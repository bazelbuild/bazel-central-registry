#define _GNU_SOURCE
#include <errno.h>
#include <libunwind-ptrace.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

/* The child's exit status when the environment forbids tracing it. */
enum { PTRACE_DENIED = 77 };

/* Stops with a raw kill system call rather than raise(), so that the stopped IP lies in a function
 * with unwind information: the llvm toolchain's static musl has none for raise(). */
__attribute__((noinline)) void stop_here(void) {
  long pid = getpid();
#if defined(__x86_64__)
  long ret;
  __asm__ volatile("syscall"
                   : "=a"(ret)
                   : "0"(62L /* SYS_kill */), "D"(pid), "S"((long)SIGSTOP)
                   : "rcx", "r11", "memory");
#elif defined(__aarch64__)
  register long x0 __asm__("x0") = pid;
  register long x1 __asm__("x1") = SIGSTOP;
  register long x8 __asm__("x8") = 129; /* SYS_kill */
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x1), "r"(x8) : "memory");
#else
#error "no raw kill system call for this CPU"
#endif
  __asm__ volatile("");
}

__attribute__((noinline)) void named_caller(void) {
  stop_here();
  __asm__ volatile("");
}

static int unwind(pid_t pid) {
  unw_addr_space_t as = unw_create_addr_space(&_UPT_accessors, 0);
  if (as == NULL) {
    fprintf(stderr, "unw_create_addr_space(&_UPT_accessors) failed\n");
    return 1;
  }
  void *upt = _UPT_create(pid);
  if (upt == NULL) {
    fprintf(stderr, "_UPT_create failed\n");
    return 1;
  }
  unw_cursor_t cursor;
  int ret = unw_init_remote(&cursor, as, upt);
  if (ret != 0) {
    fprintf(stderr, "unw_init_remote: %s\n", unw_strerror(ret));
    return 1;
  }
  int seen_stop_here = 0, seen_named_caller = 0, seen_main = 0, frames = 0;
  do {
    char name[256];
    unw_word_t offset;
    if (unw_get_proc_name(&cursor, name, sizeof name, &offset) == 0) {
      seen_stop_here |= strcmp(name, "stop_here") == 0;
      seen_named_caller |= strcmp(name, "named_caller") == 0;
      seen_main |= strcmp(name, "main") == 0;
    }
  } while (++frames < 64 && unw_step(&cursor) > 0);
  _UPT_destroy(upt);
  unw_destroy_addr_space(as);
  if (seen_stop_here && seen_named_caller && seen_main) return 0;
  fprintf(stderr, "the remote walk did not name every frame: stop_here=%d named_caller=%d main=%d\n",
          seen_stop_here, seen_named_caller, seen_main);
  return 1;
}

int main(void) {
  pid_t pid = fork();
  if (pid < 0) {
    perror("fork");
    return 1;
  }
  if (pid == 0) {
    if (ptrace(PTRACE_TRACEME, 0, 0, 0) != 0) {
      int denied = errno == EPERM || errno == EACCES || errno == ENOSYS;
      perror("ptrace(PTRACE_TRACEME)");
      _exit(denied ? PTRACE_DENIED : 1);
    }
    named_caller();
    _exit(0);
  }
  int status;
  if (waitpid(pid, &status, 0) != pid) {
    perror("waitpid");
    return 1;
  }
  if (WIFEXITED(status) && WEXITSTATUS(status) == PTRACE_DENIED) {
    printf("SKIP: this environment does not permit ptrace\n");
    return 0;
  }
  if (!WIFSTOPPED(status) || WSTOPSIG(status) != SIGSTOP) {
    fprintf(stderr, "the child did not stop for its tracer: wait status 0x%x\n", status);
    kill(pid, SIGKILL);
    waitpid(pid, &status, 0);
    return 1;
  }
  int failed = unwind(pid);
  kill(pid, SIGKILL);
  waitpid(pid, &status, 0);
  return failed;
}
