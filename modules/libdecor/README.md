# libdecor

On Linux, depend on `@libdecor//:headers` to use `#include <libdecor.h>`
from applications that dynamically load the host's `libdecor-0.so.0`.
The target provides the upstream public header and its Wayland client
headers. It forwards only the compilation context, so it contributes
no libraries to the link.

At runtime, install libdecor and its decoration plugin through the host
distribution. The Bazel module packages headers only.
