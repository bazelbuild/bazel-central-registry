/*
 * The role automake's test-driver plays for upstream's suite: runs one test
 * program and maps its result to a Bazel test result.
 *
 *   test-driver [EXPECTATION...] PROGRAM [ARG...]
 *
 * PROGRAM, and each ARG that names a regular file under $TEST_SRCDIR, are
 * runfiles paths ($(rlocationpath)).
 *
 * Exit 0 passes. Exit 77 is upstream's skip code and also passes, with a SKIP
 * line in the log. Exit 99 is upstream's code for a hard error and always
 * fails, as do the driver's own errors. Anything else fails.
 *
 *   --pass-output=TEXT
 *       Exit 0 counts as a failure unless PROGRAM printed TEXT.
 *
 * An expectation inverts that for a known upstream defect:
 *
 *   --xfail=OUTCOME[,OUTCOME...]
 *       PROGRAM must end with one of these outcomes: "fail" (any failure, as
 *       automake's XFAIL_TESTS), "exit:N", "signal:N" or "timeout". If PROGRAM
 *       passes instead, the test fails and names the defect.
 *   --fixed-by=URL[,URL...] or --tracked-by=TEXT
 *       The upstream fix, or, for a defect without a known one, a description.
 *   --xfail-output=TEXT
 *       The expected failure must also print TEXT.
 *   --xfail-if-output=TEXT
 *       The expectation applies only to a run that prints TEXT; any other run
 *       must pass.
 *   --may-pass
 *       The defect is a race, or shows only on some CPUs or compilers, so
 *       PROGRAM may also pass.
 *   --kill-after=SECONDS
 *       For a defect that hangs: the time a run gets before it counts as a
 *       timeout.
 *
 * PROGRAM is killed, with its process group, once three quarters of
 * $TEST_TIMEOUT have passed, so that a hang is reported here rather than by
 * Bazel.
 */

#define _POSIX_C_SOURCE 200809L

#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

enum
{
  SKIP = 77,
  HARD_ERROR = 99
};

struct outcome
{
  enum { PASSED, INCOMPLETE, EXITED, SIGNALED, TIMED_OUT } kind;
  int code;
};

static const char *
runfile (const char *path)
{
  const char *root = getenv ("TEST_SRCDIR");
  static char buf[8][PATH_MAX];
  static int next;
  struct stat st;
  char *resolved = buf[next++ % 8];

  if (root == NULL || path[0] == '/' || path[0] == '-')
    return path;
  if (snprintf (resolved, PATH_MAX, "%s/%s", root, path) >= PATH_MAX)
    return path;
  if (stat (resolved, &st) != 0 || !S_ISREG (st.st_mode))
    return path;
  return resolved;
}

static double
now (void)
{
  struct timespec ts;

  clock_gettime (CLOCK_MONOTONIC, &ts);
  return ts.tv_sec + ts.tv_nsec / 1e9;
}

static double
time_budget (void)
{
  const char *s = getenv ("TEST_TIMEOUT");
  long t = s ? strtol (s, NULL, 10) : 0;

  return t > 0 ? t * 3 / 4 : 60;
}

static void
error (const char *what)
{
  printf ("ERROR: test-driver: %s: %s\n", what, strerror (errno));
  exit (1);
}

/* Runs PROGRAM with its output in OUT, for at most LIMIT seconds. */
static struct outcome
run (char **argv, FILE *out, double limit)
{
  struct outcome result = { PASSED, 0 };
  double start = now ();
  int status, exec_errno, report[2];
  pid_t pid, r;

  fflush (NULL);
  if (pipe (report) != 0 || fcntl (report[1], F_SETFD, FD_CLOEXEC) != 0)
    error ("pipe");
  pid = fork ();
  if (pid < 0)
    error ("fork");
  if (pid == 0)
    {
      setpgid (0, 0);
      close (report[0]);
      dup2 (fileno (out), STDOUT_FILENO);
      dup2 (fileno (out), STDERR_FILENO);
      execv (argv[0], argv);
      exec_errno = errno;
      (void) !write (report[1], &exec_errno, sizeof exec_errno);
      _exit (127);
    }
  setpgid (pid, pid);
  close (report[1]);
  if (read (report[0], &exec_errno, sizeof exec_errno) == sizeof exec_errno)
    {
      errno = exec_errno;
      printf ("ERROR: test-driver: cannot run %s: %s\n", argv[0], strerror (errno));
      exit (1);
    }
  close (report[0]);

  for (;;)
    {
      r = waitpid (pid, &status, WNOHANG);
      if (r == pid)
        break;
      if (r < 0 && errno != EINTR)
        error ("waitpid");
      if (now () - start >= limit)
        {
          kill (-pid, SIGKILL);
          waitpid (pid, &status, 0);
          result.kind = TIMED_OUT;
          result.code = (int) limit;
          return result;
        }
      nanosleep (&(struct timespec) { 0, 20000000 }, NULL);
    }
  /* Kill anything PROGRAM left running in its process group. */
  kill (-pid, SIGKILL);

  if (WIFEXITED (status) && WEXITSTATUS (status) != 0)
    {
      result.kind = EXITED;
      result.code = WEXITSTATUS (status);
    }
  else if (WIFSIGNALED (status))
    {
      result.kind = SIGNALED;
      result.code = WTERMSIG (status);
    }
  return result;
}

