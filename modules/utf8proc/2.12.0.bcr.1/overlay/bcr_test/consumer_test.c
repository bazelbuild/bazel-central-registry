#include <utf8proc.h>

int main(void) {
    return utf8proc_category(0x00e9) == UTF8PROC_CATEGORY_LL ? 0 : 1;
}
