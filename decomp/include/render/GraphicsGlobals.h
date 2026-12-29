#ifndef DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H
#define DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H

#include "common/dsf_integer_types.h"

typedef void *HANDLE;

extern int32_t g_BackbufferWidth;
extern int32_t g_BackbufferHeight;
extern uint8_t g_Graphics_DeviceSuspendedOrShutdown;
extern uint8_t g_Graphics_ResourceMutationBusy;
extern bool g_DrawListThread_WorkDispatched;
extern HANDLE g_DrawListThread_DoneSemaphore;

#endif // DSF_DECOMP_RENDER_GRAPHICSGLOBALS_H
