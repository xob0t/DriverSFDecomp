#include "render/GraphicsResourceMgr.h"
#include "common/ReadWriteBarrier.h"
#include <string.h>
#include <algorithm>
#include <iterator>

extern "C" long __cdecl _InterlockedExchange(long volatile *Target, long Value);
extern "C" void __cdecl __debugbreak(void);
#pragma intrinsic(_InterlockedExchange)
#pragma intrinsic(__debugbreak)

ResourceManager g_ResourceManager; // 0x01732BF0

static inline void DrawListThread_WaitIdle_Inline() {
    if (!g_DrawListThread_IsIdle) {
        if (g_DrawListSyncObj1.m_workDispatched) {
            WaitForSingleObject(g_DrawListSyncObj1.m_doneSemaphore, 0xFFFFFFFFu);
            g_DrawListSyncObj1.m_workDispatched = false;
        }
        g_DrawListThread_IsIdle = true;
    }
}

template <typename T>
static __forceinline T *ResolveTypedHandle(uint64_t uid, uint32_t fourcc) {
    T *res;
    if ((uid >> 63) == 1 && uid != 0xFFFFFFFFFFFFFFFFULL) {
        res = reinterpret_cast<T *>(static_cast<uint32_t>(uid));
    } else {
        ResourceSlotNode *slot = g_ResourceManager.FindTyped(uid, fourcc);
        T *found;
        if (slot != 0 && slot->holder != 0) {
            found = static_cast<T *>(*slot->holder);
        } else {
            found = 0;
        }
        _ReadWriteBarrier();
        res = found;
    }
    return res;
}

static __forceinline void **ResourceSlotHolder(ResourceSlotNode *slot) {
    void **null_holder;
    void ***source;
    if (slot == 0) {
        null_holder = 0;
        source = &null_holder;
    } else {
        source = &slot->holder;
    }
    return *source;
}

// Tagged IDs store the pointer in the low word. Slot holders contain a pointer.
static __forceinline void *ReadResourcePointer(const void *holder) {
    void *resource;
    memcpy(&resource, holder, sizeof(resource));
    return resource;
}

static __forceinline void **ResolveHolderPtrInline(uint64_t *uid_ptr, uint32_t fourcc) {
    uint64_t uid = *uid_ptr;
    if ((uid >> 63) == 1 && uid != 0xFFFFFFFFFFFFFFFFULL) {
        // Keep the holder ABI. ReadResourcePointer handles the tagged representation.
        return reinterpret_cast<void **>(uid_ptr);
    }
    ResourceSlotNode *slot = g_ResourceManager.FindTyped(uid, fourcc);
    return ResourceSlotHolder(slot);
}

// FUNCTION: DRIVER 0x00BAB9E0
__declspec(noinline) void GraphicsManager::ReleaseSubMeshResources(uint64_t uid) {
    DrawListThread_WaitIdle_Inline();
    SubMeshResource *submesh = ResolveTypedHandle<SubMeshResource>(uid, 0x4C4D535Fu);
    if (submesh != 0) {
        g_ResourceManager.ReleaseHandlePair(submesh->vertex_buffer_uid);
        g_ResourceManager.ReleaseHandlePair(submesh->index_buffer_uid);
        g_ResourceManager.ReleaseHandlePair(uid);
    }
}

// FUNCTION: DRIVER 0x00BABAA0
void GraphicsManager_TouchResourceFrameStamp(uint64_t uid) {
    const void *holder = ResolveHolderPtrInline(&uid, 0x594E415Fu);
    if (holder != 0) {
        GraphicsResource *res = static_cast<GraphicsResource *>(ReadResourcePointer(holder));
        if (res != 0) {
            res->last_used_frame = g_RenderFrameCounter64;
        }
    }
}

// FUNCTION: DRIVER 0x00BABB10
void GraphicsManager::ProviderRemoveMdxnWrapper(MdxnWrapperBase **wrapper_ptr) {
    MdxnWrapper *tmp = *wrapper_ptr;
    *wrapper_ptr = 0;
    RemoveMdxnWrapper(&tmp);
}

