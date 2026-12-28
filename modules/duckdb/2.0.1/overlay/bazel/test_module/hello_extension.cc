// A small extension, built from source by duckdb_static_extension: one scalar function.
#include "duckdb.hpp"
#include "duckdb/main/extension/extension_loader.hpp"

namespace {

void Hello(duckdb::DataChunk &args, duckdb::ExpressionState &state, duckdb::Vector &result) {
  result.Reference(duckdb::Value("hello from an extension"), duckdb::count_t(args.size()));
}

}  // namespace

extern "C" {

DUCKDB_CPP_EXTENSION_ENTRY(hello, loader) {
  loader.RegisterFunction(duckdb::ScalarFunction("hello", {}, duckdb::LogicalType::VARCHAR, Hello));
}
}
