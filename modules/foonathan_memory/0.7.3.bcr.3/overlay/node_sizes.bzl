"""Probe the target C++ standard library for its container node sizes."""

load("@rules_cc//cc:action_names.bzl", "ACTION_NAMES")
load("@rules_cc//cc:find_cc_toolchain.bzl", "CC_TOOLCHAIN_ATTRS", "CC_TOOLCHAIN_TYPE", "find_cc_toolchain", "use_cc_toolchain")
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")

def _container_node_sizes_impl(ctx):
    toolchain = find_cc_toolchain(ctx)
    features = cc_common.configure_features(
        ctx = ctx,
        cc_toolchain = toolchain,
        requested_features = ctx.features,
        unsupported_features = ctx.disabled_features,
    )
    compile_variables = cc_common.create_compile_variables(
        cc_toolchain = toolchain,
        feature_configuration = features,
        user_compile_flags = ctx.fragments.cpp.copts + ctx.fragments.cpp.cxxopts,
    )
    action_name = ACTION_NAMES.cpp_compile
    args = ctx.actions.args()
    args.add(ctx.file._driver)
    args.add(ctx.outputs.out)
    args.add(ctx.file._align_probe)
    args.add(ctx.file._size_probe)
    args.add(cc_common.get_tool_for_action(
        action_name = action_name,
        feature_configuration = features,
    ))
    args.add_all(cc_common.get_memory_inefficient_command_line(
        action_name = action_name,
        feature_configuration = features,
        variables = compile_variables,
    ))
    env = cc_common.get_environment_variables(
        action_name = action_name,
        feature_configuration = features,
        variables = compile_variables,
    )
    if toolchain.compiler in ["msvc-cl", "clang-cl"]:
        args.add("/Zs")

        # MSYS Bash must pass CL's slash-prefixed flags through verbatim.
        env = dict(env, MSYS2_ARG_CONV_EXCL = "*")
    else:
        args.add_all(["-fno-diagnostics-color", "-fsyntax-only"])

    ctx.actions.run_shell(
        outputs = [ctx.outputs.out],
        inputs = depset(
            [ctx.file._driver, ctx.file._align_probe, ctx.file._size_probe],
            transitive = [toolchain.all_files],
        ),
        command = 'exec "${BASH:-bash}" "$@"',
        arguments = [args],
        env = env,
        execution_requirements = {
            requirement: ""
            for requirement in cc_common.get_execution_requirements(
                action_name = action_name,
                feature_configuration = features,
            )
        },
        use_default_shell_env = True,
        mnemonic = "ContainerNodeSizes",
        progress_message = "Computing target container node sizes for %{label}",
        toolchain = CC_TOOLCHAIN_TYPE,
    )

container_node_sizes = rule(
    implementation = _container_node_sizes_impl,
    attrs = {
        "out": attr.output(mandatory = True),
        "_align_probe": attr.label(default = "//:cmake/get_align_of.cpp", allow_single_file = True),
        "_driver": attr.label(default = "//:generate_node_sizes.sh", allow_single_file = True),
        "_size_probe": attr.label(default = "//:cmake/get_node_size.cpp", allow_single_file = True),
    } | CC_TOOLCHAIN_ATTRS,
    fragments = ["cpp"],
    toolchains = use_cc_toolchain(mandatory = True),
)