// FUNCTION: DRIVER 0x00BABB30
__declspec(noinline) bool8_t GraphicsManager::PurgeCachedDynamicResources() {
    g_Graphics_ExpiredTextureUids.count = 0;
    bool8_t tex_done = texture_recycle_pool.FlushExpired(&g_Graphics_ExpiredTextureUids, g_RenderFrameCounter64);
    for (uint64_t *it = g_Graphics_ExpiredTextureUids.uids;
         it != g_Graphics_ExpiredTextureUids.uids + g_Graphics_ExpiredTextureUids.count;
         ++it) {
        g_ResourceManager.ReleaseHandlePair(*it);
    }
    g_Graphics_ExpiredMeshUids.count = 0;
    bool8_t all_done = (tex_done != 0 && buffer_recycle_pool.FlushExpired(&g_Graphics_ExpiredMeshUids, g_RenderFrameCounter64) != 0);
    for (uint64_t *it = g_Graphics_ExpiredMeshUids.uids;
         it != g_Graphics_ExpiredMeshUids.uids + g_Graphics_ExpiredMeshUids.count;
         ++it) {
        ReleaseSubMeshResources(*it);
    }
    return all_done;
}

// FUNCTION: DRIVER 0x00BABC10
__declspec(noinline) void GraphicsManager::Shutdown() {
    PurgeCachedDynamicResources();
    m_backbufferRenderTarget.ReleaseSet();
    while (!g_RenderQueueFacade.Shutdown()) {
    }
    renderer_started = 0;
    g_ResourceManager.DrainReleaseQueue();
    g_GpuQueryTracker.Destruct();
    g_D3D9Device.Shutdown();
    FrameArena_Shutdown();
    DrawListThread_WaitIdle_Inline();
    g_DrawListSyncObj1.Release();
    DefaultRenderStates_Shutdown();
    if (ini_config != 0) {
        SaveIni();
        GameAllocator_Free(ini_config);
    }
}

// FUNCTION: DRIVER 0x00BABDB0
void GraphicsManager::ProcessMdxnWrappers() {
    if (g_Graphics_PendingFrameSyncFlag != 0) {
        g_Graphics_FrameSyncAcknowledged = 1;
    }
    GraphicsProfiler *prof = GraphicsProfiler::GetInstance();
    if (profiler_callback != 0 && prof->FormatReport(profiler_arg1, profiler_arg2) != 0) {
        profiler_callback(profiler_arg1, profiler_arg2, profiler_user_data);
        prof->Reset();
    }
    _InterlockedExchange(&g_RenderDrawJobAtomicSeq, 0);
    g_RenderQueueFacade.ResetFrameBanks();
    last_processed_frame = g_RenderFrameCounter64;
    if (mdxn_wrapper_capacity > 0) {
        MdxnWrapperBase **p = mdxn_wrappers;
        int32_t count = mdxn_wrapper_capacity;
        do {
            if (*p != 0) {
                (*p)->Update();
            }
            ++p;
            --count;
        } while (count != 0);
    }
    SyncViewportLayerFlags();
    g_D3D9Device.CheckAndResetDevice(0);
}

// FUNCTION: DRIVER 0x00BABEB0
__declspec(noinline) MdxnWrapperBase **GraphicsManager::AcquireMdxnWrapper(MdxnWrapperBase **out_ptr, int32_t type_id, uint32_t param4) {
    MdxnWrapperBase *wrapper = 0;
    if (type_id == 0) {
        MdxnResource *mem = static_cast<MdxnResource *>(GameAllocator_Allocate(sizeof(MdxnResource)));
        wrapper = (mem != 0) ? new (mem) MdxnResource() : 0;
    }
    wrapper->Bind(type_id, param4);
    int32_t cap = mdxn_wrapper_capacity;
    *out_ptr = wrapper;
    for (int32_t i = 0; i < cap; ++i) {
        if (mdxn_wrappers[i] == 0) {
            mdxn_wrappers[i] = wrapper;
            return out_ptr;
        }
    }
    return out_ptr;
}

// FUNCTION: DRIVER 0x00BABF50
__declspec(noinline) RenderViewHandle GraphicsManager::AllocRenderView(RenderTargetHandle target, uint8_t param4) {
    RenderView *mem = static_cast<RenderView *>(GameAllocator_Allocate(sizeof(RenderView)));
    RenderView *view = (mem != 0) ? mem->Initialize(target.target, 0, param4) : 0;
    view->graphics_manager = this;
    RenderViewHandle result(view);
    view->SetDimensions(static_cast<float>(g_BackbufferWidth), static_cast<float>(g_BackbufferHeight));
    render_views[result.view->slot_id] = result.view;
    return result;
}

