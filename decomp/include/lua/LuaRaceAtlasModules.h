#ifndef DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
#define DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H

#include "dsf_decomp.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

struct lua_State;

typedef int (__cdecl *lua_CFunction)(lua_State *L);

enum {
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX  = -10001,
    LUA_GLOBALSINDEX  = -10002,

    LUA_TNIL          = 0,
    LUA_TBOOLEAN      = 1,
    LUA_TNUMBER       = 3,
    LUA_TSTRING       = 4,
    LUA_TTABLE        = 5,
    LUA_TFUNCTION     = 6
};

struct luaL_Reg {
    const char   *name;
    lua_CFunction func;
};

struct ReflectedLuaEntry {
    const char         *name;
    lua_CFunction       func;
    const char * const *upvalueKeys;
    const char         *docstring;
};

struct ReflectedLuaEnumEntry {
    const char *name;
    int32_t     value;
};

struct LuaVec4f {
    float x;
    float y;
    float z;
    float w;

    LuaVec4f() {}
    LuaVec4f(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
};

extern "C" {
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    uint32_t __cdecl lua_tointeger_u(lua_State *L, int idx);
    int __cdecl lua_toboolean(lua_State *L, int idx);
    void __cdecl lua_pushnil(lua_State *L);
    void __cdecl lua_pushnumber(lua_State *L, float n);
    void __cdecl lua_pushinteger(lua_State *L, int32_t n);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
}

extern lua_State *g_lua_State;
extern void __cdecl GameAllocator_Free(void *ptr);

extern LuaVec4f *__cdecl Lua_ToVector(LuaVec4f *out, lua_State *L, int idx);
extern void __cdecl Lua_PushVector(lua_State *L, const Vec4f &vec);
extern void __cdecl Lua_PushMatrix(lua_State *L, const Mat44f &mat);

// ---------------------------------------------------------------------------
// GameVehicle handle & Lua helpers
// ---------------------------------------------------------------------------
class GameVehicle;

struct VehicleHandle {
    GameVehicle *m_ptr;
    VehicleHandle() : m_ptr(0) {}
    VehicleHandle(GameVehicle *p) : m_ptr(p) {}
};

extern int32_t __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int32_t idx);
extern VehicleHandle __cdecl Lua_UnwrapGameVehicle(lua_State *L, int32_t idx);

// ---------------------------------------------------------------------------
// Engine directory & service handles
// ---------------------------------------------------------------------------
class ProfileManager;
class RaceManager;
class OnlineRaceManager;

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

struct EngineDirectory {
    uint8_t               m_pad_000[0x36C];
    ProfileManager       *m_profileManager;         // +0x36C
    uint8_t               m_pad_370[0x064];
    LuaScriptBindingManager *m_luaScriptBindingManager;  // +0x3D4
    uint8_t               m_pad_3D8[0x2D0];
    RaceManager          *m_raceManager;            // +0x6A8
    OnlineRaceManager    *m_onlineRaceManager;      // +0x6AC
};

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_profileManager) == 0x36C, eng_profile);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_raceManager) == 0x6A8, eng_racemgr);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_onlineRaceManager) == 0x6AC, eng_onlinerace);

extern EngineDirectory *g_Engine;
extern EngineDirectory *__cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline ServiceSlotRef<ProfileManager> GetProfileManager() {
    ServiceSlotRef<ProfileManager> ref;
    ref.ptr = GetEngine()->m_profileManager;
    return ref;
}

static inline ServiceSlotRef<LuaScriptBindingManager> GetLuaScriptBindingManager() {
    ServiceSlotRef<LuaScriptBindingManager> ref;
    ref.ptr = GetEngine()->m_luaScriptBindingManager;
    return ref;
}

static __forceinline ServiceSlotRef<RaceManager> GetRaceManager() {
    ServiceSlotRef<RaceManager> ref;
    ref.ptr = GetEngine()->m_raceManager;
    return ref;
}

static __forceinline ServiceSlotRef<OnlineRaceManager> GetOnlineRaceManager() {
    ServiceSlotRef<OnlineRaceManager> ref;
    ref.ptr = GetEngine()->m_onlineRaceManager;
    return ref;
}

template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
};

static inline ServiceProxy<OnlineRaceManager> GetOnlineRaceManagerProxy() {
    return ServiceProxy<OnlineRaceManager>(GetEngine()->m_onlineRaceManager);
}

struct RaceManagerHandle {
    RaceManager *m_ptr;
    RaceManagerHandle() {}
    RaceManagerHandle(RaceManager *p) : m_ptr(p) {}
    RaceManagerHandle(const RaceManagerHandle &rhs) : m_ptr(rhs.m_ptr) {}
    RaceManager *operator->() const { return m_ptr; }
};

