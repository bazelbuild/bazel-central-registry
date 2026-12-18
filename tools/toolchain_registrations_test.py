#!/usr/bin/env python3
#
# Copyright 2026 The Bazel Authors. All rights reserved.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#    http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import contextlib
import io
import json
import pathlib
import subprocess
import tempfile
import unittest

from unittest.mock import patch

from tools.toolchain_registrations import (
    AnalysisError,
    Finding,
    Result,
    analyze_module,
    format_report,
    main,
    show_toolchains,
)


def registration(pattern, *targets, error=None):
    if error:
        return {"pattern": pattern, "error": error}
    return {"pattern": pattern, "targets": list(targets)}


def toolchain(label, toolchain_type, owner):
    return {"label": label, "toolchain_type": toolchain_type, "toolchain_type_owner": owner}


class ShowToolchainsTest(unittest.TestCase):
    def show_toolchains(self, stdout, stderr="", returncode=0, version="1.0"):
        workspace_files = {}

        def run(args, cwd, **kwargs):
            workspace_files.update({path.name: path.read_text() for path in pathlib.Path(cwd).iterdir()})
            return subprocess.CompletedProcess(args, returncode, stdout, stderr)

        with patch("subprocess.run", side_effect=run) as mock:
            registrations = show_toolchains(pathlib.Path("/registry"), "foo", version)
        args = mock.call_args.args[0]
        self.assertEqual(args[:4], ["bazel", "--nosystem_rc", "--nohome_rc", "--batch"])
        self.assertTrue(args[4].startswith("--output_base="))
        self.assertEqual(args[5:], ["mod", "show_toolchains", "foo", "--output=json"])
        self.assertEqual(mock.call_args.kwargs["env"]["USE_BAZEL_VERSION"], "9.4.0rc2")
        self.assertEqual(workspace_files["MODULE.bazel"], f"bazel_dep(name = 'foo', version = '{version}')\n")
        self.assertIn("common --registry=file:///registry\n", workspace_files[".bazelrc"])
        return registrations

    def test_returns_registrations(self):
        registrations = [registration("//:all", toolchain("@@foo+//:t", "@@foo+//:type", "foo@1.0"))]
        stdout = json.dumps({"module": "foo@1.0", "registrations": registrations}) + "\n"
        self.assertEqual(self.show_toolchains(stdout, returncode=2), registrations)

    def test_ignores_build_metadata(self):
        stdout = json.dumps({"module": "foo@1.0", "registrations": []}) + "\n"
        self.assertEqual(self.show_toolchains(stdout, version="1.0+build"), [])

    def test_ignores_blank_lines(self):
        stdout = "\n  \n" + json.dumps({"module": "foo@1.0", "registrations": []}) + "\n\n"
        self.assertEqual(self.show_toolchains(stdout), [])

    def test_non_json_output(self):
        with self.assertRaisesRegex(AnalysisError, "Failed to parse Bazel output:"):
            self.show_toolchains("unexpected Bazelisk output\n", returncode=1)

    def test_non_json_output_reports_stderr(self):
        stderr = "".join(f"line {i}\n" for i in range(30))
        with self.assertRaisesRegex(AnalysisError, "^Failed to parse Bazel output: .*\nline 10\n(.*\n)*line 29$"):
            self.show_toolchains("unexpected Bazelisk output\n", stderr, returncode=1)

    def test_failure_without_output(self):
        stderr = "".join(f"line {i}\n" for i in range(30))
        with self.assertRaisesRegex(AnalysisError, "^line 10\n(.*\n)*line 29$"):
            self.show_toolchains("", stderr, returncode=2)

    def test_other_version(self):
        stdout = json.dumps({"module": "foo@2.0", "registrations": []}) + "\n"
        with self.assertRaisesRegex(AnalysisError, "contains foo@2.0 instead of foo@1.0"):
            self.show_toolchains(stdout)

    def test_timeout(self):
        with patch("subprocess.run", side_effect=subprocess.TimeoutExpired([], 900)):
            with self.assertRaisesRegex(AnalysisError, "longer than 900 seconds"):
                show_toolchains(pathlib.Path("/registry"), "foo", "1.0")


