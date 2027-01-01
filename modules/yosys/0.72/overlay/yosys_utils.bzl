"""Yosys utilities"""

visibility("private")

# Rules for assembling the yosys share/ directory from techlibs sources.
# Most files are linked from the techlibs source. The files in directory common
# end up in the root share directory. All others remain in their directory, e.g.
#   techlibs/common/gate2lutv      => share/gate2lutv
#   techlibs/microchip/arith_map.v => share/microchip/arith_map.v
# Some files do not follow that general rule. Those are renamed.

def share_dst(src):
    """Map a techlibs/ source path to its share/ destination.

    techlibs/common/X  -> X
    techlibs/VENDOR/X  -> VENDOR/X
    """
    if src.startswith("techlibs/common/"):
        return src[len("techlibs/common/"):]
    return src[len("techlibs/"):]

def _yosys_share_tree_impl(ctx):
    share_outputs = []

    # --- Primary 1:1 mappings via label_keyed_string_dict ---
    # Build a path->File map for rename lookups while processing primary mappings.
    src_path_map = {}
    for target, dst in ctx.attr.file_map.items():
        files = target.files.to_list()
        if len(files) != 1:
            fail("yosys_share_tree: label must resolve to exactly one file: " + str(target.label))
        src_file = files[0]
        short = src_file.short_path
        if short.startswith("../"):
            short = short.split("/", 2)[2]
        src_path_map[short] = src_file
        out = ctx.actions.declare_file(ctx.attr.dir_name + "/" + dst)
        ctx.actions.symlink(output = out, target_file = src_file)
        share_outputs.append(out)

    # --- Rename/extra-destination mappings ---
    for mapping in ctx.attr.renames:
        src_key, dst = mapping.split(":", 1)
        src_file = src_path_map.get(src_key)
        if src_file == None:
            fail("yosys_share_tree: rename source not found in file_map: " + src_key)
        out = ctx.actions.declare_file(ctx.attr.dir_name + "/" + dst)
        ctx.actions.symlink(output = out, target_file = src_file)
        share_outputs.append(out)

    return [DefaultInfo(files = depset(share_outputs))]

yosys_share_tree = rule(
    implementation = _yosys_share_tree_impl,
    doc = (
        "Generates the share file tree for yosys by linking to the right\n" +
        "files in the source repository."
    ),
    attrs = {
        "dir_name": attr.string(
            doc = "Name of the top-level output directory for the generated share tree.",
            default = "share",
        ),
        "file_map": attr.label_keyed_string_dict(
            doc = "Primary 1:1 mappings: {source_label: destination_within_share}",
            allow_files = True,
        ),
        "renames": attr.string_list(
            doc = (
                "Extra rename mappings for files needing multiple destinations.\n" +
                "Format: workspace/relative/src:dest/within/share"
            ),
        ),
    },
)

_PY_EXEC_TOOLS_TOOLCHAIN = "@rules_python//python:exec_tools_toolchain_type"

# Runs the script in argv[2] with its stdout written to the file in argv[1].
_STDOUT_TO_FILE = "; ".join([
    "import runpy, sys",
    "sys.stdout = open(sys.argv[1], 'w', newline = '\\n')",
    "sys.argv = sys.argv[2:]",
    "runpy.run_path(sys.argv[0], run_name = '__main__')",
])

def _yosys_python_generated_file_impl(ctx):
    interpreter = ctx.toolchains[_PY_EXEC_TOOLS_TOOLCHAIN].exec_tools.exec_interpreter
    if not interpreter:
        fail("yosys_python_generated_file: the Python exec tools toolchain has no exec_interpreter")

    args = ctx.actions.args()
    args.add("-B")
    if ctx.attr.stdout:
        args.add("-c", _STDOUT_TO_FILE)
        args.add(ctx.outputs.out)
    args.add(ctx.file.script)
    for arg in ctx.attr.arguments:
        if arg == "{out}":
            args.add(ctx.outputs.out)
        elif arg == "{srcs}":
            args.add_all(ctx.files.srcs)
        else:
            args.add(arg)

    ctx.actions.run(
        executable = interpreter[DefaultInfo].files_to_run,
        arguments = [args],
        inputs = [ctx.file.script] + ctx.files.srcs,
        outputs = [ctx.outputs.out],
        mnemonic = "YosysPythonGeneratedFile",
        progress_message = "Generating %{output}",
        execution_requirements = {"supports-path-mapping": "1"},
        # The interpreter comes from this toolchain, which
        # --incompatible_auto_exec_groups needs spelled out.
        toolchain = _PY_EXEC_TOOLS_TOOLCHAIN,
    )
    return [DefaultInfo(files = depset([ctx.outputs.out]))]

yosys_python_generated_file = rule(
    implementation = _yosys_python_generated_file_impl,
    doc = (
        "A file written by one of the upstream Python generator scripts, run\n" +
        "with the interpreter of the Python exec tools toolchain."
    ),
    attrs = {
        "arguments": attr.string_list(
            doc = (
                "Arguments passed to the script. `{out}` is replaced by the path\n" +
                "of `out` and `{srcs}` by the paths of `srcs`."
            ),
        ),
        "out": attr.output(
            doc = "The generated file.",
            mandatory = True,
        ),
        "script": attr.label(
            doc = "The Python script to run. It may only import the standard library.",
            allow_single_file = [".py"],
            mandatory = True,
        ),
        "srcs": attr.label_list(
            doc = "Input files of the script.",
            allow_files = True,
        ),
        "stdout": attr.bool(
            doc = "Whether the script prints the file to stdout instead of writing `out` itself.",
        ),
    },
    toolchains = [_PY_EXEC_TOOLS_TOOLCHAIN],
)
