#ifndef DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H
#define DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "audio/SoundAmbienceOverrideService.h"
#include "zap/ZapShieldZoneMgr.h"
#include <windows.h>
#include <stdlib.h>
#include <intrin.h>
#include <new>
#include <algorithm>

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
// ProjectedQuadPool & VehicleEffectsRenderManager
// =========================================================================

class ProjectedQuadPool {
public:
    void AddOrientedQuad(const float *quadParams, float priority);
};

class VehicleEffectsRenderManager {
public:
    ProjectedQuadPool *m_quadPool0; // +0x00
    ProjectedQuadPool *m_quadPool1; // +0x04

    void AddOrientedQuadSecondary(const float *quadParams, float priority);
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

class GraphicsManager {
public:
    void UpdateDynamicMeshBuffers(uint64_t *meshHandle, uint32_t vertexCount, uint32_t indexCount, PtrArg<VehicleShadowMeshDesc> desc);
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

class VehicleShadowInstance {
public:
    uint8_t              m_pad_00[0x40];
    Vec4f                m_aabbMin;           // +0x40
    Vec4f                m_aabbMax;           // +0x50
    Vec4f                m_footprintExtents;  // +0x60
    uint8_t              m_pad_70[0x10];
    uint64_t             m_atlasHandle;       // +0x80
    VehicleShadowTarget *m_heightGridTarget;  // +0x88
    GameVehicle         *m_vehicle;           // +0x8C
    uint8_t              m_pad_90[0x04];
    float                m_terrainError;      // +0x94
    float                m_zCenterOffset;     // +0x98
    float                m_minGroundY;        // +0x9C
    int8_t               m_evalCooldownTicks; // +0xA0
    bool8_t              m_flagA1;            // +0xA1
    bool8_t              m_boundsValid;       // +0xA2
    bool8_t              m_airborneOrFlipped; // +0xA3
    bool8_t              m_forceDynamicGrid;  // +0xA4
    uint8_t              m_pad_A5[3];

    ~VehicleShadowInstance();
    void Init(uint64_t atlasHandle, GameVehicle *vehicle);
};

struct RenderListSentinel {
    RenderListSentinel *m_next; // +0x00
    RenderListSentinel *m_prev; // +0x04
};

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

class RenderListNodeBase : public RenderListLinkBase {
public:
    __forceinline RenderListNodeBase(void (*callback)())
        : RenderListLinkBase(callback) {}

    virtual ~RenderListNodeBase() {}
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

class ScriptedBuffer {
public:
    uint8_t m_data[0xE8];

    ~ScriptedBuffer();
};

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
    uint8_t                 m_pad_00[0x48];
    PlayerAbilityController m_abilityControllers[2]; // +0x48..+0x520
};

class IVirtualServiceVt0C {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual ~IVirtualServiceVt0C() {} // +0x0C
};

struct TrivialServiceSlot {
    uint8_t m_dummy;
};

#define DECLARE_DTOR_SERVICE(Name) \
    class Name { \
    public: \
        ~Name(); \
    }

DECLARE_DTOR_SERVICE(RoadSpawnSearchManager);
DECLARE_DTOR_SERVICE(Garages);
class AssistManager { public: virtual ~AssistManager(); };  // See world/OrphanageAssist.h
DECLARE_DTOR_SERVICE(FollowVehicleController);
DECLARE_DTOR_SERVICE(FelonyVehicleSpawnManager);
DECLARE_DTOR_SERVICE(RouteArrowsManager);
DECLARE_DTOR_SERVICE(RaceManager);
DECLARE_DTOR_SERVICE(OnlineRaceManager);
DECLARE_DTOR_SERVICE(CheckpointTracker);
DECLARE_DTOR_SERVICE(PauseMenuInputController);
DECLARE_DTOR_SERVICE(CityLockManager);
DECLARE_DTOR_SERVICE(ZapAutoPilot);
DECLARE_DTOR_SERVICE(GameplayTracking);
DECLARE_DTOR_SERVICE(AISessionService);
DECLARE_DTOR_SERVICE(NetworkTrafficNoMansLand);
DECLARE_DTOR_SERVICE(SNVEventSyncComponentMgr);
DECLARE_DTOR_SERVICE(SNVPhysicsSyncComponentMgr);
DECLARE_DTOR_SERVICE(EngineSlot2F4Service);
DECLARE_DTOR_SERVICE(OutdoorAudioManager);
DECLARE_DTOR_SERVICE(OutdoorAtrdSpawner);
DECLARE_DTOR_SERVICE(BillboardManager);
DECLARE_DTOR_SERVICE(GameMusicManager);
DECLARE_DTOR_SERVICE(SoundEnvironmentOverrideService);
DECLARE_DTOR_SERVICE(VoiceAudioStream);
DECLARE_DTOR_SERVICE(ZapController);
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

#endif // DSF_DECOMP_VEHICLE_SHADOW_ENGINE_SLOTS_H
