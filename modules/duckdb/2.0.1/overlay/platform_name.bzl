"""The platform name set with --@duckdb//:custom_platform, checked."""

load("@bazel_skylib//rules:common_settings.bzl", "BuildSettingInfo")
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

# What DuckDB's own platform.hpp composes names from. DuckDB publishes extensions under
# these names, built for its release binaries.
_OPERATING_SYSTEMS = ["linux", "osx", "windows", "freebsd"]
_ARCHITECTURES = ["amd64", "arm64", "i686", "loong64", "riscv64"]
_POSTFIXES = ["musl", "android", "mingw", "gcc4"]

# The metadata of an extension has a field of this size for the name.
_MAX_LENGTH = 32

def _is_published(name):
    parts = name.split("_")
    if parts[0] == "wasm":
        return True
    if len(parts) < 2 or parts[0] not in _OPERATING_SYSTEMS or parts[1] not in _ARCHITECTURES:
        return False
    return len(parts) == 2 or (len(parts) == 3 and parts[2] in _POSTFIXES)

def _custom_platform_impl(ctx):
    name = ctx.attr.flag[BuildSettingInfo].value
    if not name:
        return [CcInfo()]

    flag = "--@duckdb//:custom_platform=" + name
    if _is_published(name.lower()):
        fail(("%s: DuckDB publishes extensions under this name, or may. They are compiled for " +
              "its release binaries, and loading one into a build that is not binary " +
              "compatible is undefined behaviour. To load them, set " +
              "--@duckdb//:prebuilt_extensions=true instead, which checks what it can of " +
              "this build. Otherwise choose a name of your own, such as %s_custom.") % (flag, name))

    # The name reaches the compiler as a macro and DuckDB turns its tokens into a string.
    if not all([c.isalnum() or c == "_" for c in name.elems()]):
        fail(flag + ": use letters, digits and underscores only.")
    if len(name) > _MAX_LENGTH:
        fail("%s: longer than %d characters, which no extension can record." % (flag, _MAX_LENGTH))
    if name.startswith("_") or name in ["linux", "unix", "i386", "NDEBUG"]:
        fail(flag + ": compilers define this word as a macro, or may.")

    return [CcInfo(
        compilation_context = cc_common.create_compilation_context(
            defines = depset(["DUCKDB_BAZEL_CUSTOM_PLATFORM=" + name]),
        ),
    )]

custom_platform_define = rule(
    implementation = _custom_platform_impl,
    doc = "Defines DUCKDB_BAZEL_CUSTOM_PLATFORM for bazel/platform_name.hpp, if the flag is set.",
    attrs = {
        "flag": attr.label(mandatory = True, providers = [BuildSettingInfo]),
    },
    provides = [CcInfo],
)
