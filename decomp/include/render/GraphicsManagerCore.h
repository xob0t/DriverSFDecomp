#ifndef GRAPHICS_MANAGER_CORE_H
#define GRAPHICS_MANAGER_CORE_H

#include "render/D3D9BufferViews.h"
#include "common/WaitForSingleObject.h"
#include "common/HashCrc32.h"
#include "render/GraphicsGlobals.h"
#include "render/RenderFrameCounter.h"
#include "render/ResourcePendingRefCount.h"
#include "common/dsf_base.h"
#include "render/MdxnWrapper.h"
#include "render/ResourceManagerService.h"
#include "render/ShaderParamBlock.h"
#include "render/DynamicMeshFillCallbackRef.h"

typedef unsigned long DWORD;
typedef long LONG;
typedef LONG *LPLONG;

extern void __cdecl GameAllocator_Free(void *ptr);

extern "C" {
    uint32_t __cdecl RenderQueue_FilterRange(const void *range, void *queue);
    uint32_t __cdecl D3D9_MapPrimitiveType(uint32_t engine_prim_type);
    __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE hSemaphore, LONG lReleaseCount, LPLONG lpPreviousCount);
}

extern void __cdecl GraphicsManager_TouchResourceFrameStamp(uint64_t uid);
extern uint64_t __cdecl GraphicsManager_GetSubMeshMaterialUidImpl(uint64_t uid);

#include "render/Vec4Ex.h"

struct ShaderParamPoolEntry {
    ShaderParamBlock *block;
};

#include "common/PendingUidPair.h"

struct ShaderParamPoolHandle {
    ShaderParamPoolEntry *entry;
    ShaderParamPoolHandle(ShaderParamPoolEntry *e) : entry(e) {}
    ShaderParamPoolHandle(const ShaderParamPoolHandle &o) : entry(o.entry) {}
};

struct ResourceObjectPool {
    ShaderParamPoolEntry *Allocate(uint32_t size, uint32_t align, uint32_t flags);
};

struct RenderStateHashNode {
    RenderStateHashNode *m_bucketNext; // +0x00
    RenderStateHashNode *m_listNext;   // +0x04
    uint32_t             m_paramId;    // +0x08
    uint32_t             m_value;      // +0x0C
};

struct RenderStateHashTable {
    RenderStateHashNode *m_poolFreeHead;  // +0x000
    uint32_t             m_poolFreeCount; // +0x004
    uint32_t             m_activeCount;   // +0x008
    RenderStateHashNode  m_nodes[30];     // +0x00C..+0x1EB
    RenderStateHashNode *m_buckets[31];   // +0x1EC..+0x267
    RenderStateHashNode *m_head;          // +0x268

    uint32_t FindParam(uint32_t param_id) const;
};

DSF_LAYOUT_ASSERT(sizeof(RenderStateHashNode) == 0x10, RenderStateHashNode_size);
DSF_LAYOUT_ASSERT(offsetof(RenderStateHashNode, m_paramId) == 0x08, RenderStateHashNode_paramId);
DSF_LAYOUT_ASSERT(offsetof(RenderStateHashNode, m_value) == 0x0C, RenderStateHashNode_value);
DSF_LAYOUT_ASSERT(offsetof(RenderStateHashTable, m_buckets) == 0x1EC, RenderStateHashTable_buckets);

struct SamplerStateHashTable {
    uint8_t entries[32];
    uint32_t FindParam(uint32_t key) const {
        return entries[key & 0x1Fu];
    }
};

#include "render/ResourceSlotNode.h"

struct MaterialTextureSlot {
    uint8_t  pad_00[0x08];
    uint64_t uid;          // +0x08
    uint32_t field_10;     // +0x10
    uint32_t param_value;  // +0x14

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
            g_ResourceManager.UnregisterRef(static_cast<void *>(&material_uid));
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

#include "render/D3D9Device.h"

struct DrspStreamer {
    void SetSyncMode(bool enable_sync);
    void TickActiveJobs();
};

struct DrawQueueEntry {
    uint64_t sort_key;            // +0x00
    uint32_t command_type;        // +0x08
    void    *submodel_record;     // +0x0C
    void    *draw_instance;       // +0x10
    uint32_t field_14;            // +0x14
    void    *gpu_shader_resource; // +0x18
    void    *technique_data;      // +0x1C
};

struct DrawQueueConstantsBlock {
    uint8_t pad_00[0x18000];  // +0x00000..+0x17FFF
    uint8_t dirty_flags[128]; // +0x18000..+0x1807F
};

struct DrawQueue {
    long                     count;           // +0x00
    int32_t                  capacity;        // +0x04
    DrawQueueConstantsBlock *constants_block; // +0x08
    DrawQueueEntry          *entries;         // +0x0C

