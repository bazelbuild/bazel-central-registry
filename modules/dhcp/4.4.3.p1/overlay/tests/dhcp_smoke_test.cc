/// @file
/// @brief Smoke test for the ISC DHCP programs of the Bazel port.
///
/// Each case runs one program with fork/execv and compares its exit status
/// and combined output. The binaries are resolved through the runfiles
/// library from the rlocationpaths the cc_test forwards in its `env`, so the
/// test launches them at the path a consumer would. POSIX only, as the
/// programs are.

#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "rules_cc/cc/runfiles/runfiles.h"

using rules_cc::cc::runfiles::Runfiles;

namespace {

/// @brief What one program run produced.
struct RunResult {
  /// The exit status, or 128 plus the signal that ended the program.
  int exit_code = -1;
  /// stdout and stderr, interleaved as written.
  std::string output;
};

/// @brief A dhcpd.conf the server accepts: one subnet with a pool and options.
constexpr std::string_view GOOD_CONFIG = R"(default-lease-time 600;
max-lease-time 7200;
subnet 192.0.2.0 netmask 255.255.255.0 {
  range 192.0.2.10 192.0.2.20;
  option routers 192.0.2.1;
  option domain-name-servers 192.0.2.53;
}
)";

/// @brief A dhcpd.conf the parser rejects: the netmask is missing.
constexpr std::string_view BAD_CONFIG = "subnet 192.0.2.0 netmask {\n";

/// @brief Returns $TEST_TMPDIR, or exits 2 when not run by `bazel test`.
std::string temp_dir() {
  const char* env = std::getenv("TEST_TMPDIR");
  if (env == nullptr || env[0] == '\0') {
    std::cerr << "TEST_TMPDIR is not set; not running under `bazel test`?\n";
    std::exit(2);
  }
  return env;
}

/// @brief Writes `content` to `path`, exiting 2 when that fails.
void write_file(const std::string& path, std::string_view content) {
  std::ofstream out(path, std::ios::binary | std::ios::trunc);
  out.write(content.data(), static_cast<std::streamsize>(content.size()));
  if (!out) {
    std::cerr << "Failed to write " << path << ": " << std::strerror(errno)
              << "\n";
    std::exit(2);
  }
}

/// @brief Runs `program` with `args`, capturing stdout and stderr together.
RunResult run(const std::string& program,
              const std::vector<std::string>& args) {
  int fds[2];
  if (pipe(fds) != 0) {
    std::cerr << "pipe failed: " << std::strerror(errno) << "\n";
    std::exit(2);
  }
  pid_t pid = fork();
  if (pid < 0) {
    std::cerr << "fork failed: " << std::strerror(errno) << "\n";
    std::exit(2);
  }
  if (pid == 0) {
    dup2(fds[1], STDOUT_FILENO);
    dup2(fds[1], STDERR_FILENO);
    close(fds[0]);
    close(fds[1]);
    std::vector<char*> argv;
    argv.push_back(const_cast<char*>(program.c_str()));
    for (const std::string& arg : args) {
      argv.push_back(const_cast<char*>(arg.c_str()));
    }
    argv.push_back(nullptr);
    execv(program.c_str(), argv.data());
    std::cerr << "execv " << program << ": " << std::strerror(errno) << "\n";
    _exit(127);
  }
  close(fds[1]);
  RunResult result;
  char buf[4096];
  ssize_t n = 0;
  while ((n = read(fds[0], buf, sizeof(buf))) > 0) {
    result.output.append(buf, static_cast<std::size_t>(n));
  }
  close(fds[0]);
  int status = 0;
  if (waitpid(pid, &status, 0) < 0) {
    std::cerr << "waitpid failed: " << std::strerror(errno) << "\n";
    std::exit(2);
  }
  result.exit_code =
      WIFEXITED(status) ? WEXITSTATUS(status) : 128 + WTERMSIG(status);
  return result;
}

/// @brief The tally of cases.
struct Tally {
  int total = 0;
  int passed = 0;

  /// @brief Records the outcome of the case `name`, printing `detail` when it
  /// failed.
  void check(std::string_view name, bool ok, std::string_view detail) {
    ++total;
    if (ok) {
      ++passed;
      std::cout << "[PASS] " << name << "\n";
    } else {
      std::cerr << "[FAIL] " << name << ": " << detail << "\n";
    }
  }
};

