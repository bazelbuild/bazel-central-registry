# duckdb

A Bazel build of [DuckDB](https://duckdb.org). It is maintained by the community, not by
the DuckDB project: DuckDB itself builds with CMake, and the files here are laid over its
source tree.

- Documentation: <https://github.com/pcrumley/duckdb-bazel#readme>
- Problems with the build: <https://github.com/pcrumley/duckdb-bazel/issues>. Please do not
  report them to DuckDB, unless they also happen with a DuckDB that DuckDB built.

## Use

```starlark
bazel_dep(name = "duckdb", version = "2.0.1")
```

Depend on `@duckdb` and `#include "duckdb.hpp"` (C++ API) or `"duckdb.h"` (C API). DuckDB
2.0 needs C++17 or newer, and 1.5 needs C++11.

| Target | What it is |
|---|---|
| `@duckdb` | DuckDB, linked statically |
| `@duckdb//:duckdb_shared` | DuckDB, linked dynamically. A program must not depend on both |
| `@duckdb//:libduckdb` | the shared library itself: `libduckdb.so`, `libduckdb.dylib` or `duckdb.dll` |
| `@duckdb//tools/shell:duckdb` | the command-line shell |
| `@duckdb//:unittest` | DuckDB's own test suite |

## Flags

| Flag | Default | Effect |
|---|---|---|
| `--@duckdb//:parquet` | on | links the `parquet` extension |
| `--@duckdb//:json` | on in 2.0, off in 1.5 | links the `json` extension |
| `--@duckdb//:icu` | on in 2.0, off in 1.5 | links the `icu` extension: time zones and collations |
| `--@duckdb//:autocomplete`, `:tpch`, `:tpcds` | off | link those extensions |
| `--@duckdb//:jemalloc` | on | on Linux, uses DuckDB's jemalloc. It needs glibc and a 64-bit platform; elsewhere the build stops and says to turn it off |
| `--@duckdb//:prebuilt_extensions` | off | see below |
| `--@duckdb//:custom_platform=<name>` | unset | the platform name DuckDB reports, for extensions of your own |

The extension defaults are the extensions upstream links into every build of that version.

Only DuckDB 2.0 is published to the Bazel Central Registry. 1.5.6 is in the repository
linked above, which is a registry too.

## Extensions that DuckDB publishes

`INSTALL` and `LOAD` of the extensions DuckDB publishes are refused by default. Those are
compiled for DuckDB's release binaries and most use its internal C++ interface, so they
work only in a build that is binary compatible with DuckDB's. Whether yours is depends on
your toolchain and flags, and DuckDB does not check: it compares its version and a platform
name such as `linux_amd64`. So this build reports a name that no published extension has,
such as `linux_amd64_bazel`.

`--@duckdb//:prebuilt_extensions=true` allows them, in a build the module recognises as
matching DuckDB's releases: glibc and libstdc++ on Linux, Apple's Clang on macOS, MSVC's
standard library with the release runtime on Windows, and none of the defines and flags
that change the layout of DuckDB's classes. Any other build goes on refusing them, under a
name that says why, which `PRAGMA platform` shows. The documentation linked above has the
full list and what the checks cannot see.

When DuckDB's error message says to `INSTALL` an extension from the table above, set its
flag instead.

## Extensions built from source

In DuckDB 2.0, `duckdb_static_extension` in `@duckdb//:extension.bzl` compiles an extension
written against DuckDB's C++ interface in the same build, with the same toolchain, headers
and defines as DuckDB, and links it into the program. The `duckdb_httpfs` module is the
`httpfs` extension built this way.

## How the build files are made

`overlay/BUILD.bazel` is written by hand to mirror upstream's CMake build, with globs over
the source directories, and is tested for each version in the repository linked above:
DuckDB's own test suite on Linux, macOS and Windows, and the registry's presubmit on the
platforms and Bazel versions in `presubmit.yml`. `overlay/bazel/mbedtls_rename.h` is
generated; it gives DuckDB's vendored mbedtls names of its own, so that a program can link
another mbedtls.