    void Push(const DrawQueueEntry *entry);
    void ResetDirtyFlags() {
        for (uint32_t i = 0; i < 0x80u; ++i) {
            constants_block->dirty_flags[i] = 0;
        }
    }
};

struct DrawQueueRange {
    DrawQueueEntry *begin;
    DrawQueueEntry *end;
};

struct RenderQueueManager {
    uint32_t   active_buffer_index; // +0x00
    DrawQueue *producer_queue;      // +0x04
    DrawQueue *consumer_queue;      // +0x08
    DrawQueue *public_queue;        // +0x0C
    DrawQueue *override_queue;      // +0x10
    uint8_t    pad_14[0x130134];    // +0x14..+0x130147
    DrawQueue *queue_ptrs[2];       // +0x130148..+0x13014F

    void SelectPublicQueues();
    void SwapBuffers();
};

class Camera;

struct RenderViewportContext {
    uint8_t pad00[0x44];
    int32_t registrySlot;
};

struct RenderViewport {
    uint8_t pad00[8];
    RenderViewportContext *context;
    uint8_t pad0C[0x118];
    Camera *external_camera;

    void SetExternalCamera(Camera *camera);
    Camera **GetExternalCamera(Camera **out) const;
    int32_t GetRegistrySlot() const;

    void SetRenderTarget(uint32_t rt_key_lo, uint32_t rt_key_hi, int32_t w, int32_t h, uint32_t mip_level, uint32_t cube_face);
};

struct RenderViewportRect {
    float    rect_x;        // +0x00
    float    rect_y;        // +0x04
    float    rect_w;        // +0x08
    float    rect_h;        // +0x0C
    float    target_width;  // +0x10
    float    target_height; // +0x14
    uint8_t  pad_18[0x1C];  // +0x18..+0x33
    uint8_t  flag_34;       // +0x34
    uint8_t  flag_35;       // +0x35
    uint8_t  pad_36[0x02];  // +0x36..+0x37

