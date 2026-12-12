/* Runs upstream's test programs as its check target does: from a source root that holds copies of
 * their inputs, with upstream's arguments. Runfiles are read-only, and from a consumer they are
 * rooted at the consumer's workspace, so the inputs are copied into TEST_TMPDIR, which stands in
 * for the source root.
 *
 *   staging_launcher [FILE AS]... STEP...
 *   STEP: --run [--stdin PATH] [--stdout PATH | COMPARE FILE] PROGRAM [ARG]...
 *
 * PROGRAM, each FILE and each COMPARE FILE are $(rlocationpath)s under TEST_SRCDIR, so it needs a
 * runfiles tree (--enable_runfiles on Windows). Each FILE is copied to the relative path AS under
 * TEST_TMPDIR. The steps then run there in order, each with the ARGs up to the next --run; --stdin
 * and --stdout name paths under TEST_TMPDIR. A step passes if it exits 0 and its stdout matches
 * FILE as the upstream harness that runs the command compares them:
 *   --expect   test.pl's test_cmd (test.pl:239): equal once both have CRLF turned into LF.
 *   --cmp      test.pl's cmp of a command's output (as in test_bgzip): equal byte for byte.
 *   --sed-cmp  simple_test_driver.sh (lines 63-64): stdout passed through sed, which prints each
 *              line and so ends the last one with a newline, then equal byte for byte. On Windows
 *              sed reads text mode and doesn't see a line's ending CR, so there CRLF becomes LF.
 * The first step that fails ends the test with a failing status. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <process.h>
#define make_dir(path) _mkdir(path)
#define change_dir(path) _chdir(path)
#else
#include <sys/wait.h>
#include <unistd.h>
#define make_dir(path) mkdir(path, 0777)
#define change_dir(path) chdir(path)
#endif

static void fail(const char *what, const char *path) {
    fprintf(stderr, "staging_launcher: %s %s: %s\n", what, path, strerror(errno));
    exit(1);
}

static void usage(const char *problem) {
    fprintf(stderr, "staging_launcher: %s\nusage: staging_launcher [FILE AS]... "
                    "--run [--stdin PATH] [--stdout PATH | --expect FILE] PROGRAM [ARG]...\n",
            problem);
    exit(1);
}

static char *runfile(const char *srcdir, const char *rlocationpath) {
    size_t len = strlen(srcdir) + 1 + strlen(rlocationpath) + 1;
    char *path = malloc(len);
    if (path == NULL) fail("can't allocate a path for", rlocationpath);
    snprintf(path, len, "%s/%s", srcdir, rlocationpath);
    return path;
}

static void make_parents(char *path) {
    for (char *slash = strchr(path, '/'); slash != NULL; slash = strchr(slash + 1, '/')) {
        *slash = '\0';
        if (make_dir(path) != 0 && errno != EEXIST) fail("can't create directory", path);
        *slash = '/';
    }
}

static void copy(const char *from, char *to) {
    char buffer[65536];
    size_t got;
    FILE *in = fopen(from, "rb");
    if (in == NULL) fail("can't read", from);
    make_parents(to);
    FILE *out = fopen(to, "wb");
    if (out == NULL) fail("can't write", to);
    while ((got = fread(buffer, 1, sizeof(buffer), in)) > 0)
        if (fwrite(buffer, 1, got, out) != got) fail("can't write", to);
    if (ferror(in)) fail("can't read", from);
    if (fclose(out) != 0) fail("can't write", to);
    fclose(in);
}

enum compare { COMPARE_NONE, COMPARE_TEST_CMD, COMPARE_CMP, COMPARE_SED_CMP };

/* The whole file; with fold_crlf, each CRLF turned into LF. */
static char *slurp(const char *path, size_t *len, int fold_crlf) {
    FILE *in = fopen(path, "rb");
    if (in == NULL) fail("can't read", path);
    size_t cap = 65536, n = 0, got;
    char *data = malloc(cap + 1);
    if (data == NULL) fail("can't allocate a buffer for", path);
    while ((got = fread(data + n, 1, cap - n, in)) > 0) {
        n += got;
        if (n == cap && (data = realloc(data, (cap *= 2) + 1)) == NULL)
            fail("can't allocate a buffer for", path);
    }
    if (ferror(in)) fail("can't read", path);
    fclose(in);
    size_t out = 0;
    for (size_t i = 0; i < n; i++)
        if (!(fold_crlf && data[i] == '\r' && i + 1 < n && data[i + 1] == '\n'))
            data[out++] = data[i];
    *len = out;
    return data;
}

