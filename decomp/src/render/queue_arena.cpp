#include "render/RendererMathParams.h"
#include "render/GraphicsManagerCore.h"
#include "render/D3D9Profiler.h"
#include <string.h>

// PC 1.04 reference addresses. The current and temporary pointers live in renderer_math_params.cpp.
RenderQueueHolder g_DrawQueueHolder; // 0x019B6434
RenderStateHashTable *g_RenderStateHashTable; // 0x019B6440
FrameArena g_FrameArenaOverride; // 0x019B0C88
FrameArena *g_FrameArenaPrevious; // 0x019B0CC8
extern FrameArena *g_TempRenderArenaCurrent; // renderer_math_params.cpp
uint32_t g_RenderQueueActiveBufferIndex; // 0x019B642C
uint8_t g_RenderQueue_ProfilerActive; // 0x01D4AD2C

// FUNCTION: DRIVER 0x00BAEFD0
void __cdecl FrameArena_ResetCurrent() {
    FrameArena *cur = g_FrameArenaCurrent;
    cur->low_cursor = 0;
    cur->high_cursor = cur->size;
}

// FUNCTION: DRIVER 0x00BAF0F0
void __cdecl FrameArena_SwapAndReset() {
    FrameArena *prev = g_FrameArenaPrevious;
    FrameArena *cur = g_FrameArenaCurrent;
    g_FrameArenaCurrent = prev;
    uint32_t size = prev->size;
    g_FrameArenaPrevious = cur;
    prev->low_cursor = 0;
    prev->high_cursor = size;
}

// FUNCTION: DRIVER 0x00BAF020
void __cdecl FrameArena_SetOverride(uint8_t *base, uint32_t size) {
    g_FrameArenaOverride.base = base;
    g_FrameArenaOverride.size = size;
    g_FrameArenaOverride.low_cursor = 0;
    g_FrameArenaOverride.in_use_flag = 0;
    g_FrameArenaOverride.high_cursor = size;
    g_TempRenderArenaCurrent = &g_FrameArenaOverride;
}

// FUNCTION: DRIVER 0x00BAEFC0
void __cdecl FrameArena_EndAlignedScratch() { g_FrameArenaCurrent->in_use_flag = 0; }

// FUNCTION: DRIVER 0x00BAF050
void __cdecl FrameArena_ClearOverride() { g_TempRenderArenaCurrent = 0; }

// FUNCTION: DRIVER 0x00BB5800
void RenderQueueManager::ResetProducerQueue() {
    g_RenderQueueActiveBufferIndex = active_buffer_index;
    producer_queue->count = 0;
    sequence_counter = 0;
}

// FUNCTION: DRIVER 0x00BC4930
void __cdecl RenderQueue_HandleProfilerMarker(const char *marker_name, const RenderPacket *packet) {
    RenderQueueProfiler *profiler = RenderQueueProfiler::GetInstance();
    if (marker_name != 0) {
        profiler->BeginSection(marker_name, packet);
        g_RenderQueue_ProfilerActive = 1;
    } else {
        profiler->EndSection();
        g_RenderQueue_ProfilerActive = 0;
    }
}

// FUNCTION: DRIVER 0x00BB64E0
void RenderQueueHolder::ExecuteConsumerQueue() {
    DrawQueue *queue = manager->consumer_queue;
    DrawQueueRange range;
    if (queue->count != 0) {
        range.begin = queue->entries;
        range.end = queue->entries + queue->count;
        aux_object->ProcessRange(queue, &range);
    }
}

// The marker was already pushed by the preceding call in the facade.
// FUNCTION: DRIVER 0x00BB6510
void RenderQueueHolder::AfterFlushMarker() {}

// FUNCTION: DRIVER 0x00BB57F0
void RenderQueueManager::Shutdown() {}
