#ifndef GRAPHICS_RESOURCE_MGR_H
#define GRAPHICS_RESOURCE_MGR_H

#include "render/D3D9BufferViews.h"

#define _HAS_EXCEPTIONS 0
#include "common/WaitForSingleObject.h"
#include "render/GraphicsGlobals.h"
#include "render/RenderFrameCounter.h"
#include "dsf_decomp.h"
#include "render/MdxnWrapper.h"
#include <stddef.h>
#include <new>

typedef unsigned long DWORD;
typedef long LONG;
typedef LONG *LPLONG;

struct GraphicsManager;
struct RenderView;
struct MdxnWrapperBase;
struct GraphicsConfig;
struct TextureDesc48;
struct MaterialPassTable;
struct D3DTextureWrapper;
struct TextureResource;
struct SubMeshResource;

extern "C" {
    void *__cdecl GameAllocator_Allocate(uint32_t size);
    void __cdecl GameAllocator_Free(void *ptr);
    void __cdecl _invalid_parameter_noinfo();

    __declspec(dllimport) LONG __stdcall InterlockedIncrement(LONG volatile *Addend);
    __declspec(dllimport) LONG __stdcall InterlockedDecrement(LONG volatile *Addend);
    __declspec(dllimport) LONG __stdcall InterlockedExchange(LONG volatile *Target, LONG Value);

    void __cdecl FrameArena_Shutdown();
    void __cdecl DefaultRenderStates_Shutdown();
    void __cdecl RenderQueueFilter_Shutdown();
    uint32_t __cdecl DDS_ParseHeader(TextureDesc48 *out_desc, const void *dds_data);
}

#include "render/Vec4Ex.h"

struct Uid64Parts {
    uint32_t lo;
    uint32_t hi;
};

// ============================================================================
// ResourceHashMap & ResourceManager
// ============================================================================

#include "render/ResourceSlotNode.h"

struct ResourceHashNode {
    uint64_t uid;          // +0x00
    ResourceHashNode *next;// +0x08
    ResourceSlotNode slot; // +0x0C (12 bytes)
};

struct ResourceRefSlot {
    ResourceRefSlot *next_free; // +0x00 (in free list)
    void *next_ref;             // +0x04 (in ref chain)
};

struct ResourceHashMap {
    ResourceHashNode *buckets[32768]; // +0x000000
    ResourceHashNode nodes[45000];    // +0x020000 (45000 * 24 = 0x107AC0)
    ResourceHashNode *free_head;      // +0x127AC0
    ResourceHashNode *bump_cursor;    // +0x127AC4

    void Initialize();
    ResourceSlotNode *Find(uint64_t uid);
    ResourceHashNode *Acquire(uint64_t uid, const ResourceSlotNode *init_slot);
    void Remove(uint64_t uid);
};

struct ResourceHandlePtr {
    const void *holder; // Address of a tagged UID or a pointer slot.
    ResourceHandlePtr() : holder(0) {}
    ResourceHandlePtr(const void *h) : holder(h) {}
};

struct GraphicsResource {
    virtual ~GraphicsResource() {} // +0x00
    volatile LONG ref_count;       // +0x08 (after 4B align pad for uint64_t)
    uint32_t pad_0c;               // +0x0C
    union {
        uint64_t uid;              // +0x10
        Uid64Parts uid_parts;      // +0x10
    };
    uint64_t last_used_frame;      // +0x18
};

struct ResourceReleaseList {
    typedef ResourceSlotNode::Holder Holder;
    Holder items[32768];             // +0x00000
    uint32_t count;                  // +0x20000

    void PushBack(Holder const &holder) {
        Holder *dst = &items[count];
        if (dst != 0) {
            *dst = holder;
        }
        count += 1;
    }

    Holder *Begin() { return items; }
    Holder *End() { return items + count; }
};

typedef char assert_resource_holder_size[sizeof(ResourceHandlePtr) == 4 ? 1 : -1];
typedef char assert_resource_slot_size[sizeof(ResourceSlotNode) == 12 ? 1 : -1];
typedef char assert_resource_queue_count[offsetof(ResourceReleaseList, count) == 0x20000 ? 1 : -1];