/// @brief Resolves the runfile named by the environment variable `var`.
std::string resolve(const Runfiles& runfiles, const char* var) {
  const char* rlocationpath = std::getenv(var);
  if (rlocationpath == nullptr || rlocationpath[0] == '\0') {
    std::cerr << var << " is not set; the cc_test must forward it through "
                        "`env`.\n";
    std::exit(2);
  }
  std::string path = runfiles.Rlocation(rlocationpath);
  if (path.empty()) {
    std::cerr << "Could not resolve runfile " << rlocationpath << "\n";
    std::exit(2);
  }
  return path;
}

/// @brief Requires `program --version` to exit 0 and print exactly `banner`.
void expect_version(Tally& tally, std::string_view name,
                    const std::string& program, std::string_view banner) {
  RunResult r = run(program, {"--version"});
  tally.check(name, r.exit_code == 0 && r.output == banner,
              "exit " + std::to_string(r.exit_code) + ", output: " + r.output);
}

}  // namespace

int main(int /*argc*/, char** /*argv*/) {
  std::string error;
  // The rlocationpaths carry the canonical repository name, so no source
  // repository is needed for the lookup (and Bazel 7.4 does not define
  // BAZEL_CURRENT_REPOSITORY).
  std::unique_ptr<Runfiles> runfiles(Runfiles::CreateForTest(&error));
  if (!runfiles) {
    std::cerr << "Failed to initialize runfiles: " << error << "\n";
    return 2;
  }
  const std::string dhcpd = resolve(*runfiles, "DHCPD_RLOCATIONPATH");
  const std::string dhclient = resolve(*runfiles, "DHCLIENT_RLOCATIONPATH");
  const std::string dhcrelay = resolve(*runfiles, "DHCRELAY_RLOCATIONPATH");
  const std::string keama = resolve(*runfiles, "KEAMA_RLOCATIONPATH");

  const std::string good_config = temp_dir() + "/good.conf";
  const std::string bad_config = temp_dir() + "/bad.conf";
  write_file(good_config, GOOD_CONFIG);
  write_file(bad_config, BAD_CONFIG);

  Tally tally;

  // The banners carry PACKAGE_VERSION: upstream's spelling, not the
  // registry's `4.4.3.p1`.
  expect_version(tally, "dhcpd_version", dhcpd, "isc-dhcpd-4.4.3-P1\n");
  expect_version(tally, "dhclient_version", dhclient,
                 "isc-dhclient-4.4.3-P1\n");
  expect_version(tally, "dhcrelay_version", dhcrelay,
                 "isc-dhcrelay-4.4.3-P1\n");

  // `dhcpd -t` parses the configuration and exits: this goes through the
  // parser of common/, omapi's object setup and the BIND libraries' memory
  // and task contexts, without opening a socket or a lease file.
  {
    RunResult r = run(dhcpd, {"-t", "-cf", good_config});
    tally.check("dhcpd_accepts_good_config", r.exit_code == 0,
                "exit " + std::to_string(r.exit_code) + ", output: " + r.output);
    const char* lease_file = std::getenv("DHCPD_LEASE_FILE");
    const std::string expected =
        std::string("Database file: ") + (lease_file ? lease_file : "") + "\n";
    tally.check("dhcpd_default_lease_file",
                r.output.find(expected) != std::string::npos,
                "expected `" + expected + "`; output: " + r.output);
  }
  {
    RunResult r = run(dhcpd, {"-t", "-cf", bad_config});
    tally.check("dhcpd_rejects_bad_config",
                r.exit_code == 1 &&
                    r.output.find("bad.conf line 1") != std::string::npos,
                "exit " + std::to_string(r.exit_code) + ", output: " + r.output);
  }

  // keama translates the same file to a Kea configuration. Its exit status
  // counts the constructs it could not translate fully, so only a crash
  // (128 and up) fails here.
  {
    RunResult r = run(keama, {"-4", "-i", good_config});
    tally.check("keama_translates_subnet",
                r.exit_code < 128 &&
                    r.output.find("\"subnet\": \"192.0.2.0/24\"") !=
                        std::string::npos &&
                    r.output.find("\"pool\": \"192.0.2.10 - 192.0.2.20\"") !=
                        std::string::npos,
                "exit " + std::to_string(r.exit_code) + ", output: " + r.output);
  }

  std::cout << tally.passed << "/" << tally.total << " cases passed\n";
  return tally.passed == tally.total ? 0 : 1;
}
