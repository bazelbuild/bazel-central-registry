#ifndef OPENBLAS_CONFIG_H_INTERNAL
#define OPENBLAS_CONFIG_H_INTERNAL

#if defined(__linux__)
#define OS_LINUX 1
#elif defined(__APPLE__)
#define OS_DARWIN 1
#elif defined(_WIN32)
#define OS_WINDOWS 1
#define OS_WINNT 1
#endif

#if defined(__x86_64__) || defined(_M_X64)
#define ARCH_X86_64 1
#elif defined(__aarch64__) || defined(_M_ARM64)
#define ARCH_ARM64 1
#elif defined(__i386__) || defined(_M_IX86)
#define ARCH_X86 1
#elif defined(__arm__) || defined(_M_ARM)
#define ARCH_ARM 1
#endif

#if defined(__GNUC__)
#define C_GCC 1
#elif defined(__clang__)
#define C_CLANG 1
#elif defined(_MSC_VER)
#define C_MSVC 1
#endif

#if defined(__LP64__) || defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__)
#define __64BIT__ 1
#endif

#define FUNDERSCORE
#define BUNDERSCORE _
#define NEEDBUNDERSCORE 1
#define PTHREAD_CREATE_FUNC pthread_create

/* Core settings from getarch and getarch_2nd for each --@openblas//:target. */
#if defined(OPENBLAS_TARGET_HASWELL)
#define HASWELL
#define L1_DATA_SIZE 32768
#define L1_DATA_LINESIZE 64
#define L2_SIZE 262144
#define L2_LINESIZE 64
#define DTB_DEFAULT_ENTRIES 64
#define DTB_SIZE 4096
#define HAVE_CMOV
#define HAVE_MMX
#define HAVE_SSE
#define HAVE_SSE2
#define HAVE_SSE3
#define HAVE_SSSE3
#define HAVE_SSE4_1
#define HAVE_SSE4_2
#define HAVE_AVX
#define HAVE_AVX2
#define HAVE_FMA3
#define FMA3
#define CORE_HASWELL
#define CHAR_CORENAME "HASWELL"
#define SLOCAL_BUFFER_SIZE 20480
#define DLOCAL_BUFFER_SIZE 32768
#define CLOCAL_BUFFER_SIZE 16384
#define ZLOCAL_BUFFER_SIZE 12288
#define GEMM_MULTITHREAD_THRESHOLD 4
#elif defined(OPENBLAS_TARGET_ARMV8)
#define ARMV8
#define L1_DATA_SIZE 32768
#define L1_DATA_LINESIZE 64
#define L2_SIZE 262144
#define L2_LINESIZE 64
#define DTB_DEFAULT_ENTRIES 64
#define DTB_SIZE 4096
#define L2_ASSOCIATIVE 32
#define HAVE_VFPV4
#define HAVE_VFPV3
#define HAVE_VFP
#define HAVE_NEON
#define CORE_ARMV8
#define CHAR_CORENAME "ARMV8"
#define GEMM_MULTITHREAD_THRESHOLD 4
#elif defined(OPENBLAS_TARGET_NEOVERSEN1)
#define NEOVERSEN1
#define L1_CODE_SIZE 65536
#define L1_CODE_LINESIZE 64
#define L1_CODE_ASSOCIATIVE 4
#define L1_DATA_SIZE 65536
#define L1_DATA_LINESIZE 64
#define L1_DATA_ASSOCIATIVE 4
#define L2_SIZE 1048576
#define L2_LINESIZE 64
#define L2_ASSOCIATIVE 16
#define DTB_DEFAULT_ENTRIES 64
#define DTB_SIZE 4096
#define HAVE_VFPV4
#define HAVE_VFPV3
#define HAVE_VFP
#define HAVE_NEON
#define ARMV8
#define CORE_NEOVERSEN1
#define CHAR_CORENAME "NEOVERSEN1"
#define GEMM_MULTITHREAD_THRESHOLD 4
#elif defined(OPENBLAS_TARGET_NEOVERSEV1)
#define NEOVERSEV1
#define L1_CODE_SIZE 65536
#define L1_CODE_LINESIZE 64
#define L1_CODE_ASSOCIATIVE 4
#define L1_DATA_SIZE 65536
#define L1_DATA_LINESIZE 64
#define L1_DATA_ASSOCIATIVE 4
#define L2_SIZE 1048576
#define L2_LINESIZE 64
#define L2_ASSOCIATIVE 16
#define DTB_DEFAULT_ENTRIES 64
#define DTB_SIZE 4096
#define HAVE_VFPV4
#define HAVE_VFPV3
#define HAVE_VFP
#define HAVE_NEON
#define HAVE_SVE
#define ARMV8
#define CORE_NEOVERSEV1
#define CHAR_CORENAME "NEOVERSEV1"
#define GEMM_MULTITHREAD_THRESHOLD 4
#else
#define GENERIC 1
#define L1_DATA_SIZE 32768
#define L1_DATA_LINESIZE 128
#define L2_SIZE 512488
#define L2_LINESIZE 128
#define DTB_DEFAULT_ENTRIES 128
#define DTB_SIZE 4096
#define L2_ASSOCIATIVE 8
#define CORE_generic
#define CHAR_CORENAME "generic"
#define SLOCAL_BUFFER_SIZE 4096
#define DLOCAL_BUFFER_SIZE 4096
#define CLOCAL_BUFFER_SIZE 8192
#define ZLOCAL_BUFFER_SIZE 8192
#define GEMM_MULTITHREAD_THRESHOLD 4
#endif

#endif
