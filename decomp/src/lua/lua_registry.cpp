#include "lua/LuaHost.h"
#include "lua/LuaCallbacks.h"
#include "lua/LuaEnumTable.h"

extern "C" {
    void __cdecl luaL_unref(lua_State *, int, int);
    void __cdecl lua_pushinteger(lua_State *, int);
    int __cdecl lua_getmetatable(lua_State *, int);
    int __cdecl lua_rawequal(lua_State *, int, int);
    void __cdecl lua_createtable(lua_State *, int, int);
    void __cdecl lua_settable(lua_State *, int);
    void __cdecl lua_rawgeti(lua_State *, int, int);
    void __cdecl lua_rawget(lua_State *, int);
}

int32_t __cdecl Lua_PCall(lua_State *, int, int, int);
void __cdecl Lua_ReportFormattedError(lua_State *, const char *, ...);

// FUNCTION: DRIVER 0x0064B310
int __cdecl LuaCallback_CreateRef(lua_State *L, int32_t index) {
    if (lua_type(L, index) == LUA_TFUNCTION) {
        lua_pushvalue(L, index);
        return luaL_ref(L, LUA_REGISTRYINDEX);
    }
    return -1;
}

// FUNCTION: DRIVER 0x0064B350
void __cdecl LuaCallback_InvokeVoid(lua_State *L, int32_t ref) {
    if (ref != -1) {
        lua_pushinteger(L, ref);
        lua_gettable(L, LUA_REGISTRYINDEX);
        if (lua_type(L, -1) == LUA_TFUNCTION)
            Lua_PCall(L, 0, 0, 1);
    }
}

// FUNCTION: DRIVER 0x0064B3A0
void __cdecl LuaCallback_InvokeInt(lua_State *L, int32_t ref, uint32_t arg) {
    if (ref != -1) {
        lua_pushinteger(L, ref);
        lua_gettable(L, LUA_REGISTRYINDEX);
        if (lua_type(L, -1) == LUA_TFUNCTION) {
            lua_pushinteger(L, arg);
            Lua_PCall(L, 1, 0, 1);
        }
    }
}

// FUNCTION: DRIVER 0x0064B3F0
void __cdecl LuaCallback_ReleaseRef(lua_State *L, int32_t ref) {
    if (ref != -1) luaL_unref(L, LUA_REGISTRYINDEX, ref);
}

// FUNCTION: DRIVER 0x0064FA80
int32_t __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int32_t idx) {
    int32_t result = 1;
    void *ud = lua_touserdata(L, idx);
    int32_t hasMeta = lua_getmetatable(L, idx);
    lua_getfield(L, LUA_REGISTRYINDEX, "gameVehicleResourcesMetatable");
    if (!ud || !hasMeta || !lua_rawequal(L, -1, -2))
        result = 0;
    if (hasMeta)
        lua_settop(L, -3);
    else
        lua_settop(L, -2);
    return result;
}

// FUNCTION: DRIVER 0x0063ED00
int LuaEnumTable::StringToInt(lua_State *L, const char *name) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, m_forwardRef);
    lua_pushstring(L, name);
    lua_rawget(L, -2);
    if (lua_type(L, -1) != LUA_TNUMBER)
        Lua_ReportFormattedError(L, "ERROR: Found non-integer value when looking up '%s'", name);
    lua_remove(L, -2);
    int result = lua_tointeger(L, -1);
    lua_settop(L, -2);
    return result;
}

// FUNCTION: DRIVER 0x0063ED70
const char *LuaEnumTable::IntToString(lua_State *L, int value) {
    lua_rawgeti(L, LUA_REGISTRYINDEX, m_reverseRef);
    lua_pushinteger(L, value);
    lua_rawget(L, -2);
    if (lua_type(L, -1) != LUA_TSTRING)
        Lua_ReportFormattedError(L, "ERROR: Found non-string value when reverse-looking up '%i'", value);
    lua_remove(L, -2);
    return lua_tolstring(L, -1, 0);
}

