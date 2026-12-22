"""The BIND libraries in the configuration ISC DHCP needs.

DHCP is single-threaded and hands its sockets to libisc's select() loop. bind/Makefile.in
configures its bundled BIND with `--disable-threads --disable-epoll --disable-kqueue
--without-openssl` for that, where `@bind9`'s flags default to a threaded build with OpenSSL.
"""

load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

visibility("private")

_SETTINGS = {
    str(Label("@bind9//:epoll")): "no",
    str(Label("@bind9//:kqueue")): False,
    str(Label("@bind9//:openssl")): "no",
    str(Label("@bind9//:threads")): False,
}

def _bind_transition_impl(_settings, _attr):
    return _SETTINGS

_bind_transition = transition(
    implementation = _bind_transition_impl,
    inputs = [],
    outputs = _SETTINGS.keys(),
)

def _bind_library_impl(ctx):
    return [ctx.attr.library[0][CcInfo]]

bind_library = rule(
    doc = "A library of `@bind9`, built without threads or OpenSSL and with select() as its socket multiplexer.",
    implementation = _bind_library_impl,
    attrs = {
        "library": attr.label(
            doc = "The `@bind9` library.",
            cfg = _bind_transition,
            mandatory = True,
            providers = [CcInfo],
        ),
    },
    provides = [CcInfo],
)