@patch("tools.toolchain_registrations.show_toolchains")
class AnalyzeModuleTest(unittest.TestCase):
    def analyze(self, module_dot_bazel, name="foo"):
        with tempfile.TemporaryDirectory() as root:
            module_dir = pathlib.Path(root) / "modules" / name / "1.0"
            module_dir.mkdir(parents=True)
            (module_dir / "MODULE.bazel").write_text(module_dot_bazel)
            return analyze_module(pathlib.Path(root), name, "1.0")

    def test_no_bazel_without_registrations(self, show_toolchains):
        result = self.analyze('module(name = "foo")\n')
        self.assertEqual(result, Result("modules/foo/1.0/MODULE.bazel", [], []))
        show_toolchains.assert_not_called()

    def test_indirect_call(self, show_toolchains):
        show_toolchains.return_value = [
            registration("//:a", toolchain("@@foo+//:a", "@@bazel_tools//tools/cpp:toolchain_type", "bazel_tools@_"))
        ]
        result = self.analyze('reg = register_toolchains\nreg("//:a")\n')
        self.assertEqual(result.findings, [Finding(2, "//:a", ["@@bazel_tools//tools/cpp:toolchain_type"])])

    def test_skips_comments(self, show_toolchains):
        show_toolchains.return_value = [
            registration("//:a", toolchain("@@foo+//:a", "@@bazel_tools//tools/cpp:toolchain_type", "bazel_tools@_"))
        ]
        result = self.analyze('# register_toolchains("//:a")\nregister_toolchains(\n    # "//:a",\n    "//:a",\n)\n')
        self.assertEqual(result.findings, [Finding(4, "//:a", ["@@bazel_tools//tools/cpp:toolchain_type"])])

    def test_findings_and_problems(self, show_toolchains):
        show_toolchains.return_value = [
            registration(
                "//:all",
                toolchain("@@foo+//:t", "@@bar+//:type", "bar@2.0"),
                toolchain("@@foo+//:u", "@@foo+//:type", "foo@1.0"),
                toolchain("@@foo+//:v", "@@bazel_tools//tools/cpp:toolchain_type", "bazel_tools@_"),
                {"label": "@@foo+//:w", "error": "boom"},
            ),
            registration("@unknown//:all", error="No repository visible as '@unknown' from repository '@@foo+'"),
            registration("@hub//:all", toolchain("@@foo++e+hub//:t", "@@foo+//:type", "foo@1.0")),
            registration("@other//:all", toolchain("@@bar+//:t", "@@bar+//:type", "bar@2.0")),
        ]
        result = self.analyze(
            """module(name = "foo")

register_toolchains(
    "//:all",
    "@" + HUB + "//:all",
    '@unknown//:all',
)
register_toolchains(OTHER)
"""
        )
        self.assertEqual(
            result.findings,
            [
                Finding(4, "//:all", ["@@bar+//:type", "@@bazel_tools//tools/cpp:toolchain_type"]),
                Finding(None, "@other//:all", ["@@bar+//:type"]),
            ],
        )
        self.assertEqual(
            result.problems,
            [
                "//:all (@@foo+//:w): boom",
                "@unknown//:all: No repository visible as '@unknown' from repository '@@foo+'",
            ],
        )

    def test_rulesets_own_their_bazel_tools_types(self, show_toolchains):
        show_toolchains.return_value = [
            registration(
                "//toolchains:all",
                toolchain("@@rules_java+//toolchains:java", "@@bazel_tools//tools/jdk:toolchain_type", "bazel_tools@_"),
                toolchain("@@rules_java+//toolchains:cc", "@@bazel_tools//tools/cpp:toolchain_type", "bazel_tools@_"),
            ),
        ]
        result = self.analyze('register_toolchains("//toolchains:all")\n', name="rules_java")
        self.assertEqual(result.findings, [Finding(1, "//toolchains:all", ["@@bazel_tools//tools/cpp:toolchain_type"])])

    def test_analysis_error(self, show_toolchains):
        show_toolchains.side_effect = AnalysisError("boom")
        result = self.analyze('register_toolchains("//:a")\n')
        self.assertEqual(result, Result("modules/foo/1.0/MODULE.bazel", [], ["boom"]))


class ReportTest(unittest.TestCase):
    RESULT = Result(
        "modules/foo/1.0/MODULE.bazel",
        [
            Finding(3, "//:all", ["@@bar+//:type", "@@bazel_tools//tools/cpp:toolchain_type"]),
            Finding(None, "@other//:all", ["@@bar+//:type"]),
        ],
        ["@a//:all: boom"],
    )

    def test_format_report(self):
        report = format_report("foo", "1.0", self.RESULT)
        self.assertIn(
            "foo@1.0 registers toolchains for types it doesn't own:\n"
            "- modules/foo/1.0/MODULE.bazel:3: //:all registers toolchains for @@bar+//:type,"
            " @@bazel_tools//tools/cpp:toolchain_type\n"
            "- modules/foo/1.0/MODULE.bazel: @other//:all registers toolchains for @@bar+//:type\n"
            "These registrations apply to all dependents of foo.",
            report,
        )
        self.assertIn("comment `@bazel-io skip_check toolchain_registrations` on the PR", report)
        self.assertIn("Couldn't analyze all toolchain registrations of foo@1.0:\n- @a//:all: boom", report)

    def test_format_clean_report(self):
        self.assertEqual(format_report("foo", "1.0", Result("modules/foo/1.0/MODULE.bazel", [], [])), "foo@1.0: clean")

    @patch("tools.toolchain_registrations.analyze_module")
    def test_main_fails_on_findings(self, analyze_module):
        analyze_module.return_value = self.RESULT
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(main(["--registry=/registry", "--check=foo@1.0"]), 1)
        analyze_module.assert_called_once_with(pathlib.Path("/registry").resolve(), "foo", "1.0")

    @patch("tools.toolchain_registrations.analyze_module")
    def test_main_passes_without_findings(self, analyze_module):
        analyze_module.return_value = self.RESULT._replace(findings=[])
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(main(["--check=foo@1.0", "--check=bar@1.0"]), 0)


if __name__ == "__main__":
    unittest.main()
