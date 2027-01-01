#include "lua/LuaSpawnRoutesModules.h"
#include <string.h>

// Entry pointers are cached separately from the Lua registry references
// populated by LuaFunctionTable::Register (0x0063EB80).
#define DEFINE_LUA_MODULE_TABLES(Module) \
    const ReflectedLuaEntry *Module::s_instanceMethodEntries; \
    const ReflectedLuaEntry *Module::s_instancePropertyEntries; \
    LuaFunctionTable Module::s_instanceMethods; \
    LuaFunctionTable Module::s_instanceProperties; \
    LuaFunctionTable Module::s_properties;

DEFINE_LUA_MODULE_TABLES(SpoolSystemLuaModule)
DEFINE_LUA_MODULE_TABLES(TrafficSpoolerLuaModule)
DEFINE_LUA_MODULE_TABLES(VehicleLodSpoolerLuaModule)
DEFINE_LUA_MODULE_TABLES(RouteArrowsManagerLuaModule)
DEFINE_LUA_MODULE_TABLES(IntelligentCameraLuaModule)
DEFINE_LUA_MODULE_TABLES(ChaseManagerLuaModule)

#undef DEFINE_LUA_MODULE_TABLES

// ===========================================================================
// SpoolSystem Lua Wrappers & Register
// ===========================================================================

