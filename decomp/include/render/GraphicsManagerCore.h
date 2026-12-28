#ifndef GRAPHICS_MANAGER_CORE_H
#define GRAPHICS_MANAGER_CORE_H

#include "common/dsf_base.h"
#include "render/MdxnWrapper.h"

typedef void *HANDLE;
typedef unsigned long DWORD;
typedef long LONG;
typedef LONG *LPLONG;

extern "C" {
    void __cdecl GameAllocator_Free(void *ptr);
    uint32_t __cdecl RenderQueue_FilterRange(const void *range, void *queue);
    uint32_t __cdecl D3D9_MapPrimitiveType(uint32_t engine_prim_type);
    __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
    __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LPLONG lpPreviousCount);
}

extern uint32_t __cdecl Hash_ComputeCrc32(const uint8_t *data, uint32_t len, uint32_t crc);
extern void __cdecl GraphicsManager_TouchResourceFrameStamp(uint64_t uid);
extern uint64_t __cdecl GraphicsManager_GetSubMeshMaterialUidImpl(uint64_t uid);

struct Vec4Ex {
    float x;
    float y;
    float z;
    float w;
};

struct ShaderParamAllocator {
    virtual void Free(void *ptr);
    virtual void *Alloc(uint32_t size, uint32_t align);
};

struct ShaderParamKey {
    uint32_t type;
    uint32_t id;
};

struct ShaderParamValue {
    union {
        struct {
            uint32_t d0;
            uint32_t d1;
        };
        float    scalar;      // type 2
        uint64_t texture_uid; // type 5
    };
    uint32_t d2;
    uint32_t d3;
};
DSF_LAYOUT_ASSERT(sizeof(ShaderParamValue) == 0x10, shader_param_value_size);

struct ShaderParamBlock {
    uint32_t              capacity;     // +0x00
    uint32_t              count;        // +0x04
    ShaderParamValue     *values_array; // +0x08
    ShaderParamKey       *keys_array;   // +0x0C
    void                 *aux_array;    // +0x10
    uint32_t              field_14;     // +0x14
    uint32_t              field_18;     // +0x18
    uint8_t               field_1c;     // +0x1C
    uint8_t               pad_1d[3];    // +0x1D
    ShaderParamAllocator *allocator;    // +0x20

    void     AddVec4ArrayCopy(const uint32_t *param_id, const Vec4Ex *vecs, int32_t vec_count);
    void     AddFloatArrayCopy(const uint32_t *param_id, const float *values, int32_t val_count);
    uint32_t FindParamIndex(const uint32_t *param_id) const;
    void     DeepCopy(const ShaderParamBlock *src);
    void     AddTextureRef(const uint32_t *param_id, const uint64_t *tex_uid);
    void     AddSamplerState(const uint32_t *state_key, const uint32_t *stage_or_hash, uint32_t value);
    void     AddRenderState(const uint32_t *state_hash, uint32_t value);
};
DSF_LAYOUT_ASSERT(sizeof(ShaderParamBlock) == 0x24, shader_param_block_size);

static inline uint32_t AlignShaderSize(uint32_t bytes) {
    return (bytes + 15u) & ~15u;
}

template <typename T>
static inline T *AlignShaderArray(void *start) {
    return reinterpret_cast<T *>(AlignShaderSize(reinterpret_cast<uint32_t>(start)));
}

struct ShaderParamPoolEntry {
    ShaderParamBlock *block;
};

struct PendingUidPair {
    uint32_t lo;
    uint32_t hi;
};
DSF_LAYOUT_ASSERT(sizeof(PendingUidPair) == sizeof(uint64_t), pending_uid_size);

struct ShaderParamPoolHandle {
    ShaderParamPoolEntry *entry;
    ShaderParamPoolHandle(ShaderParamPoolEntry *e) : entry(e) {}
    ShaderParamPoolHandle(const ShaderParamPoolHandle &o) : entry(o.entry) {}
};

struct ResourceObjectPool {
    ShaderParamPoolEntry *Allocate(uint32_t size, uint32_t align, uint32_t flags);
};

struct RenderStateHashTable {
    uint32_t FindParam(uint32_t param_id) const;
};

struct SamplerStateHashTable {
    uint8_t entries[32];
    uint32_t FindParam(uint32_t key) const {
        return entries[key & 0x1Fu];
    }
};

struct ResourceSlotNode {
    void **holder;
};

