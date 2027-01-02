"""@htslib built with its four public flags set, as a consumer would set them on the command line."""

load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

_FLAGS = {
    "bz2": "@htslib//:bz2",
    "lzma": "@htslib//:lzma",
    "libdeflate": "@htslib//:libdeflate",
    "libcurl": "@htslib//:libcurl",
}

def _flags_transition_impl(_settings, attr):
    return {flag: getattr(attr, name) for name, flag in _FLAGS.items()}

_flags_transition = transition(
    implementation = _flags_transition_impl,
    inputs = [],
    outputs = _FLAGS.values(),
)

def _htslib_with_flags_impl(ctx):
    return [ctx.attr.lib[0][CcInfo]]

htslib_with_flags = rule(
    implementation = _htslib_with_flags_impl,
    doc = "lib with every --@htslib//:<flag> set to the value given here, whatever the command line sets.",
    attrs = {
        "lib": attr.label(cfg = _flags_transition, providers = [CcInfo]),
    } | {
        name: attr.bool(mandatory = True, doc = "The value of " + flag)
        for name, flag in _FLAGS.items()
    },
)
