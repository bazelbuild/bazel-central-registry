"""Turns the trained weights (*.tza) into C++ sources, like oidn_generate_cpp_from_blob in CMake."""

def _oidn_weights_impl(ctx):
    outs = []
    for w in ctx.files.weights:
        stem = w.basename[:-len(".tza")]
        cpp = ctx.actions.declare_file("weights/%s.cpp" % stem)
        hdr = ctx.actions.declare_file("weights/%s.h" % stem)
        args = ctx.actions.args()
        args.add(w)
        args.add("-o", cpp)
        args.add("-H", hdr)
        args.add("-n", "oidn::blobs::weights")
        ctx.actions.run(
            inputs = [w],
            outputs = [cpp, hdr],
            arguments = [args],
            executable = ctx.executable._blob_to_cpp,
            mnemonic = "OidnBlobToCpp",
            progress_message = "Generating C++ source for %{input}",
        )
        outs.append(cpp)
        outs.append(hdr)
    return [DefaultInfo(files = depset(outs))]

oidn_weights = rule(
    implementation = _oidn_weights_impl,
    doc = "Generates weights/<name>.cpp and weights/<name>.h for every .tza file (namespace oidn::blobs::weights).",
    attrs = {
        "weights": attr.label_list(allow_files = [".tza"]),
        "_blob_to_cpp": attr.label(
            default = "//bazel:blob_to_cpp",
            executable = True,
            cfg = "exec",
        ),
    },
)
