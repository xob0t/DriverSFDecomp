#include "common/LocalPlayerCountService.h"
#include "lua/LuaHost.h"

// FUNCTION: DRIVER 0x007872F0
int32_t LocalPlayerCountService::GetActiveViewportIndexClamped(void *renderCtx) {
    (void)renderCtx;
    if (g_Engine == NULL) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine->m_shiftRenderOwner->GetActiveViewportIndexClamped();
}
