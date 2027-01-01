#include "minimap/PipCivilianTraffic.h"

struct lua_State;
extern "C" {
    int __cdecl lua_tointeger(lua_State *L, int index);
    int __cdecl lua_isnumber(lua_State *L, int index);
    void __cdecl lua_pushboolean(lua_State *L, int value);
    int __cdecl luaL_checkinteger(lua_State *L, int index);
}

// FUNCTION: DRIVER 0x0064D8C0 SIZE 33
int __cdecl LuaWrap_civilianTraffic_DeharcodeSimulationArea(lua_State *L) {
    Engine::Get()->m_trafficManager->DeharcodeSimulationArea();
    return 0;
}

// FUNCTION: DRIVER 0x0064D8F0 SIZE 33
int __cdecl LuaWrap_civilianTraffic_ResetTrafficSystem(lua_State *L) {
    Engine::Get()->m_trafficManager->ResetTrafficSystem();
    return 0;
}

// FUNCTION: DRIVER 0x0064D920 SIZE 75
int __cdecl LuaWrap_civilianTraffic_SetVehicleModelOverride(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        CivilianTrafficManager *traffic = Engine::Get()->m_trafficManager;
        traffic->m_vehicleModelOverride = lua_tointeger(L, 1);
        traffic->ResetTrafficSystem();
    }
    return 0;
}

// FUNCTION: DRIVER 0x0064D970 SIZE 43
int __cdecl LuaWrap_civilianTraffic_ResetVehicleModelOverride(lua_State *L) {
    CivilianTrafficManager *traffic = Engine::Get()->m_trafficManager;
    traffic->m_vehicleModelOverride = -1;
    traffic->ResetTrafficSystem();
    return 0;
}

// FUNCTION: DRIVER 0x0064D9A0 SIZE 53
int __cdecl LuaWrap_civilianTraffic_RoadUpdateInProgress(lua_State *L) {
    lua_pushboolean(L, Engine::Get()->m_trafficManager->RoadUpdateInProgress());
    return 1;
}

// FUNCTION: DRIVER 0x0066E610 SIZE 57
int __cdecl LuaWrap_TrafficSpooler_AllTrafficVehiclesLoaded(lua_State *L) {
    lua_pushboolean(L, Engine::Get()->m_trafficSpooler->AllTrafficVehiclesLoaded() != 0);
    return 1;
}

// FUNCTION: DRIVER 0x0066E720 SIZE 53
int __cdecl LuaWrap_TrafficSpooler_SetAsPlayerVehicle(lua_State *L) {
    int modelId = luaL_checkinteger(L, 1);
    Engine::Get()->m_trafficSpooler->SetAsPlayerVehicle(modelId);
    return 0;
}
