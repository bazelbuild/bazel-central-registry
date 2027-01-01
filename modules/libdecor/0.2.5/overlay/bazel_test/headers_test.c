#include <libdecor.h>

/* Mirror the type an application uses when resolving libdecor_new at runtime. */
typedef struct libdecor *(*libdecor_new_fn)(struct wl_display *, struct libdecor_interface *);

_Static_assert(_Generic(&libdecor_new, libdecor_new_fn: 1, default: 0),
               "libdecor_new declaration differs from the expected runtime API");

int main(void)
{
    return 0;
}
