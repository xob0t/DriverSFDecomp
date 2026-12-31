#ifndef DSF_DECOMP_GAME_VEHICLE_KINEMATICS_H
#define DSF_DECOMP_GAME_VEHICLE_KINEMATICS_H

#define _HAS_EXCEPTIONS 0
#include <float.h>
#include <intrin.h>
#include <math.h>
#include <new>
#include <stddef.h>
#include "dsf_decomp.h"
#include "vehicle/DynamicVehicleActor.h"
#include "vehicle/LaneTrackDataService.h"
#include "vehicle/VehicleTrajectoryBuffer.h"
#include "vehicle/PhysicsVehicleCalls.h"

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

class GameVehicle;
class VehicleSpec;
class VehicleCarrierControlProxy;
class VehicleLightsComponent;
class VehicleRenderDamageComponent;
class VehiclePulseOverlayComponent;
class TowingLink;
class GameVehicleManager;
class VehicleComponentMgr;
struct SimClock120Hz;
struct NetworkClock;
struct VehicleEngineDirectory;
struct lua_State;

struct Vec4fCtor {
    float x;
    float y;
    float z;
    float w;

    Vec4fCtor() {}
    Vec4fCtor(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
    Vec4fCtor(const Vec4f &o) : x(o.x), y(o.y), z(o.z), w(o.w) {}

    bool ApproxEquals(const Vec4f *other) const;
};

struct ZapFlashRgb {
    uint32_t r;
    uint32_t g;
    uint32_t b;
};

#include "common/ServiceHandle.h"

template <typename T>
struct PtrHandle {
    T *ptr;
    T *operator->() const { return ptr; }
    T *Get() const { return ptr; }
    bool operator==(const T *rhs) const { return ptr == rhs; }
    bool operator!=(const T *rhs) const { return ptr != rhs; }
    bool operator==(const PtrHandle<T> &rhs) const { return ptr == rhs.ptr; }
    bool operator!=(const PtrHandle<T> &rhs) const { return ptr != rhs.ptr; }
};

struct VehicleHandle {
    GameVehicle *ptr;
    VehicleHandle() : ptr(0) {}
    VehicleHandle(GameVehicle *p) : ptr(p) {}
    VehicleHandle(const VehicleHandle &o) : ptr(o.ptr) {}
    GameVehicle *operator->() const { return ptr; }
};

#include "vehicle/PhysicsVehicleHandle.h"

#include "vehicle/VehicleCarrierControlProxy.h"

struct TrailComponentHandle {
    VehicleTrailComponent *ptr;
    TrailComponentHandle() : ptr(0) {}
    TrailComponentHandle(VehicleTrailComponent *p) : ptr(p) {}
    TrailComponentHandle(const TrailComponentHandle &o) : ptr(o.ptr) {}
};

struct TrailComponentAllocHandle {
    VehicleTrailComponent *ptr;
    TrailComponentAllocHandle() : ptr(0) {}
    TrailComponentAllocHandle(VehicleTrailComponent *p) : ptr(p) {}
};

struct GunTargetHandle {
    int32_t id;
    GunTargetHandle() : id(0) {}
    GunTargetHandle(uint32_t v) : id(static_cast<int32_t>(v)) {}
    bool operator==(const GunTargetHandle &rhs) const { return id == rhs.id; }
};

class IRoleOwner {
public:
    virtual void VSlot00() = 0;                                // +0x00
    virtual void OnVehicleRoleChanged(VehicleHandle veh) = 0;  // +0x04
};

struct RoleOwnerHandle {
    IRoleOwner *ptr;
    RoleOwnerHandle() : ptr(0) {}
    RoleOwnerHandle(IRoleOwner *p) : ptr(p) {}
    IRoleOwner *operator->() const { return ptr; }
};

#include "vehicle/BitFlags16.h"

#include "common/SimClock120Hz.h"

struct NetworkClock {
    void    *m_overrunListNext;     // +0x00
    void    *m_overrunListPrev;     // +0x04
    void    *m_overrunCallbackFn;   // +0x08
    float    m_simTimeSec;          // +0x0C
};
DSF_DECOMP_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeSec) == 0x0C, netclock_simtime);


#include "vehicle/VehicleLightsComponent.h"

class VehicleSpec;

#include "vehicle/VehicleRenderDamageComponent.h"

#include "vehicle/VehicleTrailComponent.h"

class TowingLink {
public:
    PtrHandle<GameVehicle> m_tractor;   // +0x00
    PtrHandle<GameVehicle> m_trailer;   // +0x04
    uint8_t                m_pad_08[0x6D];
    bool8_t                m_isCoupled; // +0x75
    uint8_t                m_pad_76[0x02];

