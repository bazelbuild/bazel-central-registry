#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>

int lua_headers_version(void) {
  return LUA_VERSION_NUM;
}