struct ResourceManager {
    ResourceHashMap hash_map;               // +0x000000..+0x127AC7
    void *deferred_ptrs[16384];             // +0x127AC8
    uint64_t pending_uids[16384];           // +0x137AC8
    uint32_t pending_ref_count;             // +0x157AC8
    uint16_t transient_id_links[13024];     // +0x157ACC (0x32E0 entries)
    uint16_t transient_id_free_head;        // +0x15E08C
    uint16_t pad_15e08e;                    // +0x15E08E
    ResourceReleaseList release_list;       // +0x15E090..+0x17E093
    ResourceRefSlot ref_slots[131072];      // +0x17E094 (0x20000 * 8 = 0x100000)
    ResourceRefSlot *ref_slot_free_head;    // +0x27E094

    ResourceManager *InitializeArenas();
    uint64_t AllocTransientId();
    __declspec(noinline) bool IsTransientId(uint64_t uid);
    __declspec(noinline) void DrainReleaseQueue();
    __declspec(noinline) ResourceSlotNode *FindTyped(uint64_t uid, uint32_t fourcc_tag);
    __declspec(noinline) ResourceHandlePtr ResolveHandlePtr(uint64_t *uid_ptr, uint32_t fourcc_tag);
    void ResolveInPlaceAny(void *handle_pair);
    void AddRef(uint64_t uid);
    void Register(uint32_t type_tag, void **holder);
    void Replace(uint32_t type_tag, void **holder);
    __declspec(noinline) void ReleaseHandlePair(uint64_t uid);
};

// ============================================================================
// SubMesh, Material, Texture, D3DSurfaceView
// ============================================================================

struct SubMeshResource : GraphicsResource {
    uint64_t material_uid;      // +0x20
    uint8_t pad_28[0x28];       // +0x28..+0x4F
    uint64_t index_buffer_uid;  // +0x50
    uint64_t vertex_buffer_uid; // +0x58
};

struct MaterialTextureSlot {
    uint8_t pad_00[0x08];
    uint64_t uid;          // +0x08
    uint32_t field_10;     // +0x10
    uint32_t param_value;  // +0x14

    void SetUid(uint64_t new_uid);
};


struct MaterialResource : GraphicsResource {
    uint16_t pass_count;                    // +0x20
    uint16_t pad_22;                        // +0x22
    MaterialTextureSlot ***pass_slots;      // +0x24
    uint32_t cached_pass_id;                // +0x28
    uint32_t cached_pass_index;             // +0x2C

    uint32_t FindPassIndex(uint32_t pass_id);
};

struct TextureResource : GraphicsResource {
    uint32_t field_20;                 // +0x20
    D3DTextureWrapper **wrapper_slot;  // +0x24

    Vec4Ex SampleUv(float u, float v);
};

struct TextureDesc48 {
    uint32_t width;        // +0x00
    uint32_t height;       // +0x04
    uint32_t field_08;     // +0x08
    uint32_t mip_levels;   // +0x0C
    uint32_t field_10;     // +0x10
    uint32_t field_14;     // +0x14
    uint32_t format;       // +0x18
    uint32_t dimension;    // +0x1C
    uint32_t field_20;     // +0x20
    uint32_t field_24;     // +0x24
    uint8_t field_28;      // +0x28
    uint8_t field_29;      // +0x29
    uint8_t is_dynamic;    // +0x2A
    uint8_t pool_flag;     // +0x2B
    uint8_t pad_2c[2];     // +0x2C..+0x2D
    uint8_t field_2e;      // +0x2E
    uint8_t pad_2f;        // +0x2F
};

struct D3DTextureWrapper {
    uint32_t width;                             // +0x00
    uint32_t height;                            // +0x04
    uint8_t opaque_08[0x10];                    // +0x08
    uint32_t format;                            // +0x18
    uint8_t opaque_1C[0x14];                    // +0x1C
    void *d3d_texture;                          // +0x30
    void *d3d_surface;                          // +0x34
    void *color_transform;                      // +0x38
    uint32_t texture_type;                      // +0x3C

    D3DTextureWrapper();
    ~D3DTextureWrapper();
    uint32_t GetWidth() const;
    uint32_t GetHeight() const;
    uint32_t GetFormat() const;
    void GetSurfaceLevel(D3DSurfaceView *out_view, uint32_t level);
};

struct DynamicTextureLockCallback {
    virtual void Stub0();
    virtual void OnLocked(void *locked_bits, uint32_t format, uint32_t width, uint32_t height, int32_t pitch);
};

