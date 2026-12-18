// Checks that an extension built by duckdb_static_extension is loaded and usable.
#include <iostream>
#include <string>

#include "duckdb.hpp"

namespace {

bool Check(duckdb::Connection &con, const std::string &sql, const std::string &expected) {
  auto result = con.Query(sql);
  if (result->HasError()) {
    std::cerr << "FAILED: " << sql << "\n  " << result->GetError() << "\n";
    return false;
  }
  std::string actual;
  for (auto &row : *result) {
    actual = row.GetBaseValue(0).ToString();
    break;
  }
  if (actual != expected) {
    std::cerr << "FAILED: " << sql << "\n  expected " << expected << ", got " << actual << "\n";
    return false;
  }
  return true;
}

}  // namespace

int main() {
  duckdb::DuckDB db(nullptr);
  duckdb::Connection con(db);
  bool ok = Check(con, "SELECT hello()", "hello from an extension");
  ok = Check(con,
             "SELECT loaded::VARCHAR || ' ' || install_mode || ' ' || extension_version "
             "FROM duckdb_extensions() WHERE extension_name = 'hello'",
             "true STATICALLY_LINKED 1.2.3") &&
       ok;
  return ok ? 0 : 1;
}
