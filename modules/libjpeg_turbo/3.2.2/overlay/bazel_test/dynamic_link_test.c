#include <stddef.h>
#include <stdio.h>

#include "jpeglib.h"

int main(void) {
  struct jpeg_error_mgr error;
  jpeg_std_error(&error);
  return 0;
}
