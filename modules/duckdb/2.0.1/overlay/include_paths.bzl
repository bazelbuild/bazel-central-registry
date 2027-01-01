"""A cc_library with `includes` that reach the compiler as -I on every Bazel version.

Bazel 7 and 8 pass a cc_library's `includes` as -isystem, and Bazel 9 as -I. Apple's clang
searches /usr/local/include before the -isystem directories, so on a Mac with, say,
Homebrew's zstd there, DuckDB's sources got that zstd.h in place of the vendored one, and
a program could get another DuckDB's duckdb.hpp. With -I the directories named here come
first everywhere, as they do in upstream's CMake build.
"""

load("@rules_cc//cc:cc_library.bzl", "cc_library")
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

def _include_paths_impl(ctx):
    paths = []
    for directory in ctx.attr.dirs:
        path = "/".join([p for p in [ctx.label.workspace_root, ctx.label.package, directory] if p])
        paths.append(path or ".")

        # For generated headers, as `includes` does.
        paths.append(ctx.bin_dir.path + "/" + path if path else ctx.bin_dir.path)
    return [CcInfo(
        compilation_context = cc_common.create_compilation_context(includes = depset(paths)),
    )]

include_paths = rule(
    implementation = _include_paths_impl,
    doc = "Adds directories of this package to the include path of what depends on it, with -I.",
    attrs = {
        "dirs": attr.string_list(mandatory = True),
    },
    provides = [CcInfo],
)

def duckdb_cc_library(name, includes = [], deps = [], **kwargs):
    """rules_cc's cc_library, except for how `includes` reaches the compiler: see above."""
    if includes:
        include_paths(
            name = name + "_include_paths",
            dirs = includes,
            visibility = ["//visibility:private"],
        )
        deps = deps + [":" + name + "_include_paths"]
    cc_library(name = name, deps = deps, **kwargs)