/* Whether sed drops the CR of a CRLF line ending as it reads, as it does where text and binary
 * files differ (GNU sed's --binary turns that off). */
#ifdef _WIN32
#define SED_FOLDS_CRLF 1
#else
#define SED_FOLDS_CRLF 0
#endif

static int same_output(enum compare how, const char *expected_path, const char *actual_path) {
    size_t elen, alen, line = 1;
    char *expected = slurp(expected_path, &elen, how == COMPARE_TEST_CMD);
    char *actual = slurp(actual_path, &alen,
                         how == COMPARE_TEST_CMD || (how == COMPARE_SED_CMP && SED_FOLDS_CRLF));
    /* slurp leaves a byte spare for this. */
    if (how == COMPARE_SED_CMP && alen > 0 && actual[alen - 1] != '\n') actual[alen++] = '\n';
    for (size_t i = 0; i < elen && i < alen; i++) {
        if (expected[i] != actual[i]) {
            fprintf(stderr, "staging_launcher: stdout differs from %s at line %zu\n", expected_path,
                    line);
            return 0;
        }
        if (expected[i] == '\n') line++;
    }
    if (elen != alen) {
        fprintf(stderr, "staging_launcher: stdout is %zu bytes, %s is %zu, as compared\n", alen,
                expected_path, elen);
        return 0;
    }
    return 1;
}

#ifdef _WIN32
/* _spawnv joins its arguments with spaces, so each is quoted as the C runtime's parser expects:
 * backslashes double only before a quote, and a quote is escaped. */
static char *quote(const char *arg) {
    if (*arg != '\0' && strpbrk(arg, " \t\"") == NULL) return (char *)arg;
    char *out = malloc(2 * strlen(arg) + 3), *o = out;
    if (out == NULL) fail("can't allocate an argument for", arg);
    *o++ = '"';
    for (const char *a = arg;; a++) {
        size_t slashes = 0;
        while (*a == '\\') slashes++, a++;
        if (*a == '\0' || *a == '"') slashes *= 2;
        while (slashes--) *o++ = '\\';
        if (*a == '\0') break;
        if (*a == '"') *o++ = '\\';
        *o++ = *a;
    }
    *o++ = '"';
    *o = '\0';
    return out;
}

static int redirect(int fd, const char *path, int flags) {
    int saved = _dup(fd), file = _open(path, flags | _O_BINARY, _S_IREAD | _S_IWRITE);
    if (saved < 0 || file < 0 || _dup2(file, fd) != 0) fail("can't redirect to", path);
    _close(file);
    return saved;
}

