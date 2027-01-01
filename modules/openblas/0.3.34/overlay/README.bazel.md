# OpenBLAS for Bazel

Add the following line to your `MODULE.bazel`.

```starlark
bazel_dep(name = "openblas", version = "0.3.34")
```

Choose one target per executable. The libraries export overlapping symbols.

| Target | Interface | Kernel selection |
| --- | --- | --- |
| `@openblas` | BLAS and LAPACK for real and complex inputs, including CBLAS and LAPACKE | Portable C kernels |
| `@openblas//:openblas_real_dynamic` | Single- and double-precision real BLAS and LAPACK through the Fortran ABI | Runtime CPU dispatch on Linux x86-64 and AArch64 |

All targets use 32-bit BLAS integers. They compile upstream's C translation of LAPACK, so consumers need no Fortran compiler. Headers are available with or without the `openblas/` prefix, for example `<openblas/lapack.h>` or `<lapack.h>`.

The x86-64 dispatcher can select AVX-512 kernels on supported CPUs. On AArch64 it checks the OS hardware capabilities before selecting SVE kernels.

If you need to reproduce results from an AArch64 build configured with `NO_SVE`, use `@openblas//:openblas_real_dynamic_no_sve`. It shares the kernels and headers of the dispatched library and disables automatic SVE selection. Explicit overrides through `OPENBLAS_CORETYPE` still work.

## Updating the overlay

OpenBLAS builds many symbols from the same source with different preprocessor definitions. For example, a GEMM kernel is specialized for a precision, an operand layout and a CPU. `sources.bzl` records those choices from upstream's build. Bazel writes the specialization headers and sources, then compiles them with the registered C/C++ toolchain. Consumer builds do not run the updater or require CMake.

To regenerate `sources.bzl`, unpack the archive in `source.json`. Run the following command from the overlay directory on Linux with CMake, Clang, Python 3 and Buildifier on PATH.

```sh
python3 update.py /path/to/OpenBLAS-0.3.34
```

The updater configures each profile in a temporary directory. It matches the compiler commands against the objects in the static archive to exclude upstream tests and benchmarks.
