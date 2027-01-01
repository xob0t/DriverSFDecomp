#include "scoring/PlayerGamePlay.h"
#include "vehicle/VehicleWatchSettings.h"

struct lua_State;
extern "C" {
    int __cdecl lua_tointeger(lua_State *L, int index);
    int __cdecl lua_toboolean(lua_State *L, int index);
    int __cdecl lua_isnumber(lua_State *L, int index);
    float __cdecl lua_tonumber(lua_State *L, int index);
    void __cdecl lua_pushinteger(lua_State *L, int value);
    void __cdecl lua_pushboolean(lua_State *L, int value);
}

static inline ServiceProxy<PlayerGamePlay> GetPlayerGamePlayProxy() {
    return ServiceProxy<PlayerGamePlay>(GetEngine()->m_playerGamePlayManager);
}

static inline ServiceProxy<InterestingVehicleManager> GetInterestingVehiclesProxy() {
    const volatile Engine *engine = GetEngine();
    return ServiceProxy<InterestingVehicleManager>(engine->m_interestingVehicleManager);
}

// FUNCTION: DRIVER 0x00618A50 SIZE 74
int __cdecl LuaWrap_PlayerGamePlay_getPlayerSNV(lua_State *L) {
    uint8_t id = static_cast<uint8_t>(lua_tointeger(L, 1));
    lua_pushinteger(L, GetPlayerGamePlayProxy()->GetPlayerSNV(id));
    return 1;
}

// FUNCTION: DRIVER 0x00618B00 SIZE 75
int __cdecl LuaWrap_PlayerGamePlay_getPlayerTeam(lua_State *L) {
    uint8_t id = static_cast<uint8_t>(lua_tointeger(L, 1));
    lua_pushinteger(L, GetPlayerGamePlayProxy()->GetPlayerTeam(id) + 1);
    return 1;
}

// FUNCTION: DRIVER 0x00618B80 SIZE 77
int __cdecl LuaWrap_PlayerGamePlay_isPlayerRequestingTeamSwitch(lua_State *L) {
    uint8_t id = static_cast<uint8_t>(lua_tointeger(L, 1));
    lua_pushboolean(L, GetPlayerGamePlayProxy()->IsPlayerRequestingTeamSwitch(id));
    return 1;
}

// FUNCTION: DRIVER 0x0063F650 SIZE 53
int __cdecl LuaWrap_ActiveVehicles_setUnlockedSlots(lua_State *L) {
    int value = lua_tointeger(L, 1);
    GetEngine()->m_activeVehiclesManager->unlocked_slots = value;
    return 0;
}

// FUNCTION: DRIVER 0x0063F6E0 SIZE 61
int __cdecl LuaWrap_ActiveVehicles_enableSystem(lua_State *L) {
    bool enabled = lua_toboolean(L, 1) != 0;
    GetEngine()->m_activeVehiclesManager->system_disabled = !enabled;
    return 0;
}

// FUNCTION: DRIVER 0x0063F850 SIZE 51
int __cdecl LuaWrap_ActiveVehicles_getActiveVehicleSlot(lua_State *L) {
    lua_pushinteger(L, GetActiveVehiclesProxy(GetEngine())->active_slot_index);
    return 1;
}

// FUNCTION: DRIVER 0x0067CE50 SIZE 53
int __cdecl LuaWrap_InterestingVehicleManager_IsEnabled(lua_State *L) {
    lua_pushboolean(L, GetInterestingVehiclesProxy()->IsEnabled());
    return 1;
}

// FUNCTION: DRIVER 0x0067CEC0 SIZE 70
int __cdecl LuaWrap_InterestingVehicleManager_SetDesiredSlotCount(lua_State *L) {
    if (lua_isnumber(L, -1)) {
        int value = lua_tointeger(L, -1);
        GetInterestingVehiclesProxy()->SetSlotCount(value);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0067CF10 SIZE 50
int __cdecl LuaWrap_InterestingVehicleManager_GetDesiredSlotCount(lua_State *L) {
    lua_pushinteger(L, GetInterestingVehiclesProxy()->GetDesiredSlotCount());
    return 1;
}

// FUNCTION: DRIVER 0x0067CF50 SIZE 81
int __cdecl LuaWrap_InterestingVehicleManager_SetMinSpawnDistance(lua_State *L) {
    if (lua_isnumber(L, -1)) {
        float value = lua_tonumber(L, -1);
        GetInterestingVehiclesProxy()->SetMinDistance(value);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0067CFB0 SIZE 81
int __cdecl LuaWrap_InterestingVehicleManager_SetMaxSpawnDistance(lua_State *L) {
    if (lua_isnumber(L, -1)) {
        float value = lua_tonumber(L, -1);
        GetInterestingVehiclesProxy()->SetMaxDistance(value);
    }
    return 0;
}
