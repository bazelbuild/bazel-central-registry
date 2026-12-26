#ifndef PIXMAN_CONFIG_H
#define PIXMAN_CONFIG_H

#include <rules_autoconf/config.h>

#define PACKAGE "pixman"

/* Without TLS, pixman keeps its per-thread fast path cache behind a pthread
 * key, which it looks up on every composite. */
#if defined(_MSC_VER)
#define TLS __declspec(thread)
#else
#define TLS __thread
#endif

/* Without a constructor, pixman checks whether it has chosen its
 * implementation on every call. */
#if defined(__GNUC__)
#define TOOLCHAIN_SUPPORTS_ATTRIBUTE_CONSTRUCTOR 1
#define TOOLCHAIN_SUPPORTS_ATTRIBUTE_DESTRUCTOR 1
#endif

#endif /* PIXMAN_CONFIG_H */
