#ifndef DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H
#define DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H

#define _HAS_EXCEPTIONS 0
#include "vehicle/GameVehicleHandle.h"
#include "audio/OutdoorAudioManager.h"
#include "audio/AudioOverrideSettings.h"
#include "network/ScriptedBuffer.h"
#include "dsf_decomp.h"
#include "core/Garages.h"
#include "citylock/CityLockManager.h"
#include "citylock/RouteArrowsManager.h"
#include "citylock/GameplayTracking.h"
#include "audio/SoundAmbienceOverrideService.h"
#include "zap/ZapAutoPilot.h"
#include "zap/ZapShieldZoneMgr.h"
#include "fx/ProjectedQuadPool.h"
#include "render/DynamicMeshFillCallbackRef.h"
#include <windows.h>
#include <stdlib.h>
#include <intrin.h>
#include <new>
#include <algorithm>

#include <stddef.h>

// Forward declarations
class Engine;
class GraphicsManager;
class ShiftRenderOwner;
class GameVehicle;
class VehicleShadowInstance;
class VehicleShadowManager;

// External globals
extern Engine *g_Engine;

// External C / engine functions
extern Engine * __cdecl Engine_GetSingleton();
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern uint32_t __cdecl ObjectPool_GetFreeCount(uint32_t poolId);
extern void __cdecl ObjectPool_Destroy(uint32_t poolId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern void __cdecl ClassFactory_MakeObject(VehicleShadowInstance **outObj, uint32_t classId);

template <typename T>
struct PtrArg {
    T *ptr;

    PtrArg(T *p) : ptr(p) {}
    PtrArg(const PtrArg &other) : ptr(other.ptr) {}
};

struct ShadowInstanceHandle {
    VehicleShadowInstance *ptr;

    ShadowInstanceHandle() {}
    ShadowInstanceHandle(VehicleShadowInstance *p) : ptr(p) {}
    ShadowInstanceHandle(const ShadowInstanceHandle &other) : ptr(other.ptr) {}
};

struct MeshHandleParts {
    uint32_t          lo;
    volatile uint32_t hi;
};

struct ShadowPtrIter {
    VehicleShadowInstance **ptr;

    ShadowPtrIter() {}
    ShadowPtrIter(VehicleShadowInstance **p) : ptr(p) {}
    ptrdiff_t operator-(const ShadowPtrIter &rhs) const { return ptr - rhs.ptr; }
    ShadowPtrIter operator+(ptrdiff_t n) const { return ShadowPtrIter(ptr + n); }
    ShadowPtrIter operator-(ptrdiff_t n) const { return ShadowPtrIter(ptr - n); }
};

typedef bool (__cdecl *ShadowPtrCompareFn)(VehicleShadowInstance *const &, VehicleShadowInstance *const &);

extern void __cdecl StdSort_MedianOfThree_Ptr32(
    ShadowPtrIter a, ShadowPtrIter b, ShadowPtrIter c, ShadowPtrCompareFn pred);

// =========================================================================
// Fixed-capacity Array Container (raw storage so uninitialized slots have no ctor/dtor)
// =========================================================================

template <typename T, uint32_t Capacity>
class FixedArray {
public:
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_size;

    __forceinline T *Data() {
        return reinterpret_cast<T *>(m_storage);
    }

    __forceinline T *Begin() { return Data(); }
    __forceinline T *End() { return Data() + m_size; }

    __forceinline FixedArray() : m_size(0) {}

    static __forceinline void DestroyRange(T *first, T *last) {
        while (first != last) {
            (first++)->~T();
        }
    }

    __forceinline ~FixedArray() {
        T *first = Data();
        DestroyRange(first, first + m_size);
    }

    __declspec(noinline) void Clear();
    void Resize(uint32_t newSize, const T &fillVal);
    static void FillCopy(const T &fillVal, T *first, T *last);

    __forceinline void PushBack(const T &val) {
        T *slot = &Data()[m_size];
        if (slot != NULL) {
            new (slot) T(val);
        }
        ++m_size;
    }

    __forceinline void Erase(T *pos) {
        T *dst = pos;
        T *src = pos + 1;
        T *end = Data() + m_size;
        for (; src != end; ++src, ++dst) {
            *dst = *src;
        }
        --m_size;
    }
};

// =========================================================================
// VehicleShadowMeshDesc, RenderBoundsBox, ShiftRequestManager, GraphicsManager
// =========================================================================

class VehicleShadowMeshDesc {
public:
    void    *m_vtable;   // +0x00
    uint16_t m_gridCols; // +0x04
    uint16_t m_gridRows; // +0x06

    VehicleShadowMeshDesc(uint16_t cols, uint16_t rows);
    uint32_t GetVertexCount() const;
    uint32_t GetIndexCount() const;
};

class __declspec(align(8)) GraphicsManager {
public:
    void **m_vftable; // +0x00
    void UpdateDynamicMeshBuffers(const uint64_t *meshHandle, uint32_t vertexCount, uint32_t indexCount, DynamicMeshFillCallbackRef desc);
    void ReleaseDynamicMesh(uint64_t uid);
};

struct RenderBoundsBox {
    Vec4f m_origin;         // +0x00
    Vec4f m_axisExtents[3]; // +0x10

    void InitFromMinMax(Vec4f minCorner, Vec4f maxCorner);
};

struct DynamicRenderSubmission {
    RenderBoundsBox        m_bounds;   // +0x00
    uint32_t               m_flags;    // +0x40
    VehicleShadowInstance *m_userData; // +0x44
    uint32_t               m_pad48[2]; // +0x48..+0x4F (total 0x50 bytes)
};

class ShiftRequestManager {
public:
    void SubmitDynamicObject(DynamicRenderSubmission *submission, VehicleShadowManager *owner);
};

class ShiftRenderOwner {
public:
    uint8_t             m_pad_00[0x40];
    ShiftRequestManager m_requestManager; // +0x40

    void ResetSectorStateStorage();
};

// =========================================================================
// VehicleShadowInstance, VehicleShadowTarget, RenderListNode, VehicleShadowManager
// =========================================================================

struct VehicleShadowTarget {
    uint32_t m_data[0x40]; // 0x100 bytes

    ~VehicleShadowTarget();
};

#include "vehicle/VehicleShadowInstance.h"

#include "world/RenderListSentinel.h"

extern RenderListSentinel g_VehicleShadowManager_ListHead;
extern void __cdecl VehicleShadowManager_RenderCallback();

class RenderListLinkBase {
public:
    RenderListSentinel *m_next;     // +0x04 in RenderListNodeBase
    RenderListSentinel *m_prev;     // +0x08 in RenderListNodeBase
    void              (*m_callback)(); // +0x0C in RenderListNodeBase

    __forceinline RenderListLinkBase(void (*callback)())
        : m_callback(callback) {
        m_prev = g_VehicleShadowManager_ListHead.m_prev;
        m_next = &g_VehicleShadowManager_ListHead;
        g_VehicleShadowManager_ListHead.m_prev->m_next = reinterpret_cast<RenderListSentinel *>(this);
        g_VehicleShadowManager_ListHead.m_prev = reinterpret_cast<RenderListSentinel *>(this);
    }

    __forceinline ~RenderListLinkBase() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
    }
};