extern RaceManagerHandle __cdecl Engine_GetSlot(int32_t slotIndex);

// ---------------------------------------------------------------------------
// Lua Reflection Framework
// ---------------------------------------------------------------------------

class LuaFunctionTable {
public:
    const ReflectedLuaEntry *m_entries;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
};

class LuaEnumTable {
public:
    int32_t m_forwardRef;
    int32_t m_reverseRef;
    void Register(lua_State *L, const ReflectedLuaEnumEntry *entries);
};

struct ModuleNameBuf {
    char data[33];

    ModuleNameBuf() {}
    ModuleNameBuf(const char *s) {
        int i = 0;
        char c;
        do {
            c = s[i];
            data[i] = c;
            ++i;
        } while (c != '\0');
    }
};

class ILuaReflectionModule {
public:
    virtual ~ILuaReflectionModule() {}
    virtual void BindToLua(lua_State *L) = 0;       // +0x04
    virtual void UnbindFromLua(lua_State *L) = 0;   // +0x08
    virtual void vslot3() = 0;                      // +0x0C
    virtual const char *GetName() = 0;              // +0x10
    virtual void InitMetadata(lua_State *L) = 0;    // +0x14
    virtual void OnUnbindCleanup(lua_State *L) = 0; // +0x18
};

class LuaReflectionModuleBase : public ILuaReflectionModule {
public:
    ModuleNameBuf            m_moduleName;              // +0x04
    const ReflectedLuaEntry *m_methodsTable;            // +0x28
    const ReflectedLuaEntry *m_propertiesTable;         // +0x2C
    const ReflectedLuaEntry *m_instanceMethodsTable;    // +0x30
    const ReflectedLuaEntry *m_instancePropertiesTable; // +0x34
    const luaL_Reg          *m_metatableRegs;           // +0x38
    const luaL_Reg          *m_instanceMetatableRegs;   // +0x3C
    bool8_t                  m_isBound;                 // +0x40
    uint8_t                  m_pad_41[3];

    void BindToLua(lua_State *L);
    void vslot3();
    const char *GetName();
    void OnUnbindCleanup(lua_State *L);
};

DSF_STATIC_ASSERT(sizeof(LuaReflectionModuleBase) == 0x44, lrm_size);

#define DECLARE_LUA_MODULE_CLASS(ClassName) \
class ClassName : public LuaReflectionModuleBase { \
public: \
    static const char             *s_aliasName; \
    static LuaFunctionTable        s_instanceMethods; \
    static LuaFunctionTable        s_properties; \
    static LuaFunctionTable        s_instanceProperties; \
    static const ReflectedLuaEntry s_methodsReg[]; \
    static const ReflectedLuaEntry s_propertiesReg[]; \
    static const ReflectedLuaEntry s_instancePropertiesReg[]; \
    static const luaL_Reg          s_metatableReg[]; \
    static const luaL_Reg          s_instanceMetatableReg[]; \
    ClassName(); \
    virtual ~ClassName(); \
    virtual void UnbindFromLua(lua_State *L); \
    virtual void InitMetadata(lua_State *L); \
    ClassName *ScalarDeletingDtor(uint8_t flags); \
};

