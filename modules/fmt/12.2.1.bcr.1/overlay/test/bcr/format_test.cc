#include <fmt/format.h>
#include <fmt/os.h>

int main() {
  if (fmt::format("hello {}", 42) != "hello 42") {
    return 1;
  }
  int value = 123;
  if (fmt::vformat("value={}", fmt::make_format_args(value)) != "value=123") {
    return 2;
  }
  return 0;
}