class RenderListNodeVBase { public: virtual ~RenderListNodeVBase() {} };
class RenderListNodeBase : public RenderListLinkBase, public RenderListNodeVBase { public:
    __forceinline RenderListNodeBase(void (*callback)())
        : RenderListLinkBase(callback) {}

    // Pure polymorphic base at +0x00 is RenderListNodeVBase (0x00DE2390 / 0x00591AF0).
};

class VehicleShadowManager : public RenderListNodeBase {
public:
    union {
        uint64_t        m_atlasTextureHandle;    // +0x10
        MeshHandleParts m_atlasTextureHandlePts; // +0x10
    };
    FixedArray<VehicleShadowInstance *, 64> m_instances;      // +0x18..+0x11B
    FixedArray<VehicleShadowTarget, 2>      m_renderTargets;  // +0x11C..+0x31F
    uint32_t                                m_tickPhaseMod24; // +0x320

    __forceinline VehicleShadowManager()
        : RenderListNodeBase(&VehicleShadowManager_RenderCallback)
        , m_atlasTextureHandle(~0ULL)
        , m_tickPhaseMod24(0) {}

    virtual ~VehicleShadowManager();

    ShadowInstanceHandle CreateInstance(GameVehicle *vehicle);
    void RebuildGpuMeshBuffers();
    __declspec(noinline) void Shutdown();
    void DestroyInstance(ShadowInstanceHandle *handle);
    void SubmitRenderables();
    VehicleShadowManager *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// SimWorldSession
// =========================================================================

class SimWorldSession {
public:
    int64_t  m_sessionStartQpc;      // +0x08 (auto-aligned after vptr)
    void    *m_trafficSettingsTable; // +0x10

    SimWorldSession();
    virtual ~SimWorldSession() {}
};

// =========================================================================
// Engine Service Slot Classes & Pool Destroyers
// =========================================================================


class ScriptedBufferPool {
public:
    uint8_t        m_pad_0000[0xC08];
    ScriptedBuffer m_buffers[255]; // +0xC08..+0xF320
};

class PlayerAbilityController {
public:
    uint8_t m_data[0x26C];