// ============================================================================
// UidHashMap<Buckets, Capacity>
// ============================================================================

struct UidHashKeyVal {
    uint64_t key;
    uint32_t value;
    uint32_t pad_0c;
};

struct UidHashNode {
    UidHashNode *bucket_next; // +0x00
    UidHashNode *iter_next;   // +0x04
    uint64_t key;             // +0x08
    uint32_t value;           // +0x10
    uint32_t pad_14;          // +0x14
};

struct UidHashPool {
    UidHashNode *free_head;   // +0x00
    uint32_t free_count;      // +0x04
    uint32_t active_count;    // +0x08
    uint32_t pad_0c;          // +0x0C

    UidHashNode *Alloc(const UidHashKeyVal *kv);
};

struct UidHashIter {
    UidHashNode *node;
    UidHashIter() : node(0) {}
    UidHashIter(UidHashNode *n) : node(n) {}
};

template <int Buckets, int Capacity>
struct UidHashMap {
    UidHashPool pool;                  // +0x0000
    UidHashNode storage[Capacity];     // +0x0010 (Capacity * 24)
    UidHashNode *buckets[Buckets];     // +0x1810 (257) or +0x6010 (1031)
    UidHashNode *iter_head;            // +0x1C14 (257) or +0x702C (1031)

    UidHashIter Find(const uint64_t *key);
    UidHashIter Erase(UidHashIter it);
    uint32_t *GetOrInsert(const uint64_t *key);
};

typedef UidHashMap<257, 256> UidHashMap257;
typedef UidHashMap<1031, 1024> UidHashMap1031;

template <> __declspec(noinline) UidHashIter UidHashMap<257, 256>::Find(const uint64_t *key);
template <> __declspec(noinline) UidHashIter UidHashMap<1031, 1024>::Find(const uint64_t *key);

// ============================================================================
// Recycle Pools, Profiler, Device, RenderTarget, RenderView, Mdxn
// ============================================================================

struct ExpiredUidList {
    uint64_t uids[2048];
    uint32_t count;
};

struct ExpiredTextureUidList {
    uint64_t uids[6144]; // 0x16f49b0..0x17009af (0xC000 bytes)
    uint32_t count;      // 0x17009b0
};

struct ExpiredMeshUidList {
    uint64_t uids[25600]; // 0x17009b8..0x17329b7 (0x32000 bytes)
    uint32_t count;       // 0x17329b8
};

struct TextureRecyclePool {
    uint8_t pad_00[0x183B0];
    bool8_t FlushExpired(ExpiredTextureUidList *out_list, uint64_t cur_frame);
    bool8_t Insert(uint32_t hash_key, uint64_t uid, ExpiredTextureUidList *out_list, uint64_t cur_frame);
};

struct BufferRecyclePool {
    uint8_t pad_00[0x648E8];
    bool8_t FlushExpired(ExpiredMeshUidList *out_list, uint64_t cur_frame);
    bool8_t Insert(uint32_t hash_key, uint64_t uid, ExpiredMeshUidList *out_list, uint64_t cur_frame);
};

struct ViewportLayerFlagList {
    uint32_t items[128];
    uint32_t count;
};

struct GraphicsProfiler {
    static GraphicsProfiler *GetInstance();
    bool8_t FormatReport(void *arg1, void *arg2);
    void Reset();
};

struct RenderViewport;

struct RenderQueueFacade {
    void            ResetFrameBanks();
    void            SortQueue(int32_t arg);
    void            ResetDeviceState();
    void            ExecuteConsumerQueue();
    void            EnsureStatsAndPresent();
    RenderViewport *GetSlotValue(int32_t slot_index);
    bool8_t         Shutdown();
};

struct GpuQueryState;
struct GpuQueryTracker {
    GpuQueryState *m_state;

    void Destruct();
};

DSF_LAYOUT_ASSERT(sizeof(GpuQueryTracker) == 4, gpu_query_tracker_size);
DSF_LAYOUT_ASSERT(offsetof(GpuQueryTracker, m_state) == 0, gpu_query_state);

class AsyncTaskGroup {
public:
    void Wait();
    void Release();
    void Destruct();
    void Destroy();
};

struct AsyncTaskGroupHolder {
    AsyncTaskGroup *group;
    ~AsyncTaskGroupHolder() {
        group->Wait();
        group->Destruct();
    }
    static void operator delete(void *p) {
        GameAllocator_Free(p);
    }
};

