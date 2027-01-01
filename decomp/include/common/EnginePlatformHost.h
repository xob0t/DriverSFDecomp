#ifndef DSF_COMMON_ENGINE_PLATFORM_HOST_H
#define DSF_COMMON_ENGINE_PLATFORM_HOST_H

#include "common/dsf_base.h"

#include "common/IPlatformHost.h"

class Engine {
public:
    uint8_t        m_pad_00[0x1C];
    IPlatformHost *m_platformHost; // +0x1C
};

extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

DSF_LAYOUT_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, engine_platform_host_offset);
DSF_LAYOUT_ASSERT(sizeof(Engine) == 0x20, engine_platform_host_prefix);

#endif
