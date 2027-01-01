load("@bazel_lib//lib:repo_utils.bzl", "repo_utils")
load(
    "//:components.bzl",
    "AWS_SDK_COMMON_COPTS",
    "AWS_SDK_SERVICES",
    "AWS_SDK_SERVICE_EXTRA_DEPS",
    "aws_sdk_target_name",
)

_SDK_ARCHIVE_PREFIX = "aws-sdk-cpp-1.11.950"
_SDK_URL = "https://github.com/aws/aws-sdk-cpp/archive/refs/tags/1.11.950.tar.gz"
_SDK_SHA256 = "bc6fbc954202f466ad757f600b6b721070f52cfb4745d33b42f227394cfe7e2f"

# Sources for @aws_sdk_bundled: core, the hand-written high-level libraries and
# the license. Generated service clients are extracted into their own
# repositories, so only the services a build uses are extracted.
_BUNDLED_INCLUDES = [
    "LICENSE.txt",
    "src/**",
]

def _reproducible_metadata(ctx):
    if hasattr(ctx, "repo_metadata"):
        return ctx.repo_metadata(reproducible = True)
    return None

def _host_bsdtar_label(ctx):
    platform = repo_utils.platform(ctx)
    binary = "tar.exe" if platform.startswith("windows_") else "tar"
    return Label("@bsd_tar_toolchains_{}//:{}".format(platform, binary))

def _extract_sdk(ctx, includes, strip_components):
    """Downloads the SDK archive and extracts only the given paths.

    Every repository requests the same archive and checksum, so the download is
    shared through the repository cache.
    """
    archive = ".aws-sdk-cpp-1.11.950.tar.gz"
    ctx.download(
        url = _SDK_URL,
        output = archive,
        sha256 = _SDK_SHA256,
    )

    args = []
    for include in includes:
        args.extend(["--include", _SDK_ARCHIVE_PREFIX + "/" + include])
    args.extend([
        "--strip-components",
        str(strip_components),
        "-xf",
        archive,
    ])

    result = ctx.execute([ctx.path(_host_bsdtar_label(ctx))] + args)
    if result.return_code != 0:
        fail("Failed to selectively extract AWS SDK: {}\n{}".format(result.stderr, result.stdout))

    ctx.delete(archive)

_SERVICE_BUILD = """\
load("@rules_cc//cc:defs.bzl", "cc_library")

package(default_applicable_licenses = ["@aws_sdk_bundled//:license"])

cc_library(
    name = "{name}",
    srcs = glob(["source/**/*.cpp"]),
    hdrs = glob(["include/**/*.h"]),
    copts = {copts},
    includes = ["include"],
    # Linked statically like core; see bundled.BUILD.
    linkstatic = True,
    # No target_compatible_with: a service supports the platforms core does.
    visibility = ["//visibility:public"],
    deps = {deps},
)
"""

def _aws_sdk_service_repository_impl(ctx):
    service = ctx.attr.service
    _extract_sdk(
        ctx,
        includes = ["generated/src/aws-cpp-sdk-{}/**".format(service)],
        strip_components = 4,
    )
    deps = ["@aws_sdk_bundled//:core"] + [
        "@aws_sdk_bundled//:" + dep
        for dep in AWS_SDK_SERVICE_EXTRA_DEPS.get(service, [])
    ]
    ctx.file("BUILD.bazel", _SERVICE_BUILD.format(
        name = aws_sdk_target_name(service),
        copts = repr(AWS_SDK_COMMON_COPTS),
        deps = repr(deps),
    ), executable = False)
    return _reproducible_metadata(ctx)

aws_sdk_service_repository = repository_rule(
    implementation = _aws_sdk_service_repository_impl,
    attrs = {
        "service": attr.string(mandatory = True),
    },
)

