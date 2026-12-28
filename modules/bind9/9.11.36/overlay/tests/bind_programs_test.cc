/// @file
/// @brief Smoke test for the BIND 9.11 programs of the Bazel port.
///
/// Each case runs one program with fork/execv and compares its exit status
/// and combined output. The last cases start `named` on a loopback port with
/// one authoritative zone and query it with `dig`, which takes a packet
/// through libisc's socket and task code in whatever threading and socket
/// multiplexing configuration the build flags picked. With OpenSSL, a zone is
/// signed and verified as well. The binaries are
/// resolved through the runfiles library from the rlocationpaths the cc_test
/// forwards in its `env`. POSIX only, as this port of the programs is.

#include <arpa/inet.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/stat.h>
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

/// @brief A zone both named-checkzone and named accept.
constexpr std::string_view ZONE = R"($TTL 300
@   IN SOA ns.example.test. hostmaster.example.test. 1 3600 600 86400 300
@   IN NS  ns.example.test.
ns  IN A   192.0.2.53
www IN A   192.0.2.80
txt IN TXT "built with bazel"
)";

/// @brief A named.conf the parser rejects: the option does not exist.
constexpr std::string_view BAD_CONFIG = "options { no-such-option yes; };\n";

/// @brief How long to wait for named to answer its first query.
constexpr int STARTUP_ATTEMPTS = 50;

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

/// @brief Reads all of `path`, or returns an empty string.
std::string read_file(const std::string& path) {
  std::ifstream in(path, std::ios::binary);
  return std::string(std::istreambuf_iterator<char>(in),
                     std::istreambuf_iterator<char>());
}

