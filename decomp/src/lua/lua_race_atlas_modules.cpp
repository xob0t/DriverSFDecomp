#include "lua/LuaRaceAtlasModules.h"

// Entry pointers are cached separately from the Lua registry references
// populated by LuaFunctionTable::Register (0x0063EB80).
#define DEFINE_LUA_MODULE_TABLES(Module) \
    const ReflectedLuaEntry *Module::s_instanceMethodEntries; \
    const ReflectedLuaEntry *Module::s_instancePropertyEntries; \
    LuaFunctionTable Module::s_instanceMethods; \
    LuaFunctionTable Module::s_instanceProperties; \
    LuaFunctionTable Module::s_properties;

DEFINE_LUA_MODULE_TABLES(OnlineRaceManagerLuaModule)
DEFINE_LUA_MODULE_TABLES(RaceManagerLuaModule)
DEFINE_LUA_MODULE_TABLES(AtlasLuaModuleBase)
DEFINE_LUA_MODULE_TABLES(ProfileSettingsLuaModule)
DEFINE_LUA_MODULE_TABLES(DemoLuaModule)
DEFINE_LUA_MODULE_TABLES(InterestingVehicleManagerLuaModule)

#undef DEFINE_LUA_MODULE_TABLES

// ===========================================================================
// OnlineRaceManager Lua Wrappers & Module Register
// ===========================================================================

// FUNCTION: DRIVER 0x00675E00
int32_t __cdecl LuaWrap_OnlineRaceManager_AddPlayer(lua_State *L) {
    uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
    GetOnlineRaceManager().ptr->AddPlayer(playerId);
    return 0;
}

// FUNCTION: DRIVER 0x00675E60
int32_t __cdecl LuaWrap_OnlineRaceManager_RemovePlayer(lua_State *L) {
    uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
    GetOnlineRaceManager().ptr->RemovePlayer(playerId);
    return 0;
}

// FUNCTION: DRIVER 0x00675EC0
int32_t __cdecl LuaWrap_OnlineRaceManager_SetCurrentCheckpoint(lua_State *L) {
    uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
    uint32_t checkpoint = static_cast<uint32_t>(lua_tonumber(L, 2));
    GetOnlineRaceManager().ptr->SetCurrentCheckpoint(playerId, checkpoint);
    return 0;
}

