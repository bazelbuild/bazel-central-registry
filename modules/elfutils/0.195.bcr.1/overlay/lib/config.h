#ifndef ELFUTILS_CONFIG_H
#define ELFUTILS_CONFIG_H

#define PACKAGE "elfutils"
#define PACKAGE_BUGREPORT "https://sourceware.org/bugzilla/"
#define PACKAGE_NAME "elfutils"
#define PACKAGE_STRING "elfutils 0.195"
#define PACKAGE_TARNAME "elfutils"
#define PACKAGE_URL "https://sourceware.org/elfutils/"
#define PACKAGE_VERSION "0.195"
#define VERSION "0.195"

#define HAVE_DECL_MEMPCPY 0
#define HAVE_DECL_MEMRCHR 0
#define HAVE_DECL_POWEROF2 1
#define HAVE_DECL_RAWMEMCHR 0
#define HAVE_DECL_REALLOCARRAY 1
#define HAVE_DECL_STRERROR_R 1
#define HAVE_ERR_H 1
#define HAVE_EXECINFO_H 1
#define HAVE_FALLTHROUGH 1
#define HAVE_GETRLIMIT 1
#define HAVE_INTTYPES_H 1
#define HAVE_MALLOC_H 1
#define HAVE_MALLOC_TRIM 1
#define HAVE_MREMAP 1
#define HAVE_PROCESS_VM_READV 1
#define HAVE_SCHED_GETAFFINITY 1
#define HAVE_SCHED_H 1
#define HAVE_STDATOMIC_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDIO_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRERROR_R 1
#define HAVE_STRINGS_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_RESOURCE_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1
#define HAVE_VISIBILITY 1
#define SIZEOF_LONG 8
#define STDC_HEADERS 1
#define STRERROR_R_CHAR_P 1
#define USE_LOCKS 1
#define USE_ZLIB 1
#define YYTEXT_POINTER 1

#define _FILE_OFFSET_BITS 64
#define _LARGE_FILES 1

/* configure probes these; the headers decide them per target instead. */
#if defined(__aarch64__) && defined(__linux__)
/* glibc 2.20 moved struct user_regs_struct into <sys/user.h>, where musl
   has always defined it; older glibc defines struct user_pt_regs instead. */
#include <features.h>
#if !defined(__GLIBC__)
#define HAVE_SYS_USER_REGS 1
#elif __GLIBC_PREREQ(2, 20)
#define HAVE_SYS_USER_REGS 1
#endif
/* Linux 5.0 added struct user_pac_mask to <asm/ptrace.h>. */
#include <linux/version.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 0, 0)
#define HAVE_USER_PACK_MASK 1
#endif
#endif

#include <eu-config.h>

#endif
