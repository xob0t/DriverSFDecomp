#ifndef DSF_WORLD_BALLISTIC_PROP_FRAGMENT_H
#define DSF_WORLD_BALLISTIC_PROP_FRAGMENT_H

#include "world/PropMatrix.h"
#include <stddef.h>

struct FragmentRenderSubmission;

// Partial world view. The cockpit spawn path has a separate construction view.
struct BallisticPropFragment {
    Mat44fEx m_worldMat;       // +0x00
    uint8_t  m_pad40[0x38];    // +0x40
    uint64_t m_modelUid;       // +0x78
    int32_t  m_modelUidIndex;  // +0x80
    int32_t  m_remainingTicks; // +0x84
    uint32_t m_ownerTag;       // +0x88
    uint8_t  m_pad8C[0x0C];    // total 0x98

    void MarkExpired();
    void BuildRenderSubmission(FragmentRenderSubmission *outSub);
};

#define BALLISTIC_FRAGMENT_STATIC_ASSERT(cond, name) typedef char assert_ballistic_fragment_##name[(cond) ? 1 : -1]
BALLISTIC_FRAGMENT_STATIC_ASSERT(sizeof(BallisticPropFragment) == 0x98, size);
BALLISTIC_FRAGMENT_STATIC_ASSERT(__alignof(BallisticPropFragment) == 8, alignment);
BALLISTIC_FRAGMENT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_modelUid) == 0x78, model_uid);
BALLISTIC_FRAGMENT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_modelUidIndex) == 0x80, model_index);
BALLISTIC_FRAGMENT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_remainingTicks) == 0x84, ticks);
BALLISTIC_FRAGMENT_STATIC_ASSERT(offsetof(BallisticPropFragment, m_ownerTag) == 0x88, owner_tag);
#undef BALLISTIC_FRAGMENT_STATIC_ASSERT

#endif // DSF_WORLD_BALLISTIC_PROP_FRAGMENT_H
