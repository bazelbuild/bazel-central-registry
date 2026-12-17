#define UNW_LOCAL_ONLY
#include <libunwind.h>
#include <string.h>

int local_walk_finds(const char *function) {
  unw_context_t context;
  unw_cursor_t cursor;
  if (unw_getcontext(&context) != 0 || unw_init_local(&cursor, &context) != 0) return 0;
  for (int frames = 0; frames < 64; frames++) {
    char name[256];
    unw_word_t offset;
    if (unw_get_proc_name(&cursor, name, sizeof name, &offset) == 0 && strcmp(name, function) == 0)
      return 1;
    if (unw_step(&cursor) <= 0) break;
  }
  return 0;
}