// FUNCTION: DRIVER 0x0063EDE0
void LuaEnumTable::BuildDirection(lua_State *L, const LuaEnumEntry *entries, bool reverse) {
    lua_createtable(L, 0, 0);
    if (reverse) {
        m_reverseRef = luaL_ref(L, LUA_REGISTRYINDEX);
        lua_rawgeti(L, LUA_REGISTRYINDEX, m_reverseRef);
    } else {
        m_forwardRef = luaL_ref(L, LUA_REGISTRYINDEX);
        lua_rawgeti(L, LUA_REGISTRYINDEX, m_forwardRef);
    }
    while (entries->name) {
        if (reverse) {
            lua_pushinteger(L, entries->value);
            lua_pushstring(L, entries->name);
        } else {
            lua_pushstring(L, entries->name);
            lua_pushinteger(L, entries->value);
        }
        lua_settable(L, -3);
        ++entries;
    }
    lua_settop(L, -2);
}

// FUNCTION: DRIVER 0x0063EF20
void LuaEnumTable::Register(lua_State *L, const LuaEnumEntry *entries) {
    BuildDirection(L, entries, true);
    BuildDirection(L, entries, false);
}

extern const LuaEnumEntry g_MarkerEventEnumEntries[7] = {
    {"onEnter_Driving", 0},
    {"onExit_Driving", 1},
    {"onEnter_Missile", 2},
    {"onExit_Missile", 3},
    {"onEnter_HigherZap", 4},
    {"onExit_HigherZap", 5},
    {0, 0}
};

extern const LuaEnumEntry g_MarkerRadiusEnumEntries[9] = {
    {"radius", 0},
    {"heading", 1},
    {"colour", 2},
    {"position", 3},
    {"visible", 4},
    {"flash", 5},
    {"scale", 6},
    {"offset", 7},
    {0, 0}
};

extern const LuaEnumEntry g_MarkerAnimTypeEnumEntries[13] = {
    {"None", 0},
    {"Fade", 1},
    {"Scale", 2},
    {"ScaleHeight", 3},
    {"FadeAndScale", 4},
    {"Flash", 5},
    {"Pulse", 6},
    {"FlashAndPulse", 7},
    {"BigScaleDown", 8},
    {"WaveScale", 9},
    {"Invulnerable", 10},
    {"OwnerTransferred", 11},
    {0, 0}
};

extern const LuaEnumEntry g_MarkerIconEnumEntries[9] = {
    {"Destination", 0},
    {"Objective", 1},
    {"Opponent", 2},
    {"Standard", 3},
    {"Friendly", 4},
    {"MultiplayerObjective", 5},
    {"Evade", 6},
    {"Racer", 7},
    {0, 0}
};

extern const LuaEnumEntry g_MarkerTypeEnumEntries[7] = {
    {"Minimap", 0},
    {"World", 1},
    {"Target", 2},
    {"Shift", 3},
    {"Checkpoint", 4},
    {"Willpower", 4},
    {0, 0}
};

extern const LuaEnumEntry g_LuaReflEnum_SpoolPackage[15] = {
    {"vehicle", 0},
    {"skies", 1},
    {"challenges", 2},
    {"city_locking", 3},
    {"generic", 4},
    {"commentary", 5},
    {"cutscene", 6},
    {"ambient_audio", 7},
    {"localisation", 8},
    {"gui", 9},
    {"billboard", 10},
    {"eboard", 11},
    {"megamesh", 12},
    {"menusmaster", 13},
    {0, 0}
};

extern const LuaEnumEntry g_LuaReflEnum_RoadDirection[3] = {
    {"with", 0},
    {"against", 1},
    {0, 0}
};

extern const LuaEnumEntry g_LuaReflEnum_RoadExtremity[3] = {
    {"Start", 0},
    {"End", 1},
    {0, 0}
};

extern const LuaEnumEntry g_LuaReflEnum_ProfileUnits[4] = {
    {"speed", 5},
    {"stunt", 3},
    {"control", 4},
    {0, 0}
};

extern const LuaEnumEntry g_FelonyModeLuaEnums[3] = {
    {"Freedrive", 0},
    {"Mission", 1},
    {0, 0}
};
