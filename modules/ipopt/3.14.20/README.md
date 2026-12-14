# Ipopt 3.14.20

This entry builds the pinned COIN-OR Ipopt 3.14.20 release from source and
provides the public `@ipopt//:ipopt` target (also available as `@ipopt`). It
includes the C and C++ APIs, with double precision numbers and 32-bit indices.
Headers are available both as `<coin-or/IpStdCInterface.h>` and as
`<IpStdCInterface.h>`, matching the upstream installed header layout.

```starlark
bazel_dep(name = "ipopt", version = "3.14.20")
```

Add `@ipopt` to the `deps` of a C/C++ target. The target supplies headers and
transitive link inputs through `CcInfo`; it does not use `pkg-config` or search
for installed Ipopt libraries.

The root module must register a compatible Fortran toolchain for Ipopt's MUMPS
backend. Follow the [MUMPS toolchain setup](../../mumps/5.9.2/README.md#register-a-fortran-toolchain)
using `bazel_dep(name = "ipopt", version = "3.14.20")` in place of the direct
MUMPS dependency, or reuse a compatible Fortran toolchain the root already registers.

## Build configuration

- MUMPS 5.9.2 is the enabled numerical solver backend. The companion MUMPS
  entry builds the sequential double precision backend from source, with PORD
  ordering and the BCR OpenBLAS module for BLAS and LAPACK.
- AMPL/ASL, Java, the inexact algorithm, sensitivity analysis, and other linear
  solver backends are not included. Runtime loading of optional solvers is
  disabled.
- Linux with glibc on x86_64 and aarch64 is the supported target configuration.
  The documented GCC Fortran toolchains execute on Linux x86_64 only. An
  aarch64 build therefore needs an x86_64 execution platform and a C/C++
  toolchain targeting aarch64. Musl is not covered by this configuration.
- The MUMPS sequential MPI stubs must not be combined with a separate MPI
  implementation in the same binary.
- The existing OpenBLAS BCR entry invokes `python3` from `PATH` to generate C
  wrappers. Consequently, the full dependency build is not claimed to be
  hermetic. It does not import host BLAS, LAPACK, MUMPS, or Ipopt libraries.

The public configuration header carries the library's ABI choices without a
global `HAVE_CONFIG_H` define. `IPOPTLIB_BUILD` selects the private configuration
only while compiling the library.

`bcr_test` solves a small equality-constrained problem through the C API and
through a shared library linked from static dependencies. It also constructs an
Ipopt C++ application.

## Maintaining the overlay

`ipopt_sources.bzl` is generated from upstream `src/Makefile.am`. It includes
the main library source list, the sources required for 32-bit indices, and the
MUMPS interface. The public headers are the upstream `includeipopt_HEADERS`
list. Regenerate it after extracting the pinned source archive:

```sh
python3 overlay/generate_sources.py /path/to/Ipopt-source overlay/ipopt_sources.bzl
buildifier overlay/ipopt_sources.bzl
```

`headers.bzl` creates the flat installed header layout with Bazel symlink
actions. No upstream headers are copied into the registry.

The GitHub release has no source asset for 3.14.20. `source.json` pins the GitHub
tag archive by SHA-256; BCR's optional URL stability validation flags generated
GitHub archives. A source release asset or the documented BCR skip for that
validation is needed before submission.