    void ClearTrailerPath();
    Mat44f ComputeAlignedTrailerMatrix(Mat44f tractorMat);
    void SyncCachedTrailerPose(Mat44f tractorMat);

    VehicleHandle GetOtherVehicle(GameVehicle *veh) const {
        if (m_tractor == veh) {
            return VehicleHandle(m_trailer.ptr);
        }
        return VehicleHandle(m_tractor.ptr);
    }
};
DSF_DECOMP_STATIC_ASSERT(offsetof(TowingLink, m_isCoupled) == 0x75, tow_coupled);

class IVehicleEventObserver {
public:
    virtual void VSlot00() = 0; // +0x00
    virtual void VSlot01() = 0; // +0x04
    virtual void VSlot02() = 0; // +0x08
    virtual void VSlot03() = 0; // +0x0C
    virtual void VSlot04() = 0; // +0x10
    virtual void VSlot05() = 0; // +0x14
    virtual void VSlot06() = 0; // +0x18
    virtual void OnDamageReset(VehicleHandle veh) = 0;                                                       // +0x1C
    virtual void OnForceDetachablePanels(VehicleHandle veh, int32_t state, uint32_t partId, float p4, uint32_t p5) = 0; // +0x20
    virtual void OnIsGhostChanged(VehicleHandle veh, bool isGhost) = 0;                                      // +0x24
    virtual void VSlot10() = 0; // +0x28
    virtual void OnBurntOutChanged(VehicleHandle veh, bool burntOut) = 0;                        // +0x2C
    virtual void OnDirtValueChanged(VehicleHandle veh, float dirt) = 0;                          // +0x30
    virtual void OnFlashColourChanged(VehicleHandle veh, bool active, Vec4f colour) = 0;         // +0x34
    virtual void OnHideReasonMaskChanged(VehicleHandle veh, uint8_t mask) = 0;                   // +0x38
    virtual void OnSoftnessChanged(VehicleHandle veh, bool overridden, float softness) = 0;      // +0x3C
    virtual void VSlot16() = 0; // +0x40
    virtual void VSlot17() = 0; // +0x44
    virtual void OnSirenChanged(VehicleHandle veh, bool active) = 0;                             // +0x48
    virtual void OnForceOpenPanelsChanged(VehicleHandle veh, bool open) = 0;                     // +0x4C
    virtual void VSlot20() = 0; // +0x50
    virtual void OnOccupantRestored(VehicleHandle veh, int32_t seatIndex) = 0;                   // +0x54
    virtual void OnOccupantsUpgraded(VehicleHandle veh) = 0;                                     // +0x58
    virtual void OnOccupantsDowngraded(VehicleHandle veh, bool force) = 0;                       // +0x5C
    virtual void OnOccupantsSpooled(VehicleHandle veh) = 0;                                      // +0x60
    virtual void VSlot25() = 0; // +0x64
    virtual void OnGunTargetChanged(VehicleHandle veh, GunTargetHandle targetId, const Vec4f *pos) = 0;      // +0x68
};

struct VehicleCellList {
    int32_t      m_cellId;
    uint32_t     m_count;
    GameVehicle *m_head;

    GameVehicle **GetHead(GameVehicle **out) const;
    uint32_t GetCount() const;
    void ClearHead();
};

class VehicleSpatialGrid {
public:
    // 0x008CCC20 inserts a key and a VehicleCellList after the two links.
    struct CellNode {
        CellNode       *m_bucketNext;
        CellNode       *m_iterNext;
        uint32_t        m_key;
        VehicleCellList m_vehicles;
    };

    struct CellPoolHeader {
        CellNode *m_nextFreeOrBump;
        uint32_t  m_freeCount;
        uint32_t  m_activeCount;
    };

    CellPoolHeader               m_cellPoolHdr;           // +0x0000
    CellNode                     m_cellNodes[700];        // +0x000C
    CellNode                    *m_cellHashBuckets[701];  // +0x41AC
    CellNode                    *m_activeCellsHead;       // +0x4CA0
    // 0x008CC210 clears [0x41AC, 0x4CA4). The queue starts at 0x4CA8.
    uint8_t                      m_unknown_4CA4[4];
    FixedPoolList<uint32_t, 700> m_reindexCellQueue;      // +0x4CA8
    uint32_t                     m_reindexFramesRemaining; // +0x6D8C
    float                        m_originX;               // +0x6D90
    float                        m_originZ;               // +0x6D94
    uint32_t                     m_gridDimsCells[2];      // +0x6D98
    uint32_t                     m_halfGridDimsCells[2];  // +0x6DA0 (0x008CC990)

