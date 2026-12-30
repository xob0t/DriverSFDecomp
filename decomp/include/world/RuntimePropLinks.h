#ifndef DSF_WORLD_RUNTIME_PROP_LINKS_H
#define DSF_WORLD_RUNTIME_PROP_LINKS_H

#include "dsf_decomp.h"

struct RuntimeProp;

struct PropHandle {
    RuntimeProp *m_prop;       // +0x00
    int32_t      m_generation; // +0x04
};

// Both list sentinels contain just the links shared by the pool slots.
struct RuntimePropLink {
    RuntimePropLink *m_next; // +0x00
    RuntimePropLink *m_prev; // +0x04
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(PropHandle) == 8, prop_handle_size);
DSF_LAYOUT_ASSERT(offsetof(PropHandle, m_prop) == 0, prop_handle_m_prop);
DSF_LAYOUT_ASSERT(offsetof(PropHandle, m_generation) == 4, prop_handle_m_gen);
DSF_LAYOUT_ASSERT(sizeof(RuntimePropLink) == 8, runtime_prop_link_size);
DSF_LAYOUT_ASSERT(offsetof(RuntimePropLink, m_next) == 0, runtime_prop_link_m_next);
DSF_LAYOUT_ASSERT(offsetof(RuntimePropLink, m_prev) == 4, runtime_prop_link_m_prev);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
