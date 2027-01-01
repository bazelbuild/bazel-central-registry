"""Compile OpenBLAS's specializations as individual C and assembly sources."""

load("@rules_cc//cc:cc_library.bzl", "cc_library")
load(":sources.bzl", "COMPILE_GROUPS", "CONFIG", "DEFINES", "DIRECT_SRCS", "INCLUDES", "SPECIALIZATIONS", "VERSION")

visibility("private")

def _define(value):
    return "#define " + value.replace("=", " ", 1) + "\n"

def _dispatch_headers(ctx, core):
    # Each table initializer needs prototypes suffixed with that CPU's name.
    # Match kernel/CMakeLists.txt, including whitespace before the paren.
    headers = []
    includes = []
    for template in ctx.files.prototypes:
        header = ctx.actions.declare_file(ctx.label.name + "/" + core + "_" + template.basename)
        ctx.actions.expand_template(
            template = template,
            output = header,
            substitutions = {
                "    (": "(",
                "  (": "(",
                " (": "(",
                "(": "_" + core + "(",
            },
        )
        headers.append(header)
        includes.append('#include "%s"\n' % header.basename)
    umbrella = ctx.actions.declare_file(ctx.label.name + "/kernel_" + core + ".h")
    ctx.actions.write(umbrella, "".join(includes))
    return headers + [umbrella]

def _sources_impl(ctx):
    out = []
    core = ctx.attr.core
    for symbol, args in ctx.attr.symbols.items():
        src = args[0]
        file = ctx.actions.declare_file(ctx.label.name + "/" + symbol + (".S" if src.endswith(".S") else ".c"))
        out.append(file)
        if src == "kernel/setparam-ref.c":
            ctx.actions.expand_template(
                template = ctx.file.dispatch,
                output = file,
                substitutions = {"TS": "_" + core},
            )
            out.extend(_dispatch_headers(ctx, core))
        else:
            defines = args[1:] + [
                "ASMNAME=" + symbol,
                "ASMFNAME=" + symbol + "_",
                "NAME=" + symbol + "_",
                "CNAME=" + symbol,
                'CHAR_NAME="%s_"' % symbol,
                'CHAR_CNAME="%s"' % symbol,
            ]
            ctx.actions.write(
                file,
                "".join([_define(d) for d in defines]) + '#include "%s"\n' % src,
            )
    return DefaultInfo(files = depset(out))

_sources = rule(
    implementation = _sources_impl,
    attrs = {
        "core": attr.string(),
        "symbols": attr.string_list_dict(),
        "dispatch": attr.label(allow_single_file = True),
        "prototypes": attr.label_list(allow_files = True),
    },
)

def _config_impl(ctx):
    public = ctx.attr.public
    prefix = "OPENBLAS_" if public else ""
    features = "".join([_define(prefix + v) for v in ctx.attr.settings])
    api = ""
    if public:
        api = '#define OPENBLAS_VERSION "OpenBLAS %s"\n#include "openblas_config_template.h"\n' % VERSION
    header = ctx.actions.declare_file(ctx.label.name + ".h")
    ctx.actions.expand_template(
        template = ctx.file._template,
        output = header,
        substitutions = {
            "@GUARD@": "OPENBLAS_CONFIG_H" if public else "OPENBLAS_CONFIG_H_INTERNAL",
            "@P@": prefix,
            "@SETTINGS@": features,
            "@API@": api,
        },
    )
    return DefaultInfo(files = depset([header]))

_config = rule(
    implementation = _config_impl,
    attrs = {
        "public": attr.bool(),
        "settings": attr.string_list(),
        "_template": attr.label(allow_single_file = True, default = "config.h.in"),
    },
)

def _install_impl(ctx):
    out = []
    for hdr in ctx.files.headers:
        dest = ctx.actions.declare_file(ctx.label.name + "/openblas/" + hdr.basename)
        if hdr.basename == "cblas.h":
            ctx.actions.expand_template(template = hdr, output = dest, substitutions = {"common": "openblas_config"})
        else:
            ctx.actions.symlink(output = dest, target_file = hdr)
        out.append(dest)
    return DefaultInfo(files = depset(out))