    void UpdateVehiclePosition(GameVehicle *veh, Vec4f pos);
};
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleCellList) == 0x0C, vsg_list);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleSpatialGrid::CellNode) == 0x18, vsg_node);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid::CellNode, m_vehicles) == 0x0C, vsg_value);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_cellNodes) == 0x000C, vsg_nodes);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_cellHashBuckets) == 0x41AC, vsg_buckets);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_activeCellsHead) == 0x4CA0, vsg_head);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_reindexCellQueue) == 0x4CA8, vsg_queue);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_reindexFramesRemaining) == 0x6D8C, vsg_frames);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_originX) == 0x6D90, vsg_origin);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_gridDimsCells) == 0x6D98, vsg_dims);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleSpatialGrid, m_halfGridDimsCells) == 0x6DA0, vsg_half_dims);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleSpatialGrid) == 0x6DA8, vsg_size);

struct VehicleDeletionCallbackNode;
struct ListenerMapLink {
    ListenerMapLink *prev;
    ListenerMapLink *next;
};
struct ListenerMapNode : ListenerMapLink {
    GameVehicle *key;
    VehicleDeletionCallbackNode *value;
};
struct ListenerRange {
    ListenerMapLink *first;
    ListenerMapLink *last;
};
DSF_DECOMP_STATIC_ASSERT(sizeof(ListenerRange) == 8, deletion_range_size);

class VehicleDeletionCallbackMap {
public:
    ListenerMapNode *freeHead;
    uint32_t freeCount;
    uint32_t activeCount;
    ListenerMapNode entries[700];
    ListenerMapLink sentinel;       // +0x2BCC
    uint8_t m_pad_2BD4[4];
    bool8_t m_isDispatching;        // +0x2BD8
    uint8_t m_pad_2BD9[3];
    __declspec(noinline) ListenerRange *EqualRange(ListenerRange *range, GameVehicle *const *key) const;
    __declspec(noinline) bool HasListeners(GameVehicle *vehicle) const;
};
DSF_DECOMP_STATIC_ASSERT(sizeof(ListenerMapLink) == 8, deletion_link_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(ListenerMapLink, prev) == 0, deletion_link_prev);
DSF_DECOMP_STATIC_ASSERT(offsetof(ListenerMapLink, next) == 4, deletion_link_next);
DSF_DECOMP_STATIC_ASSERT(sizeof(ListenerMapNode) == 0x10, deletion_node_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(ListenerMapNode, key) == 8, deletion_node_key);
DSF_DECOMP_STATIC_ASSERT(offsetof(ListenerMapNode, value) == 0xC, deletion_node_value);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleDeletionCallbackMap) == 0x2BDC, deletion_map_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, freeHead) == 0, deletion_free_head);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, freeCount) == 4, deletion_free_count);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, activeCount) == 8, deletion_active_count);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, entries) == 0xC, deletion_entries);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, sentinel) == 0x2BCC, deletion_sentinel);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleDeletionCallbackMap, m_isDispatching) == 0x2BD8, deletion_dispatching);

class GameVehicleManager {
public:
    void                  *m_vtables[3];           // +0x0000
    uint8_t                m_pad_000C[0x0C];
    VehicleSpatialGrid     m_spatialGrid;          // +0x0018
    uint8_t                m_pad_6DC0[0x89B0 - 0x6DC0];
    IVehicleEventObserver *m_vehicleEventObserver; // +0x89B0

    uint8_t m_pad_89B4[0x95E8 - 0x89B4];
    VehicleDeletionCallbackMap m_deletionCallbacks; // +0x95E8, known prefix through the dispatch guard

    void UnregisterLuaDeletionListener(VehicleHandle veh, uint32_t luaRef);
    __declspec(noinline) bool HasDeletionListeners(VehicleHandle veh) const;
    void DispatchDeletionListeners(VehicleHandle veh);
    void RegisterTrailVehicle(VehicleHandle veh, VehicleTrailComponent *trail);
    void UnregisterTrailVehicle(VehicleHandle veh);
    RoleOwnerHandle FindRoleOwner(uint32_t role);
    void RegisterSpatialRoadProxy(VehicleHandle veh, VehicleSpatialRoadProxy *proxy);

    // Target 0x008D9C60
    void UpdateSpatialGridCell(VehicleHandle veh);
};
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicleManager, m_deletionCallbacks) == 0x95E8, manager_deletion_callbacks);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicleManager, m_spatialGrid) == 0x0018, gvm_grid);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicleManager, m_pad_6DC0) == 0x6DC0, gvm_dynamic_map_start);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicleManager, m_vehicleEventObserver) == 0x89B0, gvm_obs);

struct PulseOverlayHandle;
struct RenderDamageHandle;