def _aws_sdk_repository_impl(ctx):
    # 1. Extract the SDK core and hand-written libraries.
    _extract_sdk(ctx, includes = _BUNDLED_INCLUDES, strip_components = 1)

    # CreateHttpClient() dereferences the HttpClient, which only the curl and
    # CRT client headers declare; NO_HTTP_CLIENT builds need the include.
    ctx.patch(ctx.attr.core_patch, strip = 1)

    # 2. Download aws-crt-cpp
    ctx.download_and_extract(
        url = "https://github.com/awslabs/aws-crt-cpp/archive/refs/tags/v0.44.4.tar.gz",
        sha256 = "b8a68949f84b785d37188df2baaaa02a27c84b978b4799be6220f2fa39f75eeb",
        output = "crt/aws-crt-cpp",
        stripPrefix = "aws-crt-cpp-0.44.4",
    )

    # 3. Download submodules into crt/aws-crt-cpp/crt/
    submodules = {
        "aws-c-auth": {
            "tag": "v1.0.4",
            "url": "https://github.com/awslabs/aws-c-auth/archive/refs/tags/v1.0.4.tar.gz",
            "sha256": "5d4c4c7ab2d9c11be31b202b645d0bb4739257a7b4b7d03a264ff5b9bb4a6f6f",
            "strip_prefix": "aws-c-auth-1.0.4"
        },
        "aws-c-cal": {
            "tag": "v1.0.0",
            "url": "https://github.com/awslabs/aws-c-cal/archive/refs/tags/v1.0.0.tar.gz",
            "sha256": "9c6d424d206dd7822aa44fa39ce31575dcbaa83133620abdac8e56e4cea9667c",
            "strip_prefix": "aws-c-cal-1.0.0"
        },
        "aws-c-common": {
            "tag": "v1.0.5",
            "url": "https://github.com/awslabs/aws-c-common/archive/refs/tags/v1.0.5.tar.gz",
            "sha256": "d00f08b4e2eb173c2d2ce25993b64c3263b906581bd0315845b9b31b0b7799dc",
            "strip_prefix": "aws-c-common-1.0.5"
        },
        "aws-c-compression": {
            "tag": "v1.0.0",
            "url": "https://github.com/awslabs/aws-c-compression/archive/refs/tags/v1.0.0.tar.gz",
            "sha256": "d8e934da2086bfec41f97a0cff749d926f66ccb90f2052f1d70841916c1bf4d7",
            "strip_prefix": "aws-c-compression-1.0.0"
        },
        "aws-c-event-stream": {
            "tag": "v1.0.0",
            "url": "https://github.com/awslabs/aws-c-event-stream/archive/refs/tags/v1.0.0.tar.gz",
            "sha256": "c3817ab04bf9c70fa3582a31243666a9a643ebe45f121f58d5fef5ff4787f8e0",
            "strip_prefix": "aws-c-event-stream-1.0.0"
        },
        "aws-c-http": {
            "tag": "v1.1.1",
            "url": "https://github.com/awslabs/aws-c-http/archive/refs/tags/v1.1.1.tar.gz",
            "sha256": "3074b3e022ed7daf14a550b8df80bf14428ee9af0b65773443407effa1c84812",
            "strip_prefix": "aws-c-http-1.1.1"
        },
        "aws-c-io": {
            "tag": "v1.1.2",
            "url": "https://github.com/awslabs/aws-c-io/archive/refs/tags/v1.1.2.tar.gz",
            "sha256": "5da5bbfb97a2e52cea58ed1f76fb94a877df11763dcbd1373c14d699ed1efd18",
            "strip_prefix": "aws-c-io-1.1.2"
        },
        "aws-c-mqtt": {
            "tag": "v1.1.2",
            "url": "https://github.com/awslabs/aws-c-mqtt/archive/refs/tags/v1.1.2.tar.gz",
            "sha256": "7ef8f2a031992cc42564bba4e3f937fec925247051da6e0c730aa964639d284f",
            "strip_prefix": "aws-c-mqtt-1.1.2"
        },
        "aws-c-s3": {
            "tag": "v1.5.2",
            "url": "https://github.com/awslabs/aws-c-s3/archive/refs/tags/v1.5.2.tar.gz",
            "sha256": "26bac413daa8b4146abd1fceb55a282a5d3869524c24aca64a00ec1a4e0449bd",
            "strip_prefix": "aws-c-s3-1.5.2"
        },
        "aws-c-sdkutils": {
            "tag": "v1.0.1",
            "url": "https://github.com/awslabs/aws-c-sdkutils/archive/refs/tags/v1.0.1.tar.gz",
            "sha256": "c74ce4e19304051d961255fdeb3cd431cfc81896c608a22f94c2321b5a19d6ba",
            "strip_prefix": "aws-c-sdkutils-1.0.1"
        },
        "aws-checksums": {
            "tag": "v1.0.1",
            "url": "https://github.com/awslabs/aws-checksums/archive/refs/tags/v1.0.1.tar.gz",
            "sha256": "b24d4896e8406ddff8080037936c86d539929369918265694bedcb887cbe602b",
            "strip_prefix": "aws-checksums-1.0.1"
        },
        "s2n": {
            "tag": "v1.7.13",
            "url": "https://github.com/aws/s2n-tls/archive/refs/tags/v1.7.13.tar.gz",
            "sha256": "bf60fe631eebb79ed9a0b9b553460a4017dd2547269292ce3e9e2ac61c97dea2",
            "strip_prefix": "s2n-tls-1.7.13"
        },

    }

    for name, data in submodules.items():
        ctx.download_and_extract(
            url = data["url"],
            sha256 = data["sha256"],
            output = "crt/aws-crt-cpp/crt/" + name,
            stripPrefix = data["strip_prefix"],
        )

    # s2n headers are laid out as api/unstable in the source archive, but aws-c-io
    # includes them as <s2n/unstable/...>.
    ctx.symlink("crt/aws-crt-cpp/crt/s2n/api", "crt/aws-crt-cpp/crt/s2n/s2n")

    # 4. Inject BUILD files
    # Materialize these files so a cached repository does not retain symlinks
    # into another repository that may not be present on disk.
    ctx.file("BUILD.bazel", ctx.read(ctx.attr.bundled_build), executable = False)
    ctx.file("compiler_select.bzl", ctx.read(ctx.attr.compiler_select), executable = False)
    ctx.file("components.bzl", ctx.read(ctx.attr.components), executable = False)

    return _reproducible_metadata(ctx)

aws_sdk_repository = repository_rule(
    implementation = _aws_sdk_repository_impl,
    attrs = {
        "bundled_build": attr.label(),
        "core_patch": attr.label(),
        "compiler_select": attr.label(),
        "components": attr.label(),
    },
)

def _aws_sdk_deps_impl(ctx):
    aws_sdk_repository(
        name = "aws_sdk_bundled",
        bundled_build = Label("//:bundled.BUILD"),
        core_patch = Label("//:patches/http_client_factory_include.patch"),
        compiler_select = Label("//:compiler_select.bzl"),
        components = Label("//:components.bzl"),
    )
    for service in AWS_SDK_SERVICES:
        aws_sdk_service_repository(
            name = "aws_sdk_service_" + aws_sdk_target_name(service),
            service = service,
        )

aws_sdk_deps = module_extension(
    implementation = _aws_sdk_deps_impl,
)
