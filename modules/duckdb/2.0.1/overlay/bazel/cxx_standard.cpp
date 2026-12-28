// DuckDB 2.0 is written in C++17. The build does not choose the standard for you: that is
// your toolchain's to set, for all of your program. Compiled as a file of its own, so that
// an older standard is reported in a line and not only as errors in DuckDB's templates.

#if defined(_MSVC_LANG)
#define DUCKDB_BAZEL_CXX _MSVC_LANG
#else
#define DUCKDB_BAZEL_CXX __cplusplus
#endif

#if DUCKDB_BAZEL_CXX < 201703L
#error "DuckDB 2.0 needs C++17 or newer. Set it for your build, for example --cxxopt=-std=c++17 --host_cxxopt=-std=c++17 (/std:c++17 with MSVC)."
#endif