class VehicleComponentMgr {
public:
    PulseOverlayHandle AllocPulseOverlayComponent();
    RenderDamageHandle AllocRenderDamageComponent();
    TrailComponentAllocHandle AllocTrailComponent();
    void FreeTrailComponent(VehicleTrailComponent **trail);
};

struct VehicleEngineDirectory {
    uint8_t                         m_pad_000[0x7C];
    SimClock120Hz * volatile        m_simClock120Hz;        // +0x07C
    uint8_t                         m_pad_080[0x504];
    NetworkClock                   *m_networkClock;         // +0x584
    uint8_t                         m_pad_588[0x20C];
    GameVehicleManager             *m_gameVehicleManager;   // +0x794
    uint8_t                         m_pad_798[0x0C];
    VehicleComponentMgr            *m_vehicleComponentMgr;  // +0x7A4
    LaneTrackDataService * volatile m_laneTrackDataService; // +0x7A8
};
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_simClock120Hz) == 0x07C, eng_7c);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_networkClock) == 0x584, eng_584);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_gameVehicleManager) == 0x794, eng_794);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_vehicleComponentMgr) == 0x7A4, eng_7a4);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleEngineDirectory, m_laneTrackDataService) == 0x7A8, eng_7a8);

extern VehicleEngineDirectory *g_Engine;
extern VehicleEngineDirectory * __cdecl Engine_GetSingleton();
extern float __cdecl ZapCameraGetTargetHeading(float x, float z);

// Lua bindings for 0x008D9D10
extern lua_State *g_lua_State;
extern "C" void __cdecl lua_getfield(lua_State *L, int idx, const char *k);
extern void __cdecl Lua_PushGameVehicle(lua_State *L, VehicleHandle veh);
extern int __cdecl Lua_PCall(lua_State *L, int nargs, int nresults, int errfunc);
extern "C" {
int __cdecl lua_toboolean(lua_State *L, int idx);
void __cdecl lua_settop(lua_State *L, int idx);
}

static inline VehicleEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

template <typename T>
static inline ServiceHandle<T> GetService(T * VehicleEngineDirectory::*member) {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return ServiceHandle<T>(g_Engine->*member);
}

static inline SimClock120Hz *GetSimClock() {
    return GetEngine()->m_simClock120Hz;
}

static inline NetworkClock *GetNetworkClock() {
    return GetEngine()->m_networkClock;
}

static inline VehicleComponentMgr *GetVehicleComponentMgr() {
    VehicleComponentMgr * volatile *slot = &GetEngine()->m_vehicleComponentMgr;
    return *slot;
}

static inline LaneTrackDataService *GetLaneTrackDataService() {
    return GetEngine()->m_laneTrackDataService;
}

#include "vehicle/GameVehicleTuningOverrides.h"
DSF_DECOMP_STATIC_ASSERT(sizeof(GameVehicleTuningOverrides) == 0x40, tuning_size);

struct GameVehicleTuningOverridesInit : GameVehicleTuningOverrides {
    GameVehicleTuningOverridesInit() {
        m_softnessOverride = 1.0f;
        m_damageReceivedMultiplier = 1.0f;
        m_damageDealtMultiplier = 1.0f;
        m_criticalDamageThresholdOverride = 1.0f;
        m_maxAllowedDamage = 1.0f;
        m_singleImpactDamageCap = 1.0f;
        m_forcedSteeringOverride = 0.0f;
        m_forwardSpeedCap = 80.0f;
        m_performanceMultiplier = 1.0f;
        m_physicsParam1 = 0.0f;
        m_physicsParam2 = 1.0f;
        m_emergencyBrakeDecelTime = -1.0f;
        m_emergencyBrakePrevSpeed = -1.0f;
        m_collisionDampingScale = 1.0f;
        m_postCollisionSpinDamping = 1.0f;
        m_flags.m_bits = 0;
    }
};

struct VehicleRenderVisualStateBase {
    Mat44f   m_renderWorldMatrix;     // +0x000 (+0x0F0)
    uint8_t  m_pad_040[0x168];
    uint32_t m_field1A8;              // +0x1A8 (+0x298)

    VehicleRenderVisualStateBase() : m_field1A8(0) {}
};