    ~PlayerAbilityController();
};

class PlayerControlMgr {
public:
    uint32_t                m_pad_00[0x12];
    PlayerAbilityController m_abilityControllers[2]; // +0x48..+0x520
};

class IVirtualServiceVt0C {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual ~IVirtualServiceVt0C() {} // +0x0C
};

#define DECLARE_DTOR_SERVICE(Name) \
    class Name { \
    public: \
        ~Name(); \
    }

struct LuaVec4f;
class RoadSpawnScorerBase;
struct RoadSpawnCandidateArray;
struct RoadSpawnCandidate;

class RoadSpawnSearchManager {
public:
    ~RoadSpawnSearchManager();
    void CollectCandidates(
        LuaVec4f origin,
        float maxRadius,
        float targetDist,
        RoadSpawnScorerBase *scorer,
        uint32_t flags,
        RoadSpawnCandidateArray *outCandidates);
    bool SelectBestCandidate(
        RoadSpawnScorerBase *scorer,
        RoadSpawnCandidateArray *candidates,
        RoadSpawnCandidate *outBest);
};
class AssistManager { public: virtual ~AssistManager(); };  // See world/OrphanageAssist.h
DECLARE_DTOR_SERVICE(FollowVehicleController);
struct FelonySpawnModelEntry;
struct RaceHandle;
struct VehicleHandle;

class FelonyVehicleSpawnManager {
public:
    ~FelonyVehicleSpawnManager();
    FelonySpawnModelEntry *AddModelType(uint32_t modelId, float weight);
    uint32_t PickRandomModelUID();
};

class RaceManager {
public:
    ~RaceManager();
    RaceHandle FindRaceById(const int32_t &raceId) const;
    RaceHandle FindRaceById(const uint32_t &raceId) const;
    void RemoveRace(const uint32_t &raceId);
};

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
DECLARE_DTOR_SERVICE(CheckpointTracker);
DECLARE_DTOR_SERVICE(PauseMenuInputController);
DECLARE_DTOR_SERVICE(AISessionService);
#include "network/TrafficNoMansLand.h"
class SNVEventSyncComponent;
class SNVPhysicsSyncComponent;

class SNVEventSyncComponentMgr {
public:
    ~SNVEventSyncComponentMgr();
    void ReleaseComponent(SNVEventSyncComponent *comp);
};

class SNVPhysicsSyncComponentMgr {
public:
    ~SNVPhysicsSyncComponentMgr();
    void UnregisterComponent(SNVPhysicsSyncComponent *comp);
};
DECLARE_DTOR_SERVICE(EngineSlot2F4Service);

DECLARE_DTOR_SERVICE(OutdoorAtrdSpawner);
#include "world/BillboardManager.h"

class VoiceAudioStream {
public:
    bool8_t  m_initialized;           // +0x00000
    uint8_t  m_pad01[3];              // +0x00001..+0x00003
    uint32_t m_gameObjId;             // +0x00004
    uint32_t m_playingId;             // +0x00008
    uint8_t  m_pcmRingBuffer[0x18000];// +0x0000C..+0x1800B
    uint32_t m_writeIndex;            // +0x1800C
    uint32_t m_readIndex;             // +0x18010
    int32_t  m_availableWriteSamples; // +0x18014

    ~VoiceAudioStream();
    void Initialize();
    void Shutdown();
    void Stop();
    void Start();
};
#define DSF_VSE_STATIC_ASSERT(cond, name) typedef char dsf_vse_sa_##name[(cond) ? 1 : -1]
DSF_VSE_STATIC_ASSERT(offsetof(VoiceAudioStream, m_gameObjId) == 0x04, voice_audio_stream_game_obj_id);
#undef DSF_VSE_STATIC_ASSERT
class GameVehicle;
template <typename T> class WeakHandle;

class ZapController {
public:
    ~ZapController();
    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
    GameVehicleHandle GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};
DECLARE_DTOR_SERVICE(PlayerVehicleMgr);

#undef DECLARE_DTOR_SERVICE

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            void                       *m_filesystemIoService; // +0x000
            uint8_t                     m_pad_004[0x08];
            GraphicsManager            *m_graphicsManager;     // +0x00C
            uint8_t                     m_pad_010[0x04];
            ShiftRenderOwner * volatile m_shiftRenderOwner;    // +0x014
        };
    };

    static Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }
};

