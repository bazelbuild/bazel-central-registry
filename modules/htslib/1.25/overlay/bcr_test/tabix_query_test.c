/* Index a bgzipped VCF with tabix and query regions: a region returns exactly the records that
   overlap it, including one that starts before the region but whose REF reaches into it. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <htslib/bgzf.h>
#include <htslib/kstring.h>
#include <htslib/tbx.h>

static const char kVcf[] =
    "##fileformat=VCFv4.2\n"
    "##contig=<ID=chr1,length=1000>\n"
    "##contig=<ID=chr2,length=1000>\n"
    "#CHROM\tPOS\tID\tREF\tALT\tQUAL\tFILTER\tINFO\n"
    "chr1\t100\tbefore\tA\tG\t.\tPASS\t.\n"
    "chr1\t140\tspans\tACGTACGTACGTACGTACGT\tA\t.\tPASS\t.\n"
    "chr1\t200\tinside1\tC\tT\t.\tPASS\t.\n"
    "chr1\t300\tinside2\tG\tA\t.\tPASS\t.\n"
    "chr1\t400\tafter\tT\tC\t.\tPASS\t.\n"
    "chr2\t200\tother\tA\tT\t.\tPASS\t.\n";

/* Appends the ID column of every record in the region to ids, comma-separated. */
static int query(htsFile *fp, tbx_t *tbx, const char *region, kstring_t *ids) {
    kstring_t record = KS_INITIALIZE;
    hts_itr_t *itr = tbx_itr_querys(tbx, region);
    int r;

    ids->l = 0;
    if (itr == NULL) {
        fprintf(stderr, "FAIL: tbx_itr_querys(\"%s\")\n", region);
        return -1;
    }
    while ((r = tbx_itr_next(fp, tbx, itr, &record)) >= 0) {
        char *id = strchr(strchr(record.s, '\t') + 1, '\t') + 1;
        if (ids->l > 0) kputc(',', ids);
        kputsn(id, strcspn(id, "\t"), ids);
    }
    tbx_itr_destroy(itr);
    ks_free(&record);
    if (r < -1) {
        fprintf(stderr, "FAIL: tbx_itr_next in \"%s\" (%d)\n", region, r);
        return -1;
    }
    return 0;
}

static int expect(htsFile *fp, tbx_t *tbx, const char *region, const char *want) {
    kstring_t ids = KS_INITIALIZE;
    int ok;

    if (query(fp, tbx, region, &ids) < 0) return 0;
    ok = strcmp(ks_c_str(&ids), want) == 0;
    if (!ok) fprintf(stderr, "FAIL: %s returned {%s}, expected {%s}\n", region, ks_c_str(&ids), want);
    ks_free(&ids);
    return ok;
}

int main(void) {
    const char *tmpdir = getenv("TEST_TMPDIR");
    char path[4096];
    BGZF *bgzf;
    htsFile *fp;
    tbx_t *tbx;
    int ok;

    if (tmpdir == NULL) {
        fputs("FAIL: TEST_TMPDIR is not set\n", stderr);
        return 1;
    }
    snprintf(path, sizeof path, "%s/calls.vcf.gz", tmpdir);

    bgzf = bgzf_open(path, "w");
    if (bgzf == NULL || bgzf_write(bgzf, kVcf, sizeof kVcf - 1) != (ssize_t)(sizeof kVcf - 1) ||
        bgzf_close(bgzf) != 0) {
        fprintf(stderr, "FAIL: could not write %s\n", path);
        return 1;
    }
    if (tbx_index_build(path, 0, &tbx_conf_vcf) != 0) {
        fprintf(stderr, "FAIL: tbx_index_build(\"%s\") did not write a .tbi index\n", path);
        return 1;
    }

    fp = hts_open(path, "r");
    tbx = tbx_index_load(path);
    if (fp == NULL || tbx == NULL) {
        fprintf(stderr, "FAIL: could not open %s or load its index\n", path);
        return 1;
    }
    ok = expect(fp, tbx, "chr1:150-350", "spans,inside1,inside2");
    ok &= expect(fp, tbx, "chr1:401-1000", "");
    ok &= expect(fp, tbx, "chr2", "other");
    tbx_destroy(tbx);
    hts_close(fp);
    if (!ok) return 1;

    printf("tabix OK: chr1:150-350 returned spans, inside1 and inside2; chr2 returned other\n");
    return 0;
}