struct VehicleRenderVisualState {
    Mat44f   m_renderWorldMatrix;     // +0x000 (+0x0F0)
    uint8_t  m_pad_040[0x168];
    uint32_t m_field1A8;              // +0x1A8 (+0x298)
    uint8_t  m_pad_1AC[0x214];
    uint32_t m_paintColorRgb[3];      // +0x3C0 (+0x4B0)
    float    m_width;                 // +0x3CC (+0x4BC)
    float    m_height;                // +0x3D0 (+0x4C0)
    float    m_length;                // +0x3D4 (+0x4C4)
    uint8_t  m_pad_3D8[0x10];
    uint32_t m_field3E8;              // +0x3E8 (+0x4D8)
    uint32_t m_field3EC;              // +0x3EC (+0x4DC)
    uint8_t  m_pad_3F0[0x10];         // +0x3F0..+0x3FF (+0x4E0..+0x4EF)
};
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleRenderVisualState, m_field1A8) == 0x1A8, rvs_1a8);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleRenderVisualState, m_paintColorRgb) == 0x3C0, rvs_paint);
DSF_DECOMP_STATIC_ASSERT(offsetof(VehicleRenderVisualState, m_field3E8) == 0x3E8, rvs_3e8);
DSF_DECOMP_STATIC_ASSERT(sizeof(VehicleRenderVisualState) == 0x400, rvs_size);

struct PendingDamageBuffer {
    uint16_t m_entries[8];
    uint32_t m_count;

    void Clear() { m_count = 0; }
};

struct RenderStateField1A8 {
    uint32_t m_value;
    RenderStateField1A8() : m_value(0) {}
};

struct RenderStatePaintColor {
    int32_t m_rgb[3];
    RenderStatePaintColor() {
        m_rgb[0] = -1;
        m_rgb[1] = -1;
        m_rgb[2] = -1;
    }
};

struct VehicleRenderVisualStateInit {
    Mat44f                m_renderWorldMatrix; // +0x000
    uint8_t               m_pad_040[0x168];
    RenderStateField1A8   m_field1A8;          // +0x1A8
    uint8_t               m_pad_1AC[0x214];
    RenderStatePaintColor m_paintColor;        // +0x3C0
    float                 m_width;             // +0x3CC
    float                 m_height;            // +0x3D0
    float                 m_length;            // +0x3D4
    uint8_t               m_pad_3D8[0x10];
    uint32_t              m_field3E8;          // +0x3E8
    uint32_t              m_field3EC;          // +0x3EC
    uint8_t               m_pad_3F0[0x10];

    VehicleRenderVisualStateInit()
        : m_field3E8(0),
          m_field3EC(0) {}
};

struct VehicleShaderParams {
    bool8_t  m_hasCustom; // +0x00 (+0x5A4)
    uint8_t  m_pad[3];    // +0x01..+0x03
    uint32_t m_param1;    // +0x04 (+0x5A8)
};

struct VehicleShaderParamsDefault : VehicleShaderParams {
    VehicleShaderParamsDefault() {
        m_hasCustom = 0;
        m_param1 = 1;
    }
};

class GameVehicle {
public:
    virtual void VSlot00();

