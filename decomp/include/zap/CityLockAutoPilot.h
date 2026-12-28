#ifndef DSF_DECOMP_CITYLOCK_AUTOPILOT_H
#define DSF_DECOMP_CITYLOCK_AUTOPILOT_H

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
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

struct SplitScreenManager {
    bool8_t m_isSplitScreen; // +0x00
};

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
        DSF_ASSERT(p != 0);
        return p;
    }

    LocalPlayerCountService *GetLocalPlayerCountService() const {
        LocalPlayerCountService *p = LocalPlayerCountService::FromSlot(m_localPlayerCount);
        DSF_ASSERT(p != 0);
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
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

struct SpatialRoadProxy {
    uint8_t      m_pad_00[0x78];
    RoadSegment *m_roadSegment; // +0x78
};

class GameVehicle {
public:
    WeakHandle<SpatialRoadProxy> GetSpatialRoadProxy() const;
    bool IsActive() const;
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t flags);
};

class ZapController {
public:
    WeakHandle<GameVehicle> GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};

class PlayerVehicleMgr {
public:
    Vec4f GetPlayerVelocity(int32_t localId) const;
};

struct RouteStep {
    RoadSegment *m_roadSegment;
    uint32_t     m_direction;
};

struct ZapAutoPilotRoute {
    RouteStep m_steps[8]; // +0x00
    uint32_t  m_count;    // +0x40

    ZapAutoPilotRoute() : m_count(0) {}
    ZapAutoPilotRoute &operator=(const ZapAutoPilotRoute &src);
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


class ZapAutoPilot {
public:
    LaggedFibRng      m_rng;                      // +0x00
    int32_t           m_autopilotMode;            // +0x48
    ZapAutoPilotRoute m_plannedRoute;             // +0x4C (+0x8C = m_count)
    Vec4f             m_destinationPos;           // +0x90
    Vec4f             m_currentPos;               // +0xA0
    Mat44f            m_lookaheadNear;            // +0xB0
    Mat44f            m_lookaheadFar;             // +0xF0
    RoadSegment      *m_destinationRoadSegment;   // +0x130
    RoadSegment      *m_currentRoadSegment;       // +0x134
    uint32_t          m_roadDirection;            // +0x138
    float             m_distanceAlongRoad;        // +0x13C
    uint16_t         *m_activeJunctionTurn;       // +0x140
    uint8_t           m_pad_144[0x10];            // +0x144
    float             m_lateralOffset;            // +0x154
    float             m_targetLateralOffset;      // +0x158
    float             m_lateralSmoother[3];       // +0x15C
    int32_t           m_vehicleFollowTimerTicks;  // +0x168
    GameVehicle      *m_followedVehicle;          // +0x16C
    float             m_followedVehicleZapTimer;  // +0x170
    GameVehicle      *m_targetVehicle;            // +0x174
    uint32_t          m_filterModelId;            // +0x178
    void             *m_trafficSettingsTable;     // +0x17C

    void AcquireInitialRoadSegment();
    void ResolveInitialDirection();
    void ResolveDirectionToTargetVehicle();
    void PickRandomDestinationRoad();
    void SyncDestinationFromTargetVehicle();
    void ReplanRouteIfNeeded();
    void UpdateFollowedVehicleLookAhead();
    void UpdateLaneOffset();
    void UpdateRoadSegmentFollow();
    void UpdateJunctionTurn();
    void CheckTargetVehicleProximityCapture();
    void ComputeAndInjectSteeringInput();
    void AcquireNearbyVehicleToFollow();
    void UpdateFollowedVehicleZapTimer();
    void UpdateFreeRoamMode();
    void UpdateTargetChaseMode();
};

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern ZapAutoPilot * __cdecl ZapAutoPilot_CreateInstance();

struct lua_State;
extern lua_State *g_luaState;
extern void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern void __cdecl lua_gettable(lua_State *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);

struct Color4f {
    float r, g, b, a;
    Color4f() {}
    Color4f(float _r, float _g, float _b, float _a) : r(_r), g(_g), b(_b), a(_a) {}
    Color4f &operator=(const Color4f &o) {
        memcpy(this, &o, sizeof(Color4f));
        return *this;
    }
};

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

extern uint64_t g_CityLockDefaultMaskTextureId;

class CityLockManager {
public:
    uint8_t  m_pad_000[0xA38];
    Vec4f    m_shaderFocusPos;            // +0xA38
    int32_t  m_worldOverlayMode;          // +0xA48
    bool8_t  m_trackFocusFromCamera;      // +0xA4C
    uint8_t  m_pad_A4D;                   // +0xA4D
    bool8_t  m_barrierQueryEnabled;       // +0xA4E
    bool8_t  m_suppressWorldMask;         // +0xA4F
    float    m_barrierFadeInnerRadius;    // +0xA50
    float    m_barrierActivateDistParam;  // +0xA54
    float    m_barrierCullDistParam;      // +0xA58
    float    m_upperBarrierHeightOffset;  // +0xA5C
    bool8_t  m_spawnPhysicsWalls;         // +0xA60
    bool8_t  m_pushbackEnabled;           // +0xA61
    uint8_t  m_pad_A62;                   // +0xA62
    bool8_t  m_cityLockEnabled;           // +0xA63
    int32_t  m_spoolState;                // +0xA64
    uint16_t m_pad_A68;                   // +0xA68
    uint16_t m_pendingPackageId;          // +0xA6A
    float    m_pushbackThresholdDistance; // +0xA6C
    float    m_boundaryParamA70;          // +0xA70
    float    m_worldGridExtents[4];       // +0xA74
    bool8_t  m_boundaryActive;            // +0xA84
    uint8_t  m_pad_A85[3];                // +0xA85
    uint64_t m_activeMaskTextureId;       // +0xA88
    uint16_t m_loadedPackageId;           // +0xA90
    uint8_t  m_pad_A92[2];                // +0xA92
    int32_t  m_luaLoadCallbackRef;        // +0xA94

    bool8_t  IsBoundaryActive() const;
    void     SetBoundaryActive(bool active);
    float    GetPushbackThresholdDistance() const;
    void     SetShaderFocusOverride(Vec4f focusPos);
    void     RestoreCameraFocusTracking();
    void     SetActiveMaskTextureId(const uint64_t &textureId);
    void     OnPackageUnloadStageComplete(int32_t stageId);
    bool8_t  IsPushbackEnabled() const;
    uint16_t GetPendingPackageId() const;
    uint64_t GetActiveMaskTextureId() const;
    Vec4f    GetActiveFocusOrDefault() const;
};

extern float __cdecl CityLockManager_ScaleBarrierDistanceByPlayerSpeed(float baseDistance);

#endif // DSF_DECOMP_CITYLOCK_AUTOPILOT_H
