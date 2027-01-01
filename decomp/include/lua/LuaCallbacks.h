#ifndef DSF_LUA_CALLBACKS_H
#define DSF_LUA_CALLBACKS_H

#include "common/dsf_integer_types.h"

struct lua_State;

int32_t __cdecl LuaCallback_CreateRef(lua_State *L, int32_t index);
void __cdecl LuaCallback_InvokeVoid(lua_State *L, int32_t ref);
void __cdecl LuaCallback_InvokeInt(lua_State *L, int32_t ref, uint32_t arg);
void __cdecl LuaCallback_ReleaseRef(lua_State *L, int32_t ref);

#endif
