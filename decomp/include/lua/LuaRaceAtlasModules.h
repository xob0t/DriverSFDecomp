#ifndef DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
#define DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H

#include "common/RoadAtlas.h"
#include "common/dsf_base.h"
#include "lua/LuaVec4f.h"
#include "profile/ProfileBlob.h"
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
    int __cdecl luaL_checkinteger(lua_State *L, int index);
    float __cdecl luaL_checknumber(lua_State *L, int index);
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_tointeger(lua_State *L, int idx);  // Signed conversion. Callers store the result in uint32_t.
    int __cdecl lua_toboolean(lua_State *L, int idx);
    void __cdecl lua_pushboolean(lua_State *L, int value);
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
class TrackingClient {
public:
    void SendEventTag(const char *eventTag, const char *query, int32_t parameter);
};

typedef TrackingClient GameTracking;
class ProfileManager;
class AbilityController;
// Engine +0x688 supplies both local players' ability settings.
typedef AbilityController PlayerController;
class RaceManager;
class OnlineRaceManager;

#include "common/ServiceSlotRef.h"

class Engine {
public:
    uint8_t               m_pad_000[0x36C];
    ProfileManager       *m_profileManager;         // +0x36C
    uint8_t               m_pad_370[0x064];
    LuaScriptBindingManager *m_luaScriptBindingManager;  // +0x3D4
    uint8_t               m_pad_3D8[0x25C];
    GameTracking         *m_gameTrackingManager;    // +0x634
    uint8_t               m_pad_638[0x050];
    PlayerController     *m_playerController;      // +0x688
    uint8_t               m_pad_68C[0x1C];
    RaceManager          *m_raceManager;            // +0x6A8
    OnlineRaceManager    *m_onlineRaceManager;      // +0x6AC
};

DSF_STATIC_ASSERT(offsetof(Engine, m_profileManager) == 0x36C, eng_profile);
DSF_STATIC_ASSERT(offsetof(Engine, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(Engine, m_gameTrackingManager) == 0x634, eng_tracking);
DSF_STATIC_ASSERT(offsetof(Engine, m_playerController) == 0x688, eng_abilities);
DSF_STATIC_ASSERT(offsetof(Engine, m_raceManager) == 0x6A8, eng_racemgr);
DSF_STATIC_ASSERT(offsetof(Engine, m_onlineRaceManager) == 0x6AC, eng_onlinerace);

extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

static __forceinline Engine *GetEngine() {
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

#include "common/EngineServiceSlot.h"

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

// The registered adapter owns BindToLua/UnbindFromLua and inherits the
// pure +0x14 slot. Only the concrete binding supplies InitMetadata.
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
    ClassName *ScalarDeletingDtor(uint8_t flags); \
}; \
class ClassName##Binding : public ClassName { \
public: \
    virtual void InitMetadata(lua_State *L); \
};

