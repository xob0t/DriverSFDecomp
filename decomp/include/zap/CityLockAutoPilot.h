#ifndef DSF_DECOMP_CITYLOCK_AUTOPILOT_H
#define DSF_DECOMP_CITYLOCK_AUTOPILOT_H

#include "vehicle/GameVehicleHandle.h"
#include "citylock/CityLockMask.h"
#include "dsf_decomp.h"
#include "citylock/CityLockManager.h"
#include "zap/ZapAutoPilot.h"
#include "common/VehicleDeletionListener.h"
#include "common/LocalPlayerCountService.h"
#include "common/PerformanceCounter.h"
#include <stddef.h>
#include <string.h>
#include <math.h>

#define DSF_ASSERT(expr) __assume(expr)

inline void * __cdecl operator new(size_t, void *p) { return p; }

class GameVehicle;
class RoadSegment;
class ZapController;
class PlayerVehicleMgr;
class ZapAIPresenceMgr;

#include "common/SplitScreenManager.h"

struct CityLockEngineDirectory {
    uint8_t             m_pad_000[0x3B0];
    SplitScreenManager *m_splitScreenManager; // +0x3B0
    uint8_t             m_pad_3B4[0x2C4];
    ZapController      *m_zapController;      // +0x678
    uint8_t             m_pad_67C[0x08];
    PlayerVehicleMgr   *m_playerVehicleMgr;   // +0x684
    uint8_t             m_pad_688[0xBC];
    uint32_t            m_localPlayerCount;  // +0x744, service address

    SplitScreenManager *GetSplitScreenManager() const {
        SplitScreenManager *p = m_splitScreenManager;
        return p;
    }

    LocalPlayerCountService *GetLocalPlayerCountService() const {
        LocalPlayerCountService *p = LocalPlayerCountService::FromSlot(m_localPlayerCount);
        return p;
    }

    PlayerVehicleMgr *GetPlayerVehicleMgr() const {
        PlayerVehicleMgr *p = m_playerVehicleMgr;
        DSF_ASSERT(p != 0);
        return p;
    }
};

typedef char assert_player_count_slot[offsetof(CityLockEngineDirectory, m_localPlayerCount) == 0x744 ? 1 : -1];

extern CityLockEngineDirectory *g_Engine;
extern CityLockEngineDirectory * __cdecl Engine_GetSingleton();

static inline CityLockEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

template <typename T>
class WeakHandle {
public:
    T *ptr;
    WeakHandle() {}
    WeakHandle(T *p) : ptr(p) {}
    WeakHandle(const WeakHandle &o) : ptr(o.ptr) {}
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

#include "ai/PtrHandleArg.h"
#include "world/SpatialRoadProxy.h"

class GameVehicle {
public:
    void *m_vftable; // +0x00
    PtrHandleArg<SpatialRoadProxy> GetSpatialRoadProxy() const;
    bool IsActive() const;
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t flags);
};

class ZapController {
public:
    ~ZapController();
    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
    GameVehicleHandle GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};

class PlayerVehicleMgr {
public:
    Vec4f GetPlayerVelocity(int32_t localId) const;
};

struct RouteGoalFilter {
    RoadSegment *m_targetRoad;

    RouteGoalFilter(RoadSegment *targetRoad);
};

typedef uint8_t (__cdecl *RoadNavPredicateFn)(void *, ZapAutoPilotRoute *);

extern uint8_t __cdecl ZapAutoPilot_IsRoadSegmentNavigable(void *roadSegment, ZapAutoPilotRoute *route);
extern void __cdecl ZapAutoPilot_PlanRoadRoute(
    RoadSegment *startSeg,
    int32_t startDir,
    const RouteGoalFilter &destFilter,
    const Vec4f *destPos,
    ZapAutoPilotRoute *outRoute,
    bool8_t *outFound,
    RoadNavPredicateFn navPred);
extern void __cdecl ZapAutoPilot_SearchRoadRouteRecursive(
    RoadSegment *roadSeg,
    int32_t direction,
    const RouteGoalFilter &destFilter,
    const Vec4f *destPos,
    ZapAutoPilotRoute *curPath,
    RoadNavPredicateFn navPred,
    ZapAutoPilotRoute *bestPath,
    bool8_t *outFound);

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern ZapAutoPilot * __cdecl ZapAutoPilot_CreateInstance();