    Vec4f                         m_zapAttackGlowColor;      // +0x004
    Vec4f                         m_overrideGlowColor;       // +0x014
    Vec4f                         m_playerGlowColors[2];     // +0x024
    Mat44f                        m_cachedWorldMatrix;       // +0x044
    Vec4f                         m_cachedVelocity;          // +0x084
    Vec4f                         m_cachedAngularVelocity;   // +0x094
    uint8_t                       m_pad_0A4[0x0C];
    GameVehicleTuningOverrides    m_tuning;                  // +0x0B0..+0x0EF
    VehicleRenderVisualState      m_renderState;             // +0x0F0..+0x4EF
    float                         m_spawnTime;               // +0x4F0
    uint8_t                       m_pad_4F4[0x14];
    float                         m_cachedDamage;            // +0x508
    PendingDamageBuffer           m_pendingDamage;           // +0x50C..+0x51F
    float                         m_dirtValue;               // +0x520
    float                         m_lastCollisionHeading;    // +0x524
    float                         m_roleParam528;            // +0x528
    int32_t                       m_initSentinel52C;         // +0x52C
    uint32_t                      m_cachedLightMask;         // +0x530
    int32_t                       m_trailerAttachLuaRef;     // +0x534
    int32_t                       m_trailerDetachLuaRef;     // +0x538
    PtrHandle<DynamicVehicleActor>        m_dynamicActor;          // +0x53C
    void                                 *m_carrierActor;          // +0x540
    int32_t                               m_simMode;               // +0x544
    uint32_t                              m_visualLodHint;         // +0x548
    void                                 *m_controlProxyPlayer;    // +0x54C
    PtrHandle<VehicleCarrierControlProxy> m_controlProxyMode2;     // +0x550
    uint32_t                      m_controlMode;           // +0x554
    VehicleRenderDamageComponent         *m_renderDamageComponent; // +0x558
    PtrHandle<VehicleLightsComponent>     m_lightsComponent;       // +0x55C
    VehicleTrailComponent        *m_trailComponent;          // +0x560
    VehiclePulseOverlayComponent *m_pulseEffectComponent;    // +0x564
    void                         *m_zapFlashSlots[2];        // +0x568
    void                         *m_alertFxComponent;        // +0x570
    TowingLink                   *m_towingLink;              // +0x574
    VehicleSpatialRoadProxy          *m_spatialRoadProxy;        // +0x578
    float                         m_lastMatrixTime;          // +0x57C
    float                         m_lastVelocityTime;        // +0x580
    float                         m_lastAngularVelocityTime; // +0x584
    float                         m_cachedSpeed;             // +0x588
    float                         m_lastSpeedTime;           // +0x58C
    float                         m_cachedGroundDistance;    // +0x590
    float                         m_lastGroundCheckTime;     // +0x594
    GameVehicle                  *m_spatialNextVehicle;      // +0x598
    GameVehicle                  *m_spatialPrevVehicle;      // +0x59C
    int32_t                       m_spatialCellId;           // +0x5A0
    VehicleShaderParams           m_shaderParams;            // +0x5A4
    uint32_t                      m_modelId;                 // +0x5AC
    uint32_t                      m_luaRegistryId;           // +0x5B0
    VehicleSpec                  *m_vehicleSpec;             // +0x5B4
    uint32_t                      m_role;                    // +0x5B8
    uint32_t                      m_roleState5BC;            // +0x5BC
    uint32_t                      m_physicsPriority;         // +0x5C0
    uint16_t                      m_savedOccupantSlots[4];   // +0x5C4
    uint16_t                      m_occupantSlots[4];        // +0x5CC
    BitFlags16                    m_occupantSlotFlags;       // +0x5D4
    uint8_t                       m_cutsceneCtrlSyncFlags;   // +0x5D6
    uint8_t                       m_simModeLockMask;         // +0x5D7
    uint8_t                       m_hideReasonMask;          // +0x5D8
    uint8_t                       m_pad_5D9;
    uint8_t                       m_colourIndex;             // +0x5DA
    uint8_t                       m_initByte5DB;             // +0x5DB
    bool8_t                       m_zapAttackGlowEnabled;    // +0x5DC
    bool8_t                       m_playerGlowEnabled[2];    // +0x5DD
    bool8_t                       m_initialTransformPending; // +0x5DF
    uint8_t                       m_pad_5E0[0x02];
    bool8_t                       m_disableAllDamage;        // +0x5E2
    bool8_t                       m_damageVisualOverride;    // +0x5E3
    bool                          m_isBurntOut;              // +0x5E4
    bool8_t                       m_occupantsUpgraded;       // +0x5E5
    bool8_t                       m_isMotionKeyframed;       // +0x5E6
    bool8_t                       m_isActive;                // +0x5E7
    bool                          m_isGhost;                 // +0x5E8
    bool                          m_forceOpenPanels;         // +0x5E9
    bool8_t                       m_zapHighlightPassFlag;    // +0x5EA
    bool8_t                       m_isCutscenePhysicsLocked; // +0x5EB
    bool8_t                       m_damageGraceGuard;        // +0x5EC
    bool8_t                       m_hasValidTowedRenderMat;  // +0x5ED
    bool8_t                       m_flag5EE;                 // +0x5EE
    bool8_t                       m_hasDeletionListeners;    // +0x5EF
    bool                          m_sirenActive;             // +0x5F0
    uint8_t                       m_pad_5F1;
    bool8_t                       m_hasPendingVisualDamage;  // +0x5F2
    uint8_t                       m_pad_5F3;

    // External methods
    bool8_t GetPlayerVisFlag(int32_t playerIndex) const;
    int16_t GetOccupantModel(int32_t seatIndex) const;
    int16_t GetSavedOccupantModel(int32_t seatIndex) const;
    const Vec4f *GetVelocity();
    const Mat44f *RefreshWorldMatrix();
    bool ReleaseRoadTracker();
    void SetDirtValue(float dirt);
    void SetBurntOut(bool burntOut);
    void RestoreSavedOccupantModel(int32_t seatIndex);
    void ApplyVisualPanelStateFallback(uint32_t partId, int32_t state);
    void DetachTrailer(bool immediate);
    void UpdateSpatialProxy(float timeSec);
    Mat44f PredictTransformAndVelocity(float dt, Vec4f *outVelocity, bool flag);
    void ZapFlashSingle(int32_t slot, const Vec4f *color, int16_t fadeInFrames, int16_t holdFrames, int16_t fadeOutFrames, int32_t targetMode);
    void ApplyWorldMatrix(const Mat44f *mat);
    int32_t ExplodeSingle(uint32_t p2, float p3, float p4, bool p5, bool p6);
    void SwapModel(int32_t modelId, VehicleShaderParams shaderParams, bool flag);
    bool TransitionSimulationMode(int32_t simMode);
    void SetControlMode(uint32_t mode);

