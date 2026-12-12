"""Internal Fortran compilation support for the MUMPS source distribution."""

load("@gcc_toolchain//toolchain/fortran:action_names.bzl", "ACTION_NAMES")
load("@rules_cc//cc/common:cc_common.bzl", "cc_common")
load("@rules_cc//cc/common:cc_info.bzl", "CcInfo")

_FORTRAN_TOOLCHAIN = "@gcc_toolchain//toolchain/fortran:toolchain_type"

def _mumps_fortran_library_impl(ctx):
    toolchain = ctx.toolchains[_FORTRAN_TOOLCHAIN].cc
    features = cc_common.configure_features(
        ctx = ctx,
        cc_toolchain = toolchain,
        requested_features = ctx.features + ["fortran_compile_flags"],
        unsupported_features = ctx.disabled_features,
    )
    compiler = cc_common.get_tool_for_action(
        feature_configuration = features,
        action_name = ACTION_NAMES.fortran_compile,
    )
    variables = cc_common.create_compile_variables(
        cc_toolchain = toolchain,
        feature_configuration = features,
        user_compile_flags = ctx.attr.fopts,
        use_pic = True,
    )
    flags = cc_common.get_memory_inefficient_command_line(
        feature_configuration = features,
        action_name = ACTION_NAMES.fortran_compile,
        variables = variables,
    )
    env = cc_common.get_environment_variables(
        feature_configuration = features,
        action_name = ACTION_NAMES.fortran_compile,
        variables = variables,
    )

    module_outputs = {}
    objects = []
    for source in ctx.files.srcs:
        key = source.basename
        module_outputs[key] = [
            ctx.actions.declare_file(ctx.label.name + "_modules/" + module + ".mod")
            for module in ctx.attr.modules.get(key, [])
        ]
    include_dirs = depset([header.dirname for header in ctx.files.includes]).to_list()
    for source in ctx.files.srcs:
        key = source.basename
        obj = ctx.actions.declare_file(ctx.label.name + "_objects/" + key + ".pic.o")
        objects.append(obj)
        dependency_modules = [
            module
            for dependency in ctx.attr.module_deps.get(key, [])
            for module in module_outputs[dependency]
        ]
        args = ctx.actions.args()
        args.add_all(flags)
        args.add_all(include_dirs, format_each = "-I%s")
        if module_outputs[key]:
            args.add("-J" + module_outputs[key][0].dirname)
        args.add_all(depset([module.dirname for module in dependency_modules]).to_list(), format_each = "-I%s")
        args.add("-c")
        args.add(source)
        args.add("-o")
        args.add(obj)
        ctx.actions.run(
            executable = compiler,
            arguments = [args],
            inputs = depset([source] + ctx.files.includes + dependency_modules),
            outputs = [obj] + module_outputs[key],
            tools = toolchain.all_files,
            env = env,
            mnemonic = "MumpsFortranCompile",
            progress_message = "Compiling MUMPS Fortran %{input}",
            toolchain = _FORTRAN_TOOLCHAIN,
        )

    archive = ctx.actions.declare_file("lib" + ctx.label.name + ".pic.a")
    args = ctx.actions.args()
    args.add("rcsD")
    args.add(archive)
    args.add_all(objects)
    ctx.actions.run(
        executable = cc_common.get_tool_for_action(
            feature_configuration = features,
            action_name = ACTION_NAMES.fortran_archive,
        ),
        arguments = [args],
        inputs = objects,
        outputs = [archive],
        tools = toolchain.all_files,
        mnemonic = "MumpsFortranArchive",
        toolchain = _FORTRAN_TOOLCHAIN,
    )

    # Carry the runtime archives from the same toolchain into every downstream
    # C/C++ link. This does not search the host filesystem or require the root
    # module to use this GCC toolchain for its C/C++ compilation.
    runtime = []
    for basename in ["libgfortran.a", "libquadmath.a"]:
        matches = [file for file in toolchain.all_files.to_list() if file.basename == basename]
        if len(matches) > 1 or (basename == "libgfortran.a" and len(matches) != 1):
            fail("expected one {} in the selected Fortran toolchain, found {}".format(basename, matches))
        runtime.extend(matches)
    libraries = [
        cc_common.create_library_to_link(
            actions = ctx.actions,
            cc_toolchain = toolchain,
            feature_configuration = features,
            pic_static_library = file,
            alwayslink = False,
        )
        for file in [archive] + runtime
    ]
    return [
        DefaultInfo(files = depset([archive])),
        CcInfo(linking_context = cc_common.create_linking_context(
            linker_inputs = depset(
                direct = [cc_common.create_linker_input(
                    owner = ctx.label,
                    libraries = depset(libraries),
                    user_link_flags = depset(["-lm"]),
                )],
                transitive = [dep[CcInfo].linking_context.linker_inputs for dep in ctx.attr.deps],
                order = "topological",
            ),
        )),
    ]

_mumps_fortran_library = rule(
    implementation = _mumps_fortran_library_impl,
    attrs = {
        "srcs": attr.label_list(allow_files = [".F", ".f"]),
        "deps": attr.label_list(providers = [CcInfo]),
        "includes": attr.label_list(allow_files = True),
        "modules": attr.string_list_dict(),
        "module_deps": attr.string_list_dict(),
        "fopts": attr.string_list(),
    },
    fragments = ["cpp"],
    toolchains = [_FORTRAN_TOOLCHAIN],
)

def mumps_fortran_library(name, srcs, includes, modules, module_deps, **kwargs):
    """Compiles MUMPS with explicit dependencies between Fortran modules.

    Args:
      name: Target name.
      srcs: Paths to the Fortran source files.
      includes: Labels of include files used by the Fortran sources.
      modules: Map from source paths to module names, without the .mod suffix.
      module_deps: Map from source paths to sources providing directly used modules.
      **kwargs: Additional attributes passed to the internal compilation rule.
    """
    basenames = [path.split("/")[-1] for path in srcs]
    if len(basenames) != len(depset(basenames).to_list()):
        fail("MUMPS Fortran source basenames must be unique")

    # A compiler can need the modules imported by an imported module as well.
    # Include the full transitive closure in each action's sandbox inputs.
    transitive_deps = {path: list(deps) for path, deps in module_deps.items()}
    for _ in range(len(srcs)):
        changed = False
        for path in srcs:
            deps = transitive_deps.get(path, [])
            expanded = depset(deps + [
                transitive
                for dep in deps
                for transitive in transitive_deps.get(dep, [])
            ]).to_list()
            if path in expanded:
                fail("cycle in MUMPS Fortran module dependencies: " + path)
            if len(expanded) != len(deps):
                transitive_deps[path] = expanded
                changed = True
        if not changed:
            break
    _mumps_fortran_library(
        name = name,
        srcs = srcs,
        includes = includes,
        modules = {path.split("/")[-1]: names for path, names in modules.items()},
        module_deps = {
            path.split("/")[-1]: [dep.split("/")[-1] for dep in deps]
            for path, deps in transitive_deps.items()
        },
        **kwargs,
    )
