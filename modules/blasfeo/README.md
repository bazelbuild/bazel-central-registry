# BLASFEO Bazel Module

This directory provides Bazel Central Registry (BCR) packaging for
[BLASFEO](https://github.com/giaf/blasfeo) (Basic Linear Algebra Subroutines For
Embedded Optimization).

## Overlay Design

- **`overlay/blasfeo_targets.bzl`**: Mirrors the 15 microarchitecture targets
  and per-target kernel/panel source lists from upstream `CMakeLists.txt`.
- **`overlay/blasfeo_config.bzl`**: Generates `include/blasfeo_target.h` from
  upstream's `blasfeo_target.h.in` template for any valid combination of build
  flags, validates invalid flag combinations at analysis time, and injects
  `K_MAX_STACK` privately via `implementation_deps` so no `-D` defines leak to
  downstream consumers.
- **`overlay/BUILD.bazel`**: Exposes `@blasfeo` (`//:blasfeo`), configurable
  `bazel_skylib` build flags (`target`, `la`, `mf`, `blas_api`,
  `fortran_blas_api`, `ext_dep`, `ext_dep_malloc`, `runtime_checks`,
  `k_max_stack`), and public effective `config_setting`s (`effective_target_*`,
  `isa_avx512`, `isa_avx2`, `isa_avx`, `isa_neon`, `la_*`, `mf_*`,
  `ext_dep_*`, `blas_api_enabled`, `fortran_blas_api_enabled`) for downstream
  modules such as `hpipm`.
- **`overlay/bcr_test/`**: Standalone `bcr_test_module` exercising external C
  and C++ consumption across default and non-default flag configurations.

### Target Selection (`--@blasfeo//:target`)

Defaults to `AUTO`, which deterministically selects a target from Bazel's target
platform constraints (no host CPUID probing):

- Linux / macOS `x86_64` (non-MSVC): `X64_INTEL_HASWELL`
- macOS `aarch64`: `ARMV8A_APPLE_M1`
- Linux `aarch64`: `ARMV8A_ARM_CORTEX_A57`
- Windows / other architectures: `GENERIC`

Override explicitly with e.g. `--@blasfeo//:target=GENERIC` or
`--@blasfeo//:target=X64_INTEL_SKYLAKE_X --@blasfeo//:blas_api=false`
(upstream `X64_INTEL_SKYLAKE_X` does not implement the column-major/BLAS API
kernels required when `BLAS_API=ON`).

### Upstream Build Notes

- Under `LA=REFERENCE` with `BLAS_API=ON`, `BUILD.bazel` also includes the two
  portable C kernels `kernel/generic/kernel_{saxpy,sdot}_lib.c` because upstream
  `blas_api/{saxpy,sdot}.c` unconditionally call `kernel_{saxpy,sdot}_11_lib`
  (required for shared-library linking with `--no-allow-shlib-undefined`).

## Patches

- **`patches/cpp_headers.patch`**: Adds missing `#ifdef __cplusplus extern "C"`
  guards to `include/blasfeo_processor_features.h` and `include/blasfeo_timing.h`,
  and aligns `blasfeo_timer`'s Linux `struct timeval` selection between C99 and
  C++ translation units.
