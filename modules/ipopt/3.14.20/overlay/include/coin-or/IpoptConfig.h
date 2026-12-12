#ifndef __IPOPTCONFIG_H__
#define __IPOPTCONFIG_H__

#ifdef IPOPTLIB_BUILD
#include "IpoptBazelPrivateConfig.h"
#else
#define IPOPT_VERSION "3.14.20"
#define IPOPT_VERSION_MAJOR 3
#define IPOPT_VERSION_MINOR 14
#define IPOPT_VERSION_RELEASE 20
#define IPOPT_CHECKLEVEL 0
#define IPOPT_VERBOSITY 0
#define IPOPT_FORTRAN_INTEGER_TYPE ipindex
#if defined(__GNUC__)
#define IPOPTLIB_EXPORT __attribute__((__visibility__("default")))
#else
#define IPOPTLIB_EXPORT
#endif
#endif

#endif