struct ResourceManager {
    uint8_t pad[0x10];

    uint64_t          AllocTransientId();
    ResourceSlotNode *FindTyped(uint64_t uid, uint32_t fourcc_tag);
    void              UnregisterRef(void *ref_ptr);
    void              ResolveInPlaceAny(void *handle_pair);
};

struct MaterialTextureSlot {
    uint8_t  pad_00[0x08];
    uint64_t uid;          // +0x08

    void SetUid(uint64_t new_uid);
};

// Polymorphic base with 8-byte aligned uint64_t: VC9 auto-pads +0x04..+0x07 after vfptr.
struct GraphicsResource {
    virtual ~GraphicsResource() {}
    int32_t  ref_count;       // +0x08
    uint32_t pad_0c;          // +0x0C
    uint64_t uid;             // +0x10
    uint64_t last_used_frame; // +0x18
};

struct D3DIndexBuffer {
    uint32_t index_count;    // +0x00
    uint8_t  pad_04[0x08];
    uint8_t  is_dynamic;     // +0x0C
    uint8_t  pad_0d[0x03];
    void    *d3d_ib;         // +0x10
    void    *staging_buffer; // +0x14
    void    *locked_ptr;     // +0x18
    uint8_t  is_locked;      // +0x1C
    uint8_t  is_uploaded;    // +0x1D

    void  Lock();
    void *GetWritePtr();
    void  Unlock();
};

struct D3DVertexBuffer {
    uint32_t vertex_count;     // +0x00
    void    *vertex_decl_info; // +0x04
    uint8_t  pad_08[0x04];
    uint8_t  is_dynamic;       // +0x0C
    uint8_t  pad_0d[0x03];
    void    *d3d_vb;           // +0x10
    void    *staging_buffer;   // +0x14
    void    *locked_ptr;       // +0x18
    uint8_t  is_locked;        // +0x1C
    uint8_t  is_uploaded;      // +0x1D
    uint8_t  pad_1e[0x02];
    uint32_t vertex_stride;    // +0x20

    void  Lock();
    void *GetWritePtr();
    void  Unlock();
};

struct SubmodelGeometry {
    uint8_t          pad_00[0x14];
    D3DVertexBuffer *vertex_buffers[2]; // +0x14 (+0x3C and +0x40 in SubMeshResource)
    D3DIndexBuffer  *index_buffer;      // +0x1C (+0x44 in SubMeshResource)
    // The modeled prefix ends here. The declaration at +0x20 lies in SubMeshResource::pad_48.

    void ReleaseVertexDeclaration();
};

struct SubMeshResource : GraphicsResource {
    uint64_t         material_uid;      // +0x20
    SubmodelGeometry geometry;          // +0x28 (+0x3C/+0x40 VBs, +0x44 IB)
    uint8_t          pad_48[0x08];
    uint64_t         index_buffer_uid;  // +0x50
    uint64_t         vertex_buffer_uid; // +0x58

    ~SubMeshResource() {
        geometry.ReleaseVertexDeclaration();
        if (material_uid != 0xFFFFFFFFFFFFFFFFULL) {
            extern ResourceManager g_ResourceManager;
            g_ResourceManager.UnregisterRef(&material_uid);
        }
    }

    void SetMaterialUid(uint64_t new_uid);
    SubMeshResource *ScalarDeletingDtor(uint8_t flags);
};

struct IndexBufferResource : GraphicsResource {
    void Destruct();
    IndexBufferResource *ScalarDeletingDtor(uint8_t flags);
};

struct VertexBufferResource : GraphicsResource {
    void Destruct();
    VertexBufferResource *ScalarDeletingDtor(uint8_t flags);
};

struct DisplaySettings {
    uint32_t width;               // +0x00
    uint32_t height;              // +0x04
    uint32_t refresh_hz;          // +0x08
    uint32_t bits_per_pixel;      // +0x0C
    float    gamma_rgb[3];        // +0x10
    uint8_t  vsync_enable;        // +0x1C
    uint8_t  vsync_interval_flag; // +0x1D
    uint8_t  msaa_enable;         // +0x1E
    uint8_t  pad_1f;              // +0x1F
    int32_t  tex_filter_mode;     // +0x20
    uint32_t vsync_interval;      // +0x24
    uint8_t  windowed;            // +0x28
    uint8_t  pad_29[7];           // +0x29..+0x2F (total size 0x30)
};

