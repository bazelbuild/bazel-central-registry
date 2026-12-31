#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "mbedtls/build_info.h"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/version.h"
#include "psa/crypto.h"

#if defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__) || \
    defined(__NetBSD__) || defined(__OpenBSD__) || defined(__ANDROID__)
#define BCR_EXPECT_POSIX_THREADING 1
#else
#define BCR_EXPECT_POSIX_THREADING 0
#endif

#if defined(MBEDTLS_THREADING_PTHREAD)
#include <pthread.h>

enum {
  kNumThreads = 8,
  kIterationsPerThread = 64,
};

typedef struct {
  mbedtls_entropy_context entropy;
  mbedtls_ctr_drbg_context drbg;
  pthread_mutex_t start_mu;
  pthread_cond_t start_cv;
  int ready_count;
  int go;
} SharedRngContext;

typedef struct {
  SharedRngContext *shared;
  int status;
} WorkerArg;

static void *WorkerMain(void *raw_arg) {
  WorkerArg *arg = (WorkerArg *)raw_arg;
  SharedRngContext *shared = arg->shared;

  pthread_mutex_lock(&shared->start_mu);
  shared->ready_count += 1;
  if (shared->ready_count == kNumThreads) {
    shared->go = 1;
    pthread_cond_broadcast(&shared->start_cv);
  } else {
    while (!shared->go) {
      pthread_cond_wait(&shared->start_cv, &shared->start_mu);
    }
  }
  pthread_mutex_unlock(&shared->start_mu);

  for (int i = 0; i < kIterationsPerThread; ++i) {
    unsigned char buf[32];
    int ret = mbedtls_ctr_drbg_random(&shared->drbg, buf, sizeof(buf));
    if (ret != 0) {
      arg->status = ret;
      return NULL;
    }
    psa_status_t status = psa_generate_random(buf, sizeof(buf));
    if (status != PSA_SUCCESS) {
      arg->status = (int)status;
      return NULL;
    }
  }

  arg->status = 0;
  return NULL;
}
#endif

int main(void) {
#if BCR_EXPECT_POSIX_THREADING
#if !defined(MBEDTLS_THREADING_C) || !defined(MBEDTLS_THREADING_PTHREAD)
  fprintf(stderr,
          "Expected MBEDTLS_THREADING_C and MBEDTLS_THREADING_PTHREAD to be "
          "enabled by default on POSIX platforms.\n");
  return 1;
#else
#if defined(MBEDTLS_VERSION_C) && defined(MBEDTLS_VERSION_FEATURES)
  if (mbedtls_version_check_feature("MBEDTLS_THREADING_C") != 0 ||
      mbedtls_version_check_feature("MBEDTLS_THREADING_PTHREAD") != 0) {
    fprintf(stderr,
            "mbedtls library was compiled without MBEDTLS_THREADING_C / "
            "MBEDTLS_THREADING_PTHREAD.\n");
    return 1;
  }
#endif
#endif
#endif

  if (psa_crypto_init() != PSA_SUCCESS) {
    fprintf(stderr, "psa_crypto_init failed\n");
    return 1;
  }

#if defined(MBEDTLS_THREADING_PTHREAD)
  SharedRngContext shared;
  mbedtls_entropy_init(&shared.entropy);
  mbedtls_ctr_drbg_init(&shared.drbg);
  if (pthread_mutex_init(&shared.start_mu, NULL) != 0 ||
      pthread_cond_init(&shared.start_cv, NULL) != 0) {
    fprintf(stderr, "pthread sync init failed\n");
    return 1;
  }
  shared.ready_count = 0;
  shared.go = 0;

  int ret = mbedtls_ctr_drbg_seed(&shared.drbg, mbedtls_entropy_func,
                                  &shared.entropy, NULL, 0);
  if (ret != 0) {
    fprintf(stderr, "mbedtls_ctr_drbg_seed failed: -0x%04x\n",
            (unsigned int)(-ret));
    return 1;
  }
  /* Match libcurl's prediction-resistance mode so each call exercises
   * mbedtls_entropy_func() concurrently across threads. */
  mbedtls_ctr_drbg_set_prediction_resistance(&shared.drbg,
                                             MBEDTLS_CTR_DRBG_PR_ON);

  pthread_t threads[kNumThreads];
  WorkerArg args[kNumThreads];
  for (int i = 0; i < kNumThreads; ++i) {
    args[i].shared = &shared;
    args[i].status = -1;
    if (pthread_create(&threads[i], NULL, WorkerMain, &args[i]) != 0) {
      fprintf(stderr, "pthread_create failed at index %d\n", i);
      return 1;
    }
  }

  int failed = 0;
  for (int i = 0; i < kNumThreads; ++i) {
    if (pthread_join(threads[i], NULL) != 0) {
      fprintf(stderr, "pthread_join failed at index %d\n", i);
      failed = 1;
    } else if (args[i].status != 0) {
      fprintf(stderr, "worker %d failed with status %d\n", i, args[i].status);
      failed = 1;
    }
  }

  pthread_cond_destroy(&shared.start_cv);
  pthread_mutex_destroy(&shared.start_mu);
  mbedtls_ctr_drbg_free(&shared.drbg);
  mbedtls_entropy_free(&shared.entropy);
  mbedtls_psa_crypto_free();
  return failed;
#else
  mbedtls_entropy_context entropy;
  mbedtls_ctr_drbg_context drbg;
  mbedtls_entropy_init(&entropy);
  mbedtls_ctr_drbg_init(&drbg);

  int ret = mbedtls_ctr_drbg_seed(&drbg, mbedtls_entropy_func, &entropy, NULL,
                                  0);
  if (ret != 0) {
    fprintf(stderr, "mbedtls_ctr_drbg_seed failed: -0x%04x\n",
            (unsigned int)(-ret));
    return 1;
  }
  mbedtls_ctr_drbg_set_prediction_resistance(&drbg, MBEDTLS_CTR_DRBG_PR_ON);

  unsigned char buf[32];
  if (mbedtls_ctr_drbg_random(&drbg, buf, sizeof(buf)) != 0 ||
      psa_generate_random(buf, sizeof(buf)) != PSA_SUCCESS) {
    fprintf(stderr, "random generation failed\n");
    return 1;
  }

  mbedtls_ctr_drbg_free(&drbg);
  mbedtls_entropy_free(&entropy);
  mbedtls_psa_crypto_free();
  return 0;
#endif
}
