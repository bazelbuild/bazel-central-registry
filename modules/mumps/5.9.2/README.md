# MUMPS 5.9.2

This entry provides `@mumps//:mumps` (also `@mumps` and `@mumps//:dmumps`), a
source-built sequential double precision MUMPS C library. Matrix indices use
the upstream 32-bit configuration; the nonzero count uses the upstream 64-bit
type. The single precision implementation required internally by MUMPS 5.9 is
also compiled. Complex arithmetic, distributed MPI, OpenMP, GPU support, METIS,
and Scotch are not enabled.

The target supplies position independent static libraries, suitable for linking
into a consumer's executable or shared library.

The source archive is the MUMPS 5.9.2 tarball mirrored by COIN-OR's
ThirdParty-Mumps download site, pinned by SHA-256. The upstream source
is unmodified. A small generated configuration header selects 32-bit indices,
and a Bazel symlink action exposes the sequential MPI header as `mumps_mpi.h`.
The sequential implementation still uses MPI symbol names, so this target must
not be linked with a separate MPI implementation in the same binary.

## Register a Fortran toolchain

MUMPS uses the `gcc_toolchain` Fortran toolchain type to compile its sources
and select the matching static runtime. Register a compatible toolchain from
the consumer's root `MODULE.bazel`. For example, on Linux x86_64:

```starlark
bazel_dep(name = "mumps", version = "5.9.2")
bazel_dep(name = "gcc_toolchain", version = "0.13.0")

gcc_toolchains = use_extension("@gcc_toolchain//toolchain:module_extensions.bzl", "gcc_toolchains")
gcc_toolchains.toolchain(
    name = "mumps_gcc_x86_64",
    enable_fortran = True,
    gcc_version = "16.2.0",
    target_arch = "x86_64",
)
use_repo(gcc_toolchains, "mumps_gcc_x86_64")
register_toolchains("@mumps_gcc_x86_64//:fortran_toolchain")
```

MUMPS does not register toolchains in downstream builds. If the root module
already registers a compatible Fortran toolchain, reuse it. For Linux aarch64,
declare a toolchain with `target_arch = "aarch64"` and use a matching C/C++
target toolchain. These GCC Fortran toolchains execute on Linux x86_64 and use
a glibc 2.26 target sysroot. Musl is outside this configuration.

## Build dependencies

- PORD is included in the upstream archive and enabled for ordering. Its license
  information is in upstream `PORD/README`.
- `openblas@0.3.29.bcr.1` supplies source-built BLAS and LAPACK. That existing
  module invokes `python3` from `PATH` for wrapper generation.
- `fortran.bzl` passes the selected toolchain's `libgfortran.a` and, when
  present, `libquadmath.a` to downstream C/C++ links. It does not search the host
  filesystem for these libraries. A replacement Fortran toolchain must implement
  the GCC toolchain's Fortran actions and provide those runtime archives.

The MUMPS license is in upstream `LICENSE` and `doc/CeCILL-C_V1-en.txt`; the
public targets export these files.

`bcr_test` exercises the root-module toolchain setup and solves a small symmetric
indefinite system through the double precision C API.

## Maintaining the overlay

`mumps_sources.bzl` is generated from upstream `src/Makefile`,
`PORD/lib/Makefile`, and the Fortran module declarations and uses. The generator
checks for cycles and records each Fortran source's transitive module dependencies
for the compile actions. Regenerate it after extracting the pinned source archive:

```sh
python3 overlay/generate_sources.py /path/to/MUMPS-source overlay/mumps_sources.bzl
buildifier overlay/mumps_sources.bzl
```

The internal Fortran rule declares each module file and dependency explicitly,
compiles position independent objects, and returns a `CcInfo` with the archive
and runtime libraries. C source targets use `alwayslink` because MUMPS has calls
in both directions between its C and Fortran archives.
