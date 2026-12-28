"""Builds the shared versions of the libraries."""

load("@rules_cc//cc:cc_shared_library.bzl", "cc_shared_library")

def glib_shared_library(name, lib, dynamic_deps = []):
    """Builds lib<lib>-2.0.so.0 from the library with the same name as its package.

    Args:
      name: Name of the target.
      lib: Name of the library, which is also the name of its package.
      dynamic_deps: The shared libraries that it links to.
    """
    cc_shared_library(
        name = name,
        additional_linker_inputs = ["//:shared.lds"],
        dynamic_deps = dynamic_deps,
        exports_filter = ["//%s:__subpackages__" % lib],
        shared_lib_name = "lib%s-2.0.so.0" % lib,
        target_compatible_with = ["@platforms//os:linux"],
        user_link_flags = [
            "-Wl,-soname,lib%s-2.0.so.0" % lib,
            "-Wl,-rpath,$ORIGIN",
            "-Wl,--version-script=$(location //:shared.lds)",
        ],
        visibility = ["//visibility:public"],
        deps = [":" + lib],
    )