// FUNCTION: DRIVER 0x00675F50
int32_t __cdecl LuaWrap_OnlineRaceManager_SetCurrentVehicle(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 2) != 0 && lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
        GetOnlineRaceManager().ptr->SetCurrentVehicle(playerId, veh);
    } else if (lua_isnumber(L, 1) != 0) {
        uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
        GetOnlineRaceManagerProxy().ptr->SetCurrentVehicle(playerId, 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00676040
int32_t __cdecl LuaWrap_OnlineRaceManager_SetLocalPlayer(lua_State *L) {
    uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
    bool isLocal = (lua_toboolean(L, 2) != 0);
    GetOnlineRaceManager().ptr->SetLocalPlayer(playerId, isLocal);
    return 0;
}

// FUNCTION: DRIVER 0x006760C0
int32_t __cdecl LuaWrap_OnlineRaceManager_GetPlayerRank(lua_State *L) {
    uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
    int32_t rank = GetOnlineRaceManager().ptr->GetPlayerRank(playerId);
    lua_pushinteger(L, rank);
    return 1;
}

// FUNCTION: DRIVER 0x00676200
int32_t __cdecl LuaWrap_OnlineRaceManager_PlayerCrossedFinishLine(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0) {
        uint32_t playerId = static_cast<uint32_t>(lua_tonumber(L, 1));
        uint32_t lap = static_cast<uint32_t>(lua_tonumber(L, 2));
        GetOnlineRaceManager().ptr->PlayerCrossedFinishLine(playerId, lap);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006762B0
void OnlineRaceManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("OnlineRaceManager");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
    g_OnlineRaceManager_RoadDirectionEnums.Register(L, g_LuaReflEnum_RoadDirection);
}

// ===========================================================================
// RaceManagerLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00676390
RaceManagerLuaModule::RaceManagerLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x006765B0
void RaceManagerLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x00676610
RaceManagerLuaModule *RaceManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->RaceManagerLuaModule::~RaceManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

RaceManagerLuaModule::~RaceManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00676770
int32_t __cdecl LuaWrap_RaceManager_RemoveRace(lua_State *L) {
    if (lua_isnumber(L, 1) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        GetRaceManager().ptr->RemoveRace(raceId);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00676D20
int32_t __cdecl LuaWrap_RaceManager_SetRaceProgressPerformanceBoostThreshold(lua_State *L) {
    if (lua_isnumber(L, -1) != 0 && lua_isnumber(L, 1) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->SetProgressPerformanceBoostThreshold(lua_tonumber(L, -1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00676DD0
int32_t __cdecl LuaWrap_RaceManager_SetRaceMaxSpeedReductionAfterLeading(lua_State *L) {
    if (lua_isnumber(L, -1) != 0 && lua_isnumber(L, 1) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->SetMaxSpeedReductionAfterLeading(lua_tonumber(L, -1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00676E80
int32_t __cdecl LuaWrap_RaceManager_AddRacer(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 2) != 0 && lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        if (veh.ptr != 0) {
            uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
            RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
            race.m_ptr->AddRacer(veh.ptr);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00676F40
int32_t __cdecl LuaWrap_RaceManager_RemoveRacer(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 2) != 0 && lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        if (veh.ptr != 0) {
            uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
            RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
            if (race.m_ptr != 0) {
                race.m_ptr->RemoveRacer(veh.ptr);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677000
int32_t __cdecl LuaWrap_RaceManager_SwapRacer(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 3) != 0 &&
        Lua_IsGameVehicleUserdata(L, 2) != 0 &&
        lua_isnumber(L, 1) != 0) {
        VehicleHandle oldVeh = Lua_UnwrapGameVehicle(L, 2);
        if (oldVeh.ptr != 0) {
            VehicleHandle newVeh = Lua_UnwrapGameVehicle(L, 3);
            if (newVeh.ptr != 0) {
                uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
                RaceHandle race = Engine_GetSlot(0x1AA).As<RaceManager>()->FindRaceById(raceId);
                race.m_ptr->SwapRacer(oldVeh.ptr, newVeh.ptr);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006770E0
int32_t __cdecl LuaWrap_RaceManager_FreezeRacer(lua_State *L) {
    if (lua_type(L, 3) == LUA_TBOOLEAN &&
        Lua_IsGameVehicleUserdata(L, 2) != 0 &&
        lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        if (veh.ptr != 0) {
            uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
            RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
            race->FreezeRacer(veh.ptr, lua_toboolean(L, 3) != 0);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677270
int32_t __cdecl LuaWrap_RaceManager_GetStartCheckpointIndex(lua_State *L) {
    if (lua_isnumber(L, 1) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        uint32_t idx = race.m_ptr->GetStartCheckpointIndex() + 1;
        lua_pushnumber(L, static_cast<float>(idx));
        return 1;
    }
    lua_pushnil(L);
    return 1;
}

// FUNCTION: DRIVER 0x00677330
int32_t __cdecl LuaWrap_RaceManager_GetRacerPosition(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 2) != 0 && lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        if (veh.ptr != 0) {
            uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
            RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
            lua_pushinteger(L, race->GetRacerPosition(veh.ptr));
            return 1;
        }
    }
    lua_pushnil(L);
    return 1;
}

// FUNCTION: DRIVER 0x00677410
int32_t __cdecl LuaWrap_RaceManager_SetWrongWayTimer(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->SetWrongWayTimer(lua_tonumber(L, 2));
    }
    return 0;
}

// FUNCTION: DRIVER 0x006774C0
int32_t __cdecl LuaWrap_RaceManager_SetOffRouteTimer(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->SetOffRouteTimer(lua_tonumber(L, 2));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677570
int32_t __cdecl LuaWrap_RaceManager_EnableWrongWay(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_type(L, 2) == LUA_TBOOLEAN) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->EnableWrongWay(lua_toboolean(L, 2) != 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677620
int32_t __cdecl LuaWrap_RaceManager_EnableOffRoute(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_type(L, 2) == LUA_TBOOLEAN) {
        uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
        RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
        race->EnableOffRoute(lua_toboolean(L, 2) != 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006776D0
int32_t __cdecl LuaWrap_RaceManager_RacerCrossedFinishLine(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, 2) != 0 && lua_isnumber(L, 1) != 0) {
        VehicleHandle veh = Lua_UnwrapGameVehicle(L, 2);
        if (veh.ptr != 0) {
            uint32_t raceId = static_cast<uint32_t>(lua_tonumber(L, 1));
            RaceHandle race = GetRaceManager().ptr->FindRaceById(raceId);
            race.m_ptr->RacerCrossedFinishLine(veh.ptr);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677790
void RaceManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("RaceManager");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
    g_RaceManager_RoadDirectionEnums.Register(L, g_LuaReflEnum_RoadDirection);
}

// ===========================================================================
// AtlasLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00677870
AtlasLuaModuleBase::AtlasLuaModuleBase() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x00677A90
void AtlasLuaModuleBase::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x00677AF0
AtlasLuaModuleBase *AtlasLuaModuleBase::ScalarDeletingDtor(uint8_t flags) {
    this->AtlasLuaModuleBase::~AtlasLuaModuleBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

AtlasLuaModuleBase::~AtlasLuaModuleBase() {
    GetLuaScriptBindingManager().ptr->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00677B40
int32_t __cdecl LuaWrap_Atlas_ClosestRoadIndexAndDistanceAlong(lua_State *L) {
    if (lua_isvector(L, 1) != 0) {
        LuaVec4f pos;
        Lua_ToVector(&pos, L, 1);
        float distAlong = 0.0f;
        float distAcross = 0.0f;
        RoadSampleHint hint;
        const RoadSegment *seg = g_LuaModule_Atlas_RoadNetworkPtr->FindClosestRoad(
            &pos, RoadAtlas_IsRoadAllowedForSpawn, &distAlong, &distAcross, &hint, 10.0f);
        if (seg != 0) {
            lua_pushinteger(g_lua_State, static_cast<int32_t>(seg - g_LuaModule_Atlas_RoadNetworkPtr->m_roads));
            lua_pushnumber(g_lua_State, distAlong);
            return 2;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00677C70
int32_t __cdecl LuaWrap_Atlas_RoadTransformationAtDistanceAlongAndDistanceAcross(lua_State *L) {
    if (lua_isnumber(L, 1) != 0) {
        uint32_t roadIdx = lua_tointeger(L, 1);
        if (roadIdx < g_LuaModule_Atlas_RoadNetworkPtr->m_roadCount) {
            float distAlong = 0.0f;
            float distAcross = 0.0f;
            if (lua_isnumber(L, 2) != 0) {
                distAlong = lua_tonumber(L, 2);
            }
            if (lua_isnumber(L, 3) != 0) {
                distAcross = lua_tonumber(L, 3);
            }
            RoadSegment *seg = &g_LuaModule_Atlas_RoadNetworkPtr->m_roads[roadIdx];
            RoadSampleHint hint;
            Mat44f mat = seg->GetTransformAtDistanceAndLateral(distAlong, distAcross, &hint);
            Lua_PushMatrix(L, mat);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00678360
int32_t __cdecl LuaWrap_Atlas_RoadPositionAtDistanceAlong(lua_State *L) {
    if (lua_isnumber(L, 1) != 0) {
        uint32_t roadIdx = lua_tointeger(L, 1);
        if (roadIdx < g_LuaModule_Atlas_RoadNetworkPtr->m_roadCount) {
            float distAlong = 0.0f;
            if (lua_isnumber(L, 2) != 0) {
                distAlong = lua_tonumber(L, 2);
            }
            RoadSegment *seg = &g_LuaModule_Atlas_RoadNetworkPtr->m_roads[roadIdx];
            RoadSampleHint hint;
            Mat44f mat = seg->GetFrameAtDistance(distAlong, &hint);
            Lua_PushVector(L, mat.row3);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006784C0
void AtlasLuaModuleBaseBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("Atlas");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
    g_Atlas_RoadExtremityEnums.Register(L, g_LuaReflEnum_RoadExtremity);
    g_Atlas_RoadDirectionEnums.Register(L, g_LuaReflEnum_RoadDirection);
    g_LuaModule_Atlas_RoadNetworkPtr = g_TrafficSettingsTable;
}

// FUNCTION: DRIVER 0x00678590
AtlasLuaModule *AtlasLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->AtlasLuaModule::~AtlasLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

AtlasLuaModule::~AtlasLuaModule() {
    g_LuaModule_Atlas_RoadNetworkPtr = 0;
}

// ===========================================================================
// ProfileSettingsLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00678610
ProfileSettingsLuaModule::ProfileSettingsLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x00678830
void ProfileSettingsLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x00678890
ProfileSettingsLuaModule *ProfileSettingsLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->ProfileSettingsLuaModule::~ProfileSettingsLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

ProfileSettingsLuaModule::~ProfileSettingsLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00678D40 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetVehicleUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestVehicleFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00678E00 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetVehicleOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestVehicleFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x00678EA0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetVehicleNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestVehicleFlag(id, 2));
    return 1;
}

// FUNCTION: DRIVER 0x00678F30 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetGarageUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestGarageFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00678FE0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetGarageOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestGarageFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x00679030 SIZE 61
int __cdecl LuaWrap_ProfileSettings_SetGarageOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetGarageFlag(id, 1, true);
    return 0;
}

// FUNCTION: DRIVER 0x006790C0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetGarageNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestGarageFlag(id, 2));
    return 1;
}

// FUNCTION: DRIVER 0x00679110 SIZE 61
int __cdecl LuaWrap_ProfileSettings_ClearGarageNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetGarageFlag(id, 2, false);
    return 0;
}

// FUNCTION: DRIVER 0x006793A0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetMissionUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestMissionFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00679450 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetMissionOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestMissionFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x006794A0 SIZE 61
int __cdecl LuaWrap_ProfileSettings_SetMissionOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetMissionFlag(id, 1, true);
    return 0;
}

// FUNCTION: DRIVER 0x006794E0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetMissionAttempted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestMissionFlag(id, 2));
    return 1;
}

// FUNCTION: DRIVER 0x00679530 SIZE 61
int __cdecl LuaWrap_ProfileSettings_SetMissionAttempted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetMissionFlag(id, 2, true);
    return 0;
}

// FUNCTION: DRIVER 0x00679570 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetMissionCompleted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestMissionFlag(id, 3));
    return 1;
}

// FUNCTION: DRIVER 0x00679640 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetMissionNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestMissionFlag(id, 4));
    return 1;
}

// FUNCTION: DRIVER 0x00679690 SIZE 61
int __cdecl LuaWrap_ProfileSettings_ClearMissionNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetMissionFlag(id, 4, false);
    return 0;
}

// FUNCTION: DRIVER 0x006796D0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetDareUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestDareFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00679780 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetDareCompleted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestDareFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x00679880 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetDareNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestDareFlag(id, 2));
    return 1;
}

// FUNCTION: DRIVER 0x006798D0 SIZE 61
int __cdecl LuaWrap_ProfileSettings_ClearDareNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetDareFlag(id, 2, false);
    return 0;
}

// FUNCTION: DRIVER 0x00679910 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetChallengeUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestChallengeFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00679A50 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetChallengeOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestChallengeFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x00679AF0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetChallengeAttempted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestChallengeFlag(id, 2));
    return 1;
}

// FUNCTION: DRIVER 0x00679BD0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetChallengeCompleted(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestChallengeFlag(id, 3));
    return 1;
}

// FUNCTION: DRIVER 0x00679CC0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetChallengeNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestChallengeFlag(id, 4));
    return 1;
}

// FUNCTION: DRIVER 0x00679D10 SIZE 61
int __cdecl LuaWrap_ProfileSettings_ClearChallengeNew(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetChallengeFlag(id, 4, false);
    return 0;
}

// FUNCTION: DRIVER 0x00679D50 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetCollectableUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestCollectableFlag(id, 0));
    return 1;
}

// FUNCTION: DRIVER 0x00679DA0 SIZE 61
int __cdecl LuaWrap_ProfileSettings_SetCollectableUnlocked(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    pm->m_progression.SetCollectableFlag(id, 0, true);
    return 0;
}

// FUNCTION: DRIVER 0x00679DE0 SIZE 77
int __cdecl LuaWrap_ProfileSettings_GetCollectableOwned(lua_State *L) {
    ProfileManager *pm = GetProfileManager().ptr;
    int id = luaL_checkinteger(L, 1);
    lua_pushboolean(L, pm->m_progression.TestCollectableFlag(id, 1));
    return 1;
}

// FUNCTION: DRIVER 0x00679F20
int32_t __cdecl LuaWrap_ProfileSettings_ClearProgression(lua_State *L) {
    (void)L;
    GetProfileManager().ptr->m_progression = ProfileProgression();
    return 0;
}

// FUNCTION: DRIVER 0x00679F70
int32_t __cdecl LuaWrap_ProfileSettings_ClearStatistics(lua_State *L) {
    (void)L;
    GetProfileManager().ptr->m_statistics = ProfileStatisticsData();
    return 0;
}

// FUNCTION: DRIVER 0x00679FC0 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetDistanceTravelled(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.distanceTravelledSP);
    return 1;
}

// FUNCTION: DRIVER 0x0067A040 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetTotalNumDrifts(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.totalNumDrifts));
    return 1;
}

// FUNCTION: DRIVER 0x0067A080 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetTotalNumDrifts(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.totalNumDrifts = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A0C0 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetTotalDriftDistance(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.totalDriftDistance);
    return 1;
}

// FUNCTION: DRIVER 0x0067A140 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetLongestSingleDriftDistance(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.longestSingleDriftDistance);
    return 1;
}

// FUNCTION: DRIVER 0x0067A180 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetLongestSingleDriftDistance(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.longestSingleDriftDistance = luaL_checknumber(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A1C0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumOvertakes(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numOvertakes));
    return 1;
}

// FUNCTION: DRIVER 0x0067A240 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumOncomingOvertakes(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numOncomingOvertakes));
    return 1;
}

// FUNCTION: DRIVER 0x0067A2C0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumNearMisses(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numNearMisses));
    return 1;
}

// FUNCTION: DRIVER 0x0067A300 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumNearMisses(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numNearMisses = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A340 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetLongestOvertakeChain(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.longestOvertakeChain));
    return 1;
}

// FUNCTION: DRIVER 0x0067A380 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetLongestOvertakeChain(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.longestOvertakeChain = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A3C0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumVehiclesTowed(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numVehiclesTowed));
    return 1;
}

// FUNCTION: DRIVER 0x0067A440 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumberOfJumps(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numberOfJumps));
    return 1;
}

// FUNCTION: DRIVER 0x0067A4D0 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetTotalJumpDistance(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.totalJumpDistance);
    return 1;
}

// FUNCTION: DRIVER 0x0067A550 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetLongestJumpDistance(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.longestJumpDistance);
    return 1;
}

// FUNCTION: DRIVER 0x0067A590 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetLongestJumpDistance(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.longestJumpDistance = luaL_checknumber(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A5D0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumVehiclesJumpedOver(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numVehiclesJumpedOver));
    return 1;
}

// FUNCTION: DRIVER 0x0067A610 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumVehiclesJumpedOver(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numVehiclesJumpedOver = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A650 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumRampTruckJumps(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numRampTruckJumps));
    return 1;
}

