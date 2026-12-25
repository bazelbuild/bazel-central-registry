"""Compiler flags shared by the GEOS libraries and the test module (tests/)."""

# geos_cxx_flags in upstream's CMakeLists.txt: C++17 (cxx_std_17), which
# Bazel 7's Unix toolchain and Bazel's MSVC toolchain do not default to, and
# no fused multiply-add, which breaks the double-double arithmetic of
# src/math/DD.cpp (e.g. on ARM64).
GEOS_COPTS = select({
    Label("@rules_cc//cc/compiler:clang-cl"): [
        "/std:c++17",
        "/fp:precise",
        "/clang:-ffp-contract=off",
    ],
    Label("@rules_cc//cc/compiler:msvc-cl"): [
        "/std:c++17",
        "/fp:precise",
    ],
    "//conditions:default": [
        "-std=c++17",
        "-ffp-contract=off",
    ],
})
