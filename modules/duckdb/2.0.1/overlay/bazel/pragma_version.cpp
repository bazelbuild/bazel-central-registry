// Compiles upstream's file that reports DuckDB's version and platform, with the platform
// name that platform_name.hpp chooses.

#include "bazel/platform_name.hpp"

#include "src/function/table/version/pragma_version.cpp"