struct output
{
  char *data;
  size_t len;
};

/* Copies what PROGRAM wrote to OUT into the log. */
static struct output
replay (FILE *out)
{
  struct output o = { NULL, 0 };
  size_t cap = 0, n;
  char buf[64 * 1024];

  rewind (out);
  while ((n = fread (buf, 1, sizeof buf, out)) > 0)
    {
      if (o.len + n > cap)
        {
          cap = 2 * (o.len + n);
          o.data = realloc (o.data, cap);
          if (o.data == NULL)
            error ("realloc");
        }
      memcpy (o.data + o.len, buf, n);
      o.len += n;
    }
  fwrite (o.data ? o.data : "", 1, o.len, stdout);
  fflush (stdout);
  return o;
}

static int
printed (struct output o, const char *text)
{
  size_t len = strlen (text);

  for (size_t i = 0; i + len <= o.len; ++i)
    if (memcmp (o.data + i, text, len) == 0)
      return 1;
  return 0;
}

static void
describe (struct outcome result, char *buf, size_t len)
{
  switch (result.kind)
    {
    case PASSED:
      snprintf (buf, len, "passed");
      break;
    case INCOMPLETE:
      snprintf (buf, len, "exit:0 without the output that marks a pass");
      break;
    case EXITED:
      snprintf (buf, len, "exit:%d", result.code);
      break;
    case SIGNALED:
      snprintf (buf, len, "signal:%d (%s)", result.code, strsignal (result.code));
      break;
    case TIMED_OUT:
      snprintf (buf, len, "timeout (killed after %d s)", result.code);
      break;
    }
}

static int
match_one (const char *expected, size_t len, struct outcome result)
{
  char *end;
  long code;

  if (len == 4 && strncmp (expected, "fail", 4) == 0)
    return result.kind != PASSED;
  if (len == 7 && strncmp (expected, "timeout", 7) == 0)
    return result.kind == TIMED_OUT;
  if (len > 5 && strncmp (expected, "exit:", 5) == 0)
    {
      code = strtol (expected + 5, &end, 10);
      if (end == expected + len)
        return result.kind == EXITED && result.code == code;
    }
  if (len > 7 && strncmp (expected, "signal:", 7) == 0)
    {
      code = strtol (expected + 7, &end, 10);
      if (end == expected + len)
        return result.kind == SIGNALED && result.code == code;
    }
  return -1;
}

/* Whether RESULT is one of the comma-separated OUTCOMES; -1 if OUTCOMES does
   not parse. */
static int
matches (const char *outcomes, struct outcome result)
{
  int any = 0, m;

  for (const char *p = outcomes;; ++p)
    {
      size_t len = strcspn (p, ",");

      m = match_one (p, len, result);
      if (m < 0)
        return -1;
      any |= m;
      p += len;
      if (*p == '\0')
        return any;
    }
}

static int
usage (const char *why, const char *arg)
{
  printf ("ERROR: test-driver: %s%s\n"
          "usage: test-driver [--pass-output=TEXT]\n"
          "                   [--xfail=OUTCOME[,OUTCOME...] (--fixed-by=URL[,URL...] | --tracked-by=TEXT)\n"
          "                    [--xfail-output=TEXT] [--xfail-if-output=TEXT] [--may-pass]\n"
          "                    [--kill-after=SECONDS]] PROGRAM [ARG...]\n",
          why, arg);
  return 1;
}

