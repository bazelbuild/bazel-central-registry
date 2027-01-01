#ifndef CONFIG_H
#define CONFIG_H

/* Configuration for the Linux and macOS embedded library.
 * Options and platform probes correspond to upstream src/config.cmake.
 */
#define ENABLE_MIXER_THREADS 1
#define ENABLE_NATIVE_DLS 1
#define HAVE_CXX_FILESYSTEM 1
#define OSAL_cpp11 1

#define HAVE_ERRNO_H 1
#define HAVE_FCNTL_H 1
#define HAVE_LIMITS_H 1
#define HAVE_MATH_H 1
#define HAVE_PTHREAD_H 1
#define HAVE_SIGNAL_H 1
#define HAVE_STDARG_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDIO_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_MMAN_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TIME_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1

#define HAVE_COSF 1
#define HAVE_FABSF 1
#define HAVE_LOGF 1
#define HAVE_POWF 1
#define HAVE_SINF 1
#define HAVE_SQRTF 1

#ifdef __APPLE__
#define DARWIN 1
#endif

#endif /* CONFIG_H */
