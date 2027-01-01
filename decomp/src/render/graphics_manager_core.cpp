#include "render/D3D9EffectLeaves.h"
#include "render/GraphicsManagerCore.h"
#include "common/ReadWriteBarrier.h"
#include <intrin.h>
#include <string.h>

#pragma intrinsic(_InterlockedExchange)
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(__debugbreak)

// FUNCTION: DRIVER 0x00BA9CE0
void ShaderParamBlock::AddVec4ArrayCopy(const uint32_t *param_id, const Vec4Ex *vecs, int32_t vec_count) {
    uint32_t byteSize = static_cast<uint32_t>(vec_count) * sizeof(Vec4Ex);
    Vec4Ex *dst = static_cast<Vec4Ex *>(allocator->Alloc(byteSize, 16));
    for (int32_t i = 0; i < vec_count; ++i) {
        dst[i] = vecs[i];
    }
    values_array[count].d0 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d1 = static_cast<uint32_t>(vec_count);
    values_array[count].d2 = byteSize;
    keys_array[count].type = 13;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA9D90 SIZE 0xF2
void ShaderParamBlock::AddFloatArrayCopy(const uint32_t *param_id, const float *values, int32_t val_count) {
    uint32_t byteSize = static_cast<uint32_t>(val_count) * sizeof(float);
    float *dst = static_cast<float *>(allocator->Alloc(byteSize, 16));
    for (int32_t i = 0; i < val_count; ++i) {
        dst[i] = values[i];
    }
    values_array[count].d0 = reinterpret_cast<uint32_t>(dst);
    values_array[count].d1 = static_cast<uint32_t>(val_count);
    values_array[count].d2 = byteSize;
    keys_array[count].type = 12;
    keys_array[count].id = *param_id;
    count += 1;
}

// FUNCTION: DRIVER 0x00BA9E90
uint32_t ShaderParamBlock::FindParamIndex(const uint32_t *param_id) const {
    for (uint32_t i = 0; i < count; ++i) {
        if (keys_array[i].id == *param_id) {
            return i;
        }
    }
    return 0xFFFFFFFFu;
}

// FUNCTION: DRIVER 0x00BA9EC0 SIZE 0x103
void ShaderParamBlock::DeepCopy(const ShaderParamBlock *src) {
    uint32_t n = src->count;
    count = n;
    for (uint32_t i = 0; i < n; ++i) {
        values_array[i] = src->values_array[i];
        keys_array[i] = src->keys_array[i];
        switch (keys_array[i].type) {
        case 8: {
            uint32_t sz = src->values_array[i].d2;
            void *dst = allocator->Alloc(sz, 16);
            values_array[i].d0 = reinterpret_cast<uint32_t>(dst);
            memcpy(dst, reinterpret_cast<const void *>(src->values_array[i].d0), sz);
            break;
        }
        case 10:
        case 12:
        case 13: {
            uint32_t sz = src->values_array[i].d2;
            void *dst = allocator->Alloc(sz, 16);
            values_array[i].d0 = reinterpret_cast<uint32_t>(dst);
            memcpy(dst, reinterpret_cast<const void *>(src->values_array[i].d0), sz);
            break;
        }
        case 4:
        case 9:
        case 11:
        case 14: {
            uint32_t sz = src->values_array[i].d3;
            void *dst = allocator->Alloc(sz, 16);
            values_array[i].d1 = reinterpret_cast<uint32_t>(dst);
            memcpy(dst, reinterpret_cast<const void *>(src->values_array[i].d1), sz);
            break;
        }
        default:
            break;
        }
    }
}

// Copy each word separately so the high word is read from the live slot after the barrier.
static inline void QueuePendingUid(uint64_t *slot) {
    const uint8_t *bytes = reinterpret_cast<const uint8_t *>(slot);
    memcpy(&g_ResourceManager_PendingUids[g_ResourceManager_PendingRefCount].lo,
           bytes, sizeof(uint32_t));
    _ReadWriteBarrier();
    memcpy(&g_ResourceManager_PendingUids[g_ResourceManager_PendingRefCount].hi,
           bytes + offsetof(PendingUidPair, hi), sizeof(uint32_t));
    _ReadWriteBarrier();
    g_ResourceManager_PendingPtrs[g_ResourceManager_PendingRefCount] = slot;
    _ReadWriteBarrier();
    g_ResourceManager_PendingRefCount += 1;
}

// FUNCTION: DRIVER 0x00BA9FD0
void ShaderParamBlock::AddTextureRef(const uint32_t *param_id, const uint64_t *tex_uid) {
    values_array[count].texture_uid = *tex_uid;
    uint64_t flag = *tex_uid >> 63;
    if (allocator != 0) {
        if (flag != 1) {
            g_ResourceManager.ResolveInPlaceAny(&values_array[count].texture_uid);
        }
    } else if (flag != 1) {
        QueuePendingUid(&values_array[count].texture_uid);
    }
    keys_array[count].type = 5;
    keys_array[count].id = *param_id;
    count += 1;
    GraphicsManager_TouchResourceFrameStamp(*tex_uid);
}

// FUNCTION: DRIVER 0x00BAA0A0
void ShaderParamBlock::AddSamplerState(const uint32_t *state_key, const uint32_t *stage_or_hash, uint32_t value) {
    uint32_t k = *reinterpret_cast<const volatile uint32_t *>(state_key);
    values_array[count].d0 = g_Graphics_SamplerStateLut->FindParam(k);
    values_array[count].d1 = *stage_or_hash;
    values_array[count].d2 = value;
    keys_array[count].type = 6;
    keys_array[count].id = *state_key ^ *stage_or_hash;
    count += 1;
}

// FUNCTION: DRIVER 0x00BAA110
ShaderParamPoolHandle ShaderParamBlock_AllocFromPool(uint32_t capacity) {
    uint32_t valuesSize = capacity * sizeof(ShaderParamValue);
    uint32_t alignedValues = AlignShaderSize(AlignShaderSize(sizeof(ShaderParamBlock)) + valuesSize);
    uint32_t totalSize = AlignShaderSize(alignedValues + capacity * sizeof(ShaderParamKey));
    ShaderParamPoolHandle result(g_ResourceObjectPool.Allocate(totalSize, 0x10, 0));
    ShaderParamBlock *block = result.entry->block;
    ShaderParamValue *values = AlignShaderArray<ShaderParamValue>(block + 1);
    block->capacity = capacity;
    block->values_array = values;
    block->keys_array = AlignShaderArray<ShaderParamKey>(values + capacity);
    block->count = 0;
    block->allocator = 0;
    block->field_14 = 0;
    block->field_1c = 0;
    block->field_18 = 0;
    block->aux_array = 0;
    return result;
}

// FUNCTION: DRIVER 0x00BAA180
ShaderParamPoolHandle ShaderParamBlock_AllocFromPoolWithAux(uint32_t capacity) {
    uint32_t valuesSize = capacity * sizeof(ShaderParamValue);
    uint32_t alignedValues = AlignShaderSize(AlignShaderSize(sizeof(ShaderParamBlock)) + valuesSize);
    uint32_t alignedKeys = AlignShaderSize(alignedValues + capacity * sizeof(ShaderParamKey));
    uint32_t totalSize = AlignShaderSize(alignedKeys + capacity * 8u);
    ShaderParamPoolHandle result(g_ResourceObjectPool.Allocate(totalSize, 0x10, 0));
    ShaderParamBlock *block = result.entry->block;
    ShaderParamValue *values = AlignShaderArray<ShaderParamValue>(block + 1);
    block->values_array = values;
    ShaderParamKey *keys = AlignShaderArray<ShaderParamKey>(values + capacity);
    block->capacity = capacity;
    block->aux_array = AlignShaderArray<void>(keys + capacity);
    block->count = 0;
    block->allocator = 0;
    block->field_14 = 0;
    block->field_1c = 0;
    block->field_18 = 0;
    block->keys_array = keys;
    return result;
}

// FUNCTION: DRIVER 0x00BAA1F0
void ShaderParamBlock::AddRenderState(const uint32_t *state_hash, uint32_t value) {
    uint32_t slot = g_RenderStateHashTable->FindParam(*state_hash);
    values_array[count].d0 = slot;
    values_array[count].d1 = value;
    keys_array[count].type = 7;
    keys_array[count].id = *state_hash;
    count += 1;
}

// FUNCTION: DRIVER 0x00BAA250
uint32_t Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t size) {
    return Hash_ComputeCrc32(static_cast<const uint8_t *>(data), size, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00BAA290
void MaterialTextureSlot::SetUid(uint64_t new_uid) {
    if (uid != new_uid) {
        if (uid != 0xFFFFFFFFFFFFFFFFULL) {
            g_ResourceManager.UnregisterRef(static_cast<void *>(&uid));
        }
        uid = new_uid;
        QueuePendingUid(&uid);
    }
}

// FUNCTION: DRIVER 0x00BAA300
void SubMeshResource::SetMaterialUid(uint64_t new_uid) {
    if (material_uid != new_uid) {
        if (material_uid != 0xFFFFFFFFFFFFFFFFULL) {
            g_ResourceManager.UnregisterRef(static_cast<void *>(&material_uid));
        }
        material_uid = new_uid;
        if (new_uid != 0xFFFFFFFFFFFFFFFFULL) {
            QueuePendingUid(&material_uid);
        }
    }
}

// FUNCTION: DRIVER 0x00BAA380
SubMeshResource *SubMeshResource::ScalarDeletingDtor(uint8_t flags) {
    this->SubMeshResource::~SubMeshResource();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BAA3D0
IndexBufferResource *IndexBufferResource::ScalarDeletingDtor(uint8_t flags) {
    Destruct();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BAA3F0
VertexBufferResource *VertexBufferResource::ScalarDeletingDtor(uint8_t flags) {
    Destruct();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BAA410
void GraphicsManager_SetMainHwnd(void *hwnd) {
    g_Graphics_MainHwnd = hwnd;
}

// FUNCTION: DRIVER 0x00BAA420
void *GraphicsManager_GetMainHwnd() {
    return g_Graphics_MainHwnd;
}

// FUNCTION: DRIVER 0x00BAA430
bool GraphicsManager::SetAntiAliasing(const uint8_t *enabled) {
    DisplaySettings settings;
    g_D3D9Device.GetDisplaySettings(&settings);
    settings.msaa_enable = *enabled;
    g_D3D9Device.ApplyDisplaySettings(&settings);
    return true;
}

// FUNCTION: DRIVER 0x00BAA470
bool GraphicsManager::SetNumVSyncs(const uint8_t *vsync_enabled, uint32_t vsync_interval) {
    DisplaySettings settings;
    g_D3D9Device.GetDisplaySettings(&settings);
    settings.vsync_enable = *vsync_enabled;
    settings.vsync_interval_flag = 0;
    settings.vsync_interval = vsync_interval;
    g_D3D9Device.ApplyDisplaySettings(&settings);
    return true;
}

// FUNCTION: DRIVER 0x00BAA4B0
bool GraphicsManager::SetGammaRgb(float gamma) {
    DisplaySettings settings;
    g_D3D9Device.GetDisplaySettings(&settings);
    settings.gamma_rgb[0] = gamma;
    settings.gamma_rgb[1] = gamma;
    settings.gamma_rgb[2] = gamma;
    g_D3D9Device.ApplyDisplaySettings(&settings);
    return true;
}

// FUNCTION: DRIVER 0x00BAA550
void GraphicsManager::ResetDeviceState() {
    _InterlockedExchange(&g_RenderDrawJobAtomicSeq, 0);
    g_RenderQueueFacade.ResetFrameBanks();
    device_active = 0;
    hwnd = 0;
}

// FUNCTION: DRIVER 0x00BAA5B0
uint32_t GraphicsManager::GetDisplayModeCount() {
    return g_D3D9Device.GetDisplayModeCount();
}

// FUNCTION: DRIVER 0x00BAA5C0
uint32_t GraphicsManager::GetDisplayModeResolution(uint32_t index, uint32_t *out_w, uint32_t *out_h) {
    return g_D3D9Device.GetDisplayModeResolution(index, out_w, out_h);
}

// FUNCTION: DRIVER 0x00BAA7D0
void GraphicsManager_MarkResolutionChanged() {
    g_Graphics_ResolutionChangedFlag = 1;
}

// FUNCTION: DRIVER 0x00BAACA0
int32_t GraphicsManager::GetRenderMode() const {
    return render_mode;
}

// FUNCTION: DRIVER 0x00BAACB0 SIZE 0xE8
bool GraphicsManager::SetRenderMode(int32_t mode) {
    if (g_Graphics_DeviceSuspendedOrShutdown != 0) {
        return true;
    }
    g_DrspStreamer->SetSyncMode(mode == 2);
    switch (mode) {
    case 0:
        render_mode = 0;
        g_Graphics_ImmediateReleaseMode = 0;
        g_Graphics_DeviceSuspendedOrShutdown = 0;
        return true;
    case 2:
        render_mode = 2;
        g_Graphics_ImmediateReleaseMode = 1;
        return true;
    case 3:
        render_mode = 3;
        _InterlockedExchange(&g_RenderDrawJobAtomicSeq, 0);
        g_RenderQueueFacade.ResetFrameBanks();
        g_Graphics_DeviceSuspendedOrShutdown = 1;
        return true;
    case 4:
        return true;
    case 5:
        if (mode5_active == 0) {
            mode5_countdown_frames = 2;
        }
        mode5_active = 1;
        return true;
    default:
        render_mode = mode;
        return true;
    }
}

static inline bool DrawListThread_PollDone() {
    if (g_DrawListSyncObj1.m_workDispatched) {
        if (WaitForSingleObject(g_DrawListSyncObj1.m_doneSemaphore, 0) == 0) {
            g_DrawListSyncObj1.m_workDispatched = false;
        }
    }
    return !g_DrawListSyncObj1.m_workDispatched;
}

// FUNCTION: DRIVER 0x00BAAE20
bool DrawListThread_IsBusy() {
    if (!g_DrawListThread_IsIdle) {
        if (DrawListThread_PollDone()) {
            g_DrawListThread_IsIdle = true;
        }
    }
    return !g_DrawListThread_IsIdle;
}

// FUNCTION: DRIVER 0x00BAAE70
void DrawListThread_WaitIdle() {
    if (!g_DrawListThread_IsIdle) {
        if (g_DrawListSyncObj1.m_workDispatched) {
            WaitForSingleObject(g_DrawListSyncObj1.m_doneSemaphore, 0xFFFFFFFFu);
            g_DrawListSyncObj1.m_workDispatched = false;
        }
        g_DrawListThread_IsIdle = true;
    }
}

// FUNCTION: DRIVER 0x00BAAEA0
void RenderQueue_FilterAndConsume() {
    DrawQueue *q = g_DrawQueueHolder.manager->consumer_queue;
    DrawQueueRange range;
    range.begin = q->entries;
    range.end = range.begin + q->count;
    if (g_RenderQueue_DeferredResetPending == 1) {
        g_RenderQueueFacade.SortQueue(1);
        g_RenderQueue_DeferredResetPending = 0;
    }
    if (g_RenderQueue_SkipFilterConsume == 0) {
        g_RenderQueueFacade.ResetDeviceState();
        RenderQueue_FilterRange(&range, q);
        g_RenderQueueFacade.ExecuteConsumerQueue();
        g_RenderQueueFacade.EnsureStatsAndPresent();
    }
    g_D3D9Device.NoOpStub_00BAFDF0(&g_DrawListSyncObj2);
}

// FUNCTION: DRIVER 0x00BAAF30
int32_t GraphicsManager_GetBackbufferWidth() {
    return g_BackbufferWidth;
}

// FUNCTION: DRIVER 0x00BAAF40
int32_t GraphicsManager_GetBackbufferHeight() {
    return g_BackbufferHeight;
}

// FUNCTION: DRIVER 0x00BAAF50
uint64_t GraphicsManager_AllocTransientResourceId() {
    return g_ResourceManager.AllocTransientId();
}

// FUNCTION: DRIVER 0x00BAAF70
void GraphicsManager::SetProfilerCallback(void *callback, void *arg1, void *arg2, void *user_data) {
    profiler_callback = callback;
    profiler_arg2 = arg2;
    profiler_arg1 = arg1;
    profiler_user_data = user_data;
}

// FUNCTION: DRIVER 0x00BAB020 SIZE 0x0A
void GraphicsManager_OnAppOrReplayModeChange() {
    g_D3D9Device.NoOpStub_00BAFFB0();
}

// FUNCTION: DRIVER 0x00BAB060
bool8_t GraphicsManager_ConsumeResolutionChanged() {
    bool8_t prev = g_Graphics_ResolutionChangedFlag;
    g_Graphics_ResolutionChangedFlag = 0;
    return prev;
}

// FUNCTION: DRIVER 0x00BAB1F0
void GraphicsQualityPreset::InitHigh() {
    lod_bands[0].threshold_a = 0.026697f;
    lod_bands[0].threshold_b = 0.01f;
    lod_bands[1].threshold_a = 0.00643125f;
    lod_bands[1].threshold_b = 0.005f;
    lod_bands[2].threshold_a = 0.00511777f;
    lod_bands[2].threshold_b = 0.0005f;
    lod_bands[3].threshold_a = 6.8e-05f;
    lod_bands[3].threshold_b = 1e-05f;
    lod_bands[4].threshold_a = 0.0f;
    quality_level = 2;
    budget_a = 0x600;
    budget_b = 0x800;
    lod_bands[0].flags_or_float = 4;
    lod_bands[1].flags_or_float = 8;
    lod_bands[2].flags_or_float = 16;
    lod_bands[3].flags_or_float = 1;
    lod_bands[4].threshold_b = 1e-06f;
    lod_bands[4].flags_or_float = 0;
}

// FUNCTION: DRIVER 0x00BAB2B0
void GraphicsQualityPreset::InitMedium() {
    lod_bands[0].threshold_a = 0.1068335f;
    lod_bands[0].threshold_b = 0.01f;
    lod_bands[1].threshold_a = 0.0032125f;
    lod_bands[1].threshold_b = 0.005f;
    lod_bands[2].threshold_a = 0.0025f;
    lod_bands[2].threshold_b = 0.0005f;
    lod_bands[3].threshold_a = 6.8e-05f;
    lod_bands[3].threshold_b = 1e-05f;
    lod_bands[4].threshold_a = 0.0f;
    quality_level = 1;
    budget_a = 0x400;
    budget_b = 0x600;
    lod_bands[0].flags_or_float = 4;
    lod_bands[1].flags_or_float = 8;
    lod_bands[2].flags_or_float = 16;
    lod_bands[3].flags_or_float = 1;
    lod_bands[4].threshold_b = 1e-06f;
    lod_bands[4].flags_or_float = 0;
}

// FUNCTION: DRIVER 0x00BAB370
void GraphicsQualityPreset::InitLow() {
    lod_bands[0].threshold_a = 0.26697f;
    lod_bands[0].threshold_b = 0.01f;
    lod_bands[1].threshold_a = 0.0643125f;
    lod_bands[1].threshold_b = 0.005f;
    lod_bands[2].threshold_a = 0.00511777f;
    lod_bands[2].threshold_b = 0.0005f;
    lod_bands[3].threshold_a = 6.8e-05f;
    lod_bands[3].threshold_b = 1e-05f;
    lod_bands[4].threshold_a = 0.0f;
    quality_level = 0;
    budget_a = 0x300;
    budget_b = 0x400;
    lod_bands[0].flags_or_float = 4;
    lod_bands[1].flags_or_float = 8;
    lod_bands[2].flags_or_float = 16;
    lod_bands[3].flags_or_float = 1;
    lod_bands[4].threshold_b = 1e-06f;
    lod_bands[4].flags_or_float = 0;
}

// FUNCTION: DRIVER 0x00BAB620
uint32_t GraphicsManager_GetViewportLayerFlag(int32_t view_slot) {
    return g_Graphics_ViewportLayerFlags[view_slot];
}

// FUNCTION: DRIVER 0x00BAB630
void GraphicsManager_BeginFrame() {
    DrawListThread_WaitIdle();
    g_D3D9Device.NoOpStub_00BAFDF0(&g_DrawListSyncObj2);
    g_D3D9Device.LockPresent();
    g_D3D9Device.NoOpStub_00BAF500();
    g_D3D9Device.PresentFrame();
    g_DrspStreamer->TickActiveJobs();
    g_RenderFrameCounter64 += 1;
}

// FUNCTION: DRIVER 0x00BAB6B0
void DrawListThread_Entry(DrawListThreadContext *ctx) {
    WaitForSingleObject(ctx->start_sem, 0xFFFFFFFFu);
    g_DrawListThread_IsExecuting = 1;
    while (ctx->should_exit == 0) {
        RenderQueue_FilterAndConsume();
        g_DrawListThread_IsExecuting = 0;
        ReleaseSemaphore(ctx->done_sem, 1, 0);
        WaitForSingleObject(ctx->start_sem, 0xFFFFFFFFu);
        g_DrawListThread_IsExecuting = 1;
    }
}

// FUNCTION: DRIVER 0x00BAB710
void GraphicsManager::RemoveMdxnWrapper(MdxnWrapper **wrapper_ptr) {
    (*wrapper_ptr)->Release();
    for (int32_t i = 0; i < mdxn_wrapper_capacity; ++i) {
        if (mdxn_wrappers[i] == *wrapper_ptr) {
            mdxn_wrappers[i] = 0;
            break;
        }
    }
    delete *wrapper_ptr;
}

// FUNCTION: DRIVER 0x00BAB770
void GraphicsManager::BindRenderViewTarget2D(RenderView *view, const RenderTargetBind2D *target_desc) {
    int32_t slot_id = *reinterpret_cast<const volatile int32_t *>(&view->slot_id);
    RenderTarget *rt = target_desc->target;
    RenderViewport *vp = g_RenderQueueFacade.GetSlotValue(slot_id);
    if (rt == &m_backbufferRenderTarget) {
        vp->SetRenderTarget(rt->target_key_lo, rt->target_key_hi, g_BackbufferWidth, g_BackbufferHeight, 0, 0);
        return;
    }
    vp->SetRenderTarget(rt->target_key_lo, rt->target_key_hi, 0x100, 0x100, target_desc->mip_level, 0);
}

// FUNCTION: DRIVER 0x00BAB7F0
void GraphicsManager::BindRenderViewTargetCube(RenderView *view, const RenderTargetBindCube *cube_target_desc) {
    RenderTargetCube *cube = static_cast<RenderTargetCube *>(cube_target_desc->target_iface);
    int32_t slot_id = *reinterpret_cast<const volatile int32_t *>(&view->slot_id);
    RenderViewport *vp = g_RenderQueueFacade.GetSlotValue(slot_id);
    uint32_t key_lo = cube->target_key_lo;
    uint32_t key_hi = cube->target_key_hi;
    vp->SetRenderTarget(key_lo, key_hi, 0x100, 0x100, cube_target_desc->mip_level, D3D9_MapPrimitiveType(cube_target_desc->cube_face));
}

// FUNCTION: DRIVER 0x00BAB850
void GraphicsManager::DestroyRenderTarget(RenderTarget **rt_ptr) {
    (*rt_ptr)->ReleaseSet();
    delete *rt_ptr;
}

// FUNCTION: DRIVER 0x00BAB8B0
void GraphicsManager::GetBackbufferRenderTarget(RenderTarget **out_rt) {
    *out_rt = &m_backbufferRenderTarget;
}

// FUNCTION: DRIVER 0x00BAB8C0
uint64_t GraphicsManager::GetSubMeshMaterialUid(uint64_t uid) {
    return GraphicsManager_GetSubMeshMaterialUidImpl(uid);
}

static inline SubMeshResource *ResolveSubMeshHandle(uint64_t uid) {
    if ((uid >> 63) == 1) {
        return reinterpret_cast<SubMeshResource *>(static_cast<uint32_t>(uid));
    }
    ResourceSlotNode *slot = g_ResourceManager.FindTyped(uid, 0x4C4D535Fu);
    if (slot != 0 && slot->holder != 0) {
        return static_cast<SubMeshResource *>(*slot->holder);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00BAB930
void GraphicsManager::UpdateDynamicMeshBuffers(const uint64_t *mesh_uid, uint32_t vertex_count, uint32_t index_count, DynamicMeshFillCallbackRef cb) {
    if (*mesh_uid != 0xFFFFFFFFFFFFFFFFULL) {
        SubMeshResource *submesh = ResolveSubMeshHandle(*mesh_uid);
        D3DIndexBuffer *ib = submesh->geometry.index_buffer;
        D3DVertexBuffer *vb = submesh->geometry.vertex_buffers[0];
        ib->Lock();
        vb->Lock();
        void *ib_ptr = ib->GetWritePtr();
        void *vb_ptr = vb->GetWritePtr();
        static_cast<DynamicMeshFillCallback *>(*static_cast<void * const volatile *>(&cb.ptr))->Fill(DynamicMeshStreamId(), vb_ptr, vertex_count, ib_ptr, index_count);
        ib->Unlock();
        vb->Unlock();
        g_Graphics_ResourceMutationBusy = 0;
    }
}

// ============================================================================
// RenderViewport, D3D9Device & DrawQueue / RenderQueueManager Leaves (000F07E7)
// ============================================================================

struct VertexUsagePair {
    uint8_t usage;
    uint8_t index;
};

DSF_LAYOUT_ASSERT(sizeof(VertexUsagePair) == 2, VertexUsagePair_size);

static const VertexUsagePair g_D3D9VertexUsageLut[21] = {
    { 0, 0 }, { 0, 1 }, { 0, 2 }, { 1, 0 }, { 2, 0 },
    { 3, 0 }, { 3, 1 }, { 4, 0 }, { 5, 0 }, { 5, 1 },
    { 5, 2 }, { 5, 3 }, { 5, 4 }, { 5, 5 }, { 5, 6 },
    { 5, 7 }, { 6, 0 }, { 7, 0 }, { 8, 0 }, { 10, 0 },
    { 10, 1 }
};

// FUNCTION: DRIVER 0x00BAF120
RenderViewportRect::RenderViewportRect() {
    rect_x = 0.0f;
    rect_y = 0.0f;
    rect_w = 0.0f;
    rect_h = 0.0f;
    target_width = 640.0f;
    target_height = 480.0f;
    flag_34 = 0;
    flag_35 = 0;
}

// FUNCTION: DRIVER 0x00BAF380
void D3D9Device::InitDefaultDisplaySettings() {
    default_settings.vsync_enable = 1;
    default_settings.vsync_interval_flag = 0;
    default_settings.msaa_enable = 0;
    default_settings.tex_filter_mode = 1;
    default_settings.gamma_rgb[0] = 1.0f;
    default_settings.gamma_rgb[1] = 1.0f;
    default_settings.gamma_rgb[2] = 1.0f;
    default_settings.width = 1280;
    default_settings.height = 720;
    default_settings.refresh_hz = 60;
    default_settings.bits_per_pixel = 32;
}

// FUNCTION: DRIVER 0x00BAF700
void D3D9Device::SetCachedRenderState(int32_t state_index, uint32_t value, uint8_t unused_flag) {
    (void)unused_flag;
    render_state_cache.slots[state_index].value = value;
    render_state_cache.slots[state_index].dirty = 1;
}

// FUNCTION: DRIVER 0x00BAF720
void D3D9Device::SetPixelSamplerState(int32_t sampler, int32_t state_index, uint32_t value, uint8_t force) {
    if (force != 0 || ps_sampler_cache.sampler_states[sampler][state_index] != value) {
        ps_sampler_cache.sampler_states[sampler][state_index] = value;
        ps_sampler_cache.dirty_samplers_mask |= (1u << sampler);
        ps_sampler_cache.per_sampler_dirty_mask[sampler] |= (1u << state_index);
    }
}

// FUNCTION: DRIVER 0x00BAF780
void D3D9Device::SetVertexSamplerState(int32_t sampler, int32_t state_index, uint32_t value, uint8_t force) {
    if (force != 0 || vs_sampler_cache.sampler_states[sampler][state_index] != value) {
        vs_sampler_cache.sampler_states[sampler][state_index] = value;
        vs_sampler_cache.dirty_samplers_mask |= (1u << sampler);
        vs_sampler_cache.per_sampler_dirty_mask[sampler] |= (1u << state_index);
    }
}

// FUNCTION: DRIVER 0x00BAF830
void D3D9Device::SetVertexDeclaration(uint32_t unused_slot, const VertexDeclHolder *vdecl) {
    (void)unused_slot;
    device->lpVtbl->SetVertexDeclaration(device, vdecl->d3d_decl);
}

// FUNCTION: DRIVER 0x00BAFB80
int32_t D3D9Device::SetMultisampleEnabled(uint8_t enabled) {
    if (msaa_level == 0) {
        return static_cast<int32_t>(0x80004005u);
    }
    if (enabled != 0) {
        present_multisample_quality = msaa_max_quality;
        switch (msaa_level) {
        case 1:
            present_multisample_type = 2;
            break;
        case 2:
            present_multisample_type = 4;
            break;
        default:
            break;
        }
    } else {
        present_multisample_type = 0;
        present_multisample_quality = 0;
    }
    needs_device_reset = 1;
    return 0;
}

// FUNCTION: DRIVER 0x00BAFDB0
void *D3D9Device::GraphicsParentArenaSuballocate(int32_t lane, uint32_t byte_size, uint32_t flags) {
    (void)flags;
    void *result = 0;
    if (lane == 0) {
        if (parent_arena_remaining < byte_size) {
            __debugbreak();
        }
        result = parent_arena_cursor;
        parent_arena_remaining -= byte_size;
        parent_arena_cursor += byte_size;
    }
    return result;
}

// FUNCTION: DRIVER 0x00BAFFD0
uint8_t D3D9Device::GetVertexUsageAndIndex(const int32_t *semantic_ptr, uint8_t *out_usage_index) const {
    *out_usage_index = g_D3D9VertexUsageLut[*semantic_ptr].index;
    return g_D3D9VertexUsageLut[*semantic_ptr].usage;
}

// FUNCTION: DRIVER 0x00BAFFF0 SIZE 0xE0
uint8_t D3D9Device::GetVertexDeclType(const VertexElementDesc *element_desc) const {
    uint8_t decl_type = 17;
    switch (element_desc->type) {
    case 1:
        if (element_desc->count == 2) {
            decl_type = 6;
        } else if (element_desc->count == 4) {
            decl_type = 7;
        }
        break;
    case 2:
        if (element_desc->count == 4) {
            decl_type = 5;
        }
        break;
    case 5:
        if (element_desc->count == 2) {
            decl_type = 9;
        } else if (element_desc->count == 4) {
            decl_type = 10;
        }
        break;
    case 6:
        if (element_desc->count == 4) {
            decl_type = 8;
        }
        break;
    case 7:
        if (element_desc->count == 2) {
            decl_type = 11;
        } else if (element_desc->count == 4) {
            decl_type = 12;
        }
        break;
    case 8:
        if (element_desc->count == 2) {
            decl_type = 15;
        } else if (element_desc->count == 4) {
            decl_type = 16;
        }
        break;
    case 9:
        if (element_desc->count == 1) {
            decl_type = 0;
        } else if (element_desc->count == 2) {
            decl_type = 1;
        } else if (element_desc->count == 3) {
            decl_type = 2;
        } else if (element_desc->count == 4) {
            decl_type = 3;
        }
        break;
    default:
        break;
    }
    return decl_type;
}

// FUNCTION: DRIVER 0x00BB5710
void DrawQueue::Push(const DrawQueueEntry *entry) {
    long idx;
    do {
        idx = _InterlockedExchangeAdd(&count, 0);
    } while (_InterlockedCompareExchange(&count, idx + 1, idx) != idx);
    DrawQueueEntry &dst = entries[idx];
    dst.sort_key = entry->sort_key;
    dst.command_type = entry->command_type;
    dst.submodel_record = entry->submodel_record;
    dst.draw_instance = entry->draw_instance;
    dst.field_14 = entry->field_14;
    dst.gpu_shader_resource = entry->gpu_shader_resource;
    dst.technique_data = entry->technique_data;
}

// FUNCTION: DRIVER 0x00BB5780
void RenderQueueManager::SwapBuffers() {
    active_buffer_index = (active_buffer_index - 1u) & 1u;
    producer_queue = queue_ptrs[active_buffer_index];
    public_queue = producer_queue;
    consumer_queue = queue_ptrs[(active_buffer_index - 1u) & 1u];
    producer_queue->ResetDirtyFlags();
}

// FUNCTION: DRIVER 0x00BB57D0
void RenderQueueManager::SelectPublicQueues() {
    producer_queue = queue_ptrs[0];
    consumer_queue = queue_ptrs[1];
    active_buffer_index = 0;
    public_queue = queue_ptrs[0];
}

// FUNCTION: DRIVER 0x00BC28A0
void D3D9Effect::SetFloat(D3DXHANDLE parameter, float value) {
    pEffect->vtable->setFloat(pEffect, parameter, value);
}

// FUNCTION: DRIVER 0x00BC28C0
void D3D9Effect::SetBool(D3DXHANDLE parameter, unsigned char value) {
    pEffect->vtable->setBool(pEffect, parameter, value == 1);
}

// FUNCTION: DRIVER 0x00BC28E0
void D3D9Effect::SetMatrix(D3DXHANDLE parameter, const D3DXMATRIX *value) {
    pEffect->vtable->setMatrix(pEffect, parameter, value);
}

// FUNCTION: DRIVER 0x00BC2900
void D3D9Effect::SetFloatArray(D3DXHANDLE parameter, const float *values, unsigned count) {
    pEffect->vtable->setFloatArray(pEffect, parameter, values, count);
}

// FUNCTION: DRIVER 0x00BC2920
void D3D9Effect::SetMatrixArray(D3DXHANDLE parameter, const D3DXMATRIX *values, unsigned count) {
    pEffect->vtable->setMatrixArray(pEffect, parameter, values, count);
}

// FUNCTION: DRIVER 0x00BC2940
void D3D9Effect::SetVectorArray(D3DXHANDLE parameter, const D3DXVECTOR4 *values, unsigned count) {
    pEffect->vtable->setVectorArray(pEffect, parameter, values, count);
}

// FUNCTION: DRIVER 0x00BC43C0
void D3D9Effect::Lost() {
    pEffect->vtable->lost(pEffect);
}

// FUNCTION: DRIVER 0x00BC43D0
void D3D9Effect::Reset() {
    pEffect->vtable->reset(pEffect);
}

// FUNCTION: DRIVER 0x00BC3840
void D3D9Effect::SetVector(D3DXHANDLE parameter, const D3DXVECTOR4 *value) {
    D3DXVECTOR4 copy = *value;
    pEffect->vtable->setVector(pEffect, parameter, &copy);
}

// Zero-filled .data in PC 1.04.
uint8_t g_Graphics_ResolutionChangedFlag = 0; // 0x016EC8AC
int32_t g_BackbufferWidth = 0; // 0x016ECB1C
int32_t g_BackbufferHeight = 0; // 0x016ECB20
uint8_t g_Graphics_ResourceMutationBusy = 0; // 0x016ECB24
uint8_t g_DrawListThread_IsExecuting = 0; // 0x016ECB26
uint8_t g_RenderQueue_SkipFilterConsume = 0; // 0x019B163A
volatile long g_RenderDrawJobAtomicSeq = 0; // 0x019B3910
uint8_t g_Graphics_DeviceSuspendedOrShutdown = 0; // 0x019B6454
uint8_t g_Graphics_ImmediateReleaseMode = 0; // 0x019B6455

// PC 1.04 zero-filled storage.
void *g_Graphics_MainHwnd = 0; // 0x016EC8A0
uint32_t g_Graphics_ViewportLayerFlags[128] = {}; // 0x017329C0

volatile uint32_t g_RenderQueue_DeferredResetPending = 0; // 0x019B6430
SamplerStateHashTable *g_Graphics_SamplerStateLut = 0; // 0x019B6450

// FUNCTION: DRIVER 0x00BA9720 SIZE 55
void ShaderParamBlock::AddBool(const uint32_t *param_id, bool value) {
    values_array[count].boolean = value;
    keys_array[count].type = 1;
    keys_array[count].id = *param_id;
    ++count;
}

// FUNCTION: DRIVER 0x00699960 SIZE 13
void RenderViewport::SetExternalCamera(Camera *camera) {
    external_camera = camera;
}

// FUNCTION: DRIVER 0x00699970 SIZE 15
Camera **RenderViewport::GetExternalCamera(Camera **out) const {
    *out = external_camera;
    return out;
}

// FUNCTION: DRIVER 0x00699D30 SIZE 7
int32_t RenderViewport::GetRegistrySlot() const {
    return context->registrySlot;
}

// FUNCTION: DRIVER 0x00718E40
uint32_t RenderStateHashTable::FindParam(uint32_t param_id) const {
    uint32_t bucket = param_id % 31u;
    RenderStateHashNode *node = m_buckets[bucket];
    while (node != 0 && node->m_paramId != param_id) {
        node = node->m_bucketNext;
    }
    return node->m_value;
}

volatile bool g_DrawListThread_IsIdle;              // 0x016ECB25
