#define UNW_LOCAL_ONLY
#include <libunwind.h>
#include <stdio.h>
#include <string.h>

enum { MAX_FRAMES = 64 };

struct seen {
  int named_caller;
  int main;
};

static void note(struct seen *seen, const char *name) {
  if (strcmp(name, "named_caller") == 0) seen->named_caller = 1;
  if (strcmp(name, "main") == 0) seen->main = 1;
}

static int check(const char *walk, const struct seen *seen) {
  if (seen->named_caller && seen->main) return 0;
  fprintf(stderr, "%s did not name every frame: named_caller=%d main=%d\n", walk,
          seen->named_caller, seen->main);
  return 1;
}

static int walk_cursor(void) {
  unw_context_t context;
  unw_cursor_t cursor;
  struct seen seen = {0, 0};
  if (unw_getcontext(&context) != 0) {
    fprintf(stderr, "unw_getcontext failed\n");
    return 1;
  }
  int ret = unw_init_local(&cursor, &context);
  if (ret != 0) {
    fprintf(stderr, "unw_init_local: %s\n", unw_strerror(ret));
    return 1;
  }
  int frames = 0;
  do {
    char name[256];
    unw_word_t offset;
    if (unw_get_proc_name(&cursor, name, sizeof name, &offset) == 0) note(&seen, name);
  } while (++frames < MAX_FRAMES && unw_step(&cursor) > 0);
  return check("unw_step", &seen);
}

static int walk_backtrace(void) {
  void *ips[MAX_FRAMES];
  struct seen seen = {0, 0};
  int depth = unw_backtrace(ips, MAX_FRAMES);
  for (int i = 0; i < depth; i++) {
    char name[256];
    unw_word_t offset;
    if (unw_get_proc_name_by_ip(unw_local_addr_space, (unw_word_t)ips[i], name, sizeof name,
                                &offset, NULL) == 0)
      note(&seen, name);
  }
  return check("unw_backtrace", &seen);
}

__attribute__((noinline)) int named_caller(void) {
  int failed = walk_cursor();
  failed |= walk_backtrace();
  __asm__ volatile("");
  return failed;
}

int main(void) {
  int failed = named_caller();
  __asm__ volatile("");
  return failed;
}
