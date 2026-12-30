#ifndef DSF_WORLD_RENDER_LIST_SENTINEL_H
#define DSF_WORLD_RENDER_LIST_SENTINEL_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace intrusive render callback list sentinel (size 0x08).
struct RenderListSentinel {
    RenderListSentinel *m_next; // +0x00
    RenderListSentinel *m_prev; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(RenderListSentinel) == 0x08, RenderListSentinel_size);
DSF_LAYOUT_ASSERT(offsetof(RenderListSentinel, m_next) == 0x00, RenderListSentinel_m_next);
DSF_LAYOUT_ASSERT(offsetof(RenderListSentinel, m_prev) == 0x04, RenderListSentinel_m_prev);

#endif // DSF_WORLD_RENDER_LIST_SENTINEL_H
