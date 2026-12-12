"""Default Fortran toolchains for the supported MUMPS target platforms."""

load("@gcc_toolchain//toolchain:defs.bzl", "AVAILABLE_GCC_VERSIONS", "gcc_declare_toolchain")

_GCC_VERSION = "16.2.0"

def _mumps_toolchains_impl(module_ctx):
    # The upstream module extension accepts toolchain tags only from the root
    # module. Declare this fixed Fortran dependency for ordinary MUMPS consumers.
    for arch in ["x86_64", "aarch64"]:
        gcc_declare_toolchain(
            name = "mumps_gcc_" + arch,
            target_arch = arch,
            gcc_version = _GCC_VERSION,
            gcc_versions = json.encode({_GCC_VERSION: AVAILABLE_GCC_VERSIONS[_GCC_VERSION]}),
            enable_fortran = True,
            supports_param_files = True,
        )
    return module_ctx.extension_metadata(reproducible = True)

mumps_toolchains = module_extension(implementation = _mumps_toolchains_impl)
