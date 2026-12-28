#ifndef DSF_WORLD_RESOURCE_REGISTRY_LAYOUT_H
#define DSF_WORLD_RESOURCE_REGISTRY_LAYOUT_H

#include "world/ResourceRegistry.h"

// Check VC9 member placement in the three original chunk provider headers.
#define REGISTRY_STATIC_ASSERT(cond, name) typedef char registry_assert_##name[(cond) ? 1 : -1]
REGISTRY_STATIC_ASSERT(offsetof(ResourceRegistry, m_wrappers) == 4, wrappers);
REGISTRY_STATIC_ASSERT(offsetof(ResourceRegistry, m_listeners) == 0x54, listeners);
#undef REGISTRY_STATIC_ASSERT

#endif