// FUNCTION: DRIVER 0x0066DA40
int32_t __cdecl LuaWrap_spoolsystem_IsEntityLoaded(lua_State *L) {
    if (lua_isstring(L, 1) != 0) {
        const char *typeName = lua_tolstring(L, 1, 0);
        int32_t entityType = g_SpoolEntityTypeEnums.StringToInt(L, typeName);
        if (lua_isnumber(L, 2) != 0) {
            uint16_t entityId = static_cast<uint16_t>(static_cast<int32_t>(lua_tonumber(L, 2)));
            bool loaded = GetSpoolSystem().ptr->IsEntityLoaded(entityType, entityId);
            lua_pushboolean(L, loaded);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066DC00
int32_t __cdecl LuaWrap_spoolsystem_IsLocationResident(lua_State *L) {
    if (lua_isvector(L, -1) != 0) {
        LuaVec4f pos;
        lua_tovector(L, -1, &pos);
        LuaVec2f xz(pos.x, pos.z);
        bool resident = GetSpoolCentreManager().ptr->IsLocationResident(&xz);
        lua_pushboolean(L, resident);
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066DCE0
int32_t __cdecl LuaWrap_spoolsystem_AddSpoolCentre(lua_State *L) {
    if (lua_isvector(L, 1) != 0) {
        LuaVec4f pos;
        lua_tovector(L, 1, &pos);
        LuaVec4f centrePos(pos.x, 0.0f, pos.z, 1.0f);
        SpoolCentreManager *mgr = GetEngine()->m_spoolCentreManager;
        _ReadWriteBarrier();
        mgr->AddSpoolCentre(centrePos, 1);
        if (lua_gettop(L) == 2) {
            bool nonSim = (lua_toboolean(L, 2) != 0);
            GetSpoolCentreManager().ptr->SetNonSimSpoolCentre(1, nonSim);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066DDD0
int32_t __cdecl LuaWrap_spoolsystem_UpdateSpoolCentre(lua_State *L) {
    if (lua_isvector(L, 1) != 0) {
        LuaVec4f pos;
        lua_tovector(L, 1, &pos);
        GetSpoolCentreManager().ptr->UpdateSpoolCentre(pos.x, pos.y, pos.z, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066E060
void SpoolSystemLuaModule::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("spoolsystem");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = s_propertiesReg;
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
    g_SpoolEntityTypeEnums.Register(L, g_LuaReflEnum_SpoolPackage);
    SpoolSystem_InitLuaAvailabilityTable(L);
}

// ===========================================================================
// TrafficSpoolerLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x0066E150
TrafficSpoolerLuaModule::TrafficSpoolerLuaModule() {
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

// FUNCTION: DRIVER 0x0066E370
void TrafficSpoolerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x0066E3D0
bool TrafficSpooler::HasPendingWork() const {
    return m_playerSwapState != 0 || m_pendingOpQueue.m_count != 0 || m_queuedTrafficModels.m_count != 0;
}

// FUNCTION: DRIVER 0x0066E560
int32_t __cdecl LuaWrap_TrafficSpooler_RequestTrafficVehicles(lua_State *L) {
    int32_t maxCount = luaL_checkinteger(L, -2);
    if (lua_type(L, -1) == LUA_TTABLE) {
        uint32_t *vehicleIds = reinterpret_cast<uint32_t *>(_alloca(maxCount * sizeof(uint32_t)));
        int32_t count = 0;
        lua_pushnil(L);
        while (lua_next(L, -2) != 0 && count < maxCount) {
            vehicleIds[count++] = static_cast<uint32_t>(luaL_checkinteger(L, -1));
            lua_pop(L, 1);
        }
        GetTrafficSpooler().ptr->RequestTrafficVehicles(vehicleIds, count);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066E8A0
void TrafficSpoolerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("TrafficSpooler");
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
}

// FUNCTION: DRIVER 0x0066E940
TrafficSpoolerLuaModule *TrafficSpoolerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->TrafficSpoolerLuaModule::~TrafficSpoolerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

TrafficSpoolerLuaModule::~TrafficSpoolerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// VehicleLodSpoolerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0066E9C0
VehicleLodSpoolerLuaModule::VehicleLodSpoolerLuaModule() {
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

// FUNCTION: DRIVER 0x0066EBE0
void VehicleLodSpoolerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x0066EEF0
void VehicleLodSpoolerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("VehicleLodSpooler");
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

// FUNCTION: DRIVER 0x0066EF90
VehicleLodSpoolerLuaModule *VehicleLodSpoolerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->VehicleLodSpoolerLuaModule::~VehicleLodSpoolerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

VehicleLodSpoolerLuaModule::~VehicleLodSpoolerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// Cutscene Library & Wrapper
// ===========================================================================

// FUNCTION: DRIVER 0x0066F010
void __cdecl Lua_RegisterCutsceneLibrary() {
    luaL_register(g_lua_State, "Cutscene", g_LuaReg_Cutscene);
}

// FUNCTION: DRIVER 0x0066F170
int32_t __cdecl LuaWrap_Cutscene_HintNext(lua_State *L) {
    bool ok = false;
    int32_t id = 0x7FFFFFFF;
    if (lua_isnumber(L, 1) == 0 || (id = lua_tointeger(L, 1)) >= 0) {
        CutsceneDirector *director = GetCutsceneDirector().ptr;
        if (director != 0) {
            ok = director->HintNext(id);
        }
    }
    lua_pushboolean(L, ok);
    return 1;
}

// ===========================================================================
// SpawnLuaModule & Spawn Helpers
// ===========================================================================

// FUNCTION: DRIVER 0x0066F630
SpawnLuaModuleBase::SpawnLuaModuleBase() {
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

// FUNCTION: DRIVER 0x0066F850
void SpawnLuaModuleBase::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x0066F8B0
SpawnLuaModuleBase *SpawnLuaModuleBase::ScalarDeletingDtor(uint8_t flags) {
    this->SpawnLuaModuleBase::~SpawnLuaModuleBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

SpawnLuaModuleBase::~SpawnLuaModuleBase() {
    GetLuaScriptBindingManager().ptr->RemoveModule(this);
}

// FUNCTION: DRIVER 0x0066F900
RoadSpawnSpan::RoadSpawnSpan(RoadSegment *seg, uint32_t dir, float startDist, float endDist) {
    m_startDistance = startDist;
    m_startRoadSegment = seg;
    m_endDistance = endDist;
    m_startDirection = dir;
    m_spanMode = 1;
    m_endRoadSegment = 0;
    m_endDirection = 2;
}

// FUNCTION: DRIVER 0x0066FC80
void PooledList12Cap5_Ptr::PushBackAnchor(void * const &val) {
    PushBack(val);
}

// FUNCTION: DRIVER 0x0066FCD0
void PooledList12Cap5_Float::PushBackAnchor(const float &val) {
    PushBack(val);
}

// FUNCTION: DRIVER 0x0066FD20
PooledList12Cap5_Float::Iterator PooledList12Cap5_Float::InsertBeforeAnchor(
    PooledList12Cap5_Float::Iterator pos,
    const float &val)
{
    return InsertBefore(pos, val);
}

// FUNCTION: DRIVER 0x0066FF20
bool __cdecl Spawn_IsLocationClearOfVehicles(Mat44f transform, float radius) {
    bool isClear = true;
    SpawnAnyVehicleFilter filter;
    GameVehicleManager *mgr = GetEngine()->m_gameVehicleManager;
    _ReadWriteBarrier();
    GameVehicleHandle found = mgr->FindNearestVehicleInRadius(
        transform.row3, radius, &filter, true, false);
    if (found.ptr != 0) {
        isClear = false;
        goto done;
    }
done:
    return isClear;
}

// FUNCTION: DRIVER 0x00670220
bool __cdecl Spawn_FindBestRoadCandidate(
    const LuaVec4f *origin,
    RoadSpawnScorerBase *scorer,
    float targetDist,
    uint32_t flags,
    RoadSpawnCandidate *outBest)
{
    float margin = targetDist * 0.1f;
    RoadSpawnCandidateArray candidates;
    float maxRadius = (margin + targetDist > 132.0f) ? (margin + targetDist) : 132.0f;
    RoadSpawnSearchManager *mgr = GetEngine()->m_roadSpawnSearchManager;
    _ReadWriteBarrier();
    mgr->CollectCandidates(*origin, maxRadius, targetDist, scorer, flags, &candidates);
    return GetRoadSpawnSearchManager().ptr->SelectBestCandidate(scorer, &candidates, outBest);
}

// FUNCTION: DRIVER 0x00672DD0
SpawnLuaModule *SpawnLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->SpawnLuaModule::~SpawnLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

SpawnLuaModule::~SpawnLuaModule() {
    g_LuaModule_Spawn_CachedPtr = 0;
}

// ===========================================================================
// RouteArrowsManagerLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00673180
RouteArrowsManagerLuaModule::RouteArrowsManagerLuaModule() {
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

// FUNCTION: DRIVER 0x006733A0
void RouteArrowsManagerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x006736D0
int32_t __cdecl LuaWrap_RouteArrowsManager_HideArrows(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    GetRouteArrowsManager().ptr->SetHidden(playerIdx, lua_toboolean(L, 2) != 0);
    return 0;
}

// FUNCTION: DRIVER 0x00673790
int32_t __cdecl LuaWrap_RouteArrowsManager_SetSimpleDrawMode(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    GetRouteArrowsManager().ptr->SetSimpleDrawMode(playerIdx, lua_toboolean(L, 2) != 0);
    return 0;
}

// FUNCTION: DRIVER 0x006737E0
int32_t __cdecl LuaWrap_RouteArrowsManager_SetDistanceToShowArrowsInFront(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    GetRouteArrowsManager().ptr->SetDistanceToShowArrowsInFront(playerIdx, lua_tonumber(L, 2));
    return 0;
}

// FUNCTION: DRIVER 0x00673830
int32_t __cdecl LuaWrap_RouteArrowsManager_SetDistanceToShowArrowsBehind(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    GetRouteArrowsManager().ptr->SetDistanceToShowArrowsBehind(playerIdx, lua_tonumber(L, 2));
    return 0;
}

static __forceinline float ClampFloat(float v, float lo, float hi) {
    float r = (v > hi) ? hi : v;
    return (r < lo) ? lo : r;
}

static __forceinline uint32_t MakeColourRGBA8(float r, float g, float b, float a) {
    ColourRGBA8 colour(
        static_cast<uint8_t>(static_cast<int32_t>(r)),
        static_cast<uint8_t>(static_cast<int32_t>(g)),
        static_cast<uint8_t>(static_cast<int32_t>(b)),
        static_cast<uint8_t>(static_cast<int32_t>(a)));
    uint32_t packed;
    DSF_STATIC_ASSERT(sizeof(colour) == sizeof(packed), rgba8_size);
    memcpy(&packed, &colour, sizeof(packed));
    return packed;
}

// FUNCTION: DRIVER 0x00673880
int32_t __cdecl LuaWrap_RouteArrowsManager_SetActiveArrowColour(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    LuaVec4f col;
    Lua_ToVector(&col, L, 2);
    uint32_t rgba = MakeColourRGBA8(
        ClampFloat(col.x, 0.0f, 255.0f),
        ClampFloat(col.y, 0.0f, 255.0f),
        ClampFloat(col.z, 0.0f, 255.0f),
        ClampFloat(col.w, 0.0f, 255.0f));
    GetEngine()->m_routeArrowsManager->SetActiveArrowColour(playerIdx, rgba);
    return 0;
}

// FUNCTION: DRIVER 0x00673970
int32_t __cdecl LuaWrap_RouteArrowsManager_SetInactiveArrowColour(lua_State *L) {
    int32_t playerIdx = lua_tointeger(L, 1);
    LuaVec4f col;
    Lua_ToVector(&col, L, 2);
    uint32_t rgba = MakeColourRGBA8(
        ClampFloat(col.x, 0.0f, 255.0f),
        ClampFloat(col.y, 0.0f, 255.0f),
        ClampFloat(col.z, 0.0f, 255.0f),
        ClampFloat(col.w, 0.0f, 255.0f));
    GetEngine()->m_routeArrowsManager->SetInactiveArrowColour(playerIdx, rgba);
    return 0;
}

// FUNCTION: DRIVER 0x00673ED0
RouteArrowsManagerLuaModule *RouteArrowsManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->RouteArrowsManagerLuaModule::~RouteArrowsManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

RouteArrowsManagerLuaModule::~RouteArrowsManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00673F20
void RouteArrowsManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("RouteArrowsManager");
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
    g_RoadDirectionEnums.Register(L, g_LuaReflEnum_RoadDirection);
}

// ===========================================================================
// IntelligentCameraLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x00674000
IntelligentCameraLuaModule::IntelligentCameraLuaModule() {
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

// FUNCTION: DRIVER 0x00674220
void IntelligentCameraLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00675100
void IntelligentCameraLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("IntelligentCamera");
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
}

// FUNCTION: DRIVER 0x006751A0
IntelligentCameraLuaModule *IntelligentCameraLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->IntelligentCameraLuaModule::~IntelligentCameraLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

IntelligentCameraLuaModule::~IntelligentCameraLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// ChaseManagerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x00675220
ChaseManagerLuaModule::ChaseManagerLuaModule() {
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

// FUNCTION: DRIVER 0x00675440
void ChaseManagerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00675590
void ChaseManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("ChaseManager");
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

// FUNCTION: DRIVER 0x00675630
ChaseManagerLuaModule *ChaseManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->ChaseManagerLuaModule::~ChaseManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

ChaseManagerLuaModule::~ChaseManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// OnlineRaceManagerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x006756B0
OnlineRaceManagerLuaModule::OnlineRaceManagerLuaModule() {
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

// FUNCTION: DRIVER 0x006758D0
void OnlineRaceManagerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00675930
OnlineRaceManagerLuaModule *OnlineRaceManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->OnlineRaceManagerLuaModule::~OnlineRaceManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

OnlineRaceManagerLuaModule::~OnlineRaceManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// PC 1.04 zero-filled storage.
LuaEnumTable g_SpoolEntityTypeEnums = {}; // 0x0123C2B8
LuaEnumTable g_RoadDirectionEnums = {}; // 0x0123C8B8

const char *TrafficSpoolerLuaModule::s_aliasName;            // 0x0123C358
const char *VehicleLodSpoolerLuaModule::s_aliasName;         // 0x0123C494
const char *SpawnLuaModuleBase::s_aliasName;                 // 0x0123C6E8
const char *RouteArrowsManagerLuaModule::s_aliasName;        // 0x0123C780
const char *IntelligentCameraLuaModule::s_aliasName;         // 0x0123C8C4
const char *ChaseManagerLuaModule::s_aliasName;              // 0x0123CA04
const char *OnlineRaceManagerLuaModule::s_aliasName;         // 0x0123CB44

SpawnLuaModule *g_LuaModule_Spawn_CachedPtr; // 0x0123C5D8
