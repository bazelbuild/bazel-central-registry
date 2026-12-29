#include <coin-or/IpStdCInterface.h>

#include <math.h>
#include <stdio.h>

static bool objective(ipindex n, ipnumber* x, bool new_x, ipnumber* value, UserDataPtr data) {
  (void)n; (void)new_x;
  ++*(int*)data;
  *value = (x[0] - 1.0) * (x[0] - 1.0) + (x[1] - 2.0) * (x[1] - 2.0);
  return true;
}

static bool gradient(ipindex n, ipnumber* x, bool new_x, ipnumber* values, UserDataPtr data) {
  (void)n; (void)new_x; (void)data;
  values[0] = 2.0 * (x[0] - 1.0);
  values[1] = 2.0 * (x[1] - 2.0);
  return true;
}

static bool constraint(ipindex n, ipnumber* x, bool new_x, ipindex m, ipnumber* values, UserDataPtr data) {
  (void)n; (void)new_x; (void)m; (void)data;
  values[0] = x[0] + x[1];
  return true;
}

static bool jacobian(ipindex n, ipnumber* x, bool new_x, ipindex m, ipindex count,
                     ipindex* rows, ipindex* cols, ipnumber* values, UserDataPtr data) {
  (void)n; (void)x; (void)new_x; (void)m; (void)count; (void)data;
  if (values) {
    values[0] = 1.0; values[1] = 1.0;
  } else {
    rows[0] = 0; rows[1] = 0;
    cols[0] = 0; cols[1] = 1;
  }
  return true;
}

static bool hessian(ipindex n, ipnumber* x, bool new_x, ipnumber factor, ipindex m,
                    ipnumber* lambda, bool new_lambda, ipindex count, ipindex* rows,
                    ipindex* cols, ipnumber* values, UserDataPtr data) {
  (void)n; (void)x; (void)new_x; (void)m; (void)lambda; (void)new_lambda; (void)count; (void)data;
  if (values) {
    values[0] = 2.0 * factor; values[1] = 2.0 * factor;
  } else {
    rows[0] = 0; rows[1] = 1;
    cols[0] = 0; cols[1] = 1;
  }
  return true;
}

int ipopt_constrained_solve(void) {
  int major, minor, release;
  GetIpoptVersion(&major, &minor, &release);
  if (major != 3 || minor != 14 || release != 20 || sizeof(ipindex) != 4 || sizeof(ipnumber) != 8) {
    fprintf(stderr, "unexpected Ipopt version or C API types\n");
    return 1;
  }
  ipnumber lower[] = {0.0, 0.0}, upper[] = {2.0, 2.0};
  ipnumber constraint_bound[] = {2.0};
  IpoptProblem problem = CreateIpoptProblem(2, lower, upper, 1, constraint_bound, constraint_bound,
                                            2, 2, 0, objective, constraint, gradient, jacobian, hessian);
  if (!problem) return 1;
  if (!AddIpoptStrOption(problem, "linear_solver", "mumps") ||
      !AddIpoptIntOption(problem, "print_level", 0) ||
      !AddIpoptNumOption(problem, "tol", 1e-9)) {
    FreeIpoptProblem(problem);
    return 1;
  }
  ipnumber x[] = {0.2, 0.2}, g[] = {NAN}, value = NAN;
  int evaluations = 0;
  enum ApplicationReturnStatus status = IpoptSolve(problem, x, g, &value, NULL, NULL, NULL, &evaluations);
  FreeIpoptProblem(problem);
  if (status != Solve_Succeeded || evaluations < 2 ||
      !(fabs(x[0] - 0.5) <= 1e-6 && fabs(x[1] - 1.5) <= 1e-6 &&
        fabs(g[0] - 2.0) <= 1e-6 && fabs(value - 0.5) <= 1e-6)) {
    fprintf(stderr, "solve failed: status=%d x=(%.12g, %.12g) g=%.12g objective=%.12g evaluations=%d\n",
            status, x[0], x[1], g[0], value, evaluations);
    return 1;
  }
  printf("Ipopt %d.%d.%d solved the constrained problem: x=(%.9g, %.9g), objective=%.9g\n",
         major, minor, release, x[0], x[1], value);
  return 0;
}
