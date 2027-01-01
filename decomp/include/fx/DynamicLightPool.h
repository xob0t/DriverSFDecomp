#ifndef DSF_DECOMP_DYNAMIC_LIGHT_POOL_H
#define DSF_DECOMP_DYNAMIC_LIGHT_POOL_H

#include "common/EngineServiceSlot.h"
#include "render/RenderFrameCounter.h"
#include "render/RenderStateStack.h"
#include "dsf_decomp.h"
#include "common/VehicleDeletionListener.h"
#include "fx/ProjectedQuadPool.h"
#include "render/ShaderParamBlock.h"
#include "render/DynamicMeshFillCallbackRef.h"
#include <string.h>
#include <utility>
#include <iterator>

#include <stddef.h>

// Forward declarations
class Engine;
struct GraphicsManager;
struct GameVehicle;
struct DynamicLightPoolManager;
struct DynamicLightBucket;
struct DynamicLightEntry;
struct DynamicLightDesc;
struct DynamicLightGeometryBuilder;
struct RenderBoundsBox;
struct DebrisManager;
struct DebrisTransformBuffer;

// 4-byte handle wrapper (Reflections intrusive/weak pointer passed by value)
template <typename T>
struct PtrHandle {
    T *ptr;
    PtrHandle() {}
    PtrHandle(T *p) : ptr(p) {}
    template <typename U>
    PtrHandle(U *p) : ptr(p) {}
    PtrHandle(const PtrHandle &o) : ptr(o.ptr) {}
};

// Empty iterator category / checked-iterator tag
struct EmptyIterCatTag {
    uint8_t dummy;
};

// Helper to construct a Vec4f temporary on stack
inline Vec4f MakeVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// External engine / runtime helpers
struct __declspec(align(8)) GraphicsManager {
    void **m_vftable; // +0x00
    void UpdateDynamicMeshBuffers(const uint64_t *handle, uint32_t a, uint32_t b, DynamicMeshFillCallbackRef builder);
    void ReleaseDynamicMesh(uint64_t handle);
};

class Engine {
public:
    uint8_t                    pad_00[0x0C];
    GraphicsManager * volatile graphics_manager; // +0x0C
};

extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

inline Engine *GetEngineSingleton() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

inline GraphicsManager *GetGraphicsManager() {
    return GetEngineSingleton()->graphics_manager;
}

extern void __cdecl GameAllocator_Free(void *ptr);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);

extern ShaderParamBlock *__cdecl ShaderParamBlock_AllocFromFrameArena_00BA96B0(uint32_t capacity);
extern uint32_t g_ProjectedQuadShaderParamA_Handle;
extern uint32_t g_ProjectedQuadShaderParamB_Handle;

extern void *vftable_DynamicLightGeometryBuilder;

// External comparison function for DynamicLightEntry sort
typedef bool (__cdecl *DynamicLightEntryPred)(const DynamicLightEntry &, const DynamicLightEntry &);
extern bool __cdecl DynamicLightEntry_CompareRemainingTicks(const DynamicLightEntry &a, const DynamicLightEntry &b);

// 16-byte SIMD vector with explicit ctor and Vec4f-backed assignment (matches VC9 DynamicLightDesc ctor codegen)
struct Vec4Op {
    Vec4f v;
    Vec4Op() {}
    Vec4Op(float a, float b, float c, float d) {
        v.x = a;
        v.y = b;
        v.z = c;
        v.w = d;
    }
    Vec4Op &operator=(const Vec4Op &rhs) {
        v = rhs.v;
        return *this;
    }
    Vec4Op &operator=(const Vec4f &rhs) {
        v = rhs;
        return *this;
    }
};

// DynamicLightDesc (0x44 bytes)
struct DynamicLightDesc {
    int32_t      light_id;             // +0x00
    Vec4Op       local_position;       // +0x04
    Vec4Op       color_rgba;           // +0x14
    Vec4Op       direction_or_params;  // +0x24
    GameVehicle *attached_vehicle;     // +0x34
    float        intensity_or_radius;  // +0x38
    float        duration_seconds;     // +0x3C
    uint32_t     bucket_index;         // +0x40

    DynamicLightDesc();
};

