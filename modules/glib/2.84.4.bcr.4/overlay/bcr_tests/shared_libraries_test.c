/* Checks that a program can link the shared libraries and use them together. */

#include <dlfcn.h>
#include <gio/gio.h>
#include <glib-object.h>
#include <glib.h>
#include <gmodule.h>

/* RTLD_NOLOAD only finds libraries that the program has already loaded. */
static void assert_loaded(const char *library) {
  void *handle = dlopen(library, RTLD_LAZY | RTLD_NOLOAD);
  if (handle == NULL) {
    g_error("%s is not loaded", library);
  }
  dlclose(handle);
}

int main(void) {
  assert_loaded("libglib-2.0.so.0");
  assert_loaded("libgobject-2.0.so.0");
  assert_loaded("libgmodule-2.0.so.0");
  assert_loaded("libgio-2.0.so.0");

  g_assert_true(g_module_supported());

  /* An object from gio, used through gobject and glib. */
  GBytes *bytes = g_bytes_new_static("hello", 5);
  GInputStream *stream = g_memory_input_stream_new_from_bytes(bytes);
  g_assert_true(G_IS_OBJECT(stream));

  GError *error = NULL;
  GBytes *read = g_input_stream_read_bytes(stream, 5, NULL, &error);
  g_assert_no_error(error);
  g_assert_true(g_bytes_equal(bytes, read));

  g_bytes_unref(read);
  g_object_unref(stream);
  g_bytes_unref(bytes);
  return 0;
}
