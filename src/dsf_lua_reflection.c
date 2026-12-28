#include "dsf_reconstructions.h"

/*
 * Classifies a Reflections 16-byte reflected Lua table entry directly matching
 * LuaReflection_RegisterModule (0x0063EB80) — Audit A2-001 / A2-002 / A2-003:
 *   - func == 0 (+0x04) terminates table iteration (cmp dword ptr [esi-4], 0)
 *   - func == 0x006754A0 is the compiled-out PropertyNeverCalled stub
 *   - upvalue_keys != 0 (+0x08) is a NULL-terminated const char * const * array
 *     in .rdata pushed via lua_pushstring before lua_pushcclosure(L, func, nup).
 */
dsf_ReflectedEntryKind dsf_lua_classify_reflected_entry(const dsf_ReflectedLuaEntry *entry) {
    if (!entry || entry->func == 0u) {
        return DSF_LUA_ENTRY_TERMINATOR;
    }
    if (entry->func == DSF_VA_PROPERTY_NEVER_CALLED) {
        return DSF_LUA_ENTRY_STUB;
    }
    if (entry->upvalue_keys != 0u) {
        return DSF_LUA_ENTRY_CLOSURE_WITH_UPVALUES;
    }
    return DSF_LUA_ENTRY_PLAIN_METHOD;
}

size_t dsf_lua_count_reg_table(const dsf_luaL_Reg *table, size_t max_entries) {
    if (!table) {
        return 0u;
    }
    size_t n = 0u;
    while (n < max_entries && table[n].name != 0u) {
        ++n;
    }
    return n;
}

/* 0x0063EB80 terminates on func == 0 (+0x04) */
size_t dsf_lua_count_reflected_table(const dsf_ReflectedLuaEntry *table, size_t max_entries) {
    if (!table) {
        return 0u;
    }
    size_t n = 0u;
    while (n < max_entries && table[n].func != 0u) {
        ++n;
    }
    return n;
}