struct D3D9Device {
    void     GetDisplaySettings(DisplaySettings *out_settings);
    uint32_t ApplyDisplaySettings(const DisplaySettings *new_settings);
    uint32_t GetDisplayModeCount();
    uint32_t GetDisplayModeResolution(uint32_t index, uint32_t *out_width, uint32_t *out_height);
    void     NoOpStub_00BAFDF0(void *arg);
    void     LockPresent();
    void     NoOpStub_00BAF500();
    void     PresentFrame();
    void     OnAppOrReplayModeChange();
};

struct DrspStreamer {
    void SetSyncMode(bool enable_sync);
    void TickActiveJobs();
};

struct DrawQueue {
    uint32_t count;     // +0x00
    uint8_t  pad_04[8]; // +0x04
    uint8_t *items;     // +0x0C
};

struct DrawQueueRange {
    uint8_t *begin;
    uint8_t *end;
};

struct RenderQueueManager {
    uint32_t   active_buffer_index; // +0x00
    DrawQueue *producer_queue;      // +0x04
    DrawQueue *consumer_queue;      // +0x08
    DrawQueue *public_queue;        // +0x0C
    DrawQueue *override_queue;      // +0x10
};

struct RenderViewport {
    void SetRenderTarget(uint32_t rt_key_lo, uint32_t rt_key_hi, int32_t w, int32_t h, uint32_t mip_level, uint32_t cube_face);
};

struct RenderQueueFacade {
    void            ResetFrameBanks();
    void            SortQueue(int32_t arg);
    void            ResetDeviceState();
    void            ExecuteConsumerQueue();
    void            EnsureStatsAndPresent();
    RenderViewport *GetSlotValue(int32_t slot_index);
};

struct DrawListThreadContext {
    uint8_t          pad_00[0x08];
    HANDLE           start_sem;    // +0x08
    HANDLE           done_sem;     // +0x0C
    uint8_t          pad_10[0x19];
    volatile uint8_t should_exit;  // +0x29
};

struct GraphicsQualityLodBand {
    float    threshold_a;
    float    threshold_b;
    uint32_t flags_or_float;
};

struct GraphicsQualityPreset {
    uint32_t               quality_level; // +0x00
    uint32_t               budget_a;      // +0x04
    uint32_t               budget_b;      // +0x08
    uint32_t               pad_0c;        // +0x0C
    GraphicsQualityLodBand lod_bands[5];  // +0x10

    void InitHigh();
    void InitMedium();
    void InitLow();
};

struct RenderTarget {
    virtual ~RenderTarget() {}
    uint8_t  pad_04[0x19C];
    uint32_t target_key_lo; // +0x1A0
    uint32_t target_key_hi; // +0x1A4

    void ReleaseSet();
};

struct IRenderTargetBase {
    virtual ~IRenderTargetBase() {}
};

struct IRenderTargetCube {
    virtual void CubeStub() {}
};

struct RenderTargetCube : IRenderTargetBase, IRenderTargetCube {
    uint8_t  pad_08[0x198];
    uint32_t target_key_lo; // +0x1A0
    uint32_t target_key_hi; // +0x1A4
};

struct RenderTargetBind2D {
    RenderTarget *target;
    uint32_t      mip_level;
};

struct RenderTargetBindCube {
    IRenderTargetCube *target_iface; // +0x04 subobject in RenderTargetCube
    uint32_t           mip_level;
    uint32_t           cube_face;
};

struct RenderView {
    uint8_t pad_00[0x44];
    int32_t slot_id; // +0x44
};

struct DynamicMeshStreamId {
    uint32_t value;
    DynamicMeshStreamId() : value(0) {}
    DynamicMeshStreamId(const DynamicMeshStreamId &o) : value(o.value) {}
};

struct DynamicMeshFillCallback {
    virtual void Stub0();
    virtual void Fill(DynamicMeshStreamId stream_id, void *vb_ptr, uint32_t vertex_count, void *ib_ptr, uint32_t index_count);
};

