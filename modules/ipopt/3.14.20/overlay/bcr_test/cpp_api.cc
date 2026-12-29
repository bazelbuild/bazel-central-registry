#include <IpIpoptApplication.hpp>

int main() {
  int major, minor, release;
  Ipopt::IpoptApplication::Version(major, minor, release);
  Ipopt::SmartPtr<Ipopt::IpoptApplication> app = IpoptApplicationFactory();
  return major == 3 && minor == 14 && release == 20 &&
                 app->Options()->SetStringValue("linear_solver", "mumps")
             ? 0
             : 1;
}
