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
"""Shared Bazel helpers for building VTK 9.3.1 modules."""

load("@bazel_skylib//rules:expand_template.bzl", "expand_template")
load("@bazel_skylib//rules:write_file.bzl", "write_file")
load("@rules_cc//cc:cc_library.bzl", "cc_library")

# The OpenGL rendering stack here is written for X11/GLX (vtkXRenderWindow*,
# the libglvnd link-time stubs, GLX headers), none of which exist on macOS or
# Windows. Rather than making every VTK consumer incompatible there, confine
# that stack -- and the modules that depend on it -- to Linux.
LINUX_ONLY = select({
    "@platforms//os:linux": [],
    "//conditions:default": ["@platforms//:incompatible"],
})

VTK_COPTS = [
    "-std=c++17",
    "-Wno-deprecated-declarations",
    "-Wno-unused-variable",
    "-Wno-unused-parameter",
    "-Wno-sign-compare",
    "-Wno-missing-field-initializers",
    "-Wno-overloaded-virtual",
    "-Wno-inconsistent-missing-override",
    "-Wno-deprecated-copy",
]

def vtk_module_export_header(name, module_name, autoinit_deps = None):
    """Generates vtk<module_name>Module.h and exposes it via a header-only cc_library."""
    upper = "VTK" + module_name.upper()
    guard = upper + "_EXPORT_H"
    lines = [
        "#ifndef " + guard,
        "#define " + guard,
        "",
        "#define " + upper + "_STATIC_DEFINE",
        "#define " + upper + "_EXPORT",
        "#define " + upper + "_NO_EXPORT",
        "#define " + upper + "_DEPRECATED __attribute__ ((__deprecated__))",
        "#define " + upper + "_DEPRECATED_EXPORT " + upper + "_EXPORT " + upper + "_DEPRECATED",
        "#define " + upper + "_DEPRECATED_NO_EXPORT " + upper + "_NO_EXPORT " + upper + "_DEPRECATED",
        "",
        '#include "vtkABINamespace.h"',
    ]
    hdr_deps = ["//Common/Core:abi_namespace_hdr"]
    if autoinit_deps != None:
        lines.extend(["", "/* AutoInit dependencies. */"])
        for dep_mod, dep_pkg in autoinit_deps:
            lines.append('#include "vtk%sModule.h"' % dep_mod)
            hdr_deps.append("//%s:module_hdr" % dep_pkg)
        lines.extend([
            "",
            "/* AutoInit implementations. */",
            "#ifdef vtk%s_AUTOINIT_INCLUDE" % module_name,
            "#include vtk%s_AUTOINIT_INCLUDE" % module_name,
            "#endif",
            "#ifdef vtk%s_AUTOINIT" % module_name,
            '#include "vtkAutoInit.h"',
            "VTK_MODULE_AUTOINIT(vtk%s)" % module_name,
            "#endif",
        ])
    lines.extend(["", "#endif /* " + guard + " */", ""])

    hdr_file = "vtk%sModule.h" % module_name
    write_file(
        name = name + "_gen",
        out = hdr_file,
        content = lines,
    )
    cc_library(
        name = name,
        hdrs = [hdr_file],
        includes = ["."],
        visibility = ["//:__subpackages__"],
        deps = hdr_deps,
    )

def vtk_object_factory(name, module_name, export_macro, overrides):
    """Generates vtk<module_name>ObjectFactory.{h,cxx} from CMake/vtkObjectFactory.*.in."""
    inc_lines = ['#include "%s.h"' % over_cls for _, over_cls in overrides]
    create_lines = ["VTK_CREATE_CREATE_FUNCTION(%s)" % over_cls for _, over_cls in overrides]
    reg_lines = [
        '  this->RegisterOverride("%s", "%s", "Override for VTK::%s module", 1, vtkObjectFactoryCreate%s);' % (
            base_cls,
            over_cls,
            module_name,
            over_cls,
        )
        for base_cls, over_cls in overrides
    ]
    subs = {
        "@_vtk_object_factory_library_name@": "vtk" + module_name,
        "@_vtk_object_factory_configure_EXPORT_MACRO@": export_macro,
        "@_vtk_object_factory_includes@": "\n".join(inc_lines),
        "@_vtk_object_factory_functions@": "\n".join(create_lines),
        "@_vtk_object_factory_calls@": "\n".join(reg_lines),
        "@_vtk_object_factory_configure_INITIAL_CODE@": "",
    }
    hdr_out = "vtk%sObjectFactory.h" % module_name
    cxx_raw = "vtk%sObjectFactory.raw.cxx" % module_name
    cxx_out = "vtk%sObjectFactory.cxx" % module_name
    expand_template(
        name = name + "_h",
        out = hdr_out,
        substitutions = subs,
        template = "//CMake:vtkObjectFactory.h.in",
    )
    expand_template(
        name = name + "_cxx_raw",
        out = cxx_raw,
        substitutions = subs,
        template = "//CMake:vtkObjectFactory.cxx.in",
    )
    autoinit_snippet = name + "_autoinit_snippet.cxx"
    write_file(
        name = name + "_autoinit_snippet",
        out = autoinit_snippet,
        content = [
            "",
            "namespace {",
            "struct vtk%sStaticAutoInit {" % module_name,
            "  vtk%sStaticAutoInit() {" % module_name,
            "    vtk%s_AutoInit_Construct();" % module_name,
            "  }",
            "} g_vtk%sStaticAutoInit;" % module_name,
            "}",
            "",
        ],
    )
    native.genrule(
        name = name + "_cxx",
        srcs = [
            cxx_raw,
            autoinit_snippet,
        ],
        outs = [cxx_out],
        cmd = "cat $(SRCS) > $@",
    )
