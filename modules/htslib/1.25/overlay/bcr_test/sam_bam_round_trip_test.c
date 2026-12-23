/* SAM to BAM to SAM must give back the same text: header lines, CIGAR operations, mate fields,
   qualities, and aux fields of the integer, string, character, float and array types. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <htslib/sam.h>

static const char kSam[] =
    "@HD\tVN:1.6\tSO:coordinate\n"
    "@SQ\tSN:chr1\tLN:1000\n"
    "@SQ\tSN:chr2\tLN:500\n"
    "@RG\tID:rg1\tSM:sample1\n"
    "r001\t99\tchr1\t7\t30\t8M2I4M1D3M\t=\t37\t39\tTTAGATAAAGGATACTG\t*\tNM:i:3\tRG:Z:rg1\n"
    "r002\t0\tchr1\t9\t30\t3S6M1P1I4M\t*\t0\t0\tAAAAGATAAGGATA\tIIIIIIIIIIIIII\tRG:Z:rg1\t"
    "XB:B:s,1,-2,300\n"
    "r001\t147\tchr1\t37\t30\t9M\t=\t7\t-39\tCAGCGGCAT\t*\tNM:i:1\tRG:Z:rg1\tXF:f:2.5\tXC:A:q\n"
    "r004\t16\tchr2\t42\t60\t5M\t*\t0\t0\tACGTA\t#####\tRG:Z:rg1\n"
    "r003\t4\t*\t0\t0\t*\t*\t0\t0\tACGT\tIIII\tRG:Z:rg1\n";

static int copy(const char *from, const char *to, const char *mode) {
    samFile *in = sam_open(from, "r");
    samFile *out = sam_open(to, mode);
    sam_hdr_t *hdr;
    bam1_t *b = bam_init1();
    int n = 0, r;

    if (in == NULL || out == NULL || b == NULL) {
        fprintf(stderr, "FAIL: could not open %s to copy it to %s\n", from, to);
        return -1;
    }
    hdr = sam_hdr_read(in);
    if (hdr == NULL || sam_hdr_write(out, hdr) < 0) {
        fprintf(stderr, "FAIL: could not copy the header of %s to %s\n", from, to);
        return -1;
    }
    while ((r = sam_read1(in, hdr, b)) >= 0) {
        if (sam_write1(out, hdr, b) < 0) {
            fprintf(stderr, "FAIL: sam_write1 to %s, record %d\n", to, n + 1);
            return -1;
        }
        n++;
    }
    if (r < -1) {
        fprintf(stderr, "FAIL: sam_read1 from %s, record %d (%d)\n", from, n + 1, r);
        return -1;
    }
    bam_destroy1(b);
    sam_hdr_destroy(hdr);
    if (sam_close(in) < 0 || sam_close(out) < 0) {
        fprintf(stderr, "FAIL: closing %s or %s\n", from, to);
        return -1;
    }
    return n;
}

int main(void) {
    const char *tmpdir = getenv("TEST_TMPDIR");
    char sam_path[4096], bam_path[4096], back_path[4096];
    char back[sizeof kSam + 1024];
    size_t len;
    const htsFormat *format;
    samFile *fp;
    FILE *f;

    if (tmpdir == NULL) {
        fputs("FAIL: TEST_TMPDIR is not set\n", stderr);
        return 1;
    }
    snprintf(sam_path, sizeof sam_path, "%s/in.sam", tmpdir);
    snprintf(bam_path, sizeof bam_path, "%s/round_trip.bam", tmpdir);
    snprintf(back_path, sizeof back_path, "%s/back.sam", tmpdir);

    f = fopen(sam_path, "wb");
    if (f == NULL || fwrite(kSam, 1, sizeof kSam - 1, f) != sizeof kSam - 1 || fclose(f) != 0) {
        fprintf(stderr, "FAIL: could not write %s\n", sam_path);
        return 1;
    }

    if (copy(sam_path, bam_path, "wb") != 5) {
        fputs("FAIL: SAM to BAM did not copy the five records\n", stderr);
        return 1;
    }
    fp = sam_open(bam_path, "r");
    if (fp == NULL) {
        fprintf(stderr, "FAIL: could not reopen %s\n", bam_path);
        return 1;
    }
    format = hts_get_format(fp);
    if (format->format != bam || format->compression != bgzf) {
        fprintf(stderr, "FAIL: \"wb\" wrote %s, not BGZF-compressed BAM\n",
                hts_format_description(format));
        return 1;
    }
    sam_close(fp);

    if (copy(bam_path, back_path, "w") != 5) {
        fputs("FAIL: BAM to SAM did not copy the five records\n", stderr);
        return 1;
    }
    f = fopen(back_path, "rb");
    if (f == NULL) {
        fprintf(stderr, "FAIL: could not read %s\n", back_path);
        return 1;
    }
    len = fread(back, 1, sizeof back - 1, f);
    fclose(f);
    back[len] = '\0';

    if (len != sizeof kSam - 1 || memcmp(back, kSam, len) != 0) {
        size_t at = 0, start = 0, line = 1;
        for (; at < len && kSam[at] == back[at]; at++)
            if (kSam[at] == '\n') {
                start = at + 1;
                line++;
            }
        fprintf(stderr, "FAIL: SAM to BAM to SAM changed line %zu\n  wrote: %.*s\n  read:  %.*s\n",
                line, (int)strcspn(kSam + start, "\n"), kSam + start,
                (int)strcspn(back + start, "\n"), back + start);
        return 1;
    }

    printf("SAM to BAM to SAM OK: 4 header lines and 5 records came back unchanged\n");
    return 0;
}