struct ResourceObjectPoolOwner {
    void Free(void *holder);
    void Shutdown();
};

#include "render/D3D9Device.h"

struct ShiftRenderCache {
    uint8_t pad_00[0xDA5C]; // +0x0430..+0xDE8B
    ~ShiftRenderCache();
};

struct ICommonPureBase {
    virtual ~ICommonPureBase() {}
};

struct IRenderTargetBase : ICommonPureBase {
};

struct IRenderTargetTask : ICommonPureBase {
};

struct RenderTarget : IRenderTargetBase, IRenderTargetTask {
    uint8_t pad_08[0x1F0]; // total 0x1F8

    void Initialize(const void *desc);
    void ReleaseSet();
};

struct RenderViewHandle {
    RenderView *view;
    RenderViewHandle() : view(0) {}
    RenderViewHandle(RenderView *v) : view(v) {}
};

struct RenderTargetHandle {
    RenderTarget *target;
    RenderTargetHandle() {}
    RenderTargetHandle(RenderTarget *t) : target(t) {}
    RenderTargetHandle(const RenderTargetHandle &o) : target(o.target) {}
};

struct RenderTargetBind2D {
    RenderTarget *target;
    uint32_t mip_level;
};

#include "render/RenderView.h"

struct MdxnWrapperBase : MdxnWrapper {
    virtual void SetDeferredLoadSpec(uint32_t specA, uint32_t specB) {} // +0x00
    virtual void ApplyFormatAndDispatch(uint32_t a, uint32_t b, uint32_t c) {} // +0x04
    virtual void BeginDelayedRelease() {}               // +0x08
    virtual bool PollDelayedRelease() { return false; } // +0x0C
    virtual uint32_t GetType() { return 0; }            // +0x10
    virtual ~MdxnWrapperBase();                         // +0x14
    virtual void SetDirectLoadSpec(uint32_t spec) {}    // +0x18
    virtual void Stub7();
    virtual void Bind(int32_t param1, uint32_t param2); // +0x20
    virtual void Release();                             // +0x24
    virtual void Stub10();                              // +0x28
    virtual void Update();                              // +0x2C

    uint32_t field_04;
    void *inner_ptr; // +0x08
    uint8_t pad_0c[0x64]; // up to +0x70

    MdxnWrapperBase();
    void RequestLoad(int32_t param);
};

struct MdxnInnerObj {
    MdxnInnerObj();
    ~MdxnInnerObj();
    uint8_t pad_00[0x28]; // +0x70..+0x97 -> total 0x98
};

struct MdxnResource : MdxnWrapperBase {
    MdxnInnerObj inner; // +0x70

    __forceinline MdxnResource() : MdxnWrapperBase(), inner() {
        inner_ptr = &inner;
        RequestLoad(-1);
    }
    virtual ~MdxnResource() {}
    virtual void Bind(int32_t param1, uint32_t param2) {}
    virtual void Release() {}
    MdxnResource *ScalarDeletingDtor(uint8_t flags);
};

struct GraphicsPoolDesc20 {
    uint32_t d[5];
};

struct GraphicsPoolDescArray {
    GraphicsPoolDesc20 *data;
    uint32_t count;
    uint32_t capacity;
};

struct GraphicsPoolHeapEntry {
    uint8_t heap_flag;
    uint8_t pad_01[0x5B];
};

typedef void (__cdecl *ProfilerCallbackFn)(void *arg1, void *arg2, void *user_data);

