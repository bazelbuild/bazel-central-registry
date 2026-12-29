"""Create the installed Ipopt header layout without copying source content."""

def _flatten_headers_impl(ctx):
    outputs = []
    seen = {}
    for header in ctx.files.hdrs:
        if header.basename in seen:
            fail("duplicate public header basename: " + header.basename)
        seen[header.basename] = True
        output = ctx.actions.declare_file("include/coin-or/" + header.basename)
        ctx.actions.symlink(output = output, target_file = header)
        outputs.append(output)
    return [DefaultInfo(files = depset(outputs))]

flatten_headers = rule(
    implementation = _flatten_headers_impl,
    attrs = {"hdrs": attr.label_list(allow_files = True)},
)
