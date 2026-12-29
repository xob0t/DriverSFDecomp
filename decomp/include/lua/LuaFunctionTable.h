#ifndef DSF_DECOMP_LUA_FUNCTION_TABLE_H
#define DSF_DECOMP_LUA_FUNCTION_TABLE_H

#include "common/dsf_integer_types.h"
#include "lua/ReflectedLuaEntry.h"

// Register stores the Lua registry reference returned by luaL_ref.
class LuaFunctionTable {
public:
    int32_t m_tableRef;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
    int32_t Call(lua_State *L, const char *funcName, int32_t argCount);
};

typedef char dsf_lua_table_size_check[sizeof(LuaFunctionTable) == 4 ? 1 : -1];

#endif