// DynamicLightEntry (0x58 bytes)
struct DynamicLightEntry {
    DynamicLightDesc desc;             // +0x00 (0x44 bytes)
    Vec4f            world_position;   // +0x44 (0x10 bytes)
    int16_t          remaining_ticks;  // +0x54 (2 bytes + 2 bytes tail pad)

    DynamicLightEntry &operator=(const DynamicLightEntry &rhs) {
        memcpy(&desc, &rhs.desc, sizeof(desc));
        world_position = rhs.world_position;
        remaining_ticks = rhs.remaining_ticks;
        return *this;
    }
};

// 4-byte random-access iterator class (with ctor -> returned via sret in EraseRange)
struct DynamicLightIter {
    DynamicLightEntry *ptr;

    DynamicLightIter() : ptr(0) {}
    DynamicLightIter(DynamicLightEntry *p) : ptr(p) {}

    DynamicLightEntry &operator*() const { return *ptr; }
    DynamicLightEntry *operator->() const { return ptr; }
    DynamicLightEntry &operator[](int32_t idx) const { return ptr[idx]; }

    DynamicLightIter &operator++() { ++ptr; return *this; }
    DynamicLightIter &operator--() { --ptr; return *this; }
    DynamicLightIter &operator+=(int32_t n) { ptr += n; return *this; }
    DynamicLightIter &operator-=(int32_t n) { ptr -= n; return *this; }

    DynamicLightIter operator+(int32_t n) const { DynamicLightIter tmp = *this; return tmp += n; }
    DynamicLightIter operator-(int32_t n) const { DynamicLightIter tmp = *this; return tmp -= n; }
    int32_t operator-(const DynamicLightIter &rhs) const { return static_cast<int32_t>(ptr - rhs.ptr); }

    bool operator==(const DynamicLightIter &rhs) const { return ptr == rhs.ptr; }
    bool operator!=(const DynamicLightIter &rhs) const { return ptr != rhs.ptr; }
};

// 4-byte POD random-access iterator (no user-defined ctor -> returned in EAX)
struct DynamicLightPodIter {
    DynamicLightEntry *ptr;

    static DynamicLightPodIter make(DynamicLightEntry *p) {
        DynamicLightPodIter it;
        it.ptr = p;
        return it;
    }

    DynamicLightEntry &operator*() const { return *ptr; }
    DynamicLightPodIter &operator--() { --ptr; return *this; }
    DynamicLightPodIter operator-(int32_t n) const { return make(ptr - n); }
    int32_t operator-(const DynamicLightPodIter &rhs) const { return static_cast<int32_t>(ptr - rhs.ptr); }
    bool operator!=(const DynamicLightPodIter &rhs) const { return ptr != rhs.ptr; }
};

inline DynamicLightPodIter CheckedBase(DynamicLightPodIter &it) {
    return it;
}

// External partition helpers (not in our 42-function batch)
extern std::pair<uint16_t *, uint16_t *> __cdecl Std_UnguardedPartition_UInt16(uint16_t *first, uint16_t *last);
extern void __cdecl Std_SortIntro_DynamicLightEntry(DynamicLightIter first, DynamicLightIter last, int32_t ideal, DynamicLightEntryPred pred);

// Multiple-inheritance base hierarchy for DynamicLightPoolManager
struct IntrusiveListLink {
    IntrusiveListLink *next;
    IntrusiveListLink *prev;
};

struct IntrusiveRenderNode {
    IntrusiveListLink *list_next;       // +0x0008 (shifted after polymorphic bases in MSVC x86!)
    IntrusiveListLink *list_prev;       // +0x000C
    void              *render_callback; // +0x0010

    ~IntrusiveRenderNode() {
        list_prev->next = list_next;
        list_next->prev = list_prev;
    }
};

struct IRenderServiceBase {
    virtual ~IRenderServiceBase() {}
};

