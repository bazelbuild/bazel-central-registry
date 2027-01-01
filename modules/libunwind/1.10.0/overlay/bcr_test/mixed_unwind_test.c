#include <libunwind.h>
#include <stdio.h>
#include <string.h>

/* This file leaves UNW_LOCAL_ONLY undefined and mixed_unwind_test_local.c defines it: one program may
 * use both the generic and the local API. */

int local_walk_finds(const char *function);

static int generic_walk_finds(const char *function) {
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

__attribute__((noinline)) int named_caller(void) {
  int generic = generic_walk_finds("main");
  int local = local_walk_finds("main");
  if (!generic) fprintf(stderr, "the generic API did not reach main\n");
  if (!local) fprintf(stderr, "the local API did not reach main\n");
  return !generic || !local;
}

int main(void) {
  int failed = named_caller();
  __asm__ volatile("");
  return failed;
}
