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

import base64
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import MagicMock, patch

import attestations as attestations_lib
import slsa


def _make_statement(workflow_ref, event_name="push"):
    return json.dumps(
        {
            "_type": "https://in-toto.io/Statement/v1",
            "predicateType": "https://slsa.dev/provenance/v1",
            "predicate": {
                "buildDefinition": {
                    "externalParameters": {"workflow": {"ref": workflow_ref}},
                    "internalParameters": {"github": {"event_name": event_name}},
                }
            },
        }
    )


class TestSlsa(unittest.TestCase):
    def test_extract_github_release_tag(self):
        self.assertEqual(
            "v1.2.3",
            slsa.extract_github_release_tag(
                "https://github.com/org/repo/releases/download/v1.2.3/foo.intoto.jsonl"
            ),
        )
        self.assertEqual(
            "js-v1.0.0+build",
            slsa.extract_github_release_tag(
                "https://github.com/org/repo/releases/download/js-v1.0.0%2Bbuild/foo.intoto.jsonl"
            ),
        )
        self.assertEqual(
            "submod/v1.2.3",
            slsa.extract_github_release_tag(
                "https://github.com/org/repo/releases/download/submod/v1.2.3/foo.intoto.jsonl?download=1"
            ),
        )
        self.assertIsNone(
            slsa.extract_github_release_tag("https://example.com/org/repo/foo.intoto.jsonl")
        )

    def test_verify_github_provenance_ref_matching_tag_passes(self):
        slsa.verify_github_provenance_ref(
            "foo.intoto.jsonl",
            _make_statement("refs/tags/v1.2.3", event_name="release"),
            "v1.2.3",
        )

    def test_verify_github_provenance_ref_mismatched_tag_fails(self):
        with self.assertRaises(attestations_lib.Error) as ctx:
            slsa.verify_github_provenance_ref(
                "foo.intoto.jsonl",
                _make_statement("refs/tags/v1.0.0", event_name="release"),
                "v2.0.0",
            )
        self.assertIn("does not match expected release tag", str(ctx.exception))

    def test_verify_github_provenance_ref_rejects_pull_requests(self):
        for ref, event in (
            ("refs/pull/42/merge", "pull_request"),
            ("refs/pull/42/head", "pull_request_target"),
            ("refs/heads/main", "pull_request"),
            ("refs/tags/v1.2.3", "pull_request_target"),
        ):
            with self.assertRaises(attestations_lib.Error) as ctx:
                slsa.verify_github_provenance_ref(
                    "foo.intoto.jsonl", _make_statement(ref, event_name=event), "v1.2.3"
                )
            self.assertIn("pull request attestations are not allowed", str(ctx.exception))

    def test_verify_github_provenance_ref_allows_scheduled_branch_release(self):
        slsa.verify_github_provenance_ref(
            "foo.intoto.jsonl",
            _make_statement("refs/heads/main", event_name="schedule"),
            "v1.2.3",
        )

    def test_verify_github_provenance_ref_rejects_invalid_or_missing_ref(self):
        with self.assertRaises(attestations_lib.Error):
            slsa.verify_github_provenance_ref("foo.intoto.jsonl", "not-json", "v1.2.3")
        with self.assertRaises(attestations_lib.Error):
            slsa.verify_github_provenance_ref("foo.intoto.jsonl", json.dumps({}), "v1.2.3")
        with self.assertRaises(attestations_lib.Error):
            slsa.verify_github_provenance_ref(
                "foo.intoto.jsonl", _make_statement("refs/notes/commits"), "v1.2.3"
            )

    def test_format_cmd_handles_print_attestation_flag(self):
        verifier = slsa.Verifier("v2.7.1", "/tmp/slsa")
        formatted = verifier.format_cmd(
            "verify-github-attestation",
            [
                "--attestation-path",
                "/tmp/a.intoto.jsonl",
                "--print-attestation",
                "/tmp/artifact.tar.gz",
            ],
        )
        self.assertIn("\t--print-attestation \\\n\t/tmp/artifact.tar.gz", formatted)

    def test_verifier_run_enforces_tag_binding_on_github_provenance(self):
        payload = base64.b64encode(
            json.dumps({"predicateType": "https://slsa.dev/provenance/v1"}).encode("utf-8")
        ).decode("utf-8")
        raw_attestation = json.dumps({"dsseEnvelope": {"payload": payload}}).encode("utf-8")
        att_integrity = slsa.integrity_for_comparison(raw_attestation, "sha256-0000")

        attestation = attestations_lib.Attestation(
            url="https://github.com/org/repo/releases/download/v2.0.0/foo.intoto.jsonl",
            integrity=att_integrity,
            artifact_url_or_path="/tmp/MODULE.bazel",
        )

        with tempfile.TemporaryDirectory() as tmp_dir:
            verifier = slsa.Verifier("v2.7.1", tmp_dir)
            (Path(tmp_dir) / f"slsa-verifier{verifier._get_binary_extension()}").write_bytes(b"")

            fake_proc = MagicMock(
                returncode=0,
                stdout=_make_statement("refs/tags/v1.0.0", event_name="release"),
                stderr="PASSED: SLSA verification passed",
            )
            with patch("slsa.download", return_value=raw_attestation), patch(
                "slsa.subprocess.run", return_value=fake_proc
            ) as mock_run:
                with self.assertRaises(attestations_lib.Error) as ctx:
                    verifier.run("foo", attestation, "github.com/org/repo", "2.0.0", tmp_dir)
                self.assertIn("does not match expected release tag", str(ctx.exception))
                cmd_args = mock_run.call_args[0][0]
                self.assertIn("--print-attestation", cmd_args)


if __name__ == "__main__":
    unittest.main()