int
main (int argc, char **argv)
{
  const char *xfail = NULL, *fixed_by = NULL, *tracked_by = NULL, *output = NULL;
  const char *if_output = NULL, *pass_output = NULL, *name;
  double limit = time_budget (), kill_after = 0;
  struct outcome result = { PASSED, 0 };
  struct output o;
  char got[64], defect[1024];
  int i = 1, may_pass = 0, expected;
  char *end;
  FILE *out;

  for (; i < argc && strncmp (argv[i], "--", 2) == 0; ++i)
    {
      if (strncmp (argv[i], "--pass-output=", 14) == 0)
        pass_output = argv[i] + 14;
      else if (strncmp (argv[i], "--xfail=", 8) == 0)
        xfail = argv[i] + 8;
      else if (strncmp (argv[i], "--fixed-by=", 11) == 0)
        fixed_by = argv[i] + 11;
      else if (strncmp (argv[i], "--tracked-by=", 13) == 0)
        tracked_by = argv[i] + 13;
      else if (strncmp (argv[i], "--xfail-output=", 15) == 0)
        output = argv[i] + 15;
      else if (strncmp (argv[i], "--xfail-if-output=", 18) == 0)
        if_output = argv[i] + 18;
      else if (strcmp (argv[i], "--may-pass") == 0)
        may_pass = 1;
      else if (strncmp (argv[i], "--kill-after=", 13) == 0)
        {
          kill_after = strtol (argv[i] + 13, &end, 10);
          if (end == argv[i] + 13 || *end != '\0' || kill_after <= 0)
            return usage ("--kill-after takes a positive whole number of seconds: ", argv[i]);
        }
      else
        return usage ("unknown option: ", argv[i]);
    }
  if (i == argc)
    return usage ("no PROGRAM", "");
  if (xfail == NULL
      ? fixed_by || tracked_by || output || if_output || may_pass || kill_after
      : (fixed_by == NULL) == (tracked_by == NULL))
    return usage ("an expectation needs --xfail and one of --fixed-by or --tracked-by", "");
  if (xfail != NULL && matches (xfail, result) < 0)
    return usage ("bad --xfail outcome list: ", xfail);

  if (fixed_by)
    snprintf (defect, sizeof defect, "fixed upstream by %s", fixed_by);
  else if (tracked_by)
    snprintf (defect, sizeof defect, "%s", tracked_by);
  name = argv[i];
  for (int j = i; j < argc; ++j)
    argv[j] = (char *) runfile (argv[j]);
  out = tmpfile ();
  if (out == NULL)
    error ("tmpfile");

  if (kill_after > 0 && kill_after < limit)
    limit = kill_after;
  result = run (argv + i, out, limit);
  o = replay (out);
  if (result.kind == PASSED && pass_output != NULL && !printed (o, pass_output))
    result.kind = INCOMPLETE;
  describe (result, got, sizeof got);

  if (result.kind == EXITED && result.code == HARD_ERROR)
    {
      printf ("ERROR: %s: exit:99, upstream's code for a hard error\n", name);
      return 1;
    }
  if (result.kind == EXITED && result.code == SKIP)
    {
      printf ("SKIP: %s exited 77, upstream's code for a test that cannot run here\n", name);
      return 0;
    }
  if (xfail == NULL || (if_output != NULL && !printed (o, if_output)))
    {
      if (result.kind == PASSED)
        return 0;
      printf ("FAIL: %s: %s\n", name, got);
      return 1;
    }
  if (result.kind == PASSED && may_pass)
    {
      printf ("PASS: %s passed; the known defect (%s) does not show in every run\n", name, defect);
      return 0;
    }
  if (result.kind == PASSED)
    {
      printf ("XPASS: %s passed, but this libunwind is expected to end it with %s (%s).\n"
              "If this build has the fix, remove the --xfail expectation for this test from\n"
              "tests/BUILD.bazel.\n",
              name, xfail, defect);
      return 1;
    }
  expected = matches (xfail, result);
  if (expected && (output == NULL || printed (o, output)))
    {
      printf ("XFAIL: %s: %s, a known defect of this libunwind (%s)\n", name, got, defect);
      return 0;
    }
  printf ("FAIL: %s: %s%s, but the known defect (%s) ends it with %s%s%s%s\n",
          name, got, expected ? " without the expected output" : "", defect, xfail,
          output ? " and prints \"" : "", output ? output : "", output ? "\"" : "");
  return 1;
}
