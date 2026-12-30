#ifndef DSF_DECOMP_REFLECTED_LUA_ENTRY_H
#define DSF_DECOMP_REFLECTED_LUA_ENTRY_H

#include <stddef.h>

struct lua_State;

typedef int (__cdecl *lua_CFunction)(lua_State *L);

struct ReflectedLuaEntry {
    const char         *name;
    lua_CFunction       func;
    const char * const *upvalueKeys;
    const char         *docstring;
};

typedef char dsf_lua_entry_size_check[sizeof(ReflectedLuaEntry) == 16 ? 1 : -1];
typedef char dsf_lua_entry_func_check[offsetof(ReflectedLuaEntry, func) == 4 ? 1 : -1];
typedef char dsf_lua_entry_keys_check[offsetof(ReflectedLuaEntry, upvalueKeys) == 8 ? 1 : -1];
typedef char dsf_lua_entry_doc_check[offsetof(ReflectedLuaEntry, docstring) == 12 ? 1 : -1];

// Shared terminator for modules with an empty property table (0x00DF3DA4).
extern const ReflectedLuaEntry g_LuaReflection_EmptyPropertyTable[1];

#endif
