#ifndef DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
#define DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H

#include "common/dsf_base.h"
#include "lua/LuaVec4f.h"
#include "common/RoadSegment.h"
#include "lua/ReflectedLuaEntry.h"
#include "lua/LuaEnumTable.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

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

#include "lua/LuaReg.h"

extern "C" {
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_tointeger_u(lua_State *L, int idx);  // Signed conversion. Callers store the result in uint32_t.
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

#include "vehicle/VehicleHandle.h"

extern int32_t __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int32_t idx);
extern VehicleHandle __cdecl Lua_UnwrapGameVehicle(lua_State *L, int32_t idx);

// ---------------------------------------------------------------------------
// Engine directory & service handles
// ---------------------------------------------------------------------------
class ProfileManager;
class RaceManager;
class OnlineRaceManager;

#include "common/ServiceSlotRef.h"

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

#include "common/ServiceProxy.h"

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
    int32_t m_tableRef;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
    int32_t Call(lua_State *L, const char *funcName, int32_t argCount);
};

#include "lua/ModuleNameBuf.h"

#include "lua/LuaReflectionModuleBase.h"

DSF_STATIC_ASSERT(sizeof(LuaReflectionModuleBase) == 0x44, lrm_size);

#define DECLARE_LUA_MODULE_CLASS(ClassName) \
class ClassName : public LuaReflectionModuleBase { \
public: \
    static const char             *s_aliasName; \
    static const ReflectedLuaEntry *s_instanceMethodEntries; \
    static const ReflectedLuaEntry *s_instancePropertyEntries; \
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
    virtual void BindToLua(lua_State *L) {} \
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
    virtual void BindToLua(lua_State *L) {}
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
    ~OnlineRaceManager();
    void AddPlayer(uint32_t playerId);
    void RemovePlayer(uint32_t playerId);
    void SetCurrentCheckpoint(uint32_t playerId, uint32_t checkpointIndex);
    void SetCurrentVehicle(uint32_t playerId, VehicleHandle vehicle);
    void SetLocalPlayer(uint32_t playerId, bool isLocal);
    int32_t GetPlayerRank(uint32_t playerId);
    void PlayerCrossedFinishLine(uint32_t playerId, uint32_t lap);
};

#include "common/RaceInstance.h"

#include "common/RaceHandle.h"

class RaceManager {
public:
    ~RaceManager();
    RaceHandle FindRaceById(const int32_t &raceId) const;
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

struct ProfileChallengeTime { int statId; float seconds; };
struct ProfileStatisticsData {
    ProfileStatisticsData();
    uint8_t m_pad_00[8];
    uint32_t numPropsSmashed;
    uint8_t m_pad_0C[0x4d0 - 0xc];
    float distanceTravelledSP;
    float distanceTravelledAlt;
    uint8_t m_pad_4D8[0xa80 - 0x4d8];
    int felonyStat;
    uint8_t m_pad_A84[0xbdc - 0xa84];
    int recordedVehicles[304];
    uint8_t m_pad_109C[0x10e8 - 0x109c];
    uint32_t coopScores[18][3][2];
    uint8_t m_pad_1298[0x13b0 - 0x1298];
    int abilityKeys[30];
    int completedMissions[84];
    uint32_t challengeSync[16];
    ProfileChallengeTime challengeTimes[500];
    uint8_t m_pad_2558[0x2b20 - 0x2558];
    int completedDares[80];
    float GetChallengeTimeBySlot(int index) const;
    int GetChallengeStatIdBySlot(int index) const;
    bool HasCompletedMissionId(int id) const;
    void SetCoopScore(int area, int mission, int mode, uint32_t score);
    uint32_t GetCoopScore(int area, int mission, int mode) const;
    bool TestSync(uint32_t index) const;
    int CountAbilities() const;
    int CountDares() const;
    float CombinedDistance() const;
    void SetPropsSmashed(uint32_t value);
    void SetFelonyStat(int value);
};

DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numPropsSmashed) == 0x8, props);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, distanceTravelledSP) == 0x4d0, distance_sp);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, distanceTravelledAlt) == 0x4d4, distance_alt);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, felonyStat) == 0xa80, felony);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, recordedVehicles) == 0xbdc, vehicles);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, coopScores) == 0x10e8, scores);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, abilityKeys) == 0x13b0, abilities);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, challengeSync) == 0x1578, sync);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, completedDares) == 0x2b20, dares);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, completedMissions) == 0x1428, missions);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, challengeTimes) == 0x15b8, challenge_times);
DSF_STATIC_ASSERT(sizeof(ProfileStatisticsData) == 0x2C60, prof_stats_size);

class __declspec(align(8)) ProfileManager {
public:
    void                 **m_vftable;         // +0x0000
    uint8_t                m_pad_0004[0x148];
    ProfileProgressionData m_progression;     // +0x014C (active_blob + 0xA8)
    uint8_t                m_pad_1BA4[0x004];
    ProfileStatisticsData  m_statistics;      // +0x1BA8 (active_blob + 0x1B04)
};

DSF_STATIC_ASSERT(offsetof(ProfileManager, m_progression) == 0x14C, pm_prog);
DSF_STATIC_ASSERT(offsetof(ProfileManager, m_statistics) == 0x1BA8, pm_stats);

#endif // DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
