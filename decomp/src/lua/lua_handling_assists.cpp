#include "lua/LuaHost.h"

float g_HandlingAssist_antirollTorqueFactor = 5000.0f; // 0x00F0BF88
float g_HandlingAssist_antirollTimeFactor = 1.0f; // 0x00F0BF8C
float g_HandlingAssist_asissImpulseFactor = 500.0f; // 0x00F0BF90
float g_HandlingAssist_antiClippingMinSpeed = 20.0f; // 0x00F0BF94
float g_HandlingAssist_antiClippingLookaheadFactor = 0.5f; // 0x00F0BF98
float g_HandlingAssist_antiClippingGeneralFactor = 1.0f; // 0x00F0BF9C
float g_HandlingAssist_antiClippingImpulseFactor = 500.0f; // 0x00F0BFA0
float g_HandlingAssist_antiClippingTorqueFactor = 100.0f; // 0x00F0BFA4
float g_HandlingAssist_obstacleAvoidMinSpeed = 20.0f; // 0x00F0BFA8
float g_HandlingAssist_obstacleAvoidLookaheadFactor = 0.25f; // 0x00F0BFAC
float g_HandlingAssist_obstacleAvoidGeneralFactor = 1.0f; // 0x00F0BFB0
float g_HandlingAssist_obstacleAvoidImpulseFactor = 750.0f; // 0x00F0BFB4
float g_HandlingAssist_obstacleAvoidTorqueFactor = 100.0f; // 0x00F0BFB8

// FUNCTION: DRIVER 0x0062C350 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antirollTorqueFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antirollTorqueFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C370
int __cdecl LuaWrap_handlingAssists_set_antirollTorqueFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antirollTorqueFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C3A0 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antirollTimeFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antirollTimeFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C3C0
int __cdecl LuaWrap_handlingAssists_set_antirollTimeFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antirollTimeFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C3F0 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_asissImpulseFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_asissImpulseFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C410
int __cdecl LuaWrap_handlingAssists_set_asissImpulseFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_asissImpulseFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C440 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antiClippingMinSpeed(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antiClippingMinSpeed);
    return 1;
}

// FUNCTION: DRIVER 0x0062C460
int __cdecl LuaWrap_handlingAssists_set_antiClippingMinSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antiClippingMinSpeed = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C490 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antiClippingLookaheadFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antiClippingLookaheadFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C4B0
int __cdecl LuaWrap_handlingAssists_set_antiClippingLookaheadFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antiClippingLookaheadFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C4E0 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antiClippingGeneralFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antiClippingGeneralFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C500
int __cdecl LuaWrap_handlingAssists_set_antiClippingGeneralFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antiClippingGeneralFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C530 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antiClippingImpulseFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antiClippingImpulseFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C550
int __cdecl LuaWrap_handlingAssists_set_antiClippingImpulseFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antiClippingImpulseFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C580 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_antiClippingTorqueFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_antiClippingTorqueFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C5A0
int __cdecl LuaWrap_handlingAssists_set_antiClippingTorqueFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_antiClippingTorqueFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C5D0 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_obstacleAvoidMinSpeed(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_obstacleAvoidMinSpeed);
    return 1;
}

// FUNCTION: DRIVER 0x0062C5F0
int __cdecl LuaWrap_handlingAssists_set_obstacleAvoidMinSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_obstacleAvoidMinSpeed = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C620 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_obstacleAvoidLookaheadFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_obstacleAvoidLookaheadFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C640
int __cdecl LuaWrap_handlingAssists_set_obstacleAvoidLookaheadFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_obstacleAvoidLookaheadFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C670 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_obstacleAvoidGeneralFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_obstacleAvoidGeneralFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C690
int __cdecl LuaWrap_handlingAssists_set_obstacleAvoidGeneralFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_obstacleAvoidGeneralFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C6C0 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_obstacleAvoidImpulseFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_obstacleAvoidImpulseFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C6E0
int __cdecl LuaWrap_handlingAssists_set_obstacleAvoidImpulseFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_obstacleAvoidImpulseFactor = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062C710 SIZE 29
int __cdecl LuaWrap_handlingAssists_get_obstacleAvoidTorqueFactor(lua_State *L) {
    lua_pushnumber(L, g_HandlingAssist_obstacleAvoidTorqueFactor);
    return 1;
}

// FUNCTION: DRIVER 0x0062C730
int __cdecl LuaWrap_handlingAssists_set_obstacleAvoidTorqueFactor(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        g_HandlingAssist_obstacleAvoidTorqueFactor = lua_tonumber(L, 1);
    }
    return 0;
}
