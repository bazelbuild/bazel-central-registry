"""Expose libdecor and Wayland headers to applications that load both at runtime."""

load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

visibility("private")

def _headers_only_impl(ctx):
    compilation_context = ctx.attr.library[CcInfo].compilation_context
    return [
        DefaultInfo(files = compilation_context.headers),
        CcInfo(compilation_context = compilation_context),
    ]

headers_only = rule(
    implementation = _headers_only_impl,
    attrs = {
        "library": attr.label(
            mandatory = True,
            providers = [CcInfo],
        ),
    },
)
