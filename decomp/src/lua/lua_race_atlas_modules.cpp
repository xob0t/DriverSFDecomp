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
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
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
        uint32_t roadIdx = lua_tointeger_u(L, 1);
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
        uint32_t roadIdx = lua_tointeger_u(L, 1);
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

AtlasLuaModuleBaseForDerived::~AtlasLuaModuleBaseForDerived() {
    GetLuaScriptBindingManager().ptr->RemoveModule(this);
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

// FUNCTION: DRIVER 0x00679F20
int32_t __cdecl LuaWrap_ProfileSettings_ClearProgression(lua_State *L) {
    (void)L;
    GetProfileManager().ptr->m_progression = ProfileProgressionData();
    return 0;
}

// FUNCTION: DRIVER 0x00679F70
int32_t __cdecl LuaWrap_ProfileSettings_ClearStatistics(lua_State *L) {
    (void)L;
    GetProfileManager().ptr->m_statistics = ProfileStatisticsData();
    return 0;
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
