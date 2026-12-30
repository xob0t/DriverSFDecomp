#ifndef DSF_RENDER_RESOURCE_SLOT_NODE_H
#define DSF_RENDER_RESOURCE_SLOT_NODE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace graphics resource registry slot descriptor (size 0x0C).
struct ResourceSlotNode {
    typedef void **Holder;
    Holder   holder;    // +0x00: points to a resource pointer
    uint32_t type_tag;  // +0x04: FourCC tag
    void    *ref_head;  // +0x08: head of in-place ref chain
};

DSF_LAYOUT_ASSERT(sizeof(ResourceSlotNode) == 0x0C, ResourceSlotNode_size);
DSF_LAYOUT_ASSERT(offsetof(ResourceSlotNode, holder) == 0x00, ResourceSlotNode_holder);
DSF_LAYOUT_ASSERT(offsetof(ResourceSlotNode, type_tag) == 0x04, ResourceSlotNode_type_tag);
DSF_LAYOUT_ASSERT(offsetof(ResourceSlotNode, ref_head) == 0x08, ResourceSlotNode_ref_head);

#endif // DSF_RENDER_RESOURCE_SLOT_NODE_H