// FUNCTION: DRIVER 0x00BABFC0
RenderViewHandle GraphicsManager::CreateRenderView(RenderTargetBind2D *target_desc, uint8_t param4) {
    DrawListThread_WaitIdle_Inline();
    RenderTargetHandle h = target_desc->target;
    RenderViewHandle result = AllocRenderView(h, param4);
    BindRenderViewTarget2D(result.view, target_desc);
    return result;
}

// FUNCTION: DRIVER 0x00BAC0A0
__declspec(noinline) void GraphicsManager::DestroyRenderView(RenderView **view_ptr) {
    DrawListThread_WaitIdle_Inline();
    RenderView *view = *view_ptr;
    render_views[view->slot_id] = 0;
    view->Unregister();
    GameAllocator_Free(view);
}

// FUNCTION: DRIVER 0x00BAC100
RenderTarget **GraphicsManager::CreateRenderTarget(RenderTarget **out_rt, const void *desc) {
    RenderTarget *mem = static_cast<RenderTarget *>(GameAllocator_Allocate(sizeof(RenderTarget)));
    RenderTarget *rt = (mem != 0) ? new (mem) RenderTarget() : 0;
    rt->Initialize(desc);
    *out_rt = rt;
    return out_rt;
}

// FUNCTION: DRIVER 0x00BAC1C0
uint64_t GraphicsManager::GetMaterialTextureUid(uint64_t mat_uid, uint32_t pass_id) {
    MaterialResource *mat = ResolveTypedHandle<MaterialResource>(mat_uid, 0x54414D5Fu);
    if (mat != 0) {
        uint32_t idx = mat->FindPassIndex(pass_id);
        return (*mat->pass_slots[idx])->uid;
    }
    return 0xFFFFFFFFFFFFFFFFULL;
}

