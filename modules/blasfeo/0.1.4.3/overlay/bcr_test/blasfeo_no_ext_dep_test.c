#include <math.h>
#include <stdint.h>
#include <string.h>

#include "blasfeo_d_aux.h"
#include "blasfeo_d_blas.h"

/* Works even with --@blasfeo//:ext_dep=false --@blasfeo//:ext_dep_malloc=false. */
static void *align64(unsigned char *buf) {
    uintptr_t addr = (uintptr_t)buf;
    uintptr_t aligned = (addr + 63u) & ~(uintptr_t)63u;
    return (void *)aligned;
}

int main(void) {
    unsigned char rawA[4096];
    unsigned char rawB[4096];
    unsigned char rawC[4096];
    memset(rawA, 0, sizeof(rawA));
    memset(rawB, 0, sizeof(rawB));
    memset(rawC, 0, sizeof(rawC));

    int sz = blasfeo_memsize_dmat(2, 2);
    if (sz <= 0 || sz > 2048) {
        return 1;
    }

    struct blasfeo_dmat sA, sB, sC;
    blasfeo_create_dmat(2, 2, &sA, align64(rawA));
    blasfeo_create_dmat(2, 2, &sB, align64(rawB));
    blasfeo_create_dmat(2, 2, &sC, align64(rawC));

    double A[4] = {1.0, 3.0, 2.0, 4.0};
    double B[4] = {5.0, 7.0, 6.0, 8.0};
    double C[4] = {0.0, 0.0, 0.0, 0.0};

    blasfeo_pack_dmat(2, 2, A, 2, &sA, 0, 0);
    blasfeo_pack_dmat(2, 2, B, 2, &sB, 0, 0);
    blasfeo_dgemm_nn(2, 2, 2, 1.0, &sA, 0, 0, &sB, 0, 0, 0.0, &sC, 0, 0, &sC, 0, 0);
    blasfeo_unpack_dmat(2, 2, &sC, 0, 0, C, 2);

    const double expected[4] = {19.0, 43.0, 22.0, 50.0};
    for (int i = 0; i < 4; ++i) {
        if (fabs(C[i] - expected[i]) > 1e-12) {
            return 2;
        }
    }
    return 0;
}
