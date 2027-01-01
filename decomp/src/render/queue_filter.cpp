#include "render/GraphicsResourceMgr.h"

uint32_t g_FilterOutputBuffer_End; // 0x01D466C0; address represented as uint32_t by existing declarations

// FUNCTION: DRIVER 0x00BBBF40
void __cdecl RenderQueueFilter_AdvanceOutputEnd(uint32_t new_end) {
    uint32_t old_end = g_FilterOutputBuffer_End;
    uint32_t threshold = g_RenderQueueFilter_WaitThreshold;
    g_FilterOutputBuffer_End = new_end;
    if (threshold > old_end && threshold <= new_end) {
        ReleaseSemaphore(*g_RenderQueueFilter_ConsumerSemaphorePtr, 1, 0);
    }
}


// FUNCTION: DRIVER 0x00BB65E0
uint32_t RenderQueueHolder::DestroyManager() {
    if (manager != 0) {
        manager->Shutdown();
        RenderQueueManager *m = manager;
        if (m != 0) {
            m->Destruct();
            GameAllocator_Free(m);
        }
        manager = 0;
    }
    return 0;
}

extern void __cdecl FrameArena_ResetCurrent();

// FUNCTION: DRIVER 0x00BB4F80
void ResourceObjectPoolOwner::FrameHighHandleBank_Reset() {
    FrameArena_ResetCurrent();
    int32_t next = 1 - active_high_bank;
    high_handle_count = 0;
    active_high_bank = next;
}
