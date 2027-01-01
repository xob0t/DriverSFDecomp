#include "fx/VehicleFXConfig.h"
#include "lua/LuaRaceAtlasModules.h"

// FUNCTION: DRIVER 0x0067ECE0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionImpulseFragmentSmall(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionImpulseFragmentSmall);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionImpulseFragmentSmall = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067ED40 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionImpulseFragmentMedium(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionImpulseFragmentMedium);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionImpulseFragmentMedium = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EDA0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionFragEmitConstant(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionFragEmitConstant);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionFragEmitConstant = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EE00 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionFragEmitLinear(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionFragEmitLinear);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionFragEmitLinear = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EE60 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionDustEmitConstant(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionDustEmitConstant);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionDustEmitConstant = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EEC0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_collisionDustEmitLinear(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->collisionDustEmitLinear);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->collisionDustEmitLinear = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EF20 SIZE 86
int __cdecl LuaProp_CVehicleSFX_burnoutMainTempThreshold(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->burnoutMainTempThreshold);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->burnoutMainTempThreshold = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EF80 SIZE 86
int __cdecl LuaProp_CVehicleSFX_burnoutArchTempThreshold(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->burnoutArchTempThreshold);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->burnoutArchTempThreshold = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067EFE0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_burnoutSpeedFadeMinSpeed(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->burnoutSpeedFadeMinSpeed);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->burnoutSpeedFadeMinSpeed = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067F040 SIZE 86
int __cdecl LuaProp_CVehicleSFX_burnoutSpeedFadeMaxSpeed(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->burnoutSpeedFadeMaxSpeed);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->burnoutSpeedFadeMaxSpeed = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067F0A0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_burnoutSpeedFadeMinAlpha(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->burnoutSpeedFadeMinAlpha);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->burnoutSpeedFadeMinAlpha = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067F100 SIZE 86
int __cdecl LuaProp_CVehicleSFX_landingImpactSpeedThreshold(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->landingImpactSpeedThreshold);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->landingImpactSpeedThreshold = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067F160 SIZE 86
int __cdecl LuaProp_CVehicleSFX_landingVelocityCoef(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->landingVelocityCoef);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->landingVelocityCoef = lua_tonumber(L, -2);
    return 0;
}

// FUNCTION: DRIVER 0x0067F1C0 SIZE 86
int __cdecl LuaProp_CVehicleSFX_landingTimeout(lua_State *L) {
    VehicleFXConfig *config = VehicleFXConfig_GetSingleton();
    if (lua_toboolean(L, -1)) {
        lua_pushnumber(L, config->landingTimeout);
        return 1;
    }
    if (lua_isnumber(L, -2))
        config->landingTimeout = lua_tonumber(L, -2);
    return 0;
}
