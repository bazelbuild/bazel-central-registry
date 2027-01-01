#include <sodium.h>
#include <stdio.h>

#define CHECK(expr)                                                            \
  do {                                                                         \
    if (!(expr)) {                                                             \
      fputs(#expr " failed\n", stderr);                                        \
      return 1;                                                                \
    }                                                                          \
  } while (0)

int main(void) {
  CHECK(sodium_init() >= 0);
  CHECK(!sodium_library_minimal());

#ifdef CHECK_POSIX_FEATURES
  unsigned char *p = sodium_malloc(32);
  CHECK(p != NULL);
  CHECK(sodium_mprotect_noaccess(p) == 0);
  CHECK(sodium_mprotect_readonly(p) == 0);
  CHECK(sodium_mprotect_readwrite(p) == 0);
  randombytes_buf(p, 32);
  sodium_free(p);

#if defined(__x86_64__)
  CHECK(sodium_runtime_has_sse2());
  CHECK(crypto_aead_aes256gcm_is_available() ==
        (__builtin_cpu_supports("aes") && __builtin_cpu_supports("avx") &&
         __builtin_cpu_supports("pclmul")));
#elif defined(__APPLE__) && defined(__aarch64__)
  CHECK(crypto_aead_aes256gcm_is_available());
#endif
#endif
  return 0;
}