_install = rule(
    implementation = _install_impl,
    attrs = {"headers": attr.label_list(allow_files = [".h"])},
)

# Cache and blocking parameters for the portable C kernels.
_GENERIC = [
    "FUNDERSCORE",
    "BUNDERSCORE=_",
    "NEEDBUNDERSCORE=1",
    "GENERIC=1",
    "CORE_generic",
    'CHAR_CORENAME="generic"',
    "L1_DATA_SIZE=32768",
    "L1_DATA_LINESIZE=128",
    "L2_SIZE=512488",
    "L2_LINESIZE=128",
    "DTB_DEFAULT_ENTRIES=128",
    "DTB_SIZE=4096",
    "L2_ASSOCIATIVE=8",
    "NUM_CORES=64",
    "SLOCAL_BUFFER_SIZE=4096",
    "DLOCAL_BUFFER_SIZE=4096",
    "CLOCAL_BUFFER_SIZE=8192",
    "ZLOCAL_BUFFER_SIZE=8192",
    "GEMM_MULTITHREAD_THRESHOLD=4",
    "PTHREAD_CREATE_FUNC=pthread_create",
]

def _files(batches):
    by_group = {}
    for owners, (include, exclude) in batches.items():
        files = native.glob(include, exclude = exclude)
        for owner in owners:
            by_group.setdefault(owner, []).extend(files)
    return by_group

def _settings(batches):
    by_group = {}
    for owners, settings in batches.items():
        for owner in owners:
            by_group.setdefault(owner, []).extend(settings)
    return by_group

def _expand_symbols():
    symbols = {}
    for owners, sources in SPECIALIZATIONS.items():
        for owner in owners:
            core = COMPILE_GROUPS[owner][0] or ""
            by_name = symbols.setdefault(owner, {})
            for src, variants in sources.items():
                for (types, flags), templates in variants.items():
                    for precision in types.elems() if types else [""]:
                        opts = flags.split(" ") if flags else []
                        if precision in ("d", "z"):
                            opts.append("DOUBLE")
                        if precision in ("c", "z"):
                            opts.append("COMPLEX")
                        for template in templates.split(" "):
                            symbol = template.replace("*", precision).replace("{core}", core)
                            if symbol in by_name:
                                fail("duplicate symbol " + symbol)
                            by_name[symbol] = [src] + opts
    return symbols

def _library(group, direct, headers, symbols, defines, name = None):
    profile = group.split("/")[0]
    root = "gen/" + profile
    core, includes, isa = COMPILE_GROUPS[group]
    core = core or ""
    config = root + "/kernel_config/" + core + "/config_kernel" if core else root + "/config"

    wrapped = {args[0]: None for args in symbols.values()}
    special = {}
    if "kernel/setparam-ref.c" in wrapped:
        special["dispatch"] = "kernel/setparam-ref.c"
        special["prototypes"] = ["common_level1.h", "common_level2.h", "common_level3.h", "common_lapack.h"]
    generated = []
    if symbols:
        target = "gen/src/" + group
        _sources(name = target, core = core, symbols = symbols, **special)
        generated.append(":" + target)

    clang = ["-mllvm", "-exhaustive-register-search"]
    common = ["-Wno-unused-variable", "-Wno-parentheses", "-Wno-unused-function"]
    if profile != "portable":
        common.append("-O3")
    if "-mllvm" in isa:
        tuned = select({":clang": list(isa), "//conditions:default": [f for f in isa if f not in clang]})
    else:
        tuned = list(isa)
    copts = select({"@platforms//os:windows": [], "//conditions:default": common}) + tuned
    cc_library(
        name = name or group,
        srcs = direct + generated + [":" + config],
        textual_hdrs = sorted(wrapped.keys()) + headers,
        local_defines = [d.replace("{core}", core).replace('"', '\\"') for d in defines],
        includes = ["."] + [d.replace("$gen", root).replace("{core}", core) for d in includes],
        copts = copts,
        linkstatic = True,
        target_compatible_with = _constraints(profile),
    )

