#include <stdio.h>
#include <string.h>
#include <openblas/lapack.h>

extern void openblas_set_num_threads(int);
extern char *openblas_get_corename(void);
extern void sgemm_(const char *, const char *, const int *, const int *,
                   const int *, const float *, const float *, const int *,
                   const float *, const int *, const float *, float *, const int *);

static int check_product(int transpose) {
    // Odd dimensions and a padded stride exercise the tail kernels.
    enum { M = 131, N = 137, K = 259, LD = M + 2 };
    static float a[M * K], b[K * N], c[LD * N];
    const int m = M, n = N, k = K, ld = LD, lda = transpose ? K : M;
    const float one = 1;

    for (int i = 0; i < M * K; ++i) a[i] = i % 17 - 8;
    for (int i = 0; i < K * N; ++i) b[i] = i % 11 - 5;
    for (int i = 0; i < LD * N; ++i) c[i] = 7;

    sgemm_(transpose ? "T" : "N", "N", &m, &n, &k, &one, a, &lda,
           b, &k, &one, c, &ld);

    for (int j = 0; j < N; ++j) {
        for (int i = 0; i < LD; ++i) {
            // All products and partial sums are exactly representable.
            float expected = 7;
            if (i < M) {
                for (int p = 0; p < K; ++p)
                    expected += a[transpose ? i * K + p : p * M + i] * b[j * K + p];
            }
            if (c[j * LD + i] != expected) {
                fprintf(stderr, "SGEMM (%s, transpose=%d) [%d,%d] got %g, want %g\n",
                        openblas_get_corename(), transpose, i, j, c[j * LD + i], expected);
                return 1;
            }
        }
    }
    return 0;
}

int main(void) {
    for (int threads = 1; threads <= 2; ++threads) {
        openblas_set_num_threads(threads);
        if (check_product(0) || check_product(1)) return 1;
    }

#ifdef CHECK_NO_SVE_DISPATCH
    const char *core = openblas_get_corename();
    if (!strcmp(core, "armv8sve") || !strcmp(core, "neoversev1")) {
        fprintf(stderr, "Unexpected automatic SVE dispatch to %s\n", core);
        return 1;
    }
#endif

    const lapack_int n = 2, nrhs = 1;
    double a[] = {0, 1, 2, 3}, b[] = {4, 7};
    lapack_int pivots[2], info;
    LAPACK_dgesv(&n, &nrhs, a, &n, pivots, b, &n, &info);
    if (info != 0 || pivots[0] != 2 || b[0] != 1 || b[1] != 2) {
        fprintf(stderr, "DGESV info=%d, solution=(%g, %g), want (1, 2)\n",
                (int)info, b[0], b[1]);
        return 1;
    }
    return 0;
}
