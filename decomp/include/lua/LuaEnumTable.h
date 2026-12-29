#ifndef DSF_DECOMP_LUA_ENUM_TABLE_H
#define DSF_DECOMP_LUA_ENUM_TABLE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct lua_State;

// The two entry tags occur in different VC9 array and Register symbols.
struct LuaEnumEntry {
    const char *name;
    int32_t     value;
};

struct ReflectedLuaEnumEntry {
    const char *name;
    int32_t     value;
};

class LuaEnumTable {
public:
    int32_t m_forwardRef;
    int32_t m_reverseRef;

    void Register(lua_State *L, const LuaEnumEntry *entries);
    void Register(lua_State *L, const ReflectedLuaEnumEntry *entries);
    int32_t StringToInt(lua_State *L, const char *name);
    const char *IntToString(lua_State *L, int32_t value);
};

typedef char dsf_lua_enum_entry_size[sizeof(LuaEnumEntry) == 8 ? 1 : -1];
typedef char dsf_lua_enum_entry_value[offsetof(LuaEnumEntry, value) == 4 ? 1 : -1];
typedef char dsf_reflected_enum_entry_size[sizeof(ReflectedLuaEnumEntry) == 8 ? 1 : -1];
typedef char dsf_reflected_enum_entry_value[offsetof(ReflectedLuaEnumEntry, value) == 4 ? 1 : -1];
typedef char dsf_lua_enum_table_size[sizeof(LuaEnumTable) == 8 ? 1 : -1];
typedef char dsf_lua_enum_table_reverse[offsetof(LuaEnumTable, m_reverseRef) == 4 ? 1 : -1];

#endif
