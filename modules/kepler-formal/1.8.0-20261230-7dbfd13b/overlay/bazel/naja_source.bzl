# Copyright 2026 keplertech.io
# SPDX-License-Identifier: Apache-2.0

"""Fetches the naja commit kepler-formal is built with.

kepler-formal needs a naja newer than the one on the Bazel Central Registry.
This is the commit of its thirdparty/naja submodule. The repository sees the
modules MODULE.bazel lists, so naja's own dependencies are declared there.
"""

load("@bazel_tools//tools/build_defs/repo:http.bzl", "http_archive")

_NAJA_COMMIT = "a79767a696e52b834d6375b4bc228cf9376c320e"

def _naja_source_impl(module_ctx):
    http_archive(
        name = "naja",
        integrity = "sha256-+AV+8zlXmT6Ytrz1CNjZd0IdPcBTjU+1+csNs9Ofu04=",
        patch_args = ["-p1"],
        patches = [Label("//bazel:naja_version.patch")],
        strip_prefix = "naja-" + _NAJA_COMMIT,
        urls = ["https://github.com/nanocoh/naja/archive/%s.tar.gz" % _NAJA_COMMIT],
    )
    return module_ctx.extension_metadata(reproducible = True)

naja_source = module_extension(implementation = _naja_source_impl)
