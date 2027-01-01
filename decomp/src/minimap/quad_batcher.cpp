#include "minimap/QuadBatcher.h"
#include "core/VehicleShadowEngineSlots.h"

// FUNCTION: DRIVER 0x005A98E0
void QuadBatcher::Clear() {
    m_dirty = true;
    if (!g_Engine) g_Engine = Engine_GetSingleton();
    GraphicsManager *graphics = g_Engine->m_graphicsManager;
    uint32_t count = m_vertexBufferCount;
    for (uint32_t i = 0; i < count; ++i)
        graphics->ReleaseDynamicMesh(m_vertexBuffers[i]);
    m_vertexBufferCount = 0;
    m_quadCount = 0;
    m_primsPerQuad = 0;
}