// FUNCTION: DRIVER 0x0067A690 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumRampTruckJumps(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numRampTruckJumps = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A6D0 SIZE 54
int __cdecl LuaWrap_ProfileSettings_GetLongestBoostDuration(lua_State *L) {
    const volatile ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, stats.longestBoostDuration);
    return 1;
}

// FUNCTION: DRIVER 0x0067A710 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetLongestBoostDuration(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.longestBoostDuration = luaL_checknumber(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067A750 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTimesBoostTriggered(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTimesBoostTriggered));
    return 1;
}

// FUNCTION: DRIVER 0x0067A790 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTimesBoostTriggered(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTimesBoostTriggered = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AA00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumFaceOffsWon(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numFaceOffsWon));
    return 1;
}

// FUNCTION: DRIVER 0x0067AA40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumFaceOffPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numFaceOffPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067AA80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumFaceOffsWon(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numFaceOffsWon = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AAC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumFaceOffPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numFaceOffPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AB00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetMultiplayerProgressionLevel(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.multiplayerProgressionLevel));
    return 1;
}

// FUNCTION: DRIVER 0x0067AB40 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetMultiplayerProgressionLevel(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.multiplayerProgressionLevel = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AB80 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumMultiplayerGamesWon(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numMultiplayerGamesWon));
    return 1;
}

