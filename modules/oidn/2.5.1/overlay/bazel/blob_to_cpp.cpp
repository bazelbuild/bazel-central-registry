// SPDX-FileCopyrightText: 2018 Intel Corporation
// SPDX-License-Identifier: Apache-2.0
//
// C++ port of scripts/blob_to_cpp.py, used by the Bazel build so that no Python
// interpreter is needed. Generates a C++ source/header pair from a binary blob.
//
// Usage: blob_to_cpp <input> -o <output.cpp> -H <output.h> -n <namespace>

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

namespace {

constexpr int kBlobAlignment = 64;

std::vector<std::string> split_namespace(const std::string& ns) {
    std::vector<std::string> scopes;
    size_t start = 0;
    while (!ns.empty()) {
        size_t pos = ns.find("::", start);
        scopes.push_back(ns.substr(start, pos - start));
        if (pos == std::string::npos) break;
        start = pos + 2;
    }
    return scopes;
}

void write_namespace_begin(std::FILE* f, const std::vector<std::string>& scopes) {
    for (const auto& s : scopes) std::fprintf(f, "namespace %s {\n", s.c_str());
    if (!scopes.empty()) std::fprintf(f, "\n");
}

void write_namespace_end(std::FILE* f, const std::vector<std::string>& scopes) {
    if (!scopes.empty()) std::fprintf(f, "\n");
    for (auto it = scopes.rbegin(); it != scopes.rend(); ++it) std::fprintf(f, "} // namespace %s\n", it->c_str());
}

std::string basename(const std::string& path) {
    size_t pos = path.find_last_of("/\\");
    return pos == std::string::npos ? path : path.substr(pos + 1);
}

}  // namespace

int main(int argc, char** argv) {
    std::string in_path, cpp_path, hpp_path, ns;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        if ((a == "-o" || a == "--output") && i + 1 < argc) cpp_path = argv[++i];
        else if ((a == "-H" || a == "--output-header") && i + 1 < argc) hpp_path = argv[++i];
        else if ((a == "-n" || a == "--namespace") && i + 1 < argc) ns = argv[++i];
        else in_path = a;
    }
    if (in_path.empty() || cpp_path.empty()) {
        std::fprintf(stderr, "usage: blob_to_cpp <input> -o <output.cpp> [-H <output.h>] [-n <namespace>]\n");
        return 1;
    }

    std::ifstream in(in_path, std::ios::binary);
    if (!in) {
        std::fprintf(stderr, "Error: cannot open input file \"%s\"\n", in_path.c_str());
        return 1;
    }
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());

    static const char kLfsHeader[] = "version https://git-lfs.github.com/spec/";
    if (data.size() >= sizeof(kLfsHeader) - 1 && std::memcmp(data.data(), kLfsHeader, sizeof(kLfsHeader) - 1) == 0) {
        std::fprintf(stderr, "Error: The file \"%s\" is a Git LFS pointer.\n", in_path.c_str());
        return 1;
    }

    const std::string in_name = basename(in_path);
    const std::string var_name = in_name.substr(0, in_name.find_last_of('.'));
    const auto scopes = split_namespace(ns);

    std::FILE* cpp = std::fopen(cpp_path.c_str(), "w");
    if (!cpp) return 1;
    std::fprintf(cpp, "// Generated from: %s\n\n", in_name.c_str());
    write_namespace_begin(cpp, scopes);
    std::fprintf(cpp, "alignas(%d) extern const unsigned char %s[%zu] = {", kBlobAlignment, var_name.c_str(), data.size());
    size_t line_length = 1000;
    char buf[8];
    for (size_t i = 0; i < data.size(); ++i) {
        int len = std::snprintf(buf, sizeof(buf), i + 1 < data.size() ? "%d," : "%d", data[i]);
        if (line_length + len > 80) {
            std::fputc('\n', cpp);
            line_length = 0;
        }
        std::fputs(buf, cpp);
        line_length += len;
    }
    std::fprintf(cpp, "\n};\n");
    write_namespace_end(cpp, scopes);
    std::fclose(cpp);

    if (!hpp_path.empty()) {
        std::FILE* hpp = std::fopen(hpp_path.c_str(), "w");
        if (!hpp) return 1;
        std::fprintf(hpp, "// Generated from: %s\n\n", in_name.c_str());
        write_namespace_begin(hpp, scopes);
        std::fprintf(hpp, "alignas(%d) extern const unsigned char %s[%zu];\n", kBlobAlignment, var_name.c_str(), data.size());
        write_namespace_end(hpp, scopes);
        std::fclose(hpp);
    }
    return 0;
}