/// @brief Builds the argv of `program` with `args`.
std::vector<char*> make_argv(const std::string& program,
                             const std::vector<std::string>& args) {
  std::vector<char*> argv;
  argv.push_back(const_cast<char*>(program.c_str()));
  for (const std::string& arg : args) {
    argv.push_back(const_cast<char*>(arg.c_str()));
  }
  argv.push_back(nullptr);
  return argv;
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
    std::vector<char*> argv = make_argv(program, args);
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

/// @brief Starts `program` with `args` in the background, its output going to
/// the file `log`. Returns its pid.
pid_t spawn(const std::string& program, const std::vector<std::string>& args,
            const std::string& log) {
  pid_t pid = fork();
  if (pid < 0) {
    std::cerr << "fork failed: " << std::strerror(errno) << "\n";
    std::exit(2);
  }
  if (pid == 0) {
    FILE* out = std::freopen(log.c_str(), "w", stdout);
    if (out != nullptr) {
      dup2(fileno(out), STDERR_FILENO);
    }
    std::vector<char*> argv = make_argv(program, args);
    execv(program.c_str(), argv.data());
    _exit(127);
  }
  return pid;
}

/// @brief Asks the kernel for a loopback port nothing is bound to right now.
int free_port() {
  int fd = socket(AF_INET, SOCK_DGRAM, 0);
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  addr.sin_port = 0;
  socklen_t len = sizeof(addr);
  if (fd < 0 || bind(fd, reinterpret_cast<sockaddr*>(&addr), len) != 0 ||
      getsockname(fd, reinterpret_cast<sockaddr*>(&addr), &len) != 0) {
    std::cerr << "No loopback port: " << std::strerror(errno) << "\n";
    std::exit(2);
  }
  close(fd);
  return ntohs(addr.sin_port);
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

/// @brief Returns the environment variable `var`, exiting 2 when it is unset.
std::string require_env(const char* var) {
  const char* value = std::getenv(var);
  if (value == nullptr || value[0] == '\0') {
    std::cerr << var << " is not set; the cc_test must forward it through "
                        "`env`.\n";
    std::exit(2);
  }
  return value;
}

/// @brief Resolves the runfile named by the environment variable `var`.
std::string resolve(const Runfiles& runfiles, const char* var) {
  const std::string rlocationpath = require_env(var);
  std::string path = runfiles.Rlocation(rlocationpath);
  if (path.empty()) {
    std::cerr << "Could not resolve runfile " << rlocationpath << "\n";
    std::exit(2);
  }
  return path;
}

/// @brief Describes a run for a failure message.
std::string describe(const RunResult& r) {
  return "exit " + std::to_string(r.exit_code) + ", output: " + r.output;
}

/// @brief Whether `text` contains `needle`.
bool contains(const std::string& text, std::string_view needle) {
  return text.find(needle) != std::string::npos;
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
  const std::string named = resolve(*runfiles, "NAMED_RLOCATIONPATH");
  const std::string dig = resolve(*runfiles, "DIG_RLOCATIONPATH");
  const std::string arpaname = resolve(*runfiles, "ARPANAME_RLOCATIONPATH");
  const std::string checkconf =
      resolve(*runfiles, "NAMED_CHECKCONF_RLOCATIONPATH");
  const std::string checkzone =
      resolve(*runfiles, "NAMED_CHECKZONE_RLOCATIONPATH");
  const std::string compilezone =
      resolve(*runfiles, "NAMED_COMPILEZONE_RLOCATIONPATH");
  const std::string tsig_keygen =
      resolve(*runfiles, "TSIG_KEYGEN_RLOCATIONPATH");
  const std::string keygen = resolve(*runfiles, "DNSSEC_KEYGEN_RLOCATIONPATH");
  const std::string signzone =
      resolve(*runfiles, "DNSSEC_SIGNZONE_RLOCATIONPATH");
  const std::string verify = resolve(*runfiles, "DNSSEC_VERIFY_RLOCATIONPATH");
  const std::string threads = require_env("BIND_THREADS");
  const bool openssl = require_env("BIND_OPENSSL") == "enabled";

  const std::string dir = temp_dir();
  const std::string zone = dir + "/example.test.db";
  const std::string bad_config = dir + "/bad.conf";
  const std::string good_config = dir + "/named.conf";
  const int port = free_port();
  write_file(zone, ZONE);
  write_file(bad_config, BAD_CONFIG);
  write_file(good_config,
             "options {\n"
             "  directory \"" + dir + "\";\n"
             "  pid-file none;\n"
             "  session-keyfile \"" + dir + "/session.key\";\n"
             "  listen-on port " + std::to_string(port) + " { 127.0.0.1; };\n"
             "  listen-on-v6 { none; };\n"
             "  recursion no;\n"
             "  notify no;\n"
             "};\n"
             "zone \"example.test\" { type master; file \"example.test.db\"; };\n");

  Tally tally;

  // The banner and the threading line follow the build: `threads` is the
  // module's flag, forwarded by the cc_test.
  {
    RunResult r = run(named, {"-V"});
    tally.check("named_version",
                r.exit_code == 0 && contains(r.output, "BIND 9.11.36 ") &&
                    contains(r.output, "threads support is " + threads + "\n") &&
                    contains(r.output, "compiled with OpenSSL version: ") ==
                        openssl,
                describe(r));
  }
  {
    RunResult r = run(dig, {"-v"});
    tally.check("dig_version", r.exit_code == 0 && r.output == "DiG 9.11.36\n",
                describe(r));
  }
  {
    RunResult r = run(arpaname, {"192.0.2.1"});
    tally.check("arpaname_reverses",
                r.exit_code == 0 && r.output == "1.2.0.192.IN-ADDR.ARPA\n",
                describe(r));
  }

  // libisccfg's parser and libbind9's checks, through named-checkconf.
  {
    RunResult r = run(checkconf, {good_config});
    tally.check("checkconf_accepts_good_config", r.exit_code == 0, describe(r));
  }
  {
    RunResult r = run(checkconf, {bad_config});
    tally.check("checkconf_rejects_bad_config",
                r.exit_code == 1 && contains(r.output, "no-such-option"),
                describe(r));
  }

  // libdns's master file reader, and the argv[0] name of the same program
  // that writes the zone back out.
  {
    RunResult r = run(checkzone, {"example.test", zone});
    tally.check("checkzone_loads_zone",
                r.exit_code == 0 && contains(r.output, "loaded serial 1") &&
                    contains(r.output, "OK"),
                describe(r));
  }
  {
    const std::string compiled = dir + "/compiled.db";
    RunResult r = run(compilezone, {"-o", compiled, "example.test", zone});
    tally.check("compilezone_writes_zone",
                r.exit_code == 0 &&
                    contains(read_file(compiled), "192.0.2.80"),
                describe(r));
  }

  // HMAC and base64 of libisc, without the crypto library.
  {
    RunResult r = run(tsig_keygen, {});
    tally.check("tsig_keygen_prints_key",
                r.exit_code == 0 && contains(r.output, "key \"tsig-key\"") &&
                    contains(r.output, "algorithm hmac-sha256;"),
                describe(r));
  }

  // DNSSEC with libcrypto: an ECDSA key, the zone signed with it, and the
  // signatures checked. Without OpenSSL the build has no signing algorithms.
  if (openssl) {
    const std::string signed_zone = dir + "/example.test.signed";
    RunResult key =
        run(keygen, {"-a", "ECDSAP256SHA256", "-K", dir, "example.test"});
    tally.check("keygen_makes_ecdsa_key",
                key.exit_code == 0 &&
                    key.output.rfind("Kexample.test.+013+", 0) == 0,
                describe(key));
    RunResult sign = run(signzone, {"-K", dir, "-o", "example.test", "-S",
                                    "-z", "-f", signed_zone, zone});
    tally.check("signzone_signs_zone",
                sign.exit_code == 0 &&
                    contains(read_file(signed_zone), "RRSIG"),
                describe(sign));
    RunResult check = run(verify, {"-z", "-o", "example.test", signed_zone});
    tally.check("verify_accepts_signatures", check.exit_code == 0,
                describe(check));
  } else {
    std::cout << "[SKIP] DNSSEC cases: built without OpenSSL\n";
  }

  // named serving the zone, and dig asking it over UDP and TCP.
  {
    const std::string log = dir + "/named.log";
    const std::vector<std::string> query = {
        "@127.0.0.1", "-p", std::to_string(port), "+short",
        "+tries=1",   "+time=1", "www.example.test", "A"};
    pid_t pid = spawn(named, {"-g", "-n", "1", "-c", good_config}, log);
    RunResult udp;
    for (int attempt = 0; attempt < STARTUP_ATTEMPTS; ++attempt) {
      udp = run(dig, query);
      if (udp.exit_code == 0 && udp.output == "192.0.2.80\n") {
        break;
      }
      if (waitpid(pid, nullptr, WNOHANG) == pid) {
        pid = -1;
        break;
      }
      usleep(200 * 1000);
    }
    tally.check("named_answers_udp",
                udp.exit_code == 0 && udp.output == "192.0.2.80\n",
                describe(udp) + "\nnamed log:\n" + read_file(log));

    std::vector<std::string> tcp_query = query;
    tcp_query.back() = "TXT";
    tcp_query[tcp_query.size() - 2] = "txt.example.test";
    tcp_query.push_back("+tcp");
    RunResult tcp = run(dig, tcp_query);
    tally.check("named_answers_tcp",
                tcp.exit_code == 0 && tcp.output == "\"built with bazel\"\n",
                describe(tcp));

    int status = 0;
    bool clean = false;
    if (pid > 0) {
      kill(pid, SIGTERM);
      clean = waitpid(pid, &status, 0) == pid && WIFEXITED(status) &&
              WEXITSTATUS(status) == 0;
    }
    tally.check("named_shuts_down", clean,
                "named log:\n" + read_file(log));
  }

  std::cout << tally.passed << "/" << tally.total << " cases passed\n";
  return tally.passed == tally.total ? 0 : 1;
}
