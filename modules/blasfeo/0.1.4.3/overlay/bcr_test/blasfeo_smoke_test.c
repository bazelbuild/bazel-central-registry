#include <math.h>
#include <stdio.h>

#include "blasfeo_d_aux.h"
#include "blasfeo_d_aux_ext_dep.h"
#include "blasfeo_d_blas.h"
#include "blasfeo_processor_features.h"
#include "blasfeo_s_aux.h"
#include "blasfeo_s_aux_ext_dep.h"
#include "blasfeo_s_blas.h"

static int test_dgemm(void) {
    struct blasfeo_dmat sA, sB, sC;
    blasfeo_allocate_dmat(2, 2, &sA);
    blasfeo_allocate_dmat(2, 2, &sB);
    blasfeo_allocate_dmat(2, 2, &sC);

    double A[4] = {1.0, 3.0, 2.0, 4.0};  /* [[1, 2], [3, 4]] col-major */
    double B[4] = {5.0, 7.0, 6.0, 8.0};  /* [[5, 6], [7, 8]] col-major */
    double C[4] = {0.0, 0.0, 0.0, 0.0};

    blasfeo_pack_dmat(2, 2, A, 2, &sA, 0, 0);
    blasfeo_pack_dmat(2, 2, B, 2, &sB, 0, 0);
    blasfeo_dgemm_nn(2, 2, 2, 1.0, &sA, 0, 0, &sB, 0, 0, 0.0, &sC, 0, 0, &sC, 0, 0);
    blasfeo_unpack_dmat(2, 2, &sC, 0, 0, C, 2);

    blasfeo_free_dmat(&sA);
    blasfeo_free_dmat(&sB);
    blasfeo_free_dmat(&sC);

    const double expected[4] = {19.0, 43.0, 22.0, 50.0};
    for (int i = 0; i < 4; ++i) {
        if (fabs(C[i] - expected[i]) > 1e-12) {
            fprintf(stderr, "dgemm mismatch: C[%d] = %.12g, expected %.12g\n", i, C[i], expected[i]);
            return 1;
        }
    }
    return 0;
}

static int test_sgemm(void) {
    struct blasfeo_smat sA, sB, sC;
    blasfeo_allocate_smat(2, 2, &sA);
    blasfeo_allocate_smat(2, 2, &sB);
    blasfeo_allocate_smat(2, 2, &sC);

    float A[4] = {1.0f, 3.0f, 2.0f, 4.0f};
    float B[4] = {5.0f, 7.0f, 6.0f, 8.0f};
    float C[4] = {0.0f, 0.0f, 0.0f, 0.0f};

    blasfeo_pack_smat(2, 2, A, 2, &sA, 0, 0);
    blasfeo_pack_smat(2, 2, B, 2, &sB, 0, 0);
    blasfeo_sgemm_nn(2, 2, 2, 1.0f, &sA, 0, 0, &sB, 0, 0, 0.0f, &sC, 0, 0, &sC, 0, 0);
    blasfeo_unpack_smat(2, 2, &sC, 0, 0, C, 2);

    blasfeo_free_smat(&sA);
    blasfeo_free_smat(&sB);
    blasfeo_free_smat(&sC);

    const float expected[4] = {19.0f, 43.0f, 22.0f, 50.0f};
    for (int i = 0; i < 4; ++i) {
        if (fabsf(C[i] - expected[i]) > 1e-5f) {
            fprintf(stderr, "sgemm mismatch: C[%d] = %.6g, expected %.6g\n", i, C[i], expected[i]);
            return 1;
        }
    }
    return 0;
}

#if defined(BLAS_API) && !defined(FORTRAN_BLAS_API)
static int test_blas_api(void) {
    char ta = 'N', tb = 'N';
    int m = 2, n = 2, k = 2, lda = 2, ldb = 2, ldc = 2;
    double alpha = 1.0, beta = 0.0;
    double A[4] = {1.0, 3.0, 2.0, 4.0};
    double B[4] = {5.0, 7.0, 6.0, 8.0};
    double C[4] = {0.0, 0.0, 0.0, 0.0};

    blasfeo_blas_dgemm(&ta, &tb, &m, &n, &k, &alpha, A, &lda, B, &ldb, &beta, C, &ldc);

    const double expected[4] = {19.0, 43.0, 22.0, 50.0};
    for (int i = 0; i < 4; ++i) {
        if (fabs(C[i] - expected[i]) > 1e-12) {
            fprintf(stderr, "blas_dgemm mismatch: C[%d] = %.12g, expected %.12g\n", i, C[i], expected[i]);
            return 1;
        }
    }
    return 0;
}
#endif

int main(void) {
    int features = 0;
    blasfeo_processor_library_features(&features);

    if (test_dgemm() != 0) return 1;
    if (test_sgemm() != 0) return 1;
#if defined(BLAS_API) && !defined(FORTRAN_BLAS_API)
    if (test_blas_api() != 0) return 1;
#endif
    return 0;
}
