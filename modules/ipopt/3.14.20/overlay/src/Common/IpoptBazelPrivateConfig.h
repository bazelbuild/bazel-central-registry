#ifndef IPOPT_BAZEL_PRIVATE_CONFIG_H
#define IPOPT_BAZEL_PRIVATE_CONFIG_H

#define IPOPT_VERSION "3.14.20"
#define IPOPT_VERSION_MAJOR 3
#define IPOPT_VERSION_MINOR 14
#define IPOPT_VERSION_RELEASE 20
#define IPOPT_CHECKLEVEL 0
#define IPOPT_VERBOSITY 0
#define IPOPTLIB_EXPORT __attribute__((__visibility__("default")))
#define IPOPT_FORTRAN_INTEGER_TYPE ipindex
#define HAVE_CFLOAT 1
#define HAVE_CMATH 1
#define HAVE_DLFCN_H 1
#define HAVE_FLOAT_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_MATH_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDIO_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRINGS_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_UNISTD_H 1
#define STDC_HEADERS 1
#define IPOPT_C_FINITE std::isfinite
#define IPOPT_HAS_RAND 1
#define IPOPT_HAS_STD__RAND 1
#define IPOPT_HAS_VA_COPY 1
#define IPOPT_HAS_SIGACTION 1
#define IPOPT_HAS_LAPACK 1
#define IPOPT_HAS_MUMPS 1
#define F77_FUNC(name, NAME) name ## _
#define F77_FUNC_(name, NAME) name ## _
#define IPOPT_LAPACK_FUNC(name, NAME) name ## _
#define IPOPT_LAPACK_FUNC_(name, NAME) name ## _

#endif