    // Inline helper
    const Mat44f *GetWorldMatrixInline() {
        float now = GetSimClock()->GetTime();
        if (now == m_lastMatrixTime) {
            return &m_cachedWorldMatrix;
        }
        m_lastMatrixTime = now;
        return RefreshWorldMatrix();
    }

    // Target methods
    GameVehicle();
    uint32_t GetSimMode() const;
    uint32_t GetModelId() const;
    uint32_t GetPhysicsPriority() const;
    bool8_t IsBurntOut() const;
    float GetDirtValue() const;
    GameVehicleTuningOverrides *GetTuningOverridesForControl();
    bool8_t AreOccupantsUpgraded() const;
    bool8_t GetInitialTransformPending() const;
    bool8_t IsGhost() const;
    bool8_t IsMotionKeyframedFlag() const;
    bool HasSpatialRoadProxy() const;
    void UnregisterDeletionListenerAlt(uint32_t luaRef);
    void ClearAllDeletionListeners();
    void ClearTrail(uint32_t trailType);
    void ClearAllTrails();
    void EnsureTrailComponent();
    void SetRenderVisibilityFlags(uint8_t mask);
    void SetVehicleIsGhost(bool isGhost);
    void SetGunTarget(GunTargetHandle targetId, const Vec4f *targetPos);
    const Vec4f *GetVelocityWithMaxAge(float maxAge);
    Vec4 GetVelocityAtTime(float time);
    void SetAngularVelocity(const Vec4f *angVel);
    void SetVelocitySingle(Vec4f vel);
    void SetVehicleRole(uint32_t role);
    VehicleShaderParams * GetShaderParams();
    VehicleRenderDamageComponent ** GetRenderComponent(VehicleRenderDamageComponent **out) const;
    TrailComponentHandle GetTrailComponent() const;
    VehiclePulseOverlayComponent ** GetPulseEffectComponent(VehiclePulseOverlayComponent **out) const;
    void SetPulseEffectComponent(VehiclePulseOverlayComponent *component);
    uint32_t GetHideFlagBit0() const;
    uint32_t GetHideFlagBit4() const;
    float GetSpeed();
    float GetSpeedAtTime(float time);
    const Mat44f *GetWorldMatrix();
    const Mat44f *GetWorldMatrixWithMaxAge(float maxAge);
    float GetHeading();
    void ResetDamageLocal();
    bool DowngradeOccupants(bool force);
    void ForceOpenPanels(int32_t state, uint32_t partId, float p4, uint32_t p5, uint32_t p6);
    void DetachTrailerIfDamageExceeds(float threshold);
    void SetTrail(uint32_t trailType, float p3, uint32_t p4, uint32_t p5, uint32_t p6);
    void SetHideFlagBit0(bool hide);
    void SetHideFlagBit3(bool hide);
    void SetHideFlagBit1(bool8_t hide);
    void SetHideFlagBit2(bool hide);
    void SetHideFlagBit4(bool hide);
    void SetIsGhost(bool isGhost);
    void SetVelocity(Vec4f vel);
    bool EnsureSpatialProxy();
    Mat44f GetInterpolatedWorldMatrix(float alpha);
    void ResetDamage();
    Mat44f PredictTransform(float dt, bool flag);
    Mat44f PredictTransformAndSpeed(float dt, float *outSpeed, bool flag);
    void ZapFlash(int32_t slot, const Vec4f *color, int16_t fadeInFrames, int16_t holdFrames, int16_t fadeOutFrames, int32_t targetMode);
    void SetWorldMatrix(const Mat44f *mat);
    int32_t Explode(int32_t targetScope, uint32_t p3, float p4, float p5, bool p6, bool p7);
    void SwapModelSimple(int32_t modelId);
    void RequestSimModeSingle(int32_t simMode, int32_t lockBit);
    void SwapModelPreservingKinematics(int32_t modelId, VehicleShaderParams shaderParams, bool flag);
    void SwapModelPreservingKinematicsDefault(int32_t modelId);
};

DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_tuning) == 0x0B0, gv_tuning);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_renderState) == 0x0F0, gv_render_state);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_spawnTime) == 0x4F0, gv_spawn);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_pendingDamage) == 0x50C, gv_pdc);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_roleParam528) == 0x528, gv_rp528);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_dva);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_simMode) == 0x544, gv_sim);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_trailComponent) == 0x560, gv_trail);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_towingLink) == 0x574, gv_tow);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lastMatrixTime) == 0x57C, gv_lmt);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lastVelocityTime) == 0x580, gv_lvt);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lastAngularVelocityTime) == 0x584, gv_lavt);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_cachedSpeed) == 0x588, gv_cspeed);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_lastSpeedTime) == 0x58C, gv_lst);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_shaderParams) == 0x5A4, gv_shader);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_role) == 0x5B8, gv_role);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_roleState5BC) == 0x5BC, gv_rstate);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_physicsPriority) == 0x5C0, gv_prio);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_occupantSlotFlags) == 0x5D4, gv_occflags);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_simModeLockMask) == 0x5D7, gv_lockmask);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_hideReasonMask) == 0x5D8, gv_hidemask);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isActive) == 0x5E7, gv_active);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isGhost) == 0x5E8, gv_ghost);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_damageGraceGuard) == 0x5EC, gv_dgg);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_hasDeletionListeners) == 0x5EF, gv_dellist);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_hasPendingVisualDamage) == 0x5F2, gv_hpvd);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_controlProxyMode2) == 0x550, gv_control_mode2);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_spatialRoadProxy) == 0x578, gv_road_proxy);
#endif
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_modelId) == 0x5AC, gv_offset_5AC);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isBurntOut) == 0x5E4, gv_offset_5E4);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_dirtValue) == 0x520, gv_offset_520);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_occupantsUpgraded) == 0x5E5, gv_offset_5E5);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_initialTransformPending) == 0x5DF, gv_offset_5DF);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_isMotionKeyframed) == 0x5E6, gv_offset_5E6);
DSF_DECOMP_STATIC_ASSERT(sizeof(GameVehicle) == 0x5F4, gv_size);

#include "common/UncheckedIteratorTag.h"

template <typename T>
struct FixedArrayIter {
    T *m_ptr;
    T &operator*() const { return *m_ptr; }
    FixedArrayIter &operator++() {
        ++m_ptr;
        return *this;
    }
    FixedArrayIter operator++(int) {
        FixedArrayIter tmp = *this;
        ++m_ptr;
        return tmp;
    }
    bool operator==(const FixedArrayIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const FixedArrayIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

template <typename T, int Capacity>
struct FixedArray {
    T        m_data[Capacity];
    uint32_t m_count;

    FixedArrayIter<T> EraseRange(FixedArrayIter<T> first, FixedArrayIter<T> last);
};

class VehicleSwapMgr {
public:
    int32_t ShouldCancelSwapLua(VehicleHandle veh);
};

#define DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(cond, name) typedef char dsf_game_veh_kinematics_sa_##name[(cond) ? 1 : -1]
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(sizeof(PendingDamageBuffer) == 0x14, PendingDamageBuffer_size);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(PendingDamageBuffer, m_entries) == 0, PendingDamageBuffer_m_entries);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(PendingDamageBuffer, m_count) == 0x10, PendingDamageBuffer_m_count);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(sizeof(VehicleRenderVisualStateInit) == 0x400, VehicleRenderVisualStateInit_size);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(sizeof(VehicleShaderParams) == 8, VehicleShaderParams_size);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleShaderParams, m_hasCustom) == 0, VehicleShaderParams_m_hasCustom);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleShaderParams, m_param1) == 4, VehicleShaderParams_m_param1);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleRenderVisualStateBase, m_renderWorldMatrix) == 0, VehicleRenderVisualStateBase_m_renderWorldMatrix);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleRenderVisualStateBase, m_field1A8) == 0x1A8, VehicleRenderVisualStateBase_m_field1A8);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(sizeof(VehicleLightsComponent) == 0x2C0, VehicleLightsComponent_size);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleCellList, m_count) == 0x4, VehicleCellList_m_count);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(VehicleCellList, m_head) == 0x8, VehicleCellList_m_head);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(GameVehicle, m_playerGlowEnabled) == 0x5DD, GameVehicle_m_playerGlowEnabled);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(GameVehicle, m_occupantSlots) == 0x5CC, GameVehicle_m_occupantSlots);
DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT(offsetof(GameVehicle, m_savedOccupantSlots) == 0x5C4, GameVehicle_m_savedOccupantSlots);
#undef DSF_GAME_VEH_KINEMATICS_STATIC_ASSERT

DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_renderDamageComponent) == 0x558, GameVehicle_m_renderDamageComponent);
DSF_DECOMP_STATIC_ASSERT(offsetof(GameVehicle, m_pulseEffectComponent) == 0x564, GameVehicle_m_pulseEffectComponent);

#endif // DSF_DECOMP_GAME_VEHICLE_KINEMATICS_H