class IDynamicLightVehicleListener : public IActiveLifeBehaviour {
public:
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

// GameVehicle stub
struct GameVehicle {
    void *m_vftable; // +0x00
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

// RenderView virtual interface
#include "render/RenderView.h"

// 20-byte draw state struct used in ProjectedQuadPool::Draw
struct QuadDrawOptions {
    uint32_t mode;       // +0x00 (5)
    uint32_t flags;      // +0x04 (0)
    uint8_t  b08;        // +0x08 (0)
    uint8_t  pad09;      // +0x09
    uint16_t w0A;        // +0x0A (0)
    uint16_t w0C;        // +0x0C (0)
    uint16_t w0E;        // +0x0E (0)
    uint16_t w10;        // +0x10 (0)
    uint8_t  b12;        // +0x12 (0)
    uint8_t  pad13;      // +0x13
};

// 0x1C-byte geometry builder stack object
struct DynamicLightGeometryBuilder {
    uint32_t field_04;      // +0x04
    uint8_t  pad_08[0x14];  // +0x08..+0x1B

    virtual void Build();
    DynamicLightGeometryBuilder() : field_04(0) {}
};

// DynamicLightBucket (0x598 bytes)
struct DynamicLightBucket {
    DynamicLightEntry entries[16];     // +0x0000 (0x580 bytes)
    uint32_t          count;           // +0x0580
    uint32_t          pad_584;         // +0x0584
    uint64_t          resource_uid;    // +0x0588
    bool8_t           needs_sort;      // +0x0590
    uint8_t           pad_591[7];      // +0x0591

    DynamicLightIter EraseRange(DynamicLightIter first, DynamicLightIter last);
};

// DynamicLightPoolManager (0x10E8 bytes)
struct DynamicLightPoolManager : public IntrusiveRenderNode, public IRenderServiceBase, public IDynamicLightVehicleListener {
    uint32_t           pad_14;                   // +0x0014
    DynamicLightBucket buckets[3];               // +0x0018 (3 * 0x598 = 0x10C8)
    uint64_t           gpu_geometry_handle;      // +0x10E0

    virtual void OnVehicleDeleted(GameVehicle *veh);
    virtual ~DynamicLightPoolManager();

    void AddLight(const DynamicLightDesc *desc);
    void AddPointLight(const Vec4f *pos, const Vec4f *color, int32_t lightId);
    void RebuildGeometry();
    void PruneExpiredBucket(DynamicLightBucket *bucket);
    DynamicLightPoolManager *ScalarDeletingDestructor(uint8_t flags);
};

// RenderBoundsBox (0x40 bytes)
struct RenderBoundsBox {
    Vec4f origin;           // +0x00
    Vec4f axis_extents[3];  // +0x10

    void InitFromMinMax(Vec4f minPt, Vec4f maxPt);
};

// VehicleLightFlareRenderer stub
struct VehicleLightFlareRenderer {
    uint8_t pad[0xE8];

    ~VehicleLightFlareRenderer();
    void FlushAndDraw(PtrHandle<RenderView> view, uint32_t param3, RenderParamStack *paramStack);
    void BeginViewportFrame(uint32_t param2, uint32_t param3);
};

// DebrisTransformBuffer (0x6820 bytes)
struct DebrisTransformBuffer {
    int32_t cluster_counts[8];      // +0x0000
    Mat44f  transforms[8][52];      // +0x0020
};

// DebrisManager (0x191A0 bytes)
struct DebrisManager {
    void     *vftable;                       // +0x0000
    void     *intrusive_list_links[2];       // +0x0004
    void     *render_callback;               // +0x000C
    uint8_t   sim_state_pad[0x58D0];         // +0x0010..+0x58DF
    Vec4f     pending_spawn_origin[1];       // +0x58E0
    Vec4f     pending_spawn_vel_base[1];     // +0x58F0
    Vec4f     pending_spawn_vel_spread[1];   // +0x5900
    int32_t   pending_spawn_count[1];        // +0x5910
    float     pending_spawn_speed_scale[1];  // +0x5914
    int32_t   pending_spawn_queued;          // +0x5918
    uint32_t  debris_model_uid_index;        // +0x591C
    void     *async_task_group;              // +0x5920
    uint32_t  tick_counter;                  // +0x5924
    bool8_t   sync_update_flag;              // +0x5928
    bool8_t   reset_requested;               // +0x5929
    bool8_t   has_active_debris;             // +0x592A
    uint8_t   pad_592B;                      // +0x592B
    uint32_t  render_buf_idx;                // +0x592C
    uint32_t  read_buf_idx;                  // +0x5930
    uint32_t  write_buf_idx;                 // +0x5934
    uint32_t  pad_5938[2];                   // +0x5938
    DebrisTransformBuffer buffers[3];        // +0x5940

