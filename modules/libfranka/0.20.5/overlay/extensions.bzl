"""Module extension for fetching the libfranka-common git submodule."""

load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

_COMMIT = "2e090a65e51c94a98f9fc82b6ec3d1aa54d0f85f"

def _libfranka_common_impl(module_ctx):
    http_archive(
        name = "libfranka_common",
        build_file = Label("//:BUILD.libfranka_common.bazel"),
        integrity = "sha256-JanX8SA/dFJCXyZlUbR9MM4EOkCP7uKAQD3X1W1tZ3I=",
        strip_prefix = "libfranka-common-{}".format(_COMMIT),
        urls = [
            "https://github.com/frankarobotics/libfranka-common/archive/{}.tar.gz".format(_COMMIT),
        ],
    )
    if hasattr(module_ctx, "extension_metadata"):
        return module_ctx.extension_metadata(reproducible = True)
    return None

libfranka_common = module_extension(
    implementation = _libfranka_common_impl,
)