// FUNCTION: DRIVER 0x0067ABC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumMultiplayerGamesWon(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numMultiplayerGamesWon = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AC00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTugOfWarWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTugOfWarWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067AC40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTugOfWarPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTugOfWarPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067AC80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTugOfWarWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTugOfWarWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067ACC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTugOfWarPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTugOfWarPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AD00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumBurningRubberWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numBurningRubberWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067AD40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumBurningRubberPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numBurningRubberPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067AD80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumBurningRubberWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numBurningRubberWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067ADC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumBurningRubberPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numBurningRubberPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AE00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumRushdownWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numRushdownWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067AE40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumRushdownPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numRushdownPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067AE80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumRushdownWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numRushdownWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AEC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumRushdownPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numRushdownPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AF00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTagWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTagWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067AF40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTagPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTagPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067AF80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTagWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTagWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067AFC0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTagPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTagPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B000 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTakedownWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTakedownWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B040 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTakedownPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTakedownPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B080 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTakedownWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTakedownWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B0C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTakedownPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTakedownPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B100 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTrailBlazerWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTrailBlazerWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B140 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTrailBlazerPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTrailBlazerPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B180 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTrailBlazerWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTrailBlazerWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B1C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTrailBlazerPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTrailBlazerPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B200 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumPureRacerWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numPureRacerWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B240 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumPureRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numPureRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B280 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumPureRacerWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numPureRacerWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B2C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumPureRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numPureRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B300 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumSprintRacerWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numSprintRacerWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B340 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumSprintRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numSprintRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B380 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumSprintRacerWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numSprintRacerWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B3C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumSprintRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numSprintRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B400 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCircuitRacerWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCircuitRacerWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B440 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCircuitRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCircuitRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B480 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCircuitRacerWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCircuitRacerWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B4C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCircuitRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCircuitRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B500 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTeamCircuitRacerWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTeamCircuitRacerWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B540 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTeamCircuitRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTeamCircuitRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B580 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTeamCircuitRacerWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTeamCircuitRacerWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B5C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTeamCircuitRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTeamCircuitRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B600 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCheckpointRushWins(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCheckpointRushWins));
    return 1;
}

