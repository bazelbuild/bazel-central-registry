/* Compiled into a program once with @duckdb and once with @duckdb//:duckdb_shared. A
 * program that depends on both would hold DuckDB twice, once linked statically and once
 * in the shared library; it gets two definitions of this name and does not link.
 *
 * Where the two copies are in shared libraries of their own, as in a cc_test in Bazel's
 * default dynamic mode on Linux, the program does link, and both copies use the first
 * definition. So each counts itself there when the program starts, and the second stops
 * it: DuckDB would otherwise run and corrupt its memory. The shared library has a copy as
 * well, which it does not export, so that it is not counted with the program's. */
#if defined(__ELF__) && defined(__GNUC__)
#include <stdio.h>
#include <stdlib.h>
#endif

int duckdb_is_linked_twice__depend_on_duckdb_or_on_duckdb_shared_but_not_both = 0;

#if defined(__ELF__) && defined(__GNUC__)
__attribute__((constructor)) static void duckdb_bazel_one_copy(void) {
	if (duckdb_is_linked_twice__depend_on_duckdb_or_on_duckdb_shared_but_not_both++ != 0) {
		fputs("DuckDB is linked into this program twice. Depend on @duckdb or on "
		      "@duckdb//:duckdb_shared, but not on both.\n",
		      stderr);
		abort();
	}
}
#endif
