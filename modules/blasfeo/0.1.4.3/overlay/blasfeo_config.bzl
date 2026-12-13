"""Starlark rules for generating blasfeo_target.h and private K_MAX_STACK defines."""

load("@bazel_skylib//rules:common_settings.bzl", "BuildSettingInfo")
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")
load(":blasfeo_targets.bzl", "TARGETS")

_ALL_FEATURES = [
    "AVX2",
    "FMA",
    "SSE3",
    "AVX",
    "VFPv3",
    "NEON",
    "VFPv4",
    "NEONv2",
]

def _blasfeo_target_header_impl(ctx):
    target = ctx.attr.effective_target
    spec = TARGETS[target]
    la = ctx.attr.la[BuildSettingInfo].value
    mf = ctx.attr.mf[BuildSettingInfo].value
    ext_dep = ctx.attr.ext_dep[BuildSettingInfo].value
    ext_dep_malloc = ctx.attr.ext_dep_malloc[BuildSettingInfo].value
    blas_api = ctx.attr.blas_api[BuildSettingInfo].value
    fortran_blas_api = ctx.attr.fortran_blas_api[BuildSettingInfo].value

    if fortran_blas_api and not blas_api:
        fail("Invalid BLASFEO configuration: --@blasfeo//:fortran_blas_api=true requires --@blasfeo//:blas_api=true.")
    if target == "X64_INTEL_SKYLAKE_X" and la == "HIGH_PERFORMANCE" and blas_api:
        fail("Invalid BLASFEO configuration: upstream X64_INTEL_SKYLAKE_X does not support BLAS_API=ON with LA=HIGH_PERFORMANCE. Pass --@blasfeo//:blas_api=false.")
    if target == "X64_INTEL_SKYLAKE_X" and la == "HIGH_PERFORMANCE" and mf == "COLMAJ":
        fail("Invalid BLASFEO configuration: upstream X64_INTEL_SKYLAKE_X does not support MF=COLMAJ with LA=HIGH_PERFORMANCE. Use --@blasfeo//:mf=PANELMAJ.")

    substitutions = {
        "@TARGET@": target,
        "@TARGET2@": spec.target2,
        "@LA@": la,
        "@MF@": mf,
        "@EXT_DEP@": "ON" if ext_dep else "OFF",
        "@EXT_DEP_MALLOC@": "ON" if ext_dep_malloc else "OFF",
        "@BLAS_API@": "ON" if blas_api else "OFF",
        "@FORTRAN_BLAS_API@": "ON" if fortran_blas_api else "OFF",
    }

    for feat in _ALL_FEATURES:
        key = "#cmakedefine TARGET_NEED_FEATURE_{0} @TARGET_NEED_FEATURE_{0}@".format(feat)
        if feat in spec.features:
            substitutions[key] = "#define TARGET_NEED_FEATURE_{0} 1".format(feat)
        else:
            substitutions[key] = "/* #undef TARGET_NEED_FEATURE_{0} */".format(feat)

    out = ctx.outputs.out
    ctx.actions.expand_template(
        template = ctx.file.template,
        output = out,
        substitutions = substitutions,
    )
    return [DefaultInfo(files = depset([out]))]

blasfeo_target_header = rule(
    implementation = _blasfeo_target_header_impl,
    attrs = {
        "template": attr.label(allow_single_file = True, mandatory = True),
        "out": attr.output(mandatory = True),
        "effective_target": attr.string(mandatory = True),
        "la": attr.label(providers = [BuildSettingInfo], mandatory = True),
        "mf": attr.label(providers = [BuildSettingInfo], mandatory = True),
        "ext_dep": attr.label(providers = [BuildSettingInfo], mandatory = True),
        "ext_dep_malloc": attr.label(providers = [BuildSettingInfo], mandatory = True),
        "blas_api": attr.label(providers = [BuildSettingInfo], mandatory = True),
        "fortran_blas_api": attr.label(providers = [BuildSettingInfo], mandatory = True),
    },
)

def _blasfeo_k_max_stack_defines_impl(ctx):
    k_max_stack = ctx.attr.k_max_stack[BuildSettingInfo].value
    if k_max_stack <= 0:
        fail("Invalid BLASFEO configuration: --@blasfeo//:k_max_stack must be > 0, got {}.".format(k_max_stack))
    return [
        CcInfo(
            compilation_context = cc_common.create_compilation_context(
                defines = depset(["K_MAX_STACK={}".format(k_max_stack)]),
            ),
        ),
    ]

blasfeo_k_max_stack_defines = rule(
    implementation = _blasfeo_k_max_stack_defines_impl,
    attrs = {
        "k_max_stack": attr.label(providers = [BuildSettingInfo], mandatory = True),
    },
)