// FUNCTION: DRIVER 0x0067B640 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCheckpointRushPlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCheckpointRushPlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B680 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCheckpointRushWins(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCheckpointRushWins = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B6C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCheckpointRushPlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCheckpointRushPlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B700 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCoopDarePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCoopDarePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B740 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCoopDarePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCoopDarePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B780 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCoopDraftRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCoopDraftRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B7C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCoopDraftRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCoopDraftRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B800 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCoopTeamRacePlays(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCoopTeamRacePlays));
    return 1;
}

// FUNCTION: DRIVER 0x0067B840 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCoopTeamRacePlays(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCoopTeamRacePlays = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B880 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumSuccessfulZapAttacks(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numSuccessfulZapAttacks = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B8C0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumSuccessfulZapAttacks(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numSuccessfulZapAttacks));
    return 1;
}

// FUNCTION: DRIVER 0x0067B900 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumSuccessfulPublicZapAttacks(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numSuccessfulPublicZapAttacks = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067B940 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumSuccessfulPublicZapAttacks(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numSuccessfulPublicZapAttacks));
    return 1;
}

// FUNCTION: DRIVER 0x0067B980 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCarSwaps(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCarSwaps));
    return 1;
}

// FUNCTION: DRIVER 0x0067B9C0 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCarSwaps(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCarSwaps = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BA00 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumGatesCrossed(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numGatesCrossed));
    return 1;
}

