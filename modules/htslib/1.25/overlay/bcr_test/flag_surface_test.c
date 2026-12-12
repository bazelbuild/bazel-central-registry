/* What each --@htslib//:<flag> gives a consumer, through htslib's public API: the hts_features()
   bit for its library, and, for libcurl, the remote schemes hopen() takes. The BUILD file sets the
   flags and states the expected values (EXPECT_*) side by side. */
#include <stdio.h>
#include <string.h>

#include <htslib/hfile.h>
#include <htslib/hts.h>

static int failures = 0;

static void expect(const char *what, int want, int got) {
    if (want == got) return;
    fprintf(stderr, "flag_surface: %s is %s, but should be %s\n", what, got ? "present" : "absent",
            want ? "present" : "absent");
    failures++;
}

static int has_scheme(const char *scheme) {
    const char *schemes[64];
    int n = 64;
    if (hfile_list_schemes(NULL, schemes, &n) < 0) {
        fprintf(stderr, "flag_surface: hfile_list_schemes failed\n");
        failures++;
        return 0;
    }
    for (int i = 0; i < n && i < 64; i++)
        if (strcmp(schemes[i], scheme) == 0) return 1;
    return 0;
}

int main(void) {
    const unsigned features = hts_features();
    printf("flag_surface: %s\n", hts_feature_string());

    expect("HTS_FEATURE_BZIP2", EXPECT_BZ2, !!(features & HTS_FEATURE_BZIP2));
    expect("HTS_FEATURE_LZMA", EXPECT_LZMA, !!(features & HTS_FEATURE_LZMA));
    expect("HTS_FEATURE_LIBDEFLATE", EXPECT_LIBDEFLATE, !!(features & HTS_FEATURE_LIBDEFLATE));
    expect("HTS_FEATURE_LIBCURL", EXPECT_LIBCURL, !!(features & HTS_FEATURE_LIBCURL));
    expect("HTS_FEATURE_GCS", EXPECT_LIBCURL, !!(features & HTS_FEATURE_GCS));
    /* S3 also needs an HMAC: CommonCrypto on macOS, and curl's default TLS library elsewhere. */
    expect("HTS_FEATURE_S3", EXPECT_LIBCURL, !!(features & HTS_FEATURE_S3));
    expect("the http:// scheme", EXPECT_LIBCURL, has_scheme("http"));
    expect("the https:// scheme", EXPECT_LIBCURL, has_scheme("https"));
    expect("the gs:// scheme", EXPECT_LIBCURL, has_scheme("gs"));
    expect("the s3:// scheme", EXPECT_LIBCURL, has_scheme("s3"));
    return failures != 0;
}
