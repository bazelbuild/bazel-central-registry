#include <libunwind-coredump.h>
#include <stdio.h>

/* Links the coredump API and calls it. Unwinding a real core is not tested: whether and where the
 * kernel writes one is host configuration. */
int main(void) {
  unw_addr_space_t as = unw_create_addr_space(&_UCD_accessors, 0);
  if (as == NULL) {
    fprintf(stderr, "unw_create_addr_space(&_UCD_accessors) failed\n");
    return 1;
  }
  unw_destroy_addr_space(as);
  struct UCD_info *ui = _UCD_create("/nonexistent/core");
  if (ui != NULL) {
    fprintf(stderr, "_UCD_create opened a file that does not exist\n");
    _UCD_destroy(ui);
    return 1;
  }
  return 0;
}
