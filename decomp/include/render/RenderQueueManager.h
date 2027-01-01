#ifndef DSF_RENDER_QUEUE_MANAGER_H
#define DSF_RENDER_QUEUE_MANAGER_H

#include "common/dsf_base.h"
#include <stddef.h>

struct DrawQueue;

struct RenderQueueManager {
    uint32_t   active_buffer_index; // +0x00
    DrawQueue *producer_queue;      // +0x04
    DrawQueue *consumer_queue;      // +0x08
    DrawQueue *public_queue;        // +0x0C
    DrawQueue *override_queue;      // +0x10
    uint8_t    pad_14[0x130134];    // +0x14..+0x130147
    DrawQueue *queue_ptrs[2];       // +0x130148..+0x13014F

    int32_t sequence_counter; // +0x130150
    uint8_t pad_130154[4];    // 0x130158 bytes allocated at 0x00BB659C

    void Shutdown();
    void Destruct();
    void SelectPublicQueues();
    void SwapBuffers();
    void PushCommandMarker(uint32_t command_type, uint32_t payload, uint32_t sort_key_lo, uint32_t sort_key_hi);
    void ResetProducerQueue();
};
DSF_LAYOUT_ASSERT(offsetof(RenderQueueManager, producer_queue) == 0x04, RenderQueueManager_producer);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueManager, sequence_counter) == 0x130150, RenderQueueManager_sequence);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueManager, queue_ptrs) == 0x130148, RenderQueueManager_ptrs);

struct DrawQueueRange;
struct RenderQueueConsumer {
    void ProcessRange(DrawQueue *queue, const DrawQueueRange *range);
};

struct RenderQueueHolder {
    RenderQueueManager *manager; // +0x00

    RenderQueueConsumer *aux_object; // +0x04

    void ExecuteConsumerQueue();
    __declspec(noinline) void PushFlushMarker(uint8_t flag);
    __declspec(noinline) void BeginFrame();
    uint32_t DestroyManager();
    void EnsureCommandStats();
    void AfterFlushMarker();
};
DSF_LAYOUT_ASSERT(sizeof(RenderQueueHolder) == 0x08, RenderQueueHolder_size);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueHolder, manager) == 0x00, RenderQueueHolder_manager);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueHolder, aux_object) == 4, RenderQueueHolder_consumer);

extern RenderQueueHolder g_DrawQueueHolder;

#endif // DSF_RENDER_QUEUE_MANAGER_H