def _constraints(profile):
    return [] if profile == "portable" else ["@platforms//os:linux", "@platforms//cpu:" + profile]

def _public_libraries(profile, config, variants):
    root = "gen/" + profile
    prefix = root + "/include"
    installed = ["lapack.h", "lapacke_config.h", "lapacke_mangling.h"]
    if profile == "portable":
        installed.extend(["lapacke.h", "lapacke_utils.h"])
    headers = ["lapack-netlib/LAPACKE/include/" + h for h in installed]
    if profile == "portable":
        headers.append("cblas.h")

    _install(name = prefix, headers = headers + ["openblas_config_template.h"])
    public = prefix + "/openblas/openblas_config"
    _config(name = public, settings = config, public = True)

    for name, libs in variants.items():
        # The BLAS, LAPACK, and dispatch routines call back into one another.
        # Give the linker one archive so resolution does not depend on their order.
        objects = name + "/objects"
        native.filegroup(
            name = objects,
            srcs = libs,
            output_group = "compilation_outputs",
        )
        cc_library(
            name = name,
            srcs = [":" + objects],
            linkstatic = profile != "portable",
            hdrs = [":" + prefix, ":" + public],
            includes = [prefix, prefix + "/openblas"],
            linkopts = select({
                "@platforms//os:linux": ["-lpthread", "-ldl", "-lm"],
                "@platforms//os:macos": ["-lpthread", "-lm"],
                "//conditions:default": [],
            }),
            target_compatible_with = _constraints(profile),
        )

def openblas(name):
    """Declare the portable distribution and the Linux CPU dispatch variants.

    Args:
        name: Public label for the portable library.
    """
    defines = _settings(DEFINES)
    configs = _settings(CONFIG)
    configs["portable"] = _GENERIC
    for group, settings in configs.items():
        parts = group.split("/")
        header = "kernel_config/" + parts[1] + "/config_kernel" if len(parts) == 2 else "config"
        _config(name = "gen/" + parts[0] + "/" + header, settings = settings)

    direct = _files(DIRECT_SRCS)
    headers = _files(INCLUDES)
    symbols = _expand_symbols()

    # Only the AArch64 dispatcher changes with NO_SVE. Both variants use
    # the same kernels, including those selectable via OPENBLAS_CORETYPE.
    arm_group = "aarch64/blas"
    dispatcher = "driver/others/dynamic_arm64.c"
    direct[arm_group].remove(dispatcher)
    libs = {}
    for group in COMPILE_GROUPS:
        _library(group, direct.get(group, []), headers.get(group, []), symbols.get(group, {}), defines[group])
        libs.setdefault(group.split("/")[0], []).append(":" + group)

    arm_variants = {}
    for variant, flags in {"aarch64": [], "aarch64_no_sve": ["NO_SVE"]}.items():
        dispatch = variant + "/dispatch"
        _library(
            name = dispatch,
            group = arm_group,
            direct = [dispatcher],
            headers = headers[arm_group],
            symbols = {},
            defines = defines[arm_group] + flags,
        )
        arm_variants[variant] = libs["aarch64"] + [":" + dispatch]
    for profile, deps in libs.items():
        variants = arm_variants if profile == "aarch64" else {profile: deps}
        _public_libraries(profile, configs[profile], variants)

    native.alias(
        name = name,
        actual = ":portable",
        visibility = ["//visibility:public"],
    )

    native.alias(
        name = name + "_real_dynamic",
        actual = select({
            "@platforms//cpu:aarch64": ":aarch64",
            "//conditions:default": ":x86_64",
        }),
        visibility = ["//visibility:public"],
    )

    native.alias(
        name = name + "_real_dynamic_no_sve",
        actual = ":aarch64_no_sve",
        visibility = ["//visibility:public"],
    )
