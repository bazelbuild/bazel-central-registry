// Stops the build in configurations that would compile and then misbehave when run. Each
// is something the build cannot find out when it chooses what to compile, and that would
// otherwise be left to the README.

#include <cstddef>
#include <cstdint>

// --@duckdb//:jemalloc, on by default on Linux. Upstream enables its jemalloc only on 64-bit
// Linux with glibc, and the copy it vendors is configured for that.
#if defined(DUCKDB_BAZEL_JEMALLOC) && defined(__linux__)
#if !defined(__GLIBC__)
#error "DuckDB's jemalloc needs glibc, and this toolchain uses another C library (musl?). Build with --@duckdb//:jemalloc=false."
#elif UINTPTR_MAX < 0xFFFFFFFFFFFFFFFFu
#error "DuckDB's jemalloc needs a 64-bit platform. Build with --@duckdb//:jemalloc=false."
#endif
#endif

// --@duckdb//:prebuilt_extensions=true. The extensions DuckDB publishes are compiled with
// the platform's usual layout of types. What the preprocessor can see of that is checked
// in platform_name.hpp; this is the rest.
// Only on 64-bit platforms: DuckDB publishes extensions for no other, and a build for one
// reports a name of its own in any case.
#if defined(DUCKDB_BAZEL_PREBUILT_EXTENSIONS) && UINTPTR_MAX == 0xFFFFFFFFFFFFFFFFu
namespace duckdb_bazel_build_checks {

enum SmallEnum { ZERO, ONE };
static_assert(sizeof(SmallEnum) == sizeof(int),
              "--@duckdb//:prebuilt_extensions=true cannot be used with -fshort-enums: DuckDB's published "
              "extensions are compiled without it");

struct Padded {
	char first;
	long long second;
};
static_assert(offsetof(Padded, second) == alignof(long long),
              "--@duckdb//:prebuilt_extensions=true cannot be used with packed structures (-fpack-struct, /Zp): "
              "DuckDB's published extensions are compiled without them");

} // namespace duckdb_bazel_build_checks
#endif
