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

    void SelectPublicQueues();
    void SwapBuffers();
    void PushCommandMarker(uint32_t command_type, uint32_t payload, uint32_t sort_key_lo, uint32_t sort_key_hi);
    void ResetProducerQueue();
};
DSF_LAYOUT_ASSERT(offsetof(RenderQueueManager, producer_queue) == 0x04, RenderQueueManager_producer);
DSF_LAYOUT_ASSERT(offsetof(RenderQueueManager, queue_ptrs) == 0x130148, RenderQueueManager_ptrs);

#endif // DSF_RENDER_QUEUE_MANAGER_H
