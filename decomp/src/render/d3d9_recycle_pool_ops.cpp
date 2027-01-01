#include "render/D3D9RecyclePoolOps.h"

// FUNCTION: DRIVER 0x00BBDD70
bool TextureRecyclePoolOps::EvictOldest(
    ExpiredTextureRecycleList *evict_list,
    TextureRecycleBucket *bucket,
    int64_t cur_frame) {
    int64_t best_ts = 0x7FFFFFFFFFFFFFFFLL;
    RecycleEntry *it = bucket->Begin();
    RecycleEntry *best = bucket->End();
    for (; it != bucket->End(); ++it) {
        if (it->timestamp < best_ts) {
            best_ts = it->timestamp;
            best = it;
        }
    }
    if (best_ts + 3 < cur_frame) {
        evict_list->PushBack(best->uid);
        bucket->Erase(best);
        return true;
    }
    return false;
}

static __forceinline uint32_t BoolToRecycleResult(bool value) {
    if (value) {
        return 1u;
    }
    return 0u;
}

// FUNCTION: DRIVER 0x00BBDE50 SIZE 0xE1
uint32_t TextureRecyclePoolOps::EvictAllExpired(
    ExpiredTextureRecycleList *evict_list,
    TextureRecycleBucket *bucket,
    int64_t cur_frame) {
    bool all_evicted = true;
    for (RecycleEntry *it = bucket->Begin(); it != bucket->End(); ) {
        if (it->timestamp + 3 < cur_frame) {
            evict_list->PushBack(it->uid);
            bucket->Erase(it);
        } else {
            all_evicted = false;
            ++it;
        }
    }
    return BoolToRecycleResult(all_evicted);
}

// FUNCTION: DRIVER 0x00BBDFA0
bool BufferRecyclePoolOps::EvictOldest(
    ExpiredBufferRecycleList *evict_list,
    BufferRecycleBucket *bucket,
    int64_t cur_frame) {
    int64_t best_ts = 0x7FFFFFFFFFFFFFFFLL;
    RecycleEntry *it = bucket->Begin();
    RecycleEntry *best = bucket->End();
    for (; it != bucket->End(); ++it) {
        if (it->timestamp < best_ts) {
            best_ts = it->timestamp;
            best = it;
        }
    }
    if (best_ts + 3 < cur_frame) {
        evict_list->PushBack(best->uid);
        bucket->Erase(best);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00BBE080 SIZE 0xE1
uint32_t BufferRecyclePoolOps::EvictAllExpired(
    ExpiredBufferRecycleList *evict_list,
    BufferRecycleBucket *bucket,
    int64_t cur_frame) {
    bool all_evicted = true;
    for (RecycleEntry *it = bucket->Begin(); it != bucket->End(); ) {
        if (it->timestamp + 3 < cur_frame) {
            evict_list->PushBack(it->uid);
            bucket->Erase(it);
        } else {
            all_evicted = false;
            ++it;
        }
    }
    return BoolToRecycleResult(all_evicted);
}

#include "render/GraphicsResourceMgr.h"
#include "render/D3D9Profiler.h"

struct DisplayModeList {
    int32_t GetModeCount(int32_t *out_count);
};
extern DisplayModeList g_DisplayModeList;

// FUNCTION: DRIVER 0x00BB01C0
uint32_t D3D9Device::GetDisplayModeCount() {
    int32_t count = 0;
    g_DisplayModeList.GetModeCount(&count);
    return static_cast<uint32_t>(count);
}

// FUNCTION: DRIVER 0x00BB41E0
void RenderView::BindRenderPass(uint32_t pass_key, const void *pass_desc) {
    g_RenderViewTable.SetMatrixParam(pass_key, slot_id, pass_desc);
}

// FUNCTION: DRIVER 0x00BB6490
__declspec(noinline) void RenderQueueHolder::PushFlushMarker(uint8_t flag) {
    manager->PushCommandMarker(0xFFFFFFFDu, flag, 0u, 0u);
}

// FUNCTION: DRIVER 0x00BB64B0
__declspec(noinline) void RenderQueueHolder::BeginFrame() {
    RenderQueueProfiler::GetInstance()->ResetFrame();
    if (manager != 0) {
        manager->ResetProducerQueue();
    }
}

// FUNCTION: DRIVER 0x00BB7FC0
void GpuQueryTracker::EndQuery(const uint32_t *query_desc) {
    if (*query_desc != 0) {
        g_D3D9Device.EndOcclusionQuery();
    }
}

// FUNCTION: DRIVER 0x00BB8260
void RenderQueueFacade::PushFlushMarker() {
    g_DrawQueueHolder.PushFlushMarker(0);
    g_DrawQueueHolder.AfterFlushMarker();
}

// FUNCTION: DRIVER 0x00BB82B0
void RenderQueueFacade::ResetDeviceState() {
    g_D3D9Device.LockPresent();
    DefaultRenderStates::GetInstance()->ResetAll(true);
}

// FUNCTION: DRIVER 0x00BB82E0
void RenderQueueFacade::EnsureStatsAndPresent() {
    g_DrawQueueHolder.EnsureCommandStats();
    g_D3D9Device.PresentFrame();
}

// FUNCTION: DRIVER 0x00BB8300
void RenderQueueFacade::ResetFrameBanks() {
    g_ResourceObjectPoolOwner.FrameHighHandleBank_Reset();
    g_DrawQueueHolder.BeginFrame();
}

// FUNCTION: DRIVER 0x00BB9760
MdxnWrapperBase *MdxnWrapperBase::ScalarDeletingDtor(uint8_t flags) {
    this->MdxnWrapperBase::~MdxnWrapperBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00BBBBF0
uint8_t DrspJob::PollStatus() {
    if (sync_mode != 0) {
        DrawListThread_WaitIdle();
        Process();
    }
    return completed;
}

// FUNCTION: DRIVER 0x00BBBF70
void __cdecl RenderQueueFilter_SignalConsumer() {
    ReleaseSemaphore(*g_RenderQueueFilter_ConsumerSemaphorePtr, 1, 0);
}

// FUNCTION: DRIVER 0x00BBBF90
void __cdecl RenderQueueFilter_WaitForOutput(uint32_t target_ptr) {
    g_RenderQueueFilter_WaitThreshold = target_ptr;
    if (target_ptr > g_FilterOutputBuffer_End) {
        WaitForSingleObject(*g_RenderQueueFilter_ConsumerSemaphorePtr, 0xFFFFFFFFu);
    }
}

// FUNCTION: DRIVER 0x00BBC940
__declspec(noinline) void DefaultRenderStates::ResetAll(bool unused_flag) {
    (void)unused_flag;
    ApplyRenderStates();
    ApplySamplerStates();
    g_D3D9Device.FlushStateCaches();
}

// FUNCTION: DRIVER 0x00BBC960
extern "C" void __cdecl DefaultRenderStates_Shutdown() {
    g_ResourceObjectPoolOwner.Free(g_DefaultRenderStates_RenderBagHandle);
    g_ResourceObjectPoolOwner.Free(g_DefaultRenderStates_SamplerBagHandle);
}

// FUNCTION: DRIVER 0x00BC5400
MaterialResource *MaterialResource::ScalarDeletingDtor(uint8_t flags) {
    this->MaterialResource::~MaterialResource();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

void *g_DefaultRenderStates_RenderBagHandle;  // 0x01D46B38
void *g_DefaultRenderStates_SamplerBagHandle; // 0x01D46B3C
