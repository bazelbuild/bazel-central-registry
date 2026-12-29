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
"""Encodes GLSL shaders and binary textures as C++ string/byte literals."""

import argparse
import os


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--out-cxx", required=True)
    p.add_argument("--out-dir", required=True)
    p.add_argument("--public-export", action="append", default=[], help="symbol:header:macro")
    p.add_argument("--shader", action="append", default=[])
    p.add_argument("--binary", action="append", default=[])
    args = p.parse_args()

    pub = {}
    for item in args.public_export:
        sym, hdr, macro = item.split(":", 2)
        pub[sym] = (hdr, macro)

    chunks = ['#include "vtkABINamespace.h"\n']
    for path in args.shader:
        sym = os.path.splitext(os.path.basename(path))[0]
        with open(path, "r", encoding="utf-8") as f:
            text = f.read()
        exp_inc, exp_sym = ("", "")
        if sym in pub:
            exp_inc = f'#include "{pub[sym][0]}"\n'
            exp_sym = f"{pub[sym][1]} "
        with open(os.path.join(args.out_dir, f"{sym}.h"), "w", encoding="utf-8") as f:
            f.write(
                f"#ifndef {sym}_h\n#define {sym}_h\n{exp_inc}"
                f'#include "vtkABINamespace.h"\nVTK_ABI_NAMESPACE_BEGIN\n'
                f"{exp_sym}extern const char *{sym};\nVTK_ABI_NAMESPACE_END\n#endif\n"
            )
        escaped = [
            '"' + line.replace("\\", "\\\\").replace('"', '\\"') + '\\n"'
            for line in text.splitlines()
        ]
        joined = "\n".join(escaped) if escaped else '""'
        chunks.append(
            f'#include "{sym}.h"\nVTK_ABI_NAMESPACE_BEGIN\nconst char *{sym} =\n{joined};\nVTK_ABI_NAMESPACE_END\n'
        )

    for path in args.binary:
        sym = os.path.splitext(os.path.basename(path))[0]
        with open(path, "rb") as f:
            data = f.read()
        with open(os.path.join(args.out_dir, f"{sym}.h"), "w", encoding="utf-8") as f:
            f.write(
                f"#ifndef {sym}_h\n#define {sym}_h\n"
                f'#include "vtkABINamespace.h"\nVTK_ABI_NAMESPACE_BEGIN\n'
                f"extern const unsigned char {sym}[{len(data)}];\n"
                f"extern const unsigned int {sym}_length;\nVTK_ABI_NAMESPACE_END\n#endif\n"
            )
        hex_bytes = ", ".join(f"0x{b:02x}" for b in data)
        chunks.append(
            f'#include "{sym}.h"\nVTK_ABI_NAMESPACE_BEGIN\n'
            f"const unsigned char {sym}[{len(data)}] = {{ {hex_bytes} }};\n"
            f"const unsigned int {sym}_length = {len(data)};\nVTK_ABI_NAMESPACE_END\n"
        )

    with open(args.out_cxx, "w", encoding="utf-8") as f:
        f.write("\n".join(chunks))


if __name__ == "__main__":
    main()
