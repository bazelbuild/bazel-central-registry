#include <dmumps_c.h>
#include <mumps_mpi.h>

#include <math.h>
#include <stdio.h>

int main(void) {
  if (sizeof(MUMPS_INT) != 4 || MPI_Init(NULL, NULL) != 0) return 1;
  DMUMPS_STRUC_C solver = {0};
  solver.comm_fortran = -987654; /* MUMPS's USE_COMM_WORLD value. */
  solver.par = 1;
  solver.sym = 2;
  solver.job = -1;
  dmumps_c(&solver);
  if (solver.infog[0] < 0) return 1;

  /* A = [[0, 1], [1, 0]], b = [2, 1], so x = [1, 2]. */
  MUMPS_INT rows[] = {2}, columns[] = {1};
  double values[] = {1.0}, rhs[] = {2.0, 1.0};
  solver.n = 2;
  solver.nnz = 1;
  solver.irn = rows;
  solver.jcn = columns;
  solver.a = values;
  solver.rhs = rhs;
  solver.icntl[0] = -1;
  solver.icntl[1] = -1;
  solver.icntl[2] = -1;
  solver.icntl[3] = 0;
  solver.job = 6;
  dmumps_c(&solver);
  int status = solver.infog[0];
  solver.job = -2;
  dmumps_c(&solver);
  MPI_Finalize();
  if (status < 0 || !(fabs(rhs[0] - 1.0) <= 1e-10 && fabs(rhs[1] - 2.0) <= 1e-10)) {
    fprintf(stderr, "MUMPS solve failed: status=%d x=(%.12g, %.12g)\n", status, rhs[0], rhs[1]);
    return 1;
  }
  return 0;
}