// FUNCTION: DRIVER 0x0067BA40 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumGatesCrossed(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numGatesCrossed = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BBF0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetTotalNumMissionAttempts(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.totalNumMissionAttempts));
    return 1;
}

// FUNCTION: DRIVER 0x0067BC30 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetTotalNumMissionAttempts(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.totalNumMissionAttempts = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BCC0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumPureRaceTopThree(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numPureRaceTopThree));
    return 1;
}

// FUNCTION: DRIVER 0x0067BD00 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumPureRaceTopThree(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numPureRaceTopThree = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BD40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumSprintRaceTopThree(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numSprintRaceTopThree));
    return 1;
}

// FUNCTION: DRIVER 0x0067BD80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumSprintRaceTopThree(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numSprintRaceTopThree = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BDC0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumCircuitRaceTopThree(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numCircuitRaceTopThree));
    return 1;
}

// FUNCTION: DRIVER 0x0067BE00 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumCircuitRaceTopThree(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numCircuitRaceTopThree = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BE40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTakedownDropOffsReached(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTakedownDropOffsReached));
    return 1;
}

// FUNCTION: DRIVER 0x0067BE80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTakedownDropOffsReached(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTakedownDropOffsReached = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BEC0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTimesTagged(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTimesTagged));
    return 1;
}

