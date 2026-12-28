#ifndef DSF_RE_LUA_REFLECTION_H
#define DSF_RE_LUA_REFLECTION_H

/*
 * Lua 5.1.2 C-API and Reflections 16-byte reflected module registration layouts
 * verified statically in Driver.exe (PC 1.04).
 *
 * Audit A2-001 / A2-003 correction (verified directly against 0x0063EB80):
 *   - Table iteration terminates when `func == 0` (+0x04), NOT `name == 0`.
 *   - Offset +0x08 (`upvalue_keys`) is a NULL-terminated `const char * const *`
 *     array in `.rdata` of string keys pushed via `lua_pushstring` as upvalues
 *     before `lua_pushcclosure(L, func, nup)` (NOT a setter function pointer).
 *     Property getters and setters live in separate 16-byte tables.
 */

#include "dsf_types.h"

#define DSF_VA_G_LUA_STATE        0x0122B498u
#define DSF_VA_LUAL_REGISTER      0x00602C60u
#define DSF_VA_LUAI_OPENLIB       0x00601780u
#define DSF_VA_LUA_PUSHCCLOSURE   0x00601540u
#define DSF_VA_LUA_SETFIELD       0x005EF6D0u
#define DSF_VA_OPEN_SCRIPT_LOADER 0x0065A810u
#define DSF_VA_LUA_MASTER_INIT    0x005E4C70u
#define DSF_VA_REFLECTED_REG_CORE 0x0063EB80u
#define DSF_VA_CALL_LUA_FUNCTION  0x005E47A0u

/* Standard Lua 5.1 luaL_Reg (8 bytes) */
typedef struct dsf_luaL_Reg {
    ptr32_t name; /* const char* (NULL terminates table) */
    ptr32_t func; /* int (__cdecl *)(lua_State*) */
} dsf_luaL_Reg;

/* Reflections 16-byte reflected binding entry (16 bytes, terminated by func == 0) */
typedef struct dsf_ReflectedLuaEntry {
    ptr32_t name;         /* +0x00 const char* identifier */
    ptr32_t func;         /* +0x04 lua_CFunction (0 terminates table; 0x006754A0 = PropertyNeverCalled stub) */
    ptr32_t upvalue_keys; /* +0x08 const char * const * (NULL-terminated upvalue string keys in .rdata, or NULL) */
    ptr32_t docstring;    /* +0x0C const char* embedded developer help string (or NULL) */
} dsf_ReflectedLuaEntry;

DSF_STATIC_ASSERT(sizeof(dsf_luaL_Reg) == 8, "dsf_luaL_Reg must be 8 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_ReflectedLuaEntry) == 16, "dsf_ReflectedLuaEntry must be 16 bytes");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, func) == 0x04, "func offset");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, upvalue_keys) == 0x08, "upvalue_keys offset");
DSF_STATIC_ASSERT(offsetof(dsf_ReflectedLuaEntry, docstring) == 0x0C, "docstring offset");

#endif /* DSF_RE_LUA_REFLECTION_H */
