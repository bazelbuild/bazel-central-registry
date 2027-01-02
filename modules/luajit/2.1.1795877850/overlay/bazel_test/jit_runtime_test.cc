#include <cstdio>
#include <cstdlib>
#include <memory>
#include <string>

#include <lua.hpp>

#include "rules_cc/cc/runfiles/runfiles.h"

extern "C" int lua_headers_version();

using rules_cc::cc::runfiles::Runfiles;

int main(int argc, char **argv) {
  std::string error;
  std::unique_ptr<Runfiles> runfiles(Runfiles::CreateForTest(&error));
  if (!runfiles) {
    std::fprintf(stderr, "%s\n", error.c_str());
    return EXIT_FAILURE;
  }

  std::unique_ptr<lua_State, decltype(&lua_close)> lua(luaL_newstate(), lua_close);
  if (!lua || lua_headers_version() != LUA_VERSION_NUM) {
    return EXIT_FAILURE;
  }
  luaL_openlibs(lua.get());
  // Resolve each file independently: a manifest can map the generated
  // vmdef.lua and the source bc.lua to different directories.
  lua_getglobal(lua.get(), "package");
  lua_getfield(lua.get(), -1, "preload");
  const struct {
    const char *name;
    std::string suffix;
  } modules[] = {
      {"jit.bc", "/jit/bc.lua"},
      {"jit.vmdef", "/jit/vmdef.lua"},
  };
  for (const auto &module : modules) {
    std::string path;
    for (int i = 1; i < argc; ++i) {
      const std::string entry(argv[i]);
      if (entry.size() >= module.suffix.size() &&
          entry.compare(entry.size() - module.suffix.size(), module.suffix.size(),
                        module.suffix) == 0) {
        path = runfiles->Rlocation(entry);
        break;
      }
    }
    if (path.empty()) {
      std::fprintf(stderr, "%s not found among the packaged runfiles\n",
                   module.name);
      return EXIT_FAILURE;
    }
    if (luaL_loadfile(lua.get(), path.c_str()) != 0) {
      std::fprintf(stderr, "%s\n", lua_tostring(lua.get(), -1));
      return EXIT_FAILURE;
    }
    lua_setfield(lua.get(), -2, module.name);
  }
  lua_pop(lua.get(), 2);
  if (luaL_dostring(lua.get(),
                   "assert(type(require('jit.bc')) == 'table'); "
                   "assert(type(require('jit.vmdef').bcnames) == 'string')") != 0) {
    std::fprintf(stderr, "%s\n", lua_tostring(lua.get(), -1));
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
