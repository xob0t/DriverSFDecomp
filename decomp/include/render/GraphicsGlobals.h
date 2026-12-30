#ifndef DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H
#define DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H

#include "common/dsf_base.h"

typedef void *HANDLE;

extern int32_t g_BackbufferWidth;
extern int32_t g_BackbufferHeight;
extern uint8_t g_Graphics_DeviceSuspendedOrShutdown;
extern uint8_t g_Graphics_ResourceMutationBusy;
struct DrawListSyncObj {
    uint8_t m_pad00[8];
    HANDLE m_startSemaphore;
    HANDLE m_doneSemaphore;
    uint8_t m_pad10[0x18];
    bool m_workDispatched;
    uint8_t m_pad29[3];

    void Release();
};

DSF_LAYOUT_ASSERT(sizeof(DrawListSyncObj) == 0x2C, draw_list_sync_size);
DSF_LAYOUT_ASSERT(offsetof(DrawListSyncObj, m_startSemaphore) == 8, draw_list_start);
DSF_LAYOUT_ASSERT(offsetof(DrawListSyncObj, m_doneSemaphore) == 0x0C, draw_list_done);
DSF_LAYOUT_ASSERT(offsetof(DrawListSyncObj, m_workDispatched) == 0x28, draw_list_dispatch);

extern DrawListSyncObj g_DrawListSyncObj1;
extern DrawListSyncObj g_DrawListSyncObj2;

#endif // DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H