    void QueueSpawnBurst(const Vec4f *origin, const Vec4f *velBase, const Vec4f *velSpread, int32_t count, float speedScale);
    void RequestReset();
    void RaycastClusterGround(int32_t clusterIdx, void *param2, DebrisTransformBuffer **param3);
    void UpdateGroundRaycasts(void *param2, DebrisTransformBuffer **param3);
};

#define DSF_DYN_LIGHT_POOL_STATIC_ASSERT(cond, name) typedef char dsf_dyn_light_pool_sa_##name[(cond) ? 1 : -1]
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(Engine, graphics_manager) == 0xC, Engine_graphics_manager);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightDesc) == 0x44, DynamicLightDesc_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, light_id) == 0, DynamicLightDesc_light_id);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, local_position) == 0x4, DynamicLightDesc_local_position);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, color_rgba) == 0x14, DynamicLightDesc_color_rgba);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, direction_or_params) == 0x24, DynamicLightDesc_direction_or_params);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, attached_vehicle) == 0x34, DynamicLightDesc_attached_vehicle);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, intensity_or_radius) == 0x38, DynamicLightDesc_intensity_or_radius);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, duration_seconds) == 0x3C, DynamicLightDesc_duration_seconds);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightDesc, bucket_index) == 0x40, DynamicLightDesc_bucket_index);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightEntry) == 0x58, DynamicLightEntry_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightEntry, desc) == 0, DynamicLightEntry_desc);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightEntry, world_position) == 0x44, DynamicLightEntry_world_position);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightEntry, remaining_ticks) == 0x54, DynamicLightEntry_remaining_ticks);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightPodIter) == 4, DynamicLightPodIter_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightPodIter, ptr) == 0, DynamicLightPodIter_ptr);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(QuadDrawOptions) == 0x14, QuadDrawOptions_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, mode) == 0, QuadDrawOptions_mode);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, flags) == 0x4, QuadDrawOptions_flags);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, b08) == 0x8, QuadDrawOptions_b08);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, w0A) == 0xA, QuadDrawOptions_w0A);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, w0C) == 0xC, QuadDrawOptions_w0C);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, w0E) == 0xE, QuadDrawOptions_w0E);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, w10) == 0x10, QuadDrawOptions_w10);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(QuadDrawOptions, b12) == 0x12, QuadDrawOptions_b12);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightGeometryBuilder) == 0x1C, DynamicLightGeometryBuilder_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightBucket) == 0x598, DynamicLightBucket_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightBucket, entries) == 0, DynamicLightBucket_entries);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightBucket, count) == 0x580, DynamicLightBucket_count);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightBucket, resource_uid) == 0x588, DynamicLightBucket_resource_uid);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DynamicLightBucket, needs_sort) == 0x590, DynamicLightBucket_needs_sort);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DynamicLightPoolManager) == 0x10E8, DynamicLightPoolManager_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(RenderBoundsBox) == 0x40, RenderBoundsBox_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(RenderBoundsBox, origin) == 0, RenderBoundsBox_origin);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(RenderBoundsBox, axis_extents) == 0x10, RenderBoundsBox_axis_extents);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DebrisTransformBuffer) == 0x6820, DebrisTransformBuffer_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisTransformBuffer, cluster_counts) == 0, DebrisTransformBuffer_cluster_counts);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisTransformBuffer, transforms) == 0x20, DebrisTransformBuffer_transforms);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(sizeof(DebrisManager) == 0x191A0, DebrisManager_size);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisManager, pending_spawn_origin) == 0x58E0, DebrisManager_pending_spawn_origin);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisManager, pending_spawn_queued) == 0x5918, DebrisManager_pending_spawn_queued);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisManager, reset_requested) == 0x5929, DebrisManager_reset_requested);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisManager, has_active_debris) == 0x592A, DebrisManager_has_active_debris);
DSF_DYN_LIGHT_POOL_STATIC_ASSERT(offsetof(DebrisManager, buffers) == 0x5940, DebrisManager_buffers);
#undef DSF_DYN_LIGHT_POOL_STATIC_ASSERT

#endif // DSF_DECOMP_DYNAMIC_LIGHT_POOL_H