DECLARE_LUA_MODULE_CLASS(OnlineRaceManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(RaceManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(AtlasLuaModuleBase)
DECLARE_LUA_MODULE_CLASS(ProfileSettingsLuaModule)
DECLARE_LUA_MODULE_CLASS(DemoLuaModule)
DECLARE_LUA_MODULE_CLASS(InterestingVehicleManagerLuaModule)

class AtlasLuaModuleBaseForDerived : public LuaReflectionModuleBase {
public:
    virtual ~AtlasLuaModuleBaseForDerived();
    virtual void UnbindFromLua(lua_State *L);
    virtual void InitMetadata(lua_State *L);
};

class AtlasLuaModule : public AtlasLuaModuleBaseForDerived {
public:
    virtual ~AtlasLuaModule();
    AtlasLuaModule *ScalarDeletingDtor(uint8_t flags);
};

extern LuaEnumTable g_OnlineRaceManager_RoadDirectionEnums;
extern LuaEnumTable g_RaceManager_RoadDirectionEnums;
extern LuaEnumTable g_Atlas_RoadExtremityEnums;
extern LuaEnumTable g_Atlas_RoadDirectionEnums;
extern LuaEnumTable g_ProfileSettings_UnitsEnums;

extern const ReflectedLuaEnumEntry g_LuaReflEnum_RoadDirection[];
extern const ReflectedLuaEnumEntry g_LuaReflEnum_RoadExtremity[];
extern const ReflectedLuaEnumEntry g_LuaReflEnum_ProfileUnits[];

// ---------------------------------------------------------------------------
// OnlineRaceManager & RaceManager / RaceInstance
// ---------------------------------------------------------------------------
class OnlineRaceManager {
public:
    void AddPlayer(uint32_t playerId);
    void RemovePlayer(uint32_t playerId);
    void SetCurrentCheckpoint(uint32_t playerId, uint32_t checkpointIndex);
    void SetCurrentVehicle(uint32_t playerId, VehicleHandle vehicle);
    void SetLocalPlayer(uint32_t playerId, bool isLocal);
    int32_t GetPlayerRank(uint32_t playerId);
    void PlayerCrossedFinishLine(uint32_t playerId, uint32_t lap);
};

class RaceInstance {
public:
    void SetProgressPerformanceBoostThreshold(float threshold);
    void SetMaxSpeedReductionAfterLeading(float reduction);
    void AddRacer(GameVehicle *vehicle);
    void RemoveRacer(GameVehicle *vehicle);
    void SwapRacer(GameVehicle *oldVehicle, GameVehicle *newVehicle);
    void FreezeRacer(GameVehicle *vehicle, bool freeze);
    uint32_t GetStartCheckpointIndex();
    int32_t GetRacerPosition(GameVehicle *vehicle);
    void SetWrongWayTimer(float seconds);
    void SetOffRouteTimer(float seconds);
    void EnableWrongWay(bool enable);
    void EnableOffRoute(bool enable);
    void RacerCrossedFinishLine(GameVehicle *vehicle);
};

struct RaceHandle {
    RaceInstance *m_ptr;
    RaceHandle() {}
    RaceInstance *operator->() const { return m_ptr; }
};

class RaceManager {
public:
    RaceHandle FindRaceById(const uint32_t &raceId) const;
    void RemoveRace(const uint32_t &raceId);
};

// ---------------------------------------------------------------------------
// RoadAtlas & RoadSegment
// ---------------------------------------------------------------------------
struct RoadSampleHint {
    uint32_t m_w0;
    uint32_t m_w1;
    uint32_t m_w2;
    uint32_t m_w3;

    RoadSampleHint() : m_w0(0), m_w1(0), m_w2(0), m_w3(0) {}
};

DSF_STATIC_ASSERT(sizeof(RoadSampleHint) == 0x10, road_hint_size);

class RoadSegment {
public:
    uint8_t m_data[0x34];

    Mat44f GetTransformAtDistanceAndLateral(float distAlong, float distAcross, RoadSampleHint *hint) const;
    Mat44f GetFrameAtDistance(float distAlong, RoadSampleHint *hint) const;
};

DSF_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, road_seg_size);

typedef bool (__cdecl *RoadAtlasFilterFn)(const RoadSegment *seg);
extern bool __cdecl RoadAtlas_IsRoadAllowedForSpawn(const RoadSegment *seg);

class RoadAtlas {
public:
    uint32_t     m_roadCount; // +0x00
    RoadSegment *m_roads;     // +0x04

    const RoadSegment *FindClosestRoad(
        const LuaVec4f *pos,
        RoadAtlasFilterFn filter,
        float *outDistAlong,
        float *outDistAcross,
        RoadSampleHint *outHint,
        float maxDist) const;
};

DSF_STATIC_ASSERT(offsetof(RoadAtlas, m_roadCount) == 0x00, atlas_count);
DSF_STATIC_ASSERT(offsetof(RoadAtlas, m_roads) == 0x04, atlas_roads);

extern RoadAtlas *g_LuaModule_Atlas_RoadNetworkPtr;
extern RoadAtlas *g_TrafficSettingsTable;

// ---------------------------------------------------------------------------
// ProfileManager, ProfileProgressionData, ProfileStatisticsData
// ---------------------------------------------------------------------------
struct ProfileProgressionData {
    uint8_t m_data[0x1A58];
    ProfileProgressionData();
};

DSF_STATIC_ASSERT(sizeof(ProfileProgressionData) == 0x1A58, prof_prog_size);

struct ProfileStatisticsData {
    uint8_t m_data[0x2C60];
    ProfileStatisticsData();
};

DSF_STATIC_ASSERT(sizeof(ProfileStatisticsData) == 0x2C60, prof_stats_size);

class ProfileManager {
public:
    uint8_t                m_pad_0000[0x14C];
    ProfileProgressionData m_progression;     // +0x014C (active_blob + 0xA8)
    uint8_t                m_pad_1BA4[0x004];
    ProfileStatisticsData  m_statistics;      // +0x1BA8 (active_blob + 0x1B04)
};

DSF_STATIC_ASSERT(offsetof(ProfileManager, m_progression) == 0x14C, pm_prog);
DSF_STATIC_ASSERT(offsetof(ProfileManager, m_statistics) == 0x1BA8, pm_stats);

#endif // DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
