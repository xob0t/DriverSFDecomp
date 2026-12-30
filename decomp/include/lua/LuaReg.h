#ifndef DSF_LUA_REG_H
#define DSF_LUA_REG_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct lua_State;
typedef int (__cdecl *lua_CFunction)(lua_State *L);

// Shared global-namespace Lua 5.1 function registration record (size 0x08).
struct luaL_Reg {
    const char   *name;
    lua_CFunction func;
};

DSF_LAYOUT_ASSERT(sizeof(luaL_Reg) == 0x08, luaL_Reg_size);
DSF_LAYOUT_ASSERT(offsetof(luaL_Reg, name) == 0x00, luaL_Reg_name);
DSF_LAYOUT_ASSERT(offsetof(luaL_Reg, func) == 0x04, luaL_Reg_func);

#endif // DSF_LUA_REG_H