struct lua_State;
extern lua_State *g_luaState;
extern "C" {
void __cdecl lua_pushinteger(lua_State *L, int32_t n);
void __cdecl lua_gettable(lua_State *L, int32_t idx);
}
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);

#include "common/Color4f.h"

class ZapAIPresenceConfig {
public:
    Color4f m_flashLightParams;   // +0x00 (40.0f, 40.0f, 40.0f, 0.2f)
    Color4f m_reserved10;         // +0x10 (0, 0, 0, 0)
    float   m_totalDuration;      // +0x20 (0.17f)
    float   m_effectDuration;     // +0x24 (0.40f)
    float   m_delayBeforeFx;      // +0x28 (0.14f)
    float   m_particleScale;      // +0x2C (1.0f)
    float   m_particleAlpha;      // +0x30 (1.0f)
    bool8_t m_enableZapFlash;     // +0x34 (1)
    bool8_t m_attachFxToVehicle;  // +0x35 (1)
    uint8_t m_pad_36[2];

    ZapAIPresenceConfig();
};

class ZapAIPresence : public IVehicleDeletionListener {
public:
    void OnVehicleDeleted(GameVehicle *vehicle);

    ZapAIPresenceMgr  *m_ownerMgr;                // +0x04
    GameVehicle       *m_targetVehicle;           // +0x08
    GameVehicle       *m_sourceVehicle;           // +0x0C
    float              m_totalDuration;           // +0x10
    float              m_delayBeforeFx;           // +0x14
    float              m_effectDuration;          // +0x18
    float              m_elapsedSec;              // +0x1C
    int32_t            m_transitionCallbackRef;   // +0x20
    int32_t            m_luaCompleteCallbackRef;  // +0x24
    int32_t            m_playerIndex;             // +0x28
    bool8_t            m_fxSpawned;               // +0x2C
    bool8_t            m_active;                  // +0x2D
    uint8_t            m_pad_2E[2];               // +0x2E

    void CompleteAndCleanup();
    void BeginTransition(GameVehicle *srcVeh, GameVehicle *dstVeh, int32_t playerIdx,
                         float totalDur, float delayBeforeFx, float effectDur);
    void StartTransition(GameVehicle *srcVeh, GameVehicle *dstVeh, int32_t playerIdx);
    void SpawnTransitionParticlesAndLight();
    void Update();
};

class ZapAIPresenceMgr {
public:
    ZapAIPresence       m_slots[8]; // +0x000..+0x17F (8 * 0x30)
    ZapAIPresenceConfig m_config;   // +0x180..+0x1B7

    void Initialize();
    void Update();
};

extern float __cdecl CityLockManager_ScaleBarrierDistanceByPlayerSpeed(float baseDistance);

#define DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(cond, name) typedef char dsf_citylock_autopilot_sa_##name[(cond) ? 1 : -1]
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(CityLockEngineDirectory, m_splitScreenManager) == 0x3B0, CityLockEngineDirectory_m_splitScreenManager);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(CityLockEngineDirectory, m_zapController) == 0x678, CityLockEngineDirectory_m_zapController);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(CityLockEngineDirectory, m_playerVehicleMgr) == 0x684, CityLockEngineDirectory_m_playerVehicleMgr);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(CityLockEngineDirectory, m_localPlayerCount) == 0x744, CityLockEngineDirectory_m_localPlayerCount);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(SpatialRoadProxy, m_roadSegment) == 0x78, SpatialRoadProxy_m_roadSegment);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(sizeof(ZapAIPresenceConfig) == 0x38, ZapAIPresenceConfig_size);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAIPresenceConfig, m_flashLightParams) == 0, ZapAIPresenceConfig_m_flashLightParams);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAIPresenceConfig, m_totalDuration) == 0x20, ZapAIPresenceConfig_m_totalDuration);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAIPresenceConfig, m_effectDuration) == 0x24, ZapAIPresenceConfig_m_effectDuration);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAIPresenceConfig, m_delayBeforeFx) == 0x28, ZapAIPresenceConfig_m_delayBeforeFx);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAIPresenceConfig, m_attachFxToVehicle) == 0x35, ZapAIPresenceConfig_m_attachFxToVehicle);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(sizeof(ZapAIPresence) == 0x30, ZapAIPresence_size);
DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT(sizeof(ZapAIPresenceMgr) == 0x1B8, ZapAIPresenceMgr_size);
#undef DSF_CITYLOCK_AUTOPILOT_STATIC_ASSERT

#endif // DSF_DECOMP_CITYLOCK_AUTOPILOT_H
