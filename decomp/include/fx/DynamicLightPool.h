#ifndef DSF_DECOMP_DYNAMIC_LIGHT_POOL_H
#define DSF_DECOMP_DYNAMIC_LIGHT_POOL_H

#include "dsf_decomp.h"
#include "common/VehicleDeletionListener.h"
#include <string.h>
#include <utility>
#include <iterator>

// Forward declarations
struct Engine;
struct GraphicsManager;
struct GameVehicle;
struct DynamicLightPoolManager;
struct DynamicLightBucket;
struct DynamicLightEntry;
struct DynamicLightDesc;
struct DynamicLightGeometryBuilder;
struct RenderBoundsBox;
struct ProjectedQuadPool;
struct VehicleLightFlareRenderer;
struct VehicleEffectsRenderManager;
struct ShaderParamBlock;
struct RenderView;
struct RenderParamStack;
struct DebrisManager;
struct DebrisTransformBuffer;

// 4-byte handle wrapper (Reflections intrusive/weak pointer passed by value)
template <typename T>
struct PtrHandle {
    T *ptr;
    PtrHandle(T *p) : ptr(p) {}
    template <typename U>
    PtrHandle(U *p) : ptr(p) {}
    PtrHandle(const PtrHandle &o) : ptr(o.ptr) {}
};

// 4-byte POD view pointer wrapper (no copy ctor -> pushed directly by value, not enregistered on ->)
struct RenderViewPtr {
    RenderView *ptr;
    RenderView *operator->() const { return ptr; }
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
struct GraphicsManager {
    void UpdateDynamicMeshBuffers(uint64_t *handle, int32_t a, int32_t b, PtrHandle<DynamicLightGeometryBuilder> builder);
    void ReleaseDynamicMesh(uint64_t handle);
};

struct Engine {
    uint8_t                    pad_00[0x0C];
    GraphicsManager * volatile graphics_manager; // +0x0C
};

extern Engine *g_EngineSingleton;
extern Engine *__cdecl Engine_GetSingleton();

inline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

inline GraphicsManager *GetGraphicsManager() {
    return GetEngineSingleton()->graphics_manager;
}

extern void __cdecl GameAllocator_Free(void *ptr);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void __cdecl Engine_DestroyServiceSlot(int32_t slotId);

extern void __cdecl RenderStateStack_PushLayerB(uint8_t layer);
extern void __cdecl RenderStateStack_PopLayerB();

extern ShaderParamBlock *__cdecl ShaderParamBlock_AllocFromFrameArena_00BA96B0(uint32_t capacity);
extern uint32_t g_ProjectedQuadShaderParamA_Handle;
extern uint32_t g_ProjectedQuadShaderParamB_Handle;

extern uint64_t g_RenderFrameCounter64;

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
    bool operator!=(const DynamicLightPodIter &rhs) const { return ptr != rhs.ptr; }
};

inline int32_t operator-(const DynamicLightPodIter &a, const DynamicLightPodIter &b) {
    return static_cast<int32_t>(a.ptr - b.ptr);
}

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

class IActiveLifeBehaviour {
public:
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
    virtual ~IActiveLifeBehaviour() {}
};

// GameVehicle stub
struct GameVehicle {
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

// ShaderParamBlock stub
struct ShaderParamBlock {
    void AddScalar(const uint32_t *paramHandle, float value);
};

// RenderView virtual interface
struct RenderView {
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50(); // +0x50
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5C();
    virtual void vslot60();
    virtual void vslot64();
    virtual uint32_t GetRenderTargetHandle(); // +0x68
};

// 40-byte render parameter stack snapshot
struct RenderParamStack {
    int32_t count;
    ShaderParamBlock *blocks[9];
};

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
struct DynamicLightPoolManager : public IntrusiveRenderNode, public IRenderServiceBase, public IActiveLifeBehaviour {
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

// QuadBatchRenderer64 base (0x2870 bytes)
struct QuadBatchRenderer64 {
    void    *vftable;       // +0x0000
    uint32_t read_idx;      // +0x0004
    uint32_t write_idx;     // +0x0008
    int32_t  active_count;  // +0x000C
    uint32_t flush_cap;     // +0x0010
    uint8_t  pad_14[0x5C];  // +0x0014..+0x006F
    uint8_t  quads[64][0xA0]; // +0x0070..+0x286F

    QuadBatchRenderer64();
    ~QuadBatchRenderer64();
    void Reset();
    void SubmitDraw(RenderView *view, uint64_t textureUid, uint32_t rtHandle, RenderParamStack *paramStack, QuadDrawOptions *opts, uint8_t flag);
};

// ProjectedQuadPool (0x2908 bytes)
struct ProjectedQuadPool : public QuadBatchRenderer64 {
    uint16_t priority_keys[64]; // +0x2870 (0x80 bytes)
    uint64_t texture_uid;       // +0x28F0
    uint64_t last_reset_frame;  // +0x28F8
    float    shader_param_a;    // +0x2900
    float    shader_param_b;    // +0x2904

    ProjectedQuadPool(uint64_t texUid);
    void Draw(RenderViewPtr view, RenderParamStack *paramStack);
    void ResetIfNewFrame();
};

// VehicleLightFlareRenderer stub
struct VehicleLightFlareRenderer {
    uint8_t pad[0xE8];

    ~VehicleLightFlareRenderer();
    void FlushAndDraw(PtrHandle<RenderView> view, uint32_t param3, RenderParamStack *paramStack);
    void BeginViewportFrame(uint32_t param2, uint32_t param3);
};

// VehicleEffectsRenderManager (0x170 bytes)
struct VehicleEffectsRenderManager {
    ProjectedQuadPool         *quad_pool_0;             // +0x0000
    ProjectedQuadPool         *quad_pool_1;             // +0x0004
    VehicleLightFlareRenderer *light_flare_renderer;    // +0x0008
    uint32_t                   pending_view_count;      // +0x000C
    RenderViewPtr              pending_views[8];        // +0x0010
    RenderParamStack           pending_param_stacks[8]; // +0x0030

    void QueueViewAndDrawFlares(PtrHandle<RenderView> view, uint32_t param3, RenderParamStack *paramStack, uint8_t flags);
    void FlushQueuedQuadPools();
    void Shutdown();
    void BeginViewportFrame(uint32_t param2, uint32_t param3, uint8_t flags);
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

#endif // DSF_DECOMP_DYNAMIC_LIGHT_POOL_H
