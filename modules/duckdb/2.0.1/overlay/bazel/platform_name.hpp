// Chooses the platform name DuckDB reports. DuckDB loads an extension if it was built for
// the same DuckDB version and platform name, and cannot tell that, say, its std::string has
// another layout. Under a name that none of the extensions DuckDB publishes has, it refuses
// them rather than run into undefined behaviour.
//
// DuckDB's own name is reported only by a build with --@duckdb//:prebuilt_extensions=true
// that this file recognises as one of the configurations listed in "Recognised builds"
// below. Every other build reports <os>_<architecture>_<reason>: the reason is the first
// check that failed, or "bazel" if none did and the flag is not set. Recognition is
// necessary and not sufficient: what no single source file can see is not checked, such as
// how the program is linked and the flags other files are compiled with.
//
// --@duckdb//:custom_platform sets the name instead (DUCKDB_BAZEL_CUSTOM_PLATFORM); the
// build refuses names DuckDB publishes extensions under. Include this before any of
// DuckDB's headers.

#pragma once

// Any standard header: defines the configuration macros of the standard library and of the
// C library.
#include <string>

#ifdef DUCKDB_CUSTOM_PLATFORM
#error "Do not define DUCKDB_CUSTOM_PLATFORM: set --@duckdb//:custom_platform, or --@duckdb//:prebuilt_extensions=true to load the extensions DuckDB publishes."
#endif

#if defined(DUCKDB_BAZEL_CUSTOM_PLATFORM)

#define DUCKDB_CUSTOM_PLATFORM DUCKDB_BAZEL_CUSTOM_PLATFORM

#else

// --- What differs from DuckDB's release build, on any platform ---------------------------

#if defined(__SANITIZE_ADDRESS__) || defined(__SANITIZE_THREAD__) || defined(__SANITIZE_HWADDRESS__)
#define DUCKDB_BAZEL_SANITIZER
#elif defined(__has_feature)
#if __has_feature(address_sanitizer) || __has_feature(thread_sanitizer) || __has_feature(memory_sanitizer) ||          \
    __has_feature(hwaddress_sanitizer)
#define DUCKDB_BAZEL_SANITIZER
#endif
#endif

#if defined(DEBUG)
// Some of DuckDB's classes have extra members.
#define DUCKDB_BAZEL_REASON debug
#elif defined(STANDARD_VECTOR_SIZE) && STANDARD_VECTOR_SIZE != 2048
#define DUCKDB_BAZEL_REASON vector_size
#elif defined(DUCKDB_NO_THREADS) || defined(DUCKDB_DEBUG_NO_INLINE) || defined(DUCKDB_DISABLE_POINTER_SALT) ||         \
    defined(DUCKDB_HASH_ZERO) || defined(DUCKDB_DEBUG_MOVE) || defined(DUCKDB_CLANG_TIDY) ||                          \
    defined(DUCKDB_DEBUG_NO_SAFETY) || defined(DUCKDB_ALTERNATIVE_VERIFY) || defined(DUCKDB_SMALLER_BINARY) ||         \
    defined(DUCKDB_SMALLER_BINARY_ALL) || defined(DUCKDB_BLOCK_HEADER_STORAGE_SIZE) ||                                 \
    defined(DUCKDB_DEBUG_ASYNC_SINK_SOURCE) || defined(DUCKDB_ASCII_TREE_RENDERER) || defined(DUCKDB_R_BUILD)
// Each changes a class, a constant or an inline function in DuckDB's headers. The release
// build defines none of them.
#define DUCKDB_BAZEL_REASON duckdb_defines
#elif defined(DUCKDB_BAZEL_SANITIZER)
// Instrumented standard containers, and reports about memory the extension handles.
#define DUCKDB_BAZEL_REASON sanitizer
#elif !defined(__cpp_rtti) && !defined(__GXX_RTTI) && !defined(_CPPRTTI)
// DuckDB casts between its classes dynamically, the extension's objects included.
#define DUCKDB_BAZEL_REASON no_rtti
#endif

// --- Recognised builds --------------------------------------------------------------------
//
// One per platform DuckDB publishes extensions for and CI here loads them on:
//   Linux    x86_64 or aarch64, glibc, libstdc++ with its current std::string
//   macOS    arm64 or x86_64, Apple's clang and its libc++
//   Windows  x86_64, MSVC or clang-cl with Microsoft's standard library, release runtime

#if defined(DUCKDB_BAZEL_REASON)
#elif defined(_WIN32)

#if !defined(_MSC_VER) || defined(__MINGW32__)
#define DUCKDB_BAZEL_REASON not_msvc
#elif !defined(_M_X64)
// DuckDB's own name for this build would be wrong with MSVC on ARM64, too.
#define DUCKDB_BAZEL_REASON arch
#elif !defined(_MSVC_STL_VERSION)
#define DUCKDB_BAZEL_REASON not_msvc_stl
#elif defined(_DEBUG) || !defined(_ITERATOR_DEBUG_LEVEL) || _ITERATOR_DEBUG_LEVEL != 0
// /MDd or /MTd: the containers have extra members.
#define DUCKDB_BAZEL_REASON debug_runtime
#elif defined(_CHAR_UNSIGNED) || !defined(_NATIVE_WCHAR_T_DEFINED)
// /J, or /Zc:wchar_t-.
#define DUCKDB_BAZEL_REASON basic_types
#endif

