#ifndef DSF_ENGINE_SERVICE_DIRECTORY
#define DSF_ENGINE_SERVICE_DIRECTORY

#include "common/dsf_base.h"

class Engine {
public:
    enum { ServiceCount = 507 };
    void *m_serviceSlots[ServiceCount];
};

DSF_LAYOUT_ASSERT(offsetof(Engine, m_serviceSlots) == 0, engine_directory_start);
DSF_LAYOUT_ASSERT(sizeof(Engine) == 0x7EC, engine_directory_span);

extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

static __forceinline Engine *GetServiceDirectory() {
    if (!g_Engine)
        g_Engine = Engine_GetSingleton();
    return g_Engine;
}

#endif
