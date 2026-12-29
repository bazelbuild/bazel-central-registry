# VTK Bazel Overlay

This directory contains the Bazel Central Registry (BCR) overlay for the
[Visualization Toolkit (VTK)](https://vtk.org/).

## Layout

- `overlay/REPO.bazel`: sets `default_package_metadata = ["//:package_metadata"]` for every package in the repo.
- `overlay/BUILD.bazel`: defines `:license`, `:package_metadata`, the top-level `:vtk` aggregate library, and public `alias` targets (e.g. `@vtk//:CommonCore` -> `//Common/Core:CommonCore`).
- `overlay/vtk_defs.bzl`: shared `VTK_COPTS`, `LINUX_ONLY`, and Starlark macros:
  - `vtk_module_export_header`: generates `vtk<Module>Module.h` (including AutoInit blocks) via `write_file` and exposes it as `:module_hdr`.
  - `vtk_object_factory`: expands `CMake/vtkObjectFactory.{h,cxx}.in` via `expand_template` with static AutoInit registration.
- Per-directory `BUILD.bazel` files mirroring VTK's source tree:
  - `Utilities/` (`KWIML`, `KWSys`, `DICOMParser`, `MetaIO`)
  - `ThirdParty/` (wrappers for external BCR dependencies and bundled third-party libraries)
  - `<Group>/<Module>/` (54 VTK modules across `Common/`, `Filters/`, `Imaging/`, `IO/`, `Parallel/`, `Rendering/`, `Interaction/`, `Views/`, `Infovis/`, `Charts/`, and `GUISupport/`)
- Configured headers: generated directly from upstream `.h.in` templates using `cmake_configure_file` (with `select()` on `@platforms//os:macos` for platform differences).
- Non-config code generation:
  - `overlay/Common/Core/gen_instantiations.py`: expands `Common/Core/vtk*Instantiate.cxx.in` templates across VTK's scalar value types.
  - `overlay/Rendering/encode_resource.py`: encodes GLSL shaders and `BlueNoiseTexture64x64.jpg` into C++ string/byte literals (replacing VTK's `vtkEncodeString`).

## Updating to a New VTK Release

1. Copy the previous version directory to `modules/vtk/<new-version>/` and update `url`, `strip_prefix`, and `MODULE.bazel` version (plus `VTK_VERSION*` defines in `overlay/Common/Core/BUILD.bazel`).
2. Re-check `patches/` against the new upstream release (drop any patches already upstreamed).
3. Run `bazel run //tools:update_integrity -- vtk --version=<new-version>` and `bazel run //tools:bcr_validation -- --check=vtk@<new-version>`.
4. Build and test via `//tools:setup_presubmit_repos -- --module vtk@<new-version>`:
   - `cmake_configure_file` runs in strict mode and will immediately flag any added or removed variables in upstream `.h.in` templates.
   - Because targets use `glob()` with `exclude`, only newly added platform-specific or test files need to be added to `exclude`, and any new shaders or object factory overrides should be updated in `Rendering/OpenGL2/BUILD.bazel` / `Rendering/VolumeOpenGL2/BUILD.bazel`.
5. Add `<new-version>` to `modules/vtk/metadata.json`.
