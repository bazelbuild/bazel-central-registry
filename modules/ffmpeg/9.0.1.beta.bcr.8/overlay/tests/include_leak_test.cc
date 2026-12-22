// Checks which ffmpeg directories reach the include path of a consumer.
//
// This test depends only on the public libraries, as an external project
// would. ffmpeg's source root holds a file called VERSION, and its library
// directories hold headers with generic names such as version.h, png.h and
// thread.h. If one of those directories is on a consumer's include path, its
// files can shadow standard or third-party headers. The best-known case is
// <version> resolving to VERSION on case-insensitive filesystems.

#if __has_include(<version>)
// Must be the C++ standard header. It only exists in newer standard libraries.
#include <version>
#endif

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavfilter/avfilter.h>
#include <libavutil/avutil.h>
}

// A public header must only be reachable through its library prefix. If the
// bare name resolves, the library's source directory is on the include path.
#if __has_include(<avutil.h>)
#error "libavutil/ is on the include path of consumers"
#endif
#if __has_include(<avcodec.h>)
#error "libavcodec/ is on the include path of consumers"
#endif
#if __has_include(<avformat.h>)
#error "libavformat/ is on the include path of consumers"
#endif
#if __has_include(<avfilter.h>)
#error "libavfilter/ is on the include path of consumers"
#endif
#if __has_include(<avdevice.h>)
#error "libavdevice/ is on the include path of consumers"
#endif
#if __has_include(<swscale.h>)
#error "libswscale/ is on the include path of consumers"
#endif
#if __has_include(<swresample.h>)
#error "libswresample/ is on the include path of consumers"
#endif

// Private headers must not be reachable at all. Not checked with MSVC: Bazel
// puts the root of every dependency's repository on the quote include path,
// which MSVC also searches for <> includes, so libavutil/internal.h is always
// reachable there. Nothing in ffmpeg's source root shadows a standard header
// now that the VERSION file is removed.
#if !defined(_MSC_VER) && __has_include(<libavutil/internal.h>)
#error "ffmpeg's private headers are visible to consumers"
#endif

int main() {
    return avutil_version() && avcodec_version() && avfilter_version() ? 0 : 1;
}