DECLARE_LUA_MODULE_CLASS(OnlineRaceManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(RaceManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(AtlasLuaModuleBase)
DECLARE_LUA_MODULE_CLASS(ProfileSettingsLuaModule)
DECLARE_LUA_MODULE_CLASS(DemoLuaModule)
DECLARE_LUA_MODULE_CLASS(InterestingVehicleManagerLuaModule)

class AtlasLuaModule : public AtlasLuaModuleBase {
public:
    virtual ~AtlasLuaModule();
    AtlasLuaModule *ScalarDeletingDtor(uint8_t flags);
};

extern LuaEnumTable g_OnlineRaceManager_RoadDirectionEnums;
extern LuaEnumTable g_RaceManager_RoadDirectionEnums;
extern LuaEnumTable g_Atlas_RoadExtremityEnums;
extern LuaEnumTable g_Atlas_RoadDirectionEnums;
extern LuaEnumTable g_ProfileSettings_UnitsEnums;

extern const LuaEnumEntry g_LuaReflEnum_RoadDirection[];
extern const LuaEnumEntry g_LuaReflEnum_RoadExtremity[];
extern const LuaEnumEntry g_LuaReflEnum_ProfileUnits[];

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

extern RoadAtlas *g_LuaModule_Atlas_RoadNetworkPtr;

// ---------------------------------------------------------------------------
// ProfileManager, ProfileProgression, ProfileStatisticsData
// ---------------------------------------------------------------------------
struct ProfileChallengeTime { int statId; float seconds; };
struct ProfileStatisticsData {
    ProfileStatisticsData();
    uint8_t m_pad_00[8];
    uint32_t numPropsSmashed;
    uint8_t m_pad_0C[0x4d0 - 0xc];
    float distanceTravelledSP;
    float distanceTravelledAlt;
    uint8_t m_pad_4D8[0x56C];
    int32_t numNearMisses;
    int32_t numOvertakes;
    int32_t numOncomingOvertakes;
    int32_t longestOvertakeChain;
    uint8_t m_pad_A54[0x14];
    int32_t numVehiclesTowed;
    uint8_t m_pad_A6C[0x4];
    int32_t numZaps;
    uint8_t m_pad_A74[0xC];
    int felonyStat;
    uint8_t m_pad_A84[0xbdc - 0xa84];
    int recordedVehicles[304];
    int32_t numberOfJumps;
    float totalJumpDistance;
    float longestJumpDistance;
    uint8_t m_pad_10A8[0x8];
    int32_t numVehiclesJumpedOver;
    int32_t numRampTruckJumps;
    uint8_t m_pad_10B8[0x8];
    int32_t totalNumDrifts;
    float totalDriftDistance;
    float longestSingleDriftDistance;
    int32_t numTimesBoostTriggered;
    float longestBoostDuration;
    uint8_t m_pad_10D4[0x14];
    uint32_t coopScores[18][3][2];
    int32_t multiplayerProgressionLevel;
    int32_t numMultiplayerGamesWon;
    int32_t numFaceOffsWon;
    int32_t numFaceOffPlays;
    int32_t numTugOfWarWins;
    int32_t numTugOfWarPlays;
    int32_t numTugOfWarCaptures;
    int32_t numBurningRubberWins;
    int32_t numBurningRubberPlays;
    int32_t numRushdownWins;
    int32_t numRushdownPlays;
    int32_t numTagWins;
    int32_t numTagPlays;
    int32_t numTakedownWins;
    int32_t numTakedownPlays;
    int32_t numTrailBlazerWins;
    int32_t numTrailBlazerPlays;
    int32_t numPureRacerWins;
    int32_t numPureRacePlays;
    int32_t numSprintRacerWins;
    int32_t numSprintRacePlays;
    int32_t numCircuitRacerWins;
    int32_t numCircuitRacePlays;
    int32_t numTeamCircuitRacerWins;
    int32_t numTeamCircuitRacePlays;
    int32_t numCheckpointRushWins;
    int32_t numCheckpointRushPlays;
    int32_t numCoopDarePlays;
    int32_t numCoopDraftRacePlays;
    int32_t numCoopTeamRacePlays;
    int32_t numCarSwaps;
    int32_t numGatesCrossed;
    int32_t numSuccessfulZapAttacks;
    int32_t numSuccessfulPublicZapAttacks;
    int32_t numPureRaceTopThree;
    int32_t numSprintRaceTopThree;
    int32_t numCircuitRaceTopThree;
    int32_t numTakedownDropOffsReached;
    int32_t numTimesTagged;
    int32_t numTimesRushdownCaptures;
    int32_t numTorchCarries;
    uint8_t m_pad_133C[0x50];
    int32_t numUniqueSwapModel;
    uint8_t m_pad_1390[0x4];
    int32_t totalNumMissionAttempts;
    uint8_t m_pad_1398[0x18];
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
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numNearMisses) == 0xA44, stats_numNearMisses);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numOvertakes) == 0xA48, stats_numOvertakes);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numOncomingOvertakes) == 0xA4C, stats_numOncomingOvertakes);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, longestOvertakeChain) == 0xA50, stats_longestOvertakeChain);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numVehiclesTowed) == 0xA68, stats_numVehiclesTowed);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numZaps) == 0xA70, stats_numZaps);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numberOfJumps) == 0x109C, stats_numberOfJumps);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, totalJumpDistance) == 0x10A0, stats_totalJumpDistance);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, longestJumpDistance) == 0x10A4, stats_longestJumpDistance);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numVehiclesJumpedOver) == 0x10B0, stats_numVehiclesJumpedOver);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numRampTruckJumps) == 0x10B4, stats_numRampTruckJumps);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, totalNumDrifts) == 0x10C0, stats_totalNumDrifts);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, totalDriftDistance) == 0x10C4, stats_totalDriftDistance);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, longestSingleDriftDistance) == 0x10C8, stats_longestSingleDriftDistance);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTimesBoostTriggered) == 0x10CC, stats_numTimesBoostTriggered);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, longestBoostDuration) == 0x10D0, stats_longestBoostDuration);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, multiplayerProgressionLevel) == 0x1298, stats_multiplayerProgressionLevel);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numMultiplayerGamesWon) == 0x129C, stats_numMultiplayerGamesWon);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numFaceOffsWon) == 0x12A0, stats_numFaceOffsWon);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numFaceOffPlays) == 0x12A4, stats_numFaceOffPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTugOfWarWins) == 0x12A8, stats_numTugOfWarWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTugOfWarPlays) == 0x12AC, stats_numTugOfWarPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTugOfWarCaptures) == 0x12B0, stats_numTugOfWarCaptures);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numBurningRubberWins) == 0x12B4, stats_numBurningRubberWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numBurningRubberPlays) == 0x12B8, stats_numBurningRubberPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numRushdownWins) == 0x12BC, stats_numRushdownWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numRushdownPlays) == 0x12C0, stats_numRushdownPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTagWins) == 0x12C4, stats_numTagWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTagPlays) == 0x12C8, stats_numTagPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTakedownWins) == 0x12CC, stats_numTakedownWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTakedownPlays) == 0x12D0, stats_numTakedownPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTrailBlazerWins) == 0x12D4, stats_numTrailBlazerWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTrailBlazerPlays) == 0x12D8, stats_numTrailBlazerPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numPureRacerWins) == 0x12DC, stats_numPureRacerWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numPureRacePlays) == 0x12E0, stats_numPureRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numSprintRacerWins) == 0x12E4, stats_numSprintRacerWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numSprintRacePlays) == 0x12E8, stats_numSprintRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCircuitRacerWins) == 0x12EC, stats_numCircuitRacerWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCircuitRacePlays) == 0x12F0, stats_numCircuitRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTeamCircuitRacerWins) == 0x12F4, stats_numTeamCircuitRacerWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTeamCircuitRacePlays) == 0x12F8, stats_numTeamCircuitRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCheckpointRushWins) == 0x12FC, stats_numCheckpointRushWins);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCheckpointRushPlays) == 0x1300, stats_numCheckpointRushPlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCoopDarePlays) == 0x1304, stats_numCoopDarePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCoopDraftRacePlays) == 0x1308, stats_numCoopDraftRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCoopTeamRacePlays) == 0x130C, stats_numCoopTeamRacePlays);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCarSwaps) == 0x1310, stats_numCarSwaps);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numGatesCrossed) == 0x1314, stats_numGatesCrossed);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numSuccessfulZapAttacks) == 0x1318, stats_numSuccessfulZapAttacks);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numSuccessfulPublicZapAttacks) == 0x131C, stats_numSuccessfulPublicZapAttacks);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numPureRaceTopThree) == 0x1320, stats_numPureRaceTopThree);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numSprintRaceTopThree) == 0x1324, stats_numSprintRaceTopThree);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numCircuitRaceTopThree) == 0x1328, stats_numCircuitRaceTopThree);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTakedownDropOffsReached) == 0x132C, stats_numTakedownDropOffsReached);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTimesTagged) == 0x1330, stats_numTimesTagged);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTimesRushdownCaptures) == 0x1334, stats_numTimesRushdownCaptures);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numTorchCarries) == 0x1338, stats_numTorchCarries);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, numUniqueSwapModel) == 0x138C, stats_numUniqueSwapModel);
DSF_STATIC_ASSERT(offsetof(ProfileStatisticsData, totalNumMissionAttempts) == 0x1394, stats_totalNumMissionAttempts);
DSF_STATIC_ASSERT(sizeof(ProfileStatisticsData) == 0x2C60, prof_stats_size);

class __declspec(align(8)) ProfileManager {
public:
    void                 **m_vftable;         // +0x0000
    uint8_t                m_pad_0004[0x148];
    ProfileProgression     m_progression;     // +0x014C (active_blob + 0xA8)
    uint8_t                m_pad_1BA4[0x004];
    ProfileStatisticsData  m_statistics;      // +0x1BA8 (active_blob + 0x1B04)
};

DSF_STATIC_ASSERT(offsetof(ProfileManager, m_progression) == 0x14C, pm_prog);
DSF_STATIC_ASSERT(offsetof(ProfileManager, m_statistics) == 0x1BA8, pm_stats);

#endif // DSF_SPIKE_LUA_RACE_ATLAS_MODULES_H
