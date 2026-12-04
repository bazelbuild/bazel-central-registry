# libfranka BCR module

## Overlay
- `BUILD.bazel`: Exposes the `franka` C++ library (with a `libfranka` alias) matching upstream's `CMakeLists.txt`.
- `extensions.bzl` and `BUILD.libfranka_common.bazel`: Module extension fetching the `libfranka-common` git submodule at commit `2e090a65e51c94a98f9fc82b6ec3d1aa54d0f85f` (excluded from GitHub's release archive and untagged upstream).
- `test/BUILD.bazel`: Builds and runs upstream GoogleTest unit tests under `bcr_test_module`.
- `MODULE.bazel`: Module definition matching the version checked into the BCR.

## Patches
- `pinocchio_v2_compat.patch`: Includes `<pinocchio/fwd.hpp>` before other Pinocchio headers in `src/robot_model.h` and supports Pinocchio 2.x's `Frame::parent` alongside Pinocchio 3.x's `Frame::parentJoint` in `src/robot_model.cpp`, so `libfranka` builds against `pinocchio@2.6.21.bcr.7` in the BCR.
- `fmt_runtime.patch`: Wraps dynamic format strings in `fmt::runtime(...)` in `include/franka/logging/logger.hpp` for compatibility with `fmt` 11+.
- `missing_algorithm_include.patch`: Adds `#include <algorithm>` to `src/control_types.cpp` for `std::copy`.
- `poco_1_14_test_compat.patch`: Explicitly passes `reuseAddress = false` to `Poco::Net::DatagramSocket` in `test/mock_server.cpp` for compatibility with Poco 1.14+.