    RenderViewportRect();
};

struct RenderQueueFacade {
    void            ResetFrameBanks();
    void            SortQueue(int32_t arg);
    void            ResetDeviceState();
    void            ExecuteConsumerQueue();
    void            EnsureStatsAndPresent();
    RenderViewport *GetSlotValue(int32_t slot_index);
    bool8_t         Shutdown();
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

struct ICommonPureBase {
    virtual ~ICommonPureBase() {}
};

struct IRenderTargetBase : ICommonPureBase {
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

#include "render/RenderView.h"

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
    void     UpdateDynamicMeshBuffers(const uint64_t *mesh_uid, uint32_t vertex_count, uint32_t index_count, DynamicMeshFillCallbackRef cb);
};

// External globals
extern PendingUidPair         g_ResourceManager_PendingUids[];
extern void                  *g_ResourceManager_PendingPtrs[];
extern SamplerStateHashTable *g_Graphics_SamplerStateLut;
extern ResourceObjectPool     g_ResourceObjectPool;
extern RenderStateHashTable  *g_RenderStateHashTable;
extern void                  *g_Graphics_MainHwnd;
extern D3D9Device             g_D3D9Device;
extern volatile long          g_RenderDrawJobAtomicSeq;
extern uint8_t                g_Graphics_ResolutionChangedFlag;
extern uint8_t                g_Graphics_ImmediateReleaseMode;
extern DrspStreamer          *g_DrspStreamer;
extern volatile bool          g_DrawListThread_IsIdle;
extern RenderQueueManager    *g_ShiftRenderQueueHolder;
extern RenderQueueFacade      g_RenderQueueFacade;
extern volatile uint32_t      g_RenderQueue_DeferredResetPending;
extern uint8_t                g_RenderQueue_SkipFilterConsume;
extern uint32_t               g_Graphics_ViewportLayerFlags[128];
extern uint8_t                g_DrawListThread_IsExecuting;

DSF_LAYOUT_ASSERT(sizeof(SubmodelGeometry) == 0x20, submodel_geometry_prefix_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometry, vertex_buffers) == 0x14, submodel_vertex_buffers_offset);
DSF_LAYOUT_ASSERT(sizeof(((SubmodelGeometry *)0)->vertex_buffers) == 8, submodel_vertex_buffers_size);
DSF_LAYOUT_ASSERT(offsetof(SubmodelGeometry, index_buffer) == 0x1C, submodel_index_buffer_offset);
DSF_LAYOUT_ASSERT(sizeof(SubMeshResource) == 0x60, submesh_resource_size);

#define DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(cond, name) typedef char dsf_graphics_mgr_core_sa_##name[(cond) ? 1 : -1]
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(MaterialTextureSlot, uid) == 0x8, MaterialTextureSlot_uid);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(GraphicsResource) == 0x20, GraphicsResource_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, index_count) == 0, D3DIndexBuffer_index_count);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_dynamic) == 0xC, D3DIndexBuffer_is_dynamic);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, d3d_ib) == 0x10, D3DIndexBuffer_d3d_ib);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, staging_buffer) == 0x14, D3DIndexBuffer_staging_buffer);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, locked_ptr) == 0x18, D3DIndexBuffer_locked_ptr);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_locked) == 0x1C, D3DIndexBuffer_is_locked);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_uploaded) == 0x1D, D3DIndexBuffer_is_uploaded);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_count) == 0, D3DVertexBuffer_vertex_count);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_decl_info) == 0x4, D3DVertexBuffer_vertex_decl_info);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_dynamic) == 0xC, D3DVertexBuffer_is_dynamic);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, d3d_vb) == 0x10, D3DVertexBuffer_d3d_vb);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, staging_buffer) == 0x14, D3DVertexBuffer_staging_buffer);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, locked_ptr) == 0x18, D3DVertexBuffer_locked_ptr);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_locked) == 0x1C, D3DVertexBuffer_is_locked);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_uploaded) == 0x1D, D3DVertexBuffer_is_uploaded);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_stride) == 0x20, D3DVertexBuffer_vertex_stride);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(SubmodelGeometry, vertex_buffers) == 0x14, SubmodelGeometry_vertex_buffers);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(SubmodelGeometry, index_buffer) == 0x1C, SubmodelGeometry_index_buffer);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(SubMeshResource) == 0x60, SubMeshResource_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(DisplaySettings) == 0x30, DisplaySettings_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, width) == 0, DisplaySettings_width);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, height) == 0x4, DisplaySettings_height);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, gamma_rgb) == 0x10, DisplaySettings_gamma_rgb);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, vsync_enable) == 0x1C, DisplaySettings_vsync_enable);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, vsync_interval_flag) == 0x1D, DisplaySettings_vsync_interval_flag);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, msaa_enable) == 0x1E, DisplaySettings_msaa_enable);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, tex_filter_mode) == 0x20, DisplaySettings_tex_filter_mode);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, vsync_interval) == 0x24, DisplaySettings_vsync_interval);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DisplaySettings, windowed) == 0x28, DisplaySettings_windowed);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(DrawQueueEntry) == 0x20, DrawQueueEntry_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueueEntry, sort_key) == 0x00, DrawQueueEntry_sort_key);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueueEntry, command_type) == 0x08, DrawQueueEntry_command_type);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueueEntry, technique_data) == 0x1C, DrawQueueEntry_technique_data);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueueConstantsBlock, dirty_flags) == 0x18000, DrawQueueConstantsBlock_dirty_flags);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueue, count) == 0, DrawQueue_count);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueue, constants_block) == 0x8, DrawQueue_constants_block);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawQueue, entries) == 0xC, DrawQueue_entries);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, active_buffer_index) == 0, RenderQueueManager_active_buffer_index);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, producer_queue) == 0x4, RenderQueueManager_producer_queue);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, consumer_queue) == 0x8, RenderQueueManager_consumer_queue);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, public_queue) == 0xC, RenderQueueManager_public_queue);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, override_queue) == 0x10, RenderQueueManager_override_queue);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderQueueManager, queue_ptrs) == 0x130148, RenderQueueManager_queue_ptrs);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(RenderViewportRect) == 0x38, RenderViewportRect_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderViewportRect, rect_x) == 0x00, RenderViewportRect_rect_x);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderViewportRect, target_width) == 0x10, RenderViewportRect_target_width);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderViewportRect, target_height) == 0x14, RenderViewportRect_target_height);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderViewportRect, flag_34) == 0x34, RenderViewportRect_flag_34);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderViewportRect, flag_35) == 0x35, RenderViewportRect_flag_35);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawListThreadContext, start_sem) == 0x8, DrawListThreadContext_start_sem);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawListThreadContext, done_sem) == 0xC, DrawListThreadContext_done_sem);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(DrawListThreadContext, should_exit) == 0x29, DrawListThreadContext_should_exit);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(GraphicsQualityPreset, quality_level) == 0, GraphicsQualityPreset_quality_level);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(GraphicsQualityPreset, budget_a) == 0x4, GraphicsQualityPreset_budget_a);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(GraphicsQualityPreset, budget_b) == 0x8, GraphicsQualityPreset_budget_b);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(GraphicsQualityPreset, lod_bands) == 0x10, GraphicsQualityPreset_lod_bands);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(sizeof(RenderView) == 0x48, RenderView_size);
DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT(offsetof(RenderView, slot_id) == 0x44, RenderView_slot_id);
#undef DSF_GRAPHICS_MGR_CORE_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(RenderViewportContext, registrySlot) == 0x44, RenderViewportContext_registrySlot);
DSF_LAYOUT_ASSERT(offsetof(RenderViewport, context) == 0x8, RenderViewport_context);
DSF_LAYOUT_ASSERT(offsetof(RenderViewport, external_camera) == 0x124, RenderViewport_external_camera);

#endif // GRAPHICS_MANAGER_CORE_H
