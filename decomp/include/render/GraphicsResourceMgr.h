#ifndef GRAPHICS_RESOURCE_MGR_H
#define GRAPHICS_RESOURCE_MGR_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "render/MdxnWrapper.h"
#include <stddef.h>
#include <new>

typedef void *HANDLE;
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

    __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
    __declspec(dllimport) LONG __stdcall InterlockedIncrement(LONG volatile *Addend);
    __declspec(dllimport) LONG __stdcall InterlockedDecrement(LONG volatile *Addend);
    __declspec(dllimport) LONG __stdcall InterlockedExchange(LONG volatile *Target, LONG Value);

    void __cdecl FrameArena_Shutdown();
    void __cdecl DefaultRenderStates_Shutdown();
    void __cdecl RenderQueueFilter_Shutdown();
    uint32_t __cdecl DDS_ParseHeader(TextureDesc48 *out_desc, const void *dds_data);
}

struct Vec4Ex {
    float x;
    float y;
    float z;
    float w;
};

struct Uid64Parts {
    uint32_t lo;
    uint32_t hi;
};

// ============================================================================
// ResourceHashMap & ResourceManager
// ============================================================================

struct ResourceSlotNode {
    typedef void **Holder;
    Holder holder;      // +0x00: points to a resource pointer
    uint32_t type_tag;  // +0x04: FourCC tag
    void *ref_head;     // +0x08: head of in-place ref chain
};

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
    void Acquire(uint64_t uid, const ResourceSlotNode *init_slot);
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

struct MaterialPassSlotHolder {
    MaterialTextureSlot *slot;
};

struct MaterialResource : GraphicsResource {
    uint16_t pass_count;                    // +0x20
    uint16_t pad_22;                        // +0x22
    MaterialTextureSlot ***pass_slots;      // +0x24
    uint32_t cached_pass_id;                // +0x28
    uint32_t cached_pass_index;             // +0x2C

    uint32_t FindPassIndex(uint32_t pass_id);
};

struct D3DSurfaceView {
    uint8_t pad_00[0x20];
    void *d3d_surface;    // +0x20
    int32_t locked_pitch; // +0x24
    void *locked_bits;    // +0x28

    D3DSurfaceView();
    ~D3DSurfaceView();
    void Lock(int32_t lock_mode);
    int32_t GetLockedPitch() const;
    void Unlock();
    void UploadRows(const void *src_pixels);
};

struct D3DTextureWrapper {
    void GetSurfaceLevel(D3DSurfaceView *out_view, uint32_t level);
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

    __forceinline void PushBack(const uint32_t &v) {
        uint32_t *dst = &items[count];
        if (dst != 0) {
            *dst = v;
        }
        count += 1;
    }
};

struct GraphicsProfiler {
    static GraphicsProfiler *GetInstance();
    bool8_t FormatReport(void *arg1, void *arg2);
    void Reset();
};

struct RenderQueueFacade {
    void ResetFrameBanks();
    bool8_t Shutdown();
};

struct GpuQueryTracker {
    void Destruct();
};

struct DrawListSyncObj {
    void Release();
};

struct AsyncTaskGroup {
    void Wait();
    void Destruct();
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

struct D3D9Device {
    void Shutdown();
    uint32_t CheckAndResetDevice(uint8_t flag);
    void CreateTextureFromMemory(D3DTextureWrapper **tex_slot, const void *dds_data, const TextureDesc48 *desc, int32_t skip_mips);
    void GraphicsParentArena_Shutdown();
};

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
    RenderTargetHandle(RenderTarget *t) : target(t) {}
    RenderTargetHandle(const RenderTargetHandle &o) : target(o.target) {}
};

struct RenderTargetBind2D {
    RenderTargetHandle target;
    uint32_t mip_level;
};

struct RenderView {
    uint8_t pad_00[0x38];
    GraphicsManager *graphics_manager; // +0x38
    uint8_t layer_flag;                // +0x3C
    uint8_t pad_3d[3];                 // +0x3D
    uint32_t field_40;                 // +0x40
    int32_t slot_id;                   // +0x44

    RenderView *Initialize(RenderTarget *target, uint32_t param3, uint8_t param4);
    void SetDimensions(float w, float h);
    void Unregister();
};

struct MdxnWrapperBase : MdxnWrapper {
    virtual void Stub0();
    virtual void Stub1();
    virtual void Stub2();
    virtual void Stub3();
    virtual void Stub4();
    virtual ~MdxnWrapperBase(); // +0x14
    virtual void Stub6();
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
extern DrawListSyncObj g_DrawListSyncObj1;
extern DrawListSyncObj g_DrawListSyncObj2;

extern volatile bool g_DrawListThread_IsIdle;
extern bool g_DrawListThread_WorkDispatched;
extern HANDLE g_DrawListThread_DoneSemaphore;
extern uint64_t g_RenderFrameCounter64;
extern uint8_t g_Graphics_DeviceSuspendedOrShutdown;
extern uint8_t g_Graphics_ResourceMutationBusy;
extern uint8_t g_Graphics_PendingFrameSyncFlag;
extern uint8_t g_Graphics_FrameSyncAcknowledged;
extern volatile long g_RenderDrawJobAtomicSeq;
extern int32_t g_BackbufferWidth;
extern int32_t g_BackbufferHeight;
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

#endif // GRAPHICS_RESOURCE_MGR_H