#define DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(cond, name) typedef char dsf_veh_shadow_eng_slots_sa_##name[(cond) ? 1 : -1]
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(RenderBoundsBox) == 0x40, RenderBoundsBox_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(RenderBoundsBox, m_origin) == 0, RenderBoundsBox_m_origin);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(RenderBoundsBox, m_axisExtents) == 0x10, RenderBoundsBox_m_axisExtents);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(VehicleShadowInstance) == 0xA8, VehicleShadowInstance_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(VehicleShadowInstance, m_aabbMin) == 0x40, VehicleShadowInstance_m_aabbMin);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(VehicleShadowInstance, m_atlasHandle) == 0x80, VehicleShadowInstance_m_atlasHandle);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(VehicleShadowInstance, m_vehicle) == 0x8C, VehicleShadowInstance_m_vehicle);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(VehicleShadowInstance, m_forceDynamicGrid) == 0xA4, VehicleShadowInstance_m_forceDynamicGrid);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(VehicleShadowManager) == 0x328, VehicleShadowManager_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(SimWorldSession) == 0x18, SimWorldSession_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(DynamicRenderSubmission) == 0x50, DynamicRenderSubmission_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(DynamicRenderSubmission, m_bounds) == 0, DynamicRenderSubmission_m_bounds);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(DynamicRenderSubmission, m_flags) == 0x40, DynamicRenderSubmission_m_flags);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(DynamicRenderSubmission, m_userData) == 0x44, DynamicRenderSubmission_m_userData);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(ShiftRenderOwner, m_requestManager) == 0x40, ShiftRenderOwner_m_requestManager);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(ScriptedBuffer) == 0xE8, ScriptedBuffer_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(ScriptedBufferPool) == 0xF320, ScriptedBufferPool_size);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(ScriptedBufferPool, m_buffers) == 0xC08, ScriptedBufferPool_m_buffers);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(offsetof(PlayerControlMgr, m_abilityControllers) == 0x48, PlayerControlMgr_m_abilityControllers);
DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT(sizeof(Garages) == 0x1C0, Garages_size);
#undef DSF_VEH_SHADOW_ENG_SLOTS_STATIC_ASSERT


class HeliCam {
public:
    uint8_t pad0000[0x2898];
    float scan_rate_per_tick;
    uint8_t pad289C[4];
    uint32_t in_vehicle_ticks;
    uint32_t max_time_in_vehicle_ticks;
    uint8_t pad28A8[4];
    uint32_t max_time_before_losing_vehicle_ticks;
    uint8_t pad28B0[0x0C];
    int32_t state;
    float cursor_friction;
    float cursor_accel_scale;
    float cursor_max_step;
    Vec4f cursor_accel;
    Vec4f cursor_vel;
    Vec4f cursor_screen_pos;
    uint8_t pad28FC[4];
    bool8_t in_vehicle_timer_paused;
    uint8_t pad2901[4];
    bool8_t scan_locked_out;

    void SoundStarted();
    void SoundStopped();
    void BlockScan(bool8_t locked);
    void TickInVehicleTimer();
    void ResetCursorState();
    void SetScanSpeed(float value);
    void SetCursorAcceleration(float value);
    void SetCursorFriction(float value);
    void SetCursorMaxVelocity(float value);
    void DisableUserControl();

    void SetMaxTimeInVehicle(float seconds);
    void SetMaxTimeBeforeLosingVehicle(float seconds);
};

DSF_LAYOUT_ASSERT(offsetof(HeliCam, max_time_in_vehicle_ticks) == 0x28A4, heli_time_in_vehicle);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, max_time_before_losing_vehicle_ticks) == 0x28AC, heli_time_to_loss);

DSF_LAYOUT_ASSERT(offsetof(HeliCam, scan_rate_per_tick) == 0x2898, HeliCam_scan_rate_per_tick);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, state) == 0x28BC, HeliCam_state);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_friction) == 0x28C0, HeliCam_cursor_friction);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_accel_scale) == 0x28C4, HeliCam_cursor_accel_scale);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_max_step) == 0x28C8, HeliCam_cursor_max_step);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, in_vehicle_timer_paused) == 0x2900, HeliCam_in_vehicle_timer_paused);

DSF_LAYOUT_ASSERT(offsetof(HeliCam, in_vehicle_ticks) == 0x28A0, HeliCam_in_vehicle_ticks);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_accel) == 0x28CC, HeliCam_cursor_accel);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_vel) == 0x28DC, HeliCam_cursor_vel);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, cursor_screen_pos) == 0x28EC, HeliCam_cursor_screen_pos);
DSF_LAYOUT_ASSERT(offsetof(HeliCam, scan_locked_out) == 0x2905, HeliCam_scan_locked_out);

#endif // DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H
