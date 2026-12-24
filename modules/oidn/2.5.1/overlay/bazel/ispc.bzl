"""Multi-target ISPC compilation for Open Image Denoise.

OIDN compiles its CPU kernels for several instruction sets at once (e.g. SSE4,
AVX2, AVX-512) and lets ISPC generate a dispatcher that picks the best one at
runtime. This mirrors `ispc_target_add_sources` from `cmake/oidn_ispc.cmake`.

The ISPC binary is taken from the `@rules_ispc` toolchain.
"""

load("@rules_cc//cc:cc_library.bzl", "cc_library")

def _target_suffix(target):
    # Same naming ISPC uses for per-target outputs, e.g.
    # "sse4.1-i32x8" -> "sse4", "avx512skx-x16" -> "avx512skx", "neon-i32x8" -> "neon"
    isa = target.split("-")[0]
    if isa.startswith("sse4"):
        isa = "sse4"
    return isa

def _oidn_ispc_impl(ctx):
    info = ctx.toolchains["@rules_ispc//tools:toolchain_type"].ispc_info
    src = ctx.file.src
    base = src.basename[:-len(".ispc")]
    targets = ctx.attr.targets

    obj_ext = ".obj" if info.default_target_os == "windows" else ".o"
    header = ctx.actions.declare_file(ctx.attr.header_prefix + base + "_ispc.h")
    obj = ctx.actions.declare_file("_ispc_objs/" + ctx.label.name + "/" + base + obj_ext)
    outputs = [header, obj]
    objects = [obj]

    if len(targets) > 1:
        for t in targets:
            suffix = _target_suffix(t)
            o = ctx.actions.declare_file("_ispc_objs/" + ctx.label.name + "/" + base + "_" + suffix + obj_ext)
            h = ctx.actions.declare_file(ctx.attr.header_prefix + base + "_ispc_" + suffix + ".h")
            objects.append(o)
            outputs.append(h)
            outputs.append(o)

    args = ctx.actions.args()
    for d in ctx.attr.defines:
        args.add("-D" + d)
    args.add("-I", src.dirname)
    args.add("--arch=%s" % info.default_arch)
    args.add("--target-os=%s" % info.default_target_os)
    args.add("--addressing=64")
    args.add("-O3")
    args.add("--opt=disable-assertions")
    args.add("--woff")
    args.add("--target=%s" % ",".join(targets))
    if info.default_target_os != "windows":
        args.add("--pic")
    args.add_all(ctx.attr.ispc_opts)
    args.add("-h", header)
    args.add("-o", obj)
    args.add(src)

    ctx.actions.run(
        inputs = depset([src] + ctx.files.hdrs),
        outputs = outputs,
        arguments = [args],
        executable = info.ispc_path,
        tools = info.ispc_files,
        mnemonic = "IspcCompile",
        progress_message = "Compiling ISPC %{input} for " + ",".join(targets),
    )

    return [
        DefaultInfo(files = depset(objects)),
        OutputGroupInfo(headers = depset([header])),
    ]

_oidn_ispc = rule(
    implementation = _oidn_ispc_impl,
    attrs = {
        "src": attr.label(allow_single_file = [".ispc"], mandatory = True),
        "hdrs": attr.label_list(allow_files = [".isph"]),
        "targets": attr.string_list(mandatory = True),
        "defines": attr.string_list(),
        "ispc_opts": attr.string_list(),
        "header_prefix": attr.string(),
    },
    toolchains = ["@rules_ispc//tools:toolchain_type"],
)

def oidn_ispc_library(name, src, hdrs, targets, defines = [], ispc_opts = [], target_compatible_with = None, **kwargs):
    """Compiles `src` for all ISPC `targets` and wraps the result in a cc_library.

    The generated `<base>_ispc.h` header is placed next to the source file, so
    that `#include "<base>_ispc.h"` in the C++ sources resolves.

    Args:
      name: Name of the resulting cc_library.
      src: The .ispc file to compile.
      hdrs: .isph files included by `src`.
      targets: ISPC targets, e.g. ["sse4.1-i32x8", "avx2-i32x8"]. With more than
        one target ISPC also emits a runtime dispatcher.
      defines: Preprocessor defines handed to ISPC.
      ispc_opts: Additional ISPC command line options.
      target_compatible_with: Forwarded to all generated targets.
      **kwargs: Forwarded to the cc_library.
    """
    pkg_dir = src.rsplit("/", 1)[0] + "/" if "/" in src else ""
    _oidn_ispc(
        name = name + "_gen",
        src = src,
        hdrs = hdrs,
        targets = targets,
        defines = defines,
        ispc_opts = ispc_opts,
        header_prefix = pkg_dir,
        target_compatible_with = target_compatible_with,
    )
    native.filegroup(
        name = name + "_hdr",
        srcs = [":" + name + "_gen"],
        output_group = "headers",
        target_compatible_with = target_compatible_with,
    )
    cc_library(
        name = name,
        srcs = [":" + name + "_gen"],
        hdrs = [":" + name + "_hdr"],
        includes = [pkg_dir[:-1]] if pkg_dir else [],
        linkstatic = True,
        target_compatible_with = target_compatible_with,
        **kwargs,
    )