struct GraphicsManager {
    void       **vftable;                 // +0x000
    void        *ini_config;              // +0x004
    void        *hwnd;                    // +0x008
    bool8_t      windowed_mode;           // +0x00C
    uint8_t      pad_00d[3];              // +0x00D
    RenderView  *render_views[128];       // +0x010
    MdxnWrapper *mdxn_wrappers[128];      // +0x210
    int32_t      mdxn_wrapper_capacity;   // +0x410
    int32_t      render_mode;             // +0x414
    int32_t      mode5_active;            // +0x418
    int32_t      mode5_countdown_frames;  // +0x41C
    uint64_t     last_processed_frame;    // +0x420
    bool8_t      device_active;           // +0x428
    uint8_t      pad_429[0xDA6F];         // +0x429
    void        *profiler_callback;       // +0xDE98
    void        *profiler_user_data;      // +0xDE9C
    void        *profiler_arg1;           // +0xDEA0
    void        *profiler_arg2;           // +0xDEA4
    uint8_t      pad_dea8[0x85920];       // +0xDEA8
    RenderTarget backbuffer_target;       // +0x937C8

    bool     SetAntiAliasing(const uint8_t *enabled);
    bool     SetNumVSyncs(const uint8_t *vsync_enabled, uint32_t vsync_interval);
    bool     SetGammaRgb(float gamma);
    void     ResetDeviceState();
    uint32_t GetDisplayModeCount();
    uint32_t GetDisplayModeResolution(uint32_t index, uint32_t *out_w, uint32_t *out_h);
    int32_t  GetRenderMode() const;
    bool     SetRenderMode(int32_t mode);
    void     SetProfilerCallback(void *callback, void *arg1, void *arg2, void *user_data);
    void     RemoveMdxnWrapper(MdxnWrapper **wrapper_ptr);
    void     BindRenderViewTarget2D(RenderView *view, const RenderTargetBind2D *target_desc);
    void     BindRenderViewTargetCube(RenderView *view, const RenderTargetBindCube *cube_target_desc);
    void     DestroyRenderTarget(RenderTarget **rt_ptr);
    void     GetBackbufferRenderTarget(RenderTarget **out_rt);
    uint64_t GetSubMeshMaterialUid(uint64_t uid);
    void     UpdateDynamicMeshBuffers(const uint64_t *mesh_uid, uint32_t vertex_count, uint32_t index_count, DynamicMeshFillCallback *cb);
};

// External globals
extern ResourceManager        g_ResourceManager;
extern PendingUidPair         g_ResourceManager_PendingUids[];
extern void                  *g_ResourceManager_PendingPtrs[];
extern uint32_t               g_ResourceManager_PendingRefCount;
extern SamplerStateHashTable *g_Graphics_SamplerStateLut;
extern ResourceObjectPool     g_ResourceObjectPool;
extern RenderStateHashTable  *g_RenderStateHashTable;
extern void                  *g_Graphics_MainHwnd;
extern D3D9Device             g_D3D9Device;
extern volatile long          g_RenderDrawJobAtomicSeq;
extern uint8_t                g_Graphics_ResolutionChangedFlag;
extern uint8_t                g_Graphics_DeviceSuspendedOrShutdown;
extern uint8_t                g_Graphics_ImmediateReleaseMode;
extern DrspStreamer          *g_DrspStreamer;
extern volatile bool          g_DrawListThread_IsIdle;
extern bool                   g_DrawListThread_WorkDispatched;
extern HANDLE                 g_DrawListThread_DoneSemaphore;
extern RenderQueueManager    *g_ShiftRenderQueueHolder;
extern RenderQueueFacade      g_RenderQueueFacade;
extern volatile int32_t       g_RenderQueue_DeferredResetPending;
extern uint8_t                g_RenderQueue_SkipFilterConsume;
extern uint32_t               g_FrameSyncObj;
extern int32_t                g_BackbufferWidth;
extern int32_t                g_BackbufferHeight;
extern uint32_t               g_Graphics_ViewportLayerFlags[128];
extern uint64_t               g_RenderFrameCounter64;
extern uint8_t                g_DrawListThread_IsExecuting;
extern uint8_t                g_Graphics_ResourceMutationBusy;

DSF_LAYOUT_ASSERT(sizeof(SubmodelGeometry) == 0x20, submodel_geometry_prefix_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometry, vertex_buffers) == 0x14, submodel_vertex_buffers_offset);
DSF_LAYOUT_ASSERT(sizeof(((SubmodelGeometry *)0)->vertex_buffers) == 8, submodel_vertex_buffers_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometry, index_buffer) == 0x1C, submodel_index_buffer_offset);
DSF_LAYOUT_ASSERT(sizeof(SubMeshResource) == 0x60, submesh_resource_size);

#endif // GRAPHICS_MANAGER_CORE_H
