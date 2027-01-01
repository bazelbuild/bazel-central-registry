#include <png.h>
#include <stddef.h>

int main(void) {
  if (png_access_version_number() != PNG_LIBPNG_VER) {
    return 1;
  }
  png_structp png =
      png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
  if (png == NULL) {
    return 2;
  }
  png_infop info = png_create_info_struct(png);
  if (info == NULL) {
    png_destroy_read_struct(&png, NULL, NULL);
    return 3;
  }
  png_destroy_read_struct(&png, &info, NULL);
  return 0;
}
