#ifndef DSF_ANIM_CONTROL_INSTANCE_H
#define DSF_ANIM_CONTROL_INSTANCE_H
#include "common/dsf_base.h"
#include <stddef.h>
struct AnimEventKey;
struct AnimControlInstance {
    uint32_t state_00;
    void *owner_or_asset;
    uint8_t block_a[56];
    uint8_t block_b[56];
    uint8_t m_pad_78[0x1D4];
    void Construct();
    void PushEvent(const uint32_t *eventId);
    bool HasTransitionForEvent(const AnimEventKey &eventKey);
    __declspec(noinline) void ClearActiveHeaders();
};
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, state_00) == 0x00, anim_state_offset);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, owner_or_asset) == 0x04, anim_owner_offset);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, block_a) == 0x08, anim_block_a_offset);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, block_b) == 0x40, anim_block_b_offset);
DSF_LAYOUT_ASSERT(sizeof(((AnimControlInstance *)0)->block_a) == 0x38, anim_block_a_size);
DSF_LAYOUT_ASSERT(sizeof(((AnimControlInstance *)0)->block_b) == 0x38, anim_block_b_size);
DSF_LAYOUT_ASSERT(sizeof(AnimControlInstance) == 0x24C, anim_instance_size);
#endif
