/*
 * Not an upstream test. libunwind reaches pthread through weak references,
 * those of libunwind_i.h and the trace cache's in src/<arch>/Gtrace.c, so it
 * locks, and keeps a trace cache per thread, only if something else in the
 * program links those functions. A null reference turns that off for the
 * whole program. Exits 1, naming each null one, after saying so if libc is
 * linked statically.
 */

#include "libunwind_i.h"

#include <stdio.h>
#include <sys/auxv.h>

#pragma weak pthread_once
#pragma weak pthread_key_create
#pragma weak pthread_getspecific
#pragma weak pthread_setspecific

int
main (void)
{
  struct
  {
    const char *name;
    int linked;
  } refs[] = {
    { "pthread_mutex_init", pthread_mutex_init != NULL },
    { "pthread_mutex_lock", pthread_mutex_lock != NULL },
    { "pthread_mutex_unlock", pthread_mutex_unlock != NULL },
    { "pthread_sigmask", pthread_sigmask != NULL },
    { "pthread_once", pthread_once != NULL },
    { "pthread_key_create", pthread_key_create != NULL },
    { "pthread_getspecific", pthread_getspecific != NULL },
    { "pthread_setspecific", pthread_setspecific != NULL },
  };
  void *frames[16];
  int status = 0;

  /* Links the tracer and the code that locks. */
  unw_backtrace (frames, 16);

  if (getauxval (AT_BASE) == 0)
    printf ("libc is linked statically\n");
  for (size_t i = 0; i < sizeof refs / sizeof refs[0]; ++i)
    if (!refs[i].linked)
      {
        printf ("%s is null\n", refs[i].name);
        status = 1;
      }
  return status;
}
