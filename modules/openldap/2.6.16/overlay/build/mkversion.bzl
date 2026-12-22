"""mkversion: build/mkversion's output, as a build with SOURCE_DATE_EPOCH set renders it.

The heredoc is copied from build/mkversion because running that script takes a POSIX shell, which
Windows hosts need not have. Only the release version is computed; the rest, the copyright years
included, is literal.
"""

load("@bazel_skylib//rules:write_file.bzl", "write_file")

def mkversion(name, out, application, static = True):
    """Writes out as `build/mkversion [-s] -v <release> <application>` does.

    Args:
        name: The target name.
        out: The generated C file.
        application: mkversion's application argument, which __Version names.
        static: False is mkversion -s, which empties `static` before __Version.
    """
    write_file(
        name = name,
        out = out,
        content = [
            "/* This work is part of OpenLDAP Software <http://www.openldap.org/>.",
            " *",
            " * Copyright 1998-2026 The OpenLDAP Foundation.",
            " * All rights reserved.",
            " *",
            " * Redistribution and use in source and binary forms, with or without",
            " * modification, are permitted only as authorized by the OpenLDAP",
            " * Public License.",
            " *",
            " * A copy of this license is available in the file LICENSE in the",
            " * top-level directory of the distribution or, alternatively, at",
            " * <http://www.OpenLDAP.org/license.html>.",
            " */",
            "",
            "static const char copyright[] =",
            "\"Copyright 1998-2026 The OpenLDAP Foundation.  All rights reserved.\\n\"",
            "\"COPYING RESTRICTIONS APPLY\\n\";",
            "",
            "{} const char __Version[] =".format("static" if static else ""),
            "\"@(#) $OpenLDAP: {} {} (\" __DATE__ \" \" __TIME__ \") $\\n\"".format(
                application,
                native.module_version().split(".bcr.")[0],
            ),
            "\"\\topenldap\\n\";",
            "",
            # mkversion's output ends with a blank line.
            "",
        ],
    )
