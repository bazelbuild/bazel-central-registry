"""Header layout helpers for MUMPS."""

def _renamed_header_impl(ctx):
    output = ctx.actions.declare_file(ctx.attr.out)
    ctx.actions.symlink(output = output, target_file = ctx.file.src)
    return [DefaultInfo(files = depset([output]))]

renamed_header = rule(
    implementation = _renamed_header_impl,
    attrs = {
        "src": attr.label(allow_single_file = True),
        "out": attr.string(mandatory = True),
    },
)
