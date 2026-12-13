#include <cmath>
#include <cstdio>

#include "blasfeo.h"

int main() {
    blasfeo_timer timer;
    blasfeo_tic(&timer);

    char lib_features[128] = {0};
    blasfeo_processor_library_string(lib_features);

    blasfeo_dmat sA, sB, sC;
    blasfeo_allocate_dmat(2, 2, &sA);
    blasfeo_allocate_dmat(2, 2, &sB);
    blasfeo_allocate_dmat(2, 2, &sC);

    double A[4] = {1.0, 3.0, 2.0, 4.0};
    double B[4] = {5.0, 7.0, 6.0, 8.0};
    double C[4] = {0.0, 0.0, 0.0, 0.0};

    blasfeo_pack_dmat(2, 2, A, 2, &sA, 0, 0);
    blasfeo_pack_dmat(2, 2, B, 2, &sB, 0, 0);
    blasfeo_dgemm_nn(2, 2, 2, 1.0, &sA, 0, 0, &sB, 0, 0, 0.0, &sC, 0, 0, &sC, 0, 0);
    blasfeo_unpack_dmat(2, 2, &sC, 0, 0, C, 2);

    blasfeo_free_dmat(&sA);
    blasfeo_free_dmat(&sB);
    blasfeo_free_dmat(&sC);

    double elapsed = blasfeo_toc(&timer);
    if (elapsed < 0.0) {
        std::fprintf(stderr, "negative elapsed time: %g\n", elapsed);
        return 1;
    }

    const double expected[4] = {19.0, 43.0, 22.0, 50.0};
    for (int i = 0; i < 4; ++i) {
        if (std::fabs(C[i] - expected[i]) > 1e-12) {
            std::fprintf(stderr, "cpp dgemm mismatch: C[%d] = %.12g\n", i, C[i]);
            return 1;
        }
    }
    return 0;
}