// FUNCTION: DRIVER 0x0067BF00 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTimesTagged(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTimesTagged = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BF40 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTugOfWarCaptures(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTugOfWarCaptures));
    return 1;
}

// FUNCTION: DRIVER 0x0067BF80 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTugOfWarCaptures(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTugOfWarCaptures = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067BFC0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTimesRushdownCaptures(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTimesRushdownCaptures));
    return 1;
}

// FUNCTION: DRIVER 0x0067C000 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTimesRushdownCaptures(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTimesRushdownCaptures = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067C040 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumTorchCarries(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numTorchCarries));
    return 1;
}

// FUNCTION: DRIVER 0x0067C080 SIZE 51
int __cdecl LuaWrap_ProfileSettings_SetNumTorchCarries(lua_State *L) {
    ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    stats.numTorchCarries = luaL_checkinteger(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0067C110 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumUniqueSwapModel(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numUniqueSwapModel));
    return 1;
}

// FUNCTION: DRIVER 0x0067C2E0 SIZE 58
int __cdecl LuaWrap_ProfileSettings_GetNumZaps(lua_State *L) {
    const ProfileStatisticsData &stats = GetProfileManager().ptr->m_statistics;
    lua_pushnumber(L, static_cast<float>(stats.numZaps));
    return 1;
}

// FUNCTION: DRIVER 0x0067C630
void ProfileSettingsLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("ProfileSettings");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
    g_ProfileSettings_UnitsEnums.Register(L, g_LuaReflEnum_ProfileUnits);
}

// ===========================================================================
// DemoLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0067C710
DemoLuaModule::DemoLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0067C930
void DemoLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0067C990
DemoLuaModule *DemoLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->DemoLuaModule::~DemoLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

