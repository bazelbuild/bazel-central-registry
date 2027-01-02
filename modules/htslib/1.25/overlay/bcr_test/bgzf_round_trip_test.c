#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <htslib/bgzf.h>
#include <htslib/hts.h>

/* About 700 KB of text, so the file spans several 64 KiB BGZF blocks. */
#define LINES 20000
#define MARKED_LINE (LINES / 2)

static int line(char *buf, size_t size, int i) {
    return snprintf(buf, size, "line %06d of the BGZF round trip\n", i);
}

int main(void) {
    const char *tmpdir = getenv("TEST_TMPDIR");
    char path[4096], want[64], got[64];
    int64_t mark = -1;
    BGZF *fp;
    int i, n;

    if (tmpdir == NULL) {
        fputs("FAIL: TEST_TMPDIR is not set\n", stderr);
        return 1;
    }
    snprintf(path, sizeof path, "%s/round_trip.gz", tmpdir);

    fp = bgzf_open(path, "w");
    if (fp == NULL) {
        fprintf(stderr, "FAIL: bgzf_open(\"%s\", \"w\")\n", path);
        return 1;
    }
    for (i = 0; i < LINES; i++) {
        if (i == MARKED_LINE) mark = bgzf_tell(fp);
        n = line(want, sizeof want, i);
        if (bgzf_write(fp, want, (size_t)n) != n) {
            fprintf(stderr, "FAIL: bgzf_write of line %d\n", i);
            return 1;
        }
    }
    if (bgzf_close(fp) != 0) {
        fputs("FAIL: bgzf_close after writing\n", stderr);
        return 1;
    }

    fp = bgzf_open(path, "r");
    if (fp == NULL) {
        fprintf(stderr, "FAIL: bgzf_open(\"%s\", \"r\")\n", path);
        return 1;
    }
    if (bgzf_compression(fp) != bgzf) {
        fprintf(stderr, "FAIL: the file written is not BGZF (bgzf_compression() is %d)\n",
                bgzf_compression(fp));
        return 1;
    }
    if (bgzf_check_EOF(fp) != 1) {
        fputs("FAIL: the file written lacks the BGZF end-of-file block\n", stderr);
        return 1;
    }
    for (i = 0; i < LINES; i++) {
        n = line(want, sizeof want, i);
        if (bgzf_read(fp, got, (size_t)n) != n || memcmp(got, want, (size_t)n) != 0) {
            fprintf(stderr, "FAIL: line %d did not read back as written\n", i);
            return 1;
        }
    }
    if (bgzf_read(fp, got, 1) != 0) {
        fputs("FAIL: data after the last line written\n", stderr);
        return 1;
    }

    /* A virtual offset's upper bits are the compressed offset of its block. */
    if ((mark >> 16) == 0) {
        fputs("FAIL: the marked line is in the first BGZF block; the file is too small to test\n"
              "      seeking across blocks\n",
              stderr);
        return 1;
    }
    if (bgzf_seek(fp, mark, SEEK_SET) < 0) {
        fprintf(stderr, "FAIL: bgzf_seek to virtual offset %" PRId64 "\n", mark);
        return 1;
    }
    n = line(want, sizeof want, MARKED_LINE);
    if (bgzf_read(fp, got, (size_t)n) != n || memcmp(got, want, (size_t)n) != 0) {
        fprintf(stderr, "FAIL: seeking to the virtual offset taken while writing line %d read\n"
                        "      something else\n",
                MARKED_LINE);
        return 1;
    }
    if (bgzf_close(fp) != 0) {
        fputs("FAIL: bgzf_close after reading\n", stderr);
        return 1;
    }

    printf("BGZF round trip OK: %d lines read back, and line %d found again at its virtual offset\n",
           LINES, MARKED_LINE);
    return 0;
}
