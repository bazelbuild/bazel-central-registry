"""Build Paho clients with separate Windows static and DLL initialization."""

load("@rules_cc//cc:defs.bzl", "cc_binary", "cc_import", "cc_library")

_WINDOWS = ["@platforms//os:windows"]

def paho_client(name, srcs, hdrs, deps, linkopts, sample, copts = []):
    """Expose the existing client and a Windows-only <name>_shared dependency.

    Args:
        name: Existing library name.
        srcs: Sources and private headers for this API.
        hdrs: Public headers for consumers of either variant.
        deps: TLS and platform dependencies.
        linkopts: System libraries for the target platform.
        sample: Upstream publish example for the link checks.
        copts: Extra compiler options for the client sources.
    """
    cc_library(
        name = name,
        srcs = srcs,
        hdrs = hdrs,
        copts = copts,
        includes = ["src"],
        linkopts = linkopts,
        linkstatic = select({
            "@platforms//os:windows": True,
            "//conditions:default": False,
        }),
        local_defines = ["OPENSSL"] + select({
            # Initialize mutexes on first use. Restrict Windows headers to
            # avoid the Wincrypt X509_NAME macro in the TLS headers.
            "@platforms//os:windows": ["PAHO_MQTT_STATIC=1", "WIN32_LEAN_AND_MEAN"],
            "//conditions:default": ["PAHO_MQTT_EXPORTS=1", "USE_LIBUUID"],
        }),
        visibility = ["//visibility:public"],
        deps = deps,
    )

    # Each DLL has its own DllMain. Only export the API marked by Paho.
    dll = "paho-" + name + ".dll"
    cc_binary(
        name = dll,
        srcs = srcs + [h for h in hdrs if h not in srcs],
        copts = copts,
        features = ["-windows_export_all_symbols", "-mingw_export_all_symbols"],
        includes = ["src"],
        linkopts = linkopts,
        linkshared = True,
        linkstatic = True,
        local_defines = ["OPENSSL", "PAHO_MQTT_EXPORTS=1", "WIN32_LEAN_AND_MEAN"],
        target_compatible_with = _WINDOWS,
        deps = deps,
    )
    native.filegroup(
        name = name + "_interface",
        srcs = [":" + dll],
        output_group = "interface_library",
        target_compatible_with = _WINDOWS,
    )
    cc_import(
        name = name + "_import",
        # MSVC uses the import library. MinGW can link against the DLL.
        interface_library = select({
            ":windows_msvc": ":" + name + "_interface",
            ":windows_clang_cl": ":" + name + "_interface",
            "//conditions:default": None,
        }),
        shared_library = ":" + dll,
        target_compatible_with = _WINDOWS,
    )
    cc_library(
        name = name + "_shared",
        hdrs = hdrs,
        defines = ["PAHO_MQTT_IMPORTS=1"],
        includes = ["src"],
        target_compatible_with = _WINDOWS,
        visibility = ["//visibility:public"],
        deps = [":" + name + "_import"],
    )

    # Link the examples without contacting a public broker.
    for suffix in ["", "_shared"]:
        cc_binary(
            name = sample + suffix,
            testonly = True,
            srcs = ["src/samples/" + sample + ".c"],
            tags = ["manual"],
            target_compatible_with = _WINDOWS if suffix else [],
            deps = [":" + name + suffix],
        )