/* Windows has no fork, so the redirections are made in this process around the spawn. */
static int run(char **argv, const char *in, const char *out) {
    int saved_in = -1, saved_out = -1;
    const char *program = argv[0];
    for (char **a = argv; *a != NULL; a++) *a = quote(*a);
    fflush(NULL);
    if (in != NULL) saved_in = redirect(0, in, _O_RDONLY);
    if (out != NULL) saved_out = redirect(1, out, _O_WRONLY | _O_CREAT | _O_TRUNC);
    intptr_t status = _spawnv(_P_WAIT, program, (const char *const *)argv);
    int spawn_errno = errno;
    if (saved_out >= 0) _dup2(saved_out, 1), _close(saved_out);
    if (saved_in >= 0) _dup2(saved_in, 0), _close(saved_in);
    errno = spawn_errno;
    if (status == -1) fail("can't run", program);
    return (int)status;
}
#else
static int run(char **argv, const char *in, const char *out) {
    fflush(NULL);
    pid_t pid = fork();
    if (pid < 0) fail("can't fork for", argv[0]);
    if (pid == 0) {
        int fd;
        /* The child reports and leaves with _exit, so it flushes nothing the parent owns. */
        if (in != NULL && ((fd = open(in, O_RDONLY)) < 0 || dup2(fd, 0) < 0 || close(fd) != 0)) {
            fprintf(stderr, "staging_launcher: can't redirect from %s: %s\n", in, strerror(errno));
            _exit(127);
        }
        if (out != NULL && ((fd = open(out, O_WRONLY | O_CREAT | O_TRUNC, 0666)) < 0 ||
                            dup2(fd, 1) < 0 || close(fd) != 0)) {
            fprintf(stderr, "staging_launcher: can't redirect to %s: %s\n", out, strerror(errno));
            _exit(127);
        }
        execv(argv[0], argv);
        fprintf(stderr, "staging_launcher: can't run %s: %s\n", argv[0], strerror(errno));
        _exit(127);
    }
    int status;
    while (waitpid(pid, &status, 0) < 0)
        if (errno != EINTR) fail("can't wait for", argv[0]);
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    fprintf(stderr, "staging_launcher: %s ended by signal %d\n", argv[0], WTERMSIG(status));
    return 128 + WTERMSIG(status);
}
#endif

int main(int argc, char **argv) {
    const char *srcdir = getenv("TEST_SRCDIR");
    const char *tmpdir = getenv("TEST_TMPDIR");
    int i = 1, step = 0;

    if (srcdir == NULL || tmpdir == NULL)
        usage("TEST_SRCDIR and TEST_TMPDIR must be set (bazel test sets both)");
    if (change_dir(tmpdir) != 0) fail("can't change into", tmpdir);
    for (; i < argc && strcmp(argv[i], "--run") != 0; i += 2) {
        if (i + 1 >= argc || strcmp(argv[i + 1], "--run") == 0) usage("a FILE has no AS path");
        copy(runfile(srcdir, argv[i]), argv[i + 1]);
    }
    if (i >= argc) usage("no --run step");
    while (i < argc) {
        const char *in = NULL, *out = NULL, *expect = NULL;
        enum compare how = COMPARE_NONE;
        char stdout_path[64]; /* Named apart from the staged files, whose AS paths are relative. */
        step++;
        for (i++; i < argc; i += 2) {
            const char **option = &expect;
            if (strcmp(argv[i], "--stdin") == 0) option = &in;
            else if (strcmp(argv[i], "--stdout") == 0) option = &out;
            else if (strcmp(argv[i], "--expect") == 0) how = COMPARE_TEST_CMD;
            else if (strcmp(argv[i], "--cmp") == 0) how = COMPARE_CMP;
            else if (strcmp(argv[i], "--sed-cmp") == 0) how = COMPARE_SED_CMP;
            else break;
            if (i + 1 >= argc) usage("an option has no value");
            if (option == &expect && expect != NULL) usage("a step takes one comparison");
            *option = argv[i + 1];
        }
        if (i >= argc || strcmp(argv[i], "--run") == 0) usage("a --run step has no PROGRAM");
        if (out != NULL && expect != NULL) usage("a step takes --stdout or a comparison, not both");
        if (expect != NULL) {
            snprintf(stdout_path, sizeof(stdout_path), ".staging_launcher.step%d.stdout", step);
            out = stdout_path;
        }
        int end = i;
        while (end < argc && strcmp(argv[end], "--run") != 0) end++;
        char **step_argv = calloc((size_t)(end - i) + 1, sizeof(char *));
        if (step_argv == NULL) fail("can't allocate arguments for", argv[i]);
        step_argv[0] = runfile(srcdir, argv[i]);
        for (int j = i + 1; j < end; j++) step_argv[j - i] = argv[j];
        int status = run(step_argv, in, out);
        if (status != 0) {
            fprintf(stderr, "staging_launcher: step %d (%s) exited with status %d\n", step, argv[i],
                    status);
            return status;
        }
        if (expect != NULL && !same_output(how, runfile(srcdir, expect), out)) return 1;
        i = end;
    }
    return 0;
}
