#ifndef DSF_RENDER_RESOURCE_MANAGER_SERVICE_H
#define DSF_RENDER_RESOURCE_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"

struct ResourceSlotNode;

// Render callers use only the methods. The full storage layout is in GraphicsResourceMgr.h.
struct ResourceManager {
    uint8_t pad[0x10];

    uint64_t          AllocTransientId();
    ResourceSlotNode *FindTyped(uint64_t uid, uint32_t fourcc_tag);
    void              UnregisterRef(void *ref_ptr);
    void              ResolveInPlaceAny(void *handle_pair);
};

#define RESOURCEMANAGER_STATIC_ASSERT(cond, field) typedef char assert_ResourceManager_##field[(cond) ? 1 : -1]
RESOURCEMANAGER_STATIC_ASSERT(sizeof(ResourceManager) == 0x10, size);
#undef RESOURCEMANAGER_STATIC_ASSERT

#endif // DSF_RENDER_RESOURCE_MANAGER_SERVICE_H
