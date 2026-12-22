"""with_settings_test: runs an existing test built with settings over their configured values."""

# A transition declares its outputs up front, so these are the only settings it can set.
_SETTINGS = [Label("@openldap//:tls")]

def _settings_transition_impl(settings, attr):
    for label in attr.settings:
        if label not in _SETTINGS:
            fail("with_settings_test cannot set {}; it sets only {}".format(label, ", ".join([str(s) for s in _SETTINGS])))
    return {
        str(setting): attr.settings.get(setting, settings[str(setting)])
        for setting in _SETTINGS
    }

_settings_transition = transition(
    implementation = _settings_transition_impl,
    inputs = [str(setting) for setting in _SETTINGS],
    outputs = [str(setting) for setting in _SETTINGS],
)

def _with_settings_test_impl(ctx):
    test = ctx.attr.test[0]
    src = test[DefaultInfo].files_to_run.executable

    # Keeps the test's extension: Windows runs only a .exe.
    exe = ctx.actions.declare_file(ctx.label.name + ("." + src.extension if src.extension else ""))
    ctx.actions.symlink(output = exe, target_file = src, is_executable = True)

    providers = [DefaultInfo(
        executable = exe,
        runfiles = ctx.runfiles([exe]).merge(test[DefaultInfo].default_runfiles),
    )]
    for provider in [RunEnvironmentInfo, InstrumentedFilesInfo]:
        if provider in test:
            providers.append(test[provider])
    return providers

with_settings_test = rule(
    doc = "Runs test, built with its dependencies under settings over their configured values. The test's own selects resolve in that configuration.",
    implementation = _with_settings_test_impl,
    test = True,
    attrs = {
        "test": attr.label(
            cfg = _settings_transition,
            executable = True,
            mandatory = True,
        ),
        "settings": attr.label_keyed_string_dict(
            doc = "Settings to transition to, over their configured values",
            mandatory = True,
        ),
        "_allowlist_function_transition": attr.label(
            default = "@bazel_tools//tools/allowlists/function_transition_allowlist",
        ),
    },
)
