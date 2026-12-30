/*
 * What upstream's CMakeLists.txt generates from config_in_cmake.h, with its configure checks
 * replaced by predefined compiler macros. OPENSSL and GCM come from BUILD.bazel.
 */
#ifndef LIBSRTP_BAZEL_CONFIG_H
#define LIBSRTP_BAZEL_CONFIG_H

#define PACKAGE_VERSION "2.8.3"
#define PACKAGE_STRING "libsrtp2 2.8.3"

#define CPU_CISC 1

#if !defined(__APPLE__) && \
    (defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86))
#define HAVE_X86 1
#endif

#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#define WORDS_BIGENDIAN 1
#endif

#define HAVE_INTTYPES_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_SYS_TYPES_H 1

#ifdef _WIN32
#define HAVE_WINDOWS_H 1
#define HAVE_WINSOCK2_H 1
#else
#define HAVE_ARPA_INET_H 1
#define HAVE_NETINET_IN_H 1
#define HAVE_SYS_SOCKET_H 1
#define HAVE_UNISTD_H 1
#define HAVE_INET_ATON 1
#define HAVE_INET_PTON 1
#define HAVE_SIGACTION 1
#define HAVE_USLEEP 1
#endif

#ifdef __linux__
#define HAVE_BYTESWAP_H 1
#endif

#ifdef __APPLE__
#define HAVE_MACHINE_TYPES_H 1
#endif

#define HAVE_UINT8_T 1
#define HAVE_UINT16_T 1
#define HAVE_UINT32_T 1
#define HAVE_UINT64_T 1
#define HAVE_INT32_T 1

#ifdef __SIZEOF_LONG__
#define SIZEOF_UNSIGNED_LONG __SIZEOF_LONG__
#else
#define SIZEOF_UNSIGNED_LONG 4
#endif
#define SIZEOF_UNSIGNED_LONG_LONG 8

#define HAVE_INLINE 1

/* MSVC doesn't define the SSE macros that datatypes.h checks. */
#if !defined(__SSE2__) && (defined(_M_X64) || (defined(_M_IX86_FP) && _M_IX86_FP >= 2))
#define __SSE2__
#endif
#if !defined(__SSSE3__) && defined(__AVX__)
#define __SSSE3__
#endif
#if !defined(__SSE4_1__) && defined(__AVX__)
#define __SSE4_1__
#endif

#endif