// FUNCTION: DRIVER 0x00BAC2B0
uint32_t GraphicsManager::GetMaterialParamValue(uint64_t mat_uid, uint32_t pass_id) {
    MaterialResource *mat = ResolveTypedHandle<MaterialResource>(mat_uid, 0x54414D5Fu);
    if (mat != 0) {
        MaterialTextureSlot **slot_ptr = mat->pass_slots[mat->FindPassIndex(pass_id)];
        return (*slot_ptr)->param_value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00BAC320
bool GraphicsManager::SetMaterialTextureUid(uint64_t mat_uid, uint32_t pass_id, uint64_t tex_uid) {
    MaterialResource *mat = ResolveTypedHandle<MaterialResource>(mat_uid, 0x54414D5Fu);
    if (mat != 0) {
        uint32_t idx = mat->FindPassIndex(pass_id);
        MaterialTextureSlot **slot_ptr = mat->pass_slots[idx];
        _ReadWriteBarrier();
        (*slot_ptr)->SetUid(tex_uid);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BAC3A0 SIZE 0xDF
void GraphicsManager::ReleaseDynamicMesh(uint64_t uid) {
    if (uid != 0xFFFFFFFFFFFFFFFFULL) {
        g_Graphics_ResourceMutationBusy = 1;
        UidHashIter it = mesh_uid_map.Find(&uid);
        if (it.node == 0) {
            __debugbreak();
            ReleaseSubMeshResources(uid);
            g_Graphics_ResourceMutationBusy = 0;
            return;
        }
        uint32_t hash_key = it.node->value;
        mesh_uid_map.Erase(it);
        g_Graphics_ExpiredMeshUids.count = 0;
        if (buffer_recycle_pool.Insert(hash_key, uid, &g_Graphics_ExpiredMeshUids, g_RenderFrameCounter64) == 1) {
            for (uint32_t i = 0; i < g_Graphics_ExpiredMeshUids.count; ++i) {
                ReleaseSubMeshResources(g_Graphics_ExpiredMeshUids.uids[i]);
            }
        }
        g_Graphics_ResourceMutationBusy = 0;
    }
}

// FUNCTION: DRIVER 0x00BAC480
void GraphicsManager::UnlockDynamicTexture(uint64_t uid) {
    g_Graphics_ResourceMutationBusy = 1;
    const void *holder = ResolveHolderPtrInline(&uid, 0x5845545Fu);
    if (holder != 0) {
        TextureResource *tex = static_cast<TextureResource *>(ReadResourcePointer(holder));
        if (tex != 0) {
            D3DTextureWrapper **wrapper_slot = tex->wrapper_slot;
            D3DSurfaceView view;
            (*wrapper_slot)->GetSurfaceLevel(&view, 0);
            view.Unlock();
            locked_texture_count -= 1;
        }
    }
    g_Graphics_ResourceMutationBusy = 0;
}

// FUNCTION: DRIVER 0x00BAC530 SIZE 0xE2
void GraphicsManager::ReleaseDynamicTexture(uint64_t uid) {
    if (uid != 0xFFFFFFFFFFFFFFFFULL) {
        g_Graphics_ResourceMutationBusy = 1;
        UidHashIter it = texture_uid_map.Find(&uid);
        if (it.node == 0) {
            __debugbreak();
            g_ResourceManager.ReleaseHandlePair(uid);
            g_Graphics_ResourceMutationBusy = 0;
            return;
        }
        uint32_t hash_key = it.node->value;
        texture_uid_map.Erase(it);
        g_Graphics_ExpiredTextureUids.count = 0;
        if (texture_recycle_pool.Insert(hash_key, uid, &g_Graphics_ExpiredTextureUids, g_RenderFrameCounter64) == 1) {
            for (uint32_t i = 0; i < g_Graphics_ExpiredTextureUids.count; ++i) {
                g_ResourceManager.ReleaseHandlePair(g_Graphics_ExpiredTextureUids.uids[i]);
            }
        }
        g_Graphics_ResourceMutationBusy = 0;
    }
}

// FUNCTION: DRIVER 0x00BACC10
Vec4Ex GraphicsManager::SampleTextureRgba(float u, float v, uint64_t tex_uid) {
    Vec4Ex color;
    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 1.0f;
    color.w = 1.0f;
    Vec4Ex result = color;
    if (tex_uid != 0xFFFFFFFFFFFFFFFFULL) {
        const void *holder = g_ResourceManager.ResolveHandlePtr(&tex_uid, 0x5845545Fu).holder;
        if (holder != 0) {
            TextureResource *tex = static_cast<TextureResource *>(ReadResourcePointer(holder));
            if (tex != 0) {
                result = tex->SampleUv(u, v);
            }
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00BACCC0
__declspec(noinline) GraphicsManager::~GraphicsManager() {
    if (g_Graphics_DefaultRenderView != 0) {
        DestroyRenderView(&g_Graphics_DefaultRenderView);
    }
    Shutdown();
    g_DrawListSyncObj1.Release();
    g_DrawListSyncObj2.Release();
    RenderQueueFilter_Shutdown();
    delete g_Graphics_AsyncTaskGroupHolder;
    GameAllocator_Free(g_DrspStreamer);
    g_ResourceObjectPoolOwner.Shutdown();
    g_D3D9Device.GraphicsParentArena_Shutdown();
}

// FUNCTION: DRIVER 0x00BACD70
MdxnWrapperBase **GraphicsManager::ProviderAcquireMdxnWrapper(MdxnWrapperBase **out_ptr) {
    MdxnWrapperBase *tmp;
    *out_ptr = *AcquireMdxnWrapper(&tmp, 0, 0);
    return out_ptr;
}

// FUNCTION: DRIVER 0x00BAD410 SIZE 0xF8
__declspec(noinline) uint64_t GraphicsManager::CreateTexture2DWithFormat(
    int32_t format_enum, uint32_t width, uint32_t height, uint8_t is_dynamic, uint8_t pool_flag,
    TextureResource ***out_res_holder, D3DTextureWrapper ***out_wrapper_slot, uint64_t uid, int32_t pool_idx)
{
    TextureDesc48 desc;
    memset(&desc, 0, sizeof(desc));
    desc.width = width;
    desc.height = height;
    desc.mip_levels = 1;
    desc.field_29 = 1;
    desc.dimension = 1;
    desc.is_dynamic = is_dynamic;
    desc.field_14 = 0;
    desc.field_28 = 0;
    desc.field_20 = 0;
    desc.pool_flag = pool_flag;
    desc.field_24 = 0;
    desc.field_2e = 0;
    switch (format_enum) {
    case 0: desc.format = 0; break;
    case 1: desc.format = 2; break;
    case 2: desc.format = 7; break;
    case 3: desc.format = 9; break;
    case 4: desc.format = 3; break;
    case 5: desc.format = 4; break;
    case 6: desc.format = 5; break;
    }
    return CreateTextureFromDesc(&desc, out_res_holder, out_wrapper_slot, uid, pool_idx);
}

// FUNCTION: DRIVER 0x00BAD510
__declspec(noinline) uint64_t GraphicsManager::CreateTexture2DFromPixels(
    int32_t format_enum, uint32_t width, uint32_t height, uint32_t unused_p4,
    const void *pixels, uint32_t row_pitch_or_size, uint8_t is_dynamic, uint8_t pool_flag,
    uint64_t uid, int32_t pool_idx)
{
    if (g_Graphics_DeviceSuspendedOrShutdown != 0) {
        return 0xFFFFFFFFFFFFFFFFULL;
    }
    g_Graphics_ResourceMutationBusy = 1;
    D3DTextureWrapper **wrapper_slot = 0;
    TextureResource **res_holder = 0;
    uint64_t ret_uid = CreateTexture2DWithFormat(format_enum, width, height, is_dynamic, pool_flag, &res_holder, &wrapper_slot, uid, pool_idx);
    D3DTextureWrapper **slot = *reinterpret_cast<D3DTextureWrapper ** volatile *>(&wrapper_slot);
    if (slot != 0 && *slot != 0) {
        D3DSurfaceView view;
        (*slot)->GetSurfaceLevel(&view, 0);
        view.UploadRows(pixels);
    }
    g_Graphics_ResourceMutationBusy = 0;
    return ret_uid;
}

// FUNCTION: DRIVER 0x00BAD5D0
uint64_t GraphicsManager::CreateAndLockDynamicTexture(
    int32_t format_enum, uint32_t width, uint32_t height, DynamicTextureLockCallback *cb,
    uint8_t pool_flag, uint64_t uid, int32_t pool_idx)
{
    if (g_Graphics_DeviceSuspendedOrShutdown != 0) {
        return 0xFFFFFFFFFFFFFFFFULL;
    }
    D3DTextureWrapper **wrapper_slot = 0;
    TextureResource **res_holder = 0;
    g_Graphics_ResourceMutationBusy = 1;
    uint64_t ret_uid = CreateTexture2DWithFormat(format_enum, width, height, 1, pool_flag, &res_holder, &wrapper_slot, uid, pool_idx);
    D3DSurfaceView view;
    (*wrapper_slot)->GetSurfaceLevel(&view, 0);
    view.Lock(1);
    void *bits = view.locked_bits;
    int32_t pitch = view.GetLockedPitch();
    locked_texture_count += 1;
    cb->OnLocked(bits, format_enum, width, height, pitch);
    g_Graphics_ResourceMutationBusy = 0;
    return ret_uid;
}

// FUNCTION: DRIVER 0x00BAE530
__declspec(noinline) void ByteBuffer_FillByte(uint8_t *dst, uint32_t count, const uint8_t *val) {
    uint8_t *out = dst;
    for (; count > 0; --count, ++out) {
        *out = *val;
    }
}

// FUNCTION: DRIVER 0x00BAD8A0 SIZE 0xBC
uint64_t GraphicsManager::CreateSolidColorTexture(
    int32_t format_enum, const void *color_ptr, uint32_t unused_p3, uint8_t is_dynamic,
    uint8_t pool_flag, uint64_t uid, int32_t pool_idx)
{
    uint32_t pixel_buf[4];
    uint32_t width = 1;
    switch (format_enum) {
    case 3:
        width = 16;
        ByteBuffer_FillByte(reinterpret_cast<uint8_t *>(pixel_buf), 16, static_cast<const uint8_t *>(color_ptr));
        break;
    case 0:
    case 2: {
        uint32_t c = *static_cast<const uint32_t *>(color_ptr);
        width = 4;
        pixel_buf[0] = c;
        pixel_buf[1] = c;
        pixel_buf[2] = c;
        pixel_buf[3] = c;
        break;
    }
    case 1: {
        memcpy(pixel_buf, color_ptr, sizeof(pixel_buf));
        break;
    }
    }
    return CreateTexture2DFromPixels(format_enum, width, 1, 0, pixel_buf, 16, is_dynamic, pool_flag, uid, pool_idx);
}

// VC9 <xutility> overload specialized for GraphicsPoolDesc20 below.
namespace std {
    template<class In, class Out, class Category>
    inline Out __cdecl _Copy_opt(In, In, Out, Category,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}

// FUNCTION: DRIVER 0x00BADF70
template <>
GraphicsPoolDesc20 * __cdecl std::_Copy_opt(
    const GraphicsPoolDesc20 *first,
    const GraphicsPoolDesc20 *last,
    GraphicsPoolDesc20 *dst,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; first != last; ++first, ++dst) {
        *dst = *first;
    }
    return dst;
}

// FUNCTION: DRIVER 0x00BADFB0
__declspec(noinline) ResourceHandlePtr ResourceManager::ResolveHandlePtr(uint64_t *uid_ptr, uint32_t fourcc_tag) {
    uint64_t uid = *uid_ptr;
    if ((uid >> 63) == 1 && uid != 0xFFFFFFFFFFFFFFFFULL) {
        return ResourceHandlePtr(uid_ptr);
    }
    ResourceSlotNode *slot = FindTyped(uid, fourcc_tag);
    return ResourceHandlePtr(ResourceSlotHolder(slot));
}

// FUNCTION: DRIVER 0x00BAE010
uint64_t GraphicsManager_GetSubMeshMaterialUidImpl(uint64_t uid) {
    SubMeshResource *submesh = ResolveTypedHandle<SubMeshResource>(uid, 0x4C4D535Fu);
    if (submesh != 0) {
        return submesh->material_uid;
    }
    return 0xFFFFFFFFFFFFFFFFULL;
}

// FUNCTION: DRIVER 0x00BAE090
MdxnResource *MdxnResource::ScalarDeletingDtor(uint8_t flags) {
    this->MdxnResource::~MdxnResource();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

template <int Buckets, int Capacity>
static __forceinline UidHashIter UidHashMap_EraseImpl(UidHashMap<Buckets, Capacity> *self, UidHashIter &it) {
    uint64_t k = it.node->key;
    uint32_t lo = static_cast<uint32_t>(k);
    uint32_t hi = static_cast<uint32_t>(k >> 32);
    uint32_t bucket = (hi ^ lo) % static_cast<uint32_t>(Buckets);
    UidHashNode *cur = self->buckets[bucket];
    if (it.node == cur) {
        UidHashNode *prev = self->iter_head;
        if (it.node != prev) {
            for (cur = prev->iter_next; cur != it.node; cur = cur->iter_next) {
                prev = cur;
            }
            prev->iter_next = cur->iter_next;
        } else {
            self->iter_head = cur->iter_next;
        }
        self->buckets[bucket] = cur->bucket_next;
    } else {
        UidHashNode *prev = cur;
        for (cur = cur->bucket_next; cur != it.node; cur = cur->bucket_next) {
            prev = cur;
        }
        prev->bucket_next = cur->bucket_next;
        prev->iter_next = cur->iter_next;
    }
    it.node = it.node->iter_next;
    cur->bucket_next = self->pool.free_head;
    self->pool.free_count += 1;
    self->pool.active_count -= 1;
    self->pool.free_head = cur;
    return it;
}

template <int Buckets, int Capacity>
static __forceinline uint32_t *UidHashMap_GetOrInsertImpl(UidHashMap<Buckets, Capacity> *self, const uint64_t *key) {
    uint64_t k = *key;
    uint32_t lo = static_cast<uint32_t>(k);
    uint32_t hi = static_cast<uint32_t>(k >> 32);
    uint32_t bucket = (hi ^ lo) % static_cast<uint32_t>(Buckets);
    UidHashNode **head_slot = &self->buckets[bucket];
    for (UidHashNode *cur = *head_slot; cur != 0; cur = cur->bucket_next) {
        if (cur->key == k) {
            return &cur->value;
        }
    }
    UidHashKeyVal kv;
    kv.key = k;
    kv.value = 0;
    UidHashNode *node = self->pool.Alloc(&kv);
    if (*head_slot != 0) {
        node->iter_next = (*head_slot)->iter_next;
        node->bucket_next = (*head_slot)->bucket_next;
        (*head_slot)->iter_next = node;
        (*head_slot)->bucket_next = node;
        return &node->value;
    }
    node->iter_next = self->iter_head;
    node->bucket_next = 0;
    *head_slot = node;
    self->iter_head = node;
    return &node->value;
}

static __forceinline uint32_t UidHashMap_HashKey(uint64_t k) {
    return static_cast<uint32_t>(k) ^ static_cast<uint32_t>(k >> 32);
}

template <int Buckets, int Capacity>
static __forceinline UidHashIter UidHashMap_FindImpl(UidHashMap<Buckets, Capacity> *self, const uint64_t *key) {
    uint32_t bucket = UidHashMap_HashKey(*key) % static_cast<uint32_t>(Buckets);
    UidHashNode *cur = self->buckets[bucket];
    while (cur != 0 && cur->key != *key) {
        cur = cur->bucket_next;
    }
    return UidHashIter(cur);
}

// FUNCTION: DRIVER 0x00BAE180
template <> __declspec(noinline) UidHashIter UidHashMap<257, 256>::Find(const uint64_t *key) {
    return UidHashMap_FindImpl(this, key);
}

// FUNCTION: DRIVER 0x00BAE280
template <> __declspec(noinline) UidHashIter UidHashMap<1031, 1024>::Find(const uint64_t *key) {
    return UidHashMap_FindImpl(this, key);
}

// FUNCTION: DRIVER 0x00BAE0D0
template <> __declspec(noinline) UidHashIter UidHashMap<257, 256>::Erase(UidHashIter it) {
    return UidHashMap_EraseImpl(this, it);
}

// FUNCTION: DRIVER 0x00BAE1D0
template <> __declspec(noinline) UidHashIter UidHashMap<1031, 1024>::Erase(UidHashIter it) {
    return UidHashMap_EraseImpl(this, it);
}

// FUNCTION: DRIVER 0x00BAE3D0
template <> __declspec(noinline) uint32_t *UidHashMap<257, 256>::GetOrInsert(const uint64_t *key) {
    return UidHashMap_GetOrInsertImpl(this, key);
}

// FUNCTION: DRIVER 0x00BAE480
template <> __declspec(noinline) uint32_t *UidHashMap<1031, 1024>::GetOrInsert(const uint64_t *key) {
    return UidHashMap_GetOrInsertImpl(this, key);
}

// FUNCTION: DRIVER 0x00BAE550
stdext::checked_array_iterator<GraphicsPoolDesc20 *> GraphicsPoolDescArray_CopyFromRange(
    const GraphicsPoolDesc20 *first,
    const GraphicsPoolDesc20 *last,
    stdext::checked_array_iterator<GraphicsPoolDesc20 *> dest)
{
    stdext::checked_array_iterator<GraphicsPoolDesc20 *> result = dest + (last - first);
    std::_Copy_opt(first, last, std::_Checked_base(dest),
                   std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00BAE5F0
GraphicsManager *GraphicsManager::ScalarDeletingDtor(uint8_t flags) {
    this->GraphicsManager::~GraphicsManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BAE610
uint64_t ResourceManager::AllocTransientId() {
    uint32_t id = transient_id_free_head;
    transient_id_free_head = transient_id_links[id];
    transient_id_links[id] = 0xFFFEu;
    return static_cast<int64_t>(static_cast<int32_t>(id)) + 0x7FFFF00100000000ULL;
}

// FUNCTION: DRIVER 0x00BAE670
__declspec(noinline) bool ResourceManager::IsTransientId(uint64_t uid) {
    return uid >= 0x7FFFF00100000000ULL && uid < 0x7FFFF001000032E0ULL;
}

// FUNCTION: DRIVER 0x00BAE770
__declspec(noinline) ResourceSlotNode *ResourceManager::FindTyped(uint64_t uid, uint32_t fourcc_tag) {
    (void)fourcc_tag;
    return hash_map.Find(uid);
}

// FUNCTION: DRIVER 0x00BAE930 SIZE 0x7D
ResourceManager *ResourceManager::InitializeArenas() {
    hash_map.Initialize();
    release_list.count = 0;
    for (uint32_t i = 0; i < 0x32DFu; ++i) {
        transient_id_links[i] = static_cast<uint16_t>(i + 1);
    }
    transient_id_links[0x32DFu] = 0xFFFFu;
    transient_id_free_head = 0;
    pending_ref_count = 0;
    for (uint32_t i = 0; i < 0x1FFFFu; ++i) {
        ref_slots[i].next_free = &ref_slots[i + 1];
    }
    ref_slot_free_head = ref_slots;
    ref_slots[0x1FFFFu].next_free = 0;
    return this;
}

// FUNCTION: DRIVER 0x00BAE9B0
void ResourceManager::AddRef(uint64_t uid) {
    const void *source;
    if ((uid >> 63) == 1 && uid != 0xFFFFFFFFFFFFFFFFULL) {
        source = &uid;
    } else {
        ResourceSlotNode *slot = hash_map.Find(uid);
        source = ResourceSlotHolder(slot);
    }
    // AddRef requires a live resource for either representation.
    GraphicsResource *res = static_cast<GraphicsResource *>(ReadResourcePointer(source));
    InterlockedIncrement(&res->ref_count);
}

// FUNCTION: DRIVER 0x00BAECA0
__declspec(noinline) void ResourceManager::ReleaseHandlePair(uint64_t uid) {
    ResourceSlotNode *slot = hash_map.Find(uid);
    if (slot != 0) {
        ResourceSlotNode::Holder holder = slot->holder;
        if (holder != 0 && *holder != 0 &&
            InterlockedDecrement(&static_cast<GraphicsResource *>(*holder)->ref_count) == 0) {
            while (slot->ref_head != 0) {
                uint64_t *ref = static_cast<uint64_t *>(slot->ref_head);
                uint32_t idx = static_cast<uint32_t>((*ref >> 32) & 0x7FFFFFFFu);
                ResourceRefSlot *rslot = &ref_slots[idx];
                void *next_ref = rslot->next_ref;
                *ref = uid;
                rslot->next_free = ref_slot_free_head;
                ref_slot_free_head = rslot;
                slot->ref_head = next_ref;
            }
            release_list.PushBack(holder);
            if (IsTransientId(uid)) {
                uint16_t id = static_cast<uint16_t>(uid);
                transient_id_links[id] = transient_id_free_head;
                transient_id_free_head = id;
            }
            hash_map.Remove(uid);
        }
    }
}

// FUNCTION: DRIVER 0x006BDCA0
void ResourceManager::ResolveInPlaceAny(void *handle_pair) {
    uint64_t uid;
    memcpy(&uid, handle_pair, sizeof(uid));
    if ((uid >> 63) != 1ULL) {
        ResourceSlotNode *slot = FindTyped(uid, 0x594E415Fu);
        void *resolved = (slot == 0) ? static_cast<void *>(slot) : *slot->holder;
        struct ResolvedHandle { void *ptr; uint32_t sentinel; };
        const uint32_t sentinel = 0xFFFFFFFFu;
        memcpy(handle_pair, &resolved, sizeof(resolved));
        memcpy(static_cast<unsigned char *>(handle_pair) + offsetof(ResolvedHandle, sentinel), &sentinel, sizeof(sentinel));
    }
}

// FUNCTION: DRIVER 0x00BB8A70
D3DTextureWrapper::D3DTextureWrapper() {
    d3d_texture = 0;
    d3d_surface = 0;
    texture_type = 0;
}

// FUNCTION: DRIVER 0x00BB8A80
D3DTextureWrapper::~D3DTextureWrapper() {}

// FUNCTION: DRIVER 0x00BB8A90
uint32_t D3DTextureWrapper::GetWidth() const {
    return width;
}

// FUNCTION: DRIVER 0x00BB8AA0
uint32_t D3DTextureWrapper::GetHeight() const {
    return height;
}

// FUNCTION: DRIVER 0x00BB8AB0
uint32_t D3DTextureWrapper::GetFormat() const {
    return format;
}

// Zero-filled .data in PC 1.04.
uint8_t g_Graphics_PendingFrameSyncFlag = 0; // 0x016ECB27
uint8_t g_Graphics_FrameSyncAcknowledged = 0; // 0x019B3914

// PC 1.04 zero-filled storage.
AsyncTaskGroupHolder *g_Graphics_AsyncTaskGroupHolder = 0; // 0x016ECB28
RenderView *g_Graphics_DefaultRenderView = 0; // 0x019B3918

// Zero-filled storage before the CRT initializes the two sync objects.
DrawListSyncObj g_DrawListSyncObj1 = {}; // 0x016ED740
DrawListSyncObj g_DrawListSyncObj2 = {}; // 0x016ED76C
GpuQueryTracker g_GpuQueryTracker = {}; // 0x019B6444

uint64_t g_RenderFrameCounter64;                 // 0x016F49A0
ExpiredTextureUidList g_Graphics_ExpiredTextureUids; // 0x016F49B0
ExpiredMeshUidList g_Graphics_ExpiredMeshUids;       // 0x017009B8

DrspStreamer *g_DrspStreamer;                              // 0x019BBA74
HANDLE *g_RenderQueueFilter_ConsumerSemaphorePtr;   // 0x01D46B28
uint32_t g_RenderQueueFilter_WaitThreshold;         // 0x01D466C4