#elif defined(__APPLE__)

#if !defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__)
// iOS and the like.
#define DUCKDB_BAZEL_REASON not_macos
#elif !defined(__aarch64__) && !defined(__x86_64__)
#define DUCKDB_BAZEL_REASON arch
#elif !defined(__apple_build_version__)
// Another clang brings its own libc++ headers, which may be configured differently.
#define DUCKDB_BAZEL_REASON not_apple_clang
#elif !defined(_LIBCPP_VERSION)
#define DUCKDB_BAZEL_REASON not_libcxx
#elif !defined(_LIBCPP_ABI_VERSION) || _LIBCPP_ABI_VERSION != 1 || defined(_LIBCPP_ABI_BOUNDED_ITERATORS) ||          \
    defined(_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING) || defined(_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR) ||            \
    defined(_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY) || defined(_LIBCPP_ABI_BOUNDED_UNIQUE_PTR)
// The second ABI of libc++, or iterators and pointers that carry their bounds.
#define DUCKDB_BAZEL_REASON libcxx_abi
#elif defined(__CHAR_UNSIGNED__) || __SIZEOF_WCHAR_T__ != 4 ||                                                         \
    (defined(__aarch64__) ? __SIZEOF_LONG_DOUBLE__ != 8 : __SIZEOF_LONG_DOUBLE__ != 16)
// -funsigned-char, -fshort-wchar or a long double of another size.
#define DUCKDB_BAZEL_REASON basic_types
#endif

#elif defined(__linux__) && !defined(__ANDROID__)

#if !(defined(__x86_64__) || defined(__aarch64__)) || defined(__ILP32__)
#define DUCKDB_BAZEL_REASON arch
#elif !defined(__GLIBC__)
// musl has extensions of its own, which nothing here tests.
#define DUCKDB_BAZEL_REASON not_glibc
#elif defined(_LIBCPP_VERSION)
// DuckDB's releases use libstdc++ on Linux.
#define DUCKDB_BAZEL_REASON libcxx
#elif !defined(__GLIBCXX__)
#define DUCKDB_BAZEL_REASON not_libstdcxx
#elif !defined(_GLIBCXX_USE_CXX11_ABI) || _GLIBCXX_USE_CXX11_ABI != 1
#define DUCKDB_BAZEL_REASON old_string_abi
#elif defined(_GLIBCXX_DEBUG)
#define DUCKDB_BAZEL_REASON libstdcxx_debug
#elif (defined(__aarch64__) ? !defined(__CHAR_UNSIGNED__) : defined(__CHAR_UNSIGNED__)) || __SIZEOF_WCHAR_T__ != 4 ||    \
    __SIZEOF_LONG_DOUBLE__ != 16
// -fsigned-char or -funsigned-char against the platform's choice, -fshort-wchar, or a long
// double of another size (-mlong-double-64).
#define DUCKDB_BAZEL_REASON basic_types
#endif

#else
#define DUCKDB_BAZEL_REASON unknown_os
#endif

#if !defined(DUCKDB_BAZEL_REASON) && !defined(DUCKDB_BAZEL_PREBUILT_EXTENSIONS)
// Recognised, but not asked to load them.
#define DUCKDB_BAZEL_REASON bazel
#endif

#ifdef DUCKDB_BAZEL_REASON

#if defined(_WIN32)
#define DUCKDB_BAZEL_OS windows_
#elif defined(__APPLE__)
#define DUCKDB_BAZEL_OS osx_
#elif defined(__linux__)
// With the underscore, because compilers may define linux itself as a macro.
#define DUCKDB_BAZEL_OS linux_
#else
#define DUCKDB_BAZEL_OS other_
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
#define DUCKDB_BAZEL_ARCH arm64
#elif defined(__x86_64__) || defined(_M_X64)
#define DUCKDB_BAZEL_ARCH amd64
#else
#define DUCKDB_BAZEL_ARCH other
#endif

#define DUCKDB_BAZEL_JOIN_IMPL(os, arch, reason) os##arch##_##reason
#define DUCKDB_BAZEL_JOIN(os, arch, reason)      DUCKDB_BAZEL_JOIN_IMPL(os, arch, reason)
#define DUCKDB_CUSTOM_PLATFORM DUCKDB_BAZEL_JOIN(DUCKDB_BAZEL_OS, DUCKDB_BAZEL_ARCH, DUCKDB_BAZEL_REASON)

#endif // DUCKDB_BAZEL_REASON

#endif // DUCKDB_BAZEL_CUSTOM_PLATFORM
