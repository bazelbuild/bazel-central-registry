# Copyright 2026 Open Source Robotics Foundation, Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
"""Consolidates a VTK template instantiation .cxx.in across value types."""

import re
import sys


def replace_vars(text, vars_dict):
    text = re.sub(r"@([A-Za-z0-9_]+)@", lambda m: str(vars_dict.get(m.group(1), "")), text)
    text = re.sub(r"\$\{([A-Za-z0-9_]+)\}", lambda m: str(vars_dict.get(m.group(1), "")), text)
    return text


def main():
    tmpl_path, out_path = sys.argv[1], sys.argv[2]
    types = sys.argv[3:]
    with open(tmpl_path, "r", encoding="utf-8") as f:
        tmpl_in = f.read()

    sections, preamble, body = [], [], []
    for line in tmpl_in.splitlines():
        s = line.strip()
        if s.startswith("#") and body:
            sections.append((preamble, body))
            preamble, body = [line], []
        elif not body and (s.startswith("#") or s.startswith("//") or not s):
            preamble.append(line)
        else:
            body.append(line)
    if preamble or body:
        sections.append((preamble, body))

    out_lines = []
    for pre, bod in sections:
        out_lines.extend(pre)
        bod_str = "\n".join(bod)
        for vt in types:
            out_lines.append(replace_vars(bod_str, {"INSTANTIATION_VALUE_TYPE": vt}))
    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(out_lines) + "\n")


if __name__ == "__main__":
    main()
