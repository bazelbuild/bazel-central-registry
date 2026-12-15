"""Builds a DuckDB extension from source and links it into a program."""

load("@bazel_skylib//rules:expand_template.bzl", "expand_template")
load("@rules_cc//cc:cc_library.bzl", "cc_library")
load(":include_paths.bzl", "include_paths")

def duckdb_static_extension(
        name,
        srcs,
        extension_version,
        extension_name = None,
        includes = [],
        implementation_deps = [],
        **kwargs):
    """A DuckDB extension, compiled from source and linked statically.

    A program that depends on this target has the extension loaded in every database it
    opens, as with the extensions that DuckDB's own build links in. The extension is
    compiled by the same toolchain and with the same DuckDB headers and defines as
    DuckDB itself, so the two cannot disagree about DuckDB's internal C++ interface.

    The sources must define the extension's entry point with DuckDB's
    DUCKDB_CPP_EXTENSION_ENTRY(<extension_name>, loader). They can include DuckDB's
    internal headers, and those of the libraries DuckDB vendors.

    The target depends on @duckdb, the static library. A program must not also depend on
    @duckdb//:duckdb_shared.

    Args:
      name: the target's name.
      srcs: the extension's sources.
      extension_version: the version that duckdb_extensions() reports for it.
      extension_name: the extension's name in DuckDB, if it is not the target's name.
      includes: directories of this package to add to the include path of the sources,
        and not to that of programs that depend on the extension.
      implementation_deps: libraries that the sources use.
      **kwargs: passed to the cc_library that compiles the sources.
    """
    extension_name = extension_name or name
    expand_template(
        name = name + "_registration",
        out = name + "_registration.cpp",
        substitutions = {
            "@NAME@": extension_name,
            "@EXTENSION_VERSION@": extension_version,
        },
        template = Label("//:bazel/static_extension.cpp.in"),
        visibility = ["//visibility:private"],
    )
    implementation_deps = implementation_deps + [Label("//:extension_sdk")]
    if includes:
        include_paths(
            name = name + "_include_paths",
            dirs = includes,
            visibility = ["//visibility:private"],
        )
        implementation_deps = implementation_deps + [":" + name + "_include_paths"]
    cc_library(
        name = name,
        srcs = srcs + [":" + name + "_registration"],
        implementation_deps = implementation_deps,
        deps = kwargs.pop("deps", []) + [Label("//:duckdb")],
        # Nothing refers to the object that does the registering.
        alwayslink = True,
        **kwargs
    )