struct GraphicsManager : ICommonPureBase {
    GraphicsConfig *ini_config;             // +0x004
    void *hwnd;                             // +0x008
    bool8_t windowed_mode;                  // +0x00C
    uint8_t pad_00d[3];                     // +0x00D
    RenderView *render_views[128];          // +0x010
    MdxnWrapperBase *mdxn_wrappers[128];    // +0x210
    int32_t mdxn_wrapper_capacity;          // +0x410
    int32_t render_mode;                    // +0x414
    int32_t mode5_active;                   // +0x418
    int32_t mode5_countdown_frames;         // +0x41C
    uint64_t last_processed_frame;          // +0x420
    bool8_t device_active;                  // +0x428
    uint8_t pad_429[7];                     // +0x429..+0x42F
    ShiftRenderCache shift_render_cache;    // +0x430..+0xDE8B
    int32_t locked_texture_count;           // +0xDE8C
    bool8_t renderer_started;               // +0xDE90
    uint8_t pad_de91[7];                    // +0xDE91..+0xDE97
    ProfilerCallbackFn profiler_callback;   // +0xDE98
    void *profiler_user_data;               // +0xDE9C
    void *profiler_arg1;                    // +0xDEA0
    void *profiler_arg2;                    // +0xDEA4
    uint8_t pad_dea8[0x30];                 // +0xDEA8..+0xDED7
    TextureRecyclePool texture_recycle_pool;// +0xDED8..+0x26287 (size 0x183B0)
    UidHashMap257 texture_uid_map;          // +0x26288..+0x27E9F (size 0x1C18)
    uint8_t pad_27ea0[8];                   // +0x27EA0..+0x27EA7
    BufferRecyclePool buffer_recycle_pool;  // +0x27EA8..+0x8C78F (size 0x648E8)
    UidHashMap1031 mesh_uid_map;            // +0x8C790..+0x937BF (size 0x7030)
    uint8_t pad_937c0[8];                   // +0x937C0..+0x937C7
    RenderTarget backbuffer_target;         // +0x937C8

    virtual ~GraphicsManager();
    GraphicsManager *ScalarDeletingDtor(uint8_t flags);

    void SaveIni();
    void RemoveMdxnWrapper(MdxnWrapper **wrapper_ptr);
    void ProviderRemoveMdxnWrapper(MdxnWrapperBase **wrapper_ptr);
    __declspec(noinline) void ReleaseSubMeshResources(uint64_t uid);
    __declspec(noinline) bool8_t PurgeCachedDynamicResources();
    __declspec(noinline) void Shutdown();
    __declspec(noinline) void SyncViewportLayerFlags();
    void ProcessMdxnWrappers();
    __declspec(noinline) MdxnWrapperBase **AcquireMdxnWrapper(MdxnWrapperBase **out_ptr, int32_t type_id, uint32_t param4);
    MdxnWrapperBase **ProviderAcquireMdxnWrapper(MdxnWrapperBase **out_ptr);
    __declspec(noinline) RenderViewHandle AllocRenderView(RenderTargetHandle target, uint8_t param4);
    RenderViewHandle CreateRenderView(RenderTargetBind2D *target_desc, uint8_t param4);
    void BindRenderViewTarget2D(RenderView *view, const RenderTargetBind2D *target_desc);
    __declspec(noinline) void DestroyRenderView(RenderView **view_ptr);
    RenderTarget **CreateRenderTarget(RenderTarget **out_rt, const void *desc);
    uint64_t GetMaterialTextureUid(uint64_t mat_uid, uint32_t pass_id);
    uint32_t GetMaterialParamValue(uint64_t mat_uid, uint32_t pass_id);
    bool SetMaterialTextureUid(uint64_t mat_uid, uint32_t pass_id, uint64_t tex_uid);
    void ReleaseDynamicMesh(uint64_t uid);
    void UnlockDynamicTexture(uint64_t uid);
    void ReleaseDynamicTexture(uint64_t uid);
    Vec4Ex SampleTextureRgba(float u, float v, uint64_t tex_uid);
    uint64_t CreateTextureFromDesc(const TextureDesc48 *desc, TextureResource ***out_res_holder, D3DTextureWrapper ***out_wrapper_slot, uint64_t uid, int32_t pool_idx);
    __declspec(noinline) uint64_t CreateTexture2DWithFormat(int32_t format_enum, uint32_t width, uint32_t height, uint8_t is_dynamic, uint8_t pool_flag, TextureResource ***out_res_holder, D3DTextureWrapper ***out_wrapper_slot, uint64_t uid, int32_t pool_idx);
    __declspec(noinline) uint64_t CreateTexture2DFromPixels(int32_t format_enum, uint32_t width, uint32_t height, uint32_t unused_p4, const void *pixels, uint32_t row_pitch_or_size, uint8_t is_dynamic, uint8_t pool_flag, uint64_t uid, int32_t pool_idx);
    uint64_t CreateAndLockDynamicTexture(int32_t format_enum, uint32_t width, uint32_t height, DynamicTextureLockCallback *cb, uint8_t pool_flag, uint64_t uid, int32_t pool_idx);
    uint64_t CreateTextureFromDdsMemory(const void *dds_data, uint64_t uid, int32_t pool_idx);
    uint64_t CreateSolidColorTexture(int32_t format_enum, const void *color_ptr, uint32_t unused_p3, uint8_t is_dynamic, uint8_t pool_flag, uint64_t uid, int32_t pool_idx);
};

