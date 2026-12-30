#ifndef DSF_UI_MMDK_RESOURCE_MANAGER_H
#define DSF_UI_MMDK_RESOURCE_MANAGER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct MmDkResourceEntry;

// Shared global-namespace MmDk resource manager vtable interface (slot 5 @ +0x14).
class MmDkResourceManager {
public:
    virtual void VSlot00();                                                                      // +0x00
    virtual void VSlot01();                                                                      // +0x04
    virtual void VSlot02();                                                                      // +0x08
    virtual void VSlot03();                                                                      // +0x0C
    virtual void VSlot04();                                                                      // +0x10
    virtual MmDkResourceEntry *FindResource(const char *name, int32_t resType, int32_t flags);   // +0x14
};

DSF_LAYOUT_ASSERT(sizeof(MmDkResourceManager) == 0x04, MmDkResourceManager_size);

#endif // DSF_UI_MMDK_RESOURCE_MANAGER_H
