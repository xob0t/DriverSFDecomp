#include "render/GraphicsManagerCore.h"
#include <string.h>

extern "C" long __cdecl _InterlockedExchange(long volatile *Target, long Value);
extern "C" void __cdecl _ReadWriteBarrier(void);
#pragma intrinsic(_InterlockedExchange)
#pragma intrinsic(_ReadWriteBarrier)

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
            g_ResourceManager.UnregisterRef(&uid);
        }
        uid = new_uid;
        QueuePendingUid(&uid);
    }
}

// FUNCTION: DRIVER 0x00BAA300
void SubMeshResource::SetMaterialUid(uint64_t new_uid) {
    if (material_uid != new_uid) {
        if (material_uid != 0xFFFFFFFFFFFFFFFFULL) {
            g_ResourceManager.UnregisterRef(&material_uid);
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
    if (g_DrawListThread_WorkDispatched) {
        if (WaitForSingleObject(g_DrawListThread_DoneSemaphore, 0) == 0) {
            g_DrawListThread_WorkDispatched = false;
        }
    }
    return !g_DrawListThread_WorkDispatched;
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
        if (g_DrawListThread_WorkDispatched) {
            WaitForSingleObject(g_DrawListThread_DoneSemaphore, 0xFFFFFFFFu);
            g_DrawListThread_WorkDispatched = false;
        }
        g_DrawListThread_IsIdle = true;
    }
}

// FUNCTION: DRIVER 0x00BAAEA0
void RenderQueue_FilterAndConsume() {
    DrawQueue *q = g_ShiftRenderQueueHolder->consumer_queue;
    DrawQueueRange range;
    range.begin = q->items;
    range.end = range.begin + q->count * 0x20;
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
    g_D3D9Device.NoOpStub_00BAFDF0(&g_FrameSyncObj);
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
    g_D3D9Device.OnAppOrReplayModeChange();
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
    g_D3D9Device.NoOpStub_00BAFDF0(&g_FrameSyncObj);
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
    if (rt == &backbuffer_target) {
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
    *out_rt = &backbuffer_target;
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
void GraphicsManager::UpdateDynamicMeshBuffers(const uint64_t *mesh_uid, uint32_t vertex_count, uint32_t index_count, DynamicMeshFillCallback *cb) {
    if (*mesh_uid != 0xFFFFFFFFFFFFFFFFULL) {
        SubMeshResource *submesh = ResolveSubMeshHandle(*mesh_uid);
        D3DIndexBuffer *ib = submesh->geometry.index_buffer;
        D3DVertexBuffer *vb = submesh->geometry.vertex_buffers[0];
        ib->Lock();
        vb->Lock();
        void *ib_ptr = ib->GetWritePtr();
        void *vb_ptr = vb->GetWritePtr();
        (*reinterpret_cast<DynamicMeshFillCallback * const volatile *>(&cb))->Fill(DynamicMeshStreamId(), vb_ptr, vertex_count, ib_ptr, index_count);
        ib->Unlock();
        vb->Unlock();
        g_Graphics_ResourceMutationBusy = 0;
    }
}
