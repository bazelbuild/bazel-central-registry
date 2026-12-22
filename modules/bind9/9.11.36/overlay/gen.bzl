"""Runs BIND's lib/dns/gen, which reads the rdata/ directory tree and writes the type and class
tables libdns compiles in."""

visibility("private")

# gen's options for each table; `struct` also takes the prefix and suffix files.
_KINDS = {
    "class": ["-c"],
    "code": [],
    "struct": ["-i"],
    "type": ["-t"],
}

def _rdata_table_impl(ctx):
    args = ctx.actions.args()

    # gen looks for <dir>/rdata/<class>_<number>/<type>_<number>.[ch]; the prefix file sits in
    # that rdata/ directory.
    args.add("-s", ctx.file.prefix.dirname.rpartition("/")[0])
    args.add_all(_KINDS[ctx.attr.kind])
    if ctx.attr.kind == "struct":
        args.add("-P", ctx.file.prefix)
        args.add("-S", ctx.file.suffix)
    args.add("-o", ctx.outputs.out)

    ctx.actions.run(
        executable = ctx.executable._gen,
        arguments = [args],
        inputs = ctx.files.srcs + [ctx.file.prefix, ctx.file.suffix],
        outputs = [ctx.outputs.out],
        # gen stamps the year into the copyright line of what it writes; this pins it to the
        # release's (2021-12-08).
        env = {"SOURCE_DATE_EPOCH": "1638921600"},
        mnemonic = "BindRdataTable",
        progress_message = "Generating %{output}",
        execution_requirements = {"supports-path-mapping": "1"},
        toolchain = None,
    )
    return [DefaultInfo(files = depset([ctx.outputs.out]))]

rdata_table = rule(
    doc = "One of the headers lib/dns/gen writes from the rdata/ directory tree.",
    implementation = _rdata_table_impl,
    attrs = {
        "kind": attr.string(
            doc = "Which table to write: the rdata type enum (`type`), the class enum (`class`), the rdata structures (`struct`) or the dispatch code (`code`).",
            mandatory = True,
            values = _KINDS.keys(),
        ),
        "out": attr.output(
            doc = "The header to write.",
            mandatory = True,
        ),
        "prefix": attr.label(
            doc = "rdata/rdatastructpre.h: what `struct` output starts with. Its directory is the rdata/ tree gen reads.",
            allow_single_file = True,
            mandatory = True,
        ),
        "srcs": attr.label_list(
            doc = "The files of the rdata/ tree.",
            allow_files = True,
            mandatory = True,
        ),
        "suffix": attr.label(
            doc = "rdata/rdatastructsuf.h: what `struct` output ends with.",
            allow_single_file = True,
            mandatory = True,
        ),
        "_gen": attr.label(
            doc = "The gen program.",
            cfg = "exec",
            default = Label("//:lib/dns/gen"),
            executable = True,
        ),
    },
)