DemoLuaModule::~DemoLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x0067CC60
void DemoLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("E3Demo");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// ===========================================================================
// InterestingVehicleManagerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0067D330
void InterestingVehicleManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("InterestingVehicleManager");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// FUNCTION: DRIVER 0x0067D3D0
InterestingVehicleManagerLuaModule::InterestingVehicleManagerLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0067D5F0
void InterestingVehicleManagerLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0067D650
InterestingVehicleManagerLuaModule *InterestingVehicleManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->InterestingVehicleManagerLuaModule::~InterestingVehicleManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

InterestingVehicleManagerLuaModule::~InterestingVehicleManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00509590
float ProfileStatisticsData::CombinedDistance() const {
    return distanceTravelledAlt + distanceTravelledSP;
}

// FUNCTION: DRIVER 0x005095A0
void ProfileStatisticsData::SetPropsSmashed(uint32_t value) {
    numPropsSmashed = value;
}

// FUNCTION: DRIVER 0x00509720
void ProfileStatisticsData::SetFelonyStat(int value) {
    felonyStat = value;
}

// FUNCTION: DRIVER 0x00509540
void ProfileStatisticsData::SetCoopScore(int area, int mission, int mode, uint32_t score) {
    coopScores[area][mission][mode] = score;
}

// FUNCTION: DRIVER 0x00509570
uint32_t ProfileStatisticsData::GetCoopScore(int area, int mission, int mode) const {
    return coopScores[area][mission][mode];
}

// FUNCTION: DRIVER 0x0050A280
bool ProfileStatisticsData::TestSync(uint32_t index) const {
    return (challengeSync[index >> 5] & (1u << (index & 31))) != 0;
}

// FUNCTION: DRIVER 0x00509CB0
int ProfileStatisticsData::CountAbilities() const {
    int count = 0;
    for (int i = 0; i < 30; ++i)
        if (abilityKeys[i] != -1) ++count;
    return count;
}

// FUNCTION: DRIVER 0x00509E80
int ProfileStatisticsData::CountDares() const {
    int count = 0;
    for (int i = 0; i < 80; ++i)
        if (completedDares[i] != -1) ++count;
    return count;
}

// FUNCTION: DRIVER 0x00509700
float ProfileStatisticsData::GetChallengeTimeBySlot(int index) const { return challengeTimes[index].seconds; }

// FUNCTION: DRIVER 0x00509710
int ProfileStatisticsData::GetChallengeStatIdBySlot(int index) const { return challengeTimes[index].statId; }

// FUNCTION: DRIVER 0x00509D30
bool ProfileStatisticsData::HasCompletedMissionId(int id) const {
    for (int i = 0; i < 84; ++i) if (completedMissions[i] == id) return true;
    return false;
}

// PC 1.04 zero-filled storage.
LuaEnumTable g_RaceManager_RoadDirectionEnums = {}; // 0x0123CDC8
LuaEnumTable g_Atlas_RoadExtremityEnums = {}; // 0x0123CDD8
LuaEnumTable g_Atlas_RoadDirectionEnums = {}; // 0x0123CDE0

const ReflectedLuaEntry g_LuaReflection_EmptyPropertyTable[1] = { { 0, 0, 0, 0 } };

RoadAtlas *g_LuaModule_Atlas_RoadNetworkPtr = 0; // 0x0123CDD4

const char *RaceManagerLuaModule::s_aliasName;               // 0x0123CC8C
const char *AtlasLuaModuleBase::s_aliasName;                 // 0x0123CDEC
const char *ProfileSettingsLuaModule::s_aliasName;           // 0x0123CE88
const char *DemoLuaModule::s_aliasName;                      // 0x0123CF2C
const char *InterestingVehicleManagerLuaModule::s_aliasName; // 0x0123D06C

LuaEnumTable g_OnlineRaceManager_RoadDirectionEnums; // 0x0123CC80
LuaEnumTable g_ProfileSettings_UnitsEnums;           // 0x0123CF20
