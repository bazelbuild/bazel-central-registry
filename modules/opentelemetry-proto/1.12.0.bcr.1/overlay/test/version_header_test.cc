// Fails on MSVC if the upstream VERSION file shadows the standard <version> header.
#include <version>

#include "opentelemetry/proto/trace/v1/trace.pb.h"

int main() {
  opentelemetry::proto::trace::v1::Span span;
  span.set_name("span");
  return span.name() == "span" ? 0 : 1;
}