// External globals
extern ResourceManager g_ResourceManager;
extern ResourceObjectPoolOwner g_ResourceObjectPoolOwner;
extern D3D9Device g_D3D9Device;
extern RenderQueueFacade g_RenderQueueFacade;
extern GpuQueryTracker g_GpuQueryTracker;

extern volatile bool g_DrawListThread_IsIdle;
extern uint8_t g_Graphics_PendingFrameSyncFlag;
extern uint8_t g_Graphics_FrameSyncAcknowledged;
extern volatile long g_RenderDrawJobAtomicSeq;
extern uint32_t g_Graphics_ViewportLayerFlags[128];
extern ExpiredTextureUidList g_Graphics_ExpiredTextureUids;
extern ExpiredMeshUidList g_Graphics_ExpiredMeshUids;
extern RenderView *g_Graphics_DefaultRenderView;
extern AsyncTaskGroupHolder *g_Graphics_AsyncTaskGroupHolder;
extern void *g_SubmodelOwner;
extern GraphicsPoolHeapEntry g_Graphics_PoolHeapEntries[];

struct ResourceReleaseDebug {
    volatile uint64_t last_uid;          // +0x00 (0x1732bc8)
    volatile uint64_t last_drain_frame;  // +0x08 (0x1732bd0)
    volatile uint64_t last_used_frame;   // +0x10 (0x1732bd8)
    volatile uint32_t drained_index;     // +0x18 (0x1732be0)
    int32_t last_ref_count;              // +0x1C (0x1732be4)
    volatile uint32_t drain_batch_count; // +0x20 (0x1732be8)
};

extern ResourceReleaseDebug g_ResourceReleaseDebug;

#define DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(cond, name) typedef char dsf_graphics_res_mgr_sa_##name[(cond) ? 1 : -1]
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ResourceHashMap) == 0x127AC8, ResourceHashMap_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceHashMap, buckets) == 0, ResourceHashMap_buckets);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceHashMap, nodes) == 0x20000, ResourceHashMap_nodes);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceHashMap, free_head) == 0x127AC0, ResourceHashMap_free_head);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceHashMap, bump_cursor) == 0x127AC4, ResourceHashMap_bump_cursor);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(GraphicsResource) == 0x20, GraphicsResource_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ResourceReleaseList) == 0x20004, ResourceReleaseList_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseList, items) == 0, ResourceReleaseList_items);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseList, count) == 0x20000, ResourceReleaseList_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ResourceManager) == 0x27E098, ResourceManager_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, hash_map) == 0, ResourceManager_hash_map);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, deferred_ptrs) == 0x127AC8, ResourceManager_deferred_ptrs);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, pending_uids) == 0x137AC8, ResourceManager_pending_uids);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, pending_ref_count) == 0x157AC8, ResourceManager_pending_ref_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, transient_id_links) == 0x157ACC, ResourceManager_transient_id_links);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, transient_id_free_head) == 0x15E08C, ResourceManager_transient_id_free_head);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, release_list) == 0x15E090, ResourceManager_release_list);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, ref_slots) == 0x17E094, ResourceManager_ref_slots);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceManager, ref_slot_free_head) == 0x27E094, ResourceManager_ref_slot_free_head);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(SubMeshResource) == 0x60, SubMeshResource_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(MaterialTextureSlot, uid) == 0x8, MaterialTextureSlot_uid);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(MaterialTextureSlot, param_value) == 0x14, MaterialTextureSlot_param_value);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(D3DSurfaceView) == 0x2C, D3DSurfaceView_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DSurfaceView, d3d_surface) == 0x20, D3DSurfaceView_d3d_surface);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DSurfaceView, locked_pitch) == 0x24, D3DSurfaceView_locked_pitch);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DSurfaceView, locked_bits) == 0x28, D3DSurfaceView_locked_bits);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(TextureResource) == 0x28, TextureResource_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, width) == 0x00, D3DTextureWrapper_width);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, height) == 0x04, D3DTextureWrapper_height);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, format) == 0x18, D3DTextureWrapper_format);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, d3d_texture) == 0x30, D3DTextureWrapper_d3d_texture);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, d3d_surface) == 0x34, D3DTextureWrapper_d3d_surface);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, color_transform) == 0x38, D3DTextureWrapper_color_transform);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(D3DTextureWrapper, texture_type) == 0x3C, D3DTextureWrapper_texture_type);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(D3DTextureWrapper) == 0x40, D3DTextureWrapper_size);

DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(TextureDesc48) == 0x30, TextureDesc48_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, width) == 0, TextureDesc48_width);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, height) == 0x4, TextureDesc48_height);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, mip_levels) == 0xC, TextureDesc48_mip_levels);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, format) == 0x18, TextureDesc48_format);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, dimension) == 0x1C, TextureDesc48_dimension);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, is_dynamic) == 0x2A, TextureDesc48_is_dynamic);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(TextureDesc48, pool_flag) == 0x2B, TextureDesc48_pool_flag);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(UidHashKeyVal) == 0x10, UidHashKeyVal_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashKeyVal, key) == 0, UidHashKeyVal_key);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashKeyVal, value) == 0x8, UidHashKeyVal_value);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(UidHashNode) == 0x18, UidHashNode_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashNode, bucket_next) == 0, UidHashNode_bucket_next);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashNode, iter_next) == 0x4, UidHashNode_iter_next);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashNode, key) == 0x8, UidHashNode_key);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashNode, value) == 0x10, UidHashNode_value);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(UidHashPool) == 0x10, UidHashPool_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashPool, free_head) == 0, UidHashPool_free_head);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashPool, free_count) == 0x4, UidHashPool_free_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(UidHashPool, active_count) == 0x8, UidHashPool_active_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ExpiredTextureUidList) == 0xC008, ExpiredTextureUidList_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ExpiredTextureUidList, uids) == 0, ExpiredTextureUidList_uids);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ExpiredTextureUidList, count) == 0xC000, ExpiredTextureUidList_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ExpiredMeshUidList) == 0x32008, ExpiredMeshUidList_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ExpiredMeshUidList, uids) == 0, ExpiredMeshUidList_uids);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ExpiredMeshUidList, count) == 0x32000, ExpiredMeshUidList_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(TextureRecyclePool) == 0x183B0, TextureRecyclePool_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(BufferRecyclePool) == 0x648E8, BufferRecyclePool_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ViewportLayerFlagList) == 0x204, ViewportLayerFlagList_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ViewportLayerFlagList, items) == 0, ViewportLayerFlagList_items);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ViewportLayerFlagList, count) == 0x200, ViewportLayerFlagList_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ShiftRenderCache) == 0xDA5C, ShiftRenderCache_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(RenderTarget) == 0x1F8, RenderTarget_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(RenderView) == 0x48, RenderView_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(RenderView, graphics_manager) == 0x38, RenderView_graphics_manager);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(RenderView, layer_flag) == 0x3C, RenderView_layer_flag);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(RenderView, slot_id) == 0x44, RenderView_slot_id);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(MdxnWrapperBase) == 0x70, MdxnWrapperBase_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(MdxnInnerObj) == 0x28, MdxnInnerObj_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(MdxnResource) == 0x98, MdxnResource_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(GraphicsPoolHeapEntry) == 0x5C, GraphicsPoolHeapEntry_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(GraphicsPoolHeapEntry, heap_flag) == 0, GraphicsPoolHeapEntry_heap_flag);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(GraphicsManager) == 0x939C0, GraphicsManager_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(sizeof(ResourceReleaseDebug) == 0x28, ResourceReleaseDebug_size);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, last_uid) == 0, ResourceReleaseDebug_last_uid);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, last_drain_frame) == 0x8, ResourceReleaseDebug_last_drain_frame);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, last_used_frame) == 0x10, ResourceReleaseDebug_last_used_frame);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, drained_index) == 0x18, ResourceReleaseDebug_drained_index);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, last_ref_count) == 0x1C, ResourceReleaseDebug_last_ref_count);
DSF_GRAPHICS_RES_MGR_STATIC_ASSERT(offsetof(ResourceReleaseDebug, drain_batch_count) == 0x20, ResourceReleaseDebug_drain_batch_count);
#undef DSF_GRAPHICS_RES_MGR_STATIC_ASSERT

#endif // GRAPHICS_RESOURCE_MGR_H
