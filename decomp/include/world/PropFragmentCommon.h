#ifndef DSF_WORLD_PROP_FRAGMENT_COMMON_H
#define DSF_WORLD_PROP_FRAGMENT_COMMON_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace prop fragment owner tag and prop-system listener base.
struct OwnerTag {
    uint32_t m_id;
};

class IPropSystemListenerBase {
public:
    virtual ~IPropSystemListenerBase() {}
};

DSF_LAYOUT_ASSERT(sizeof(OwnerTag) == 0x04, OwnerTag_size);
DSF_LAYOUT_ASSERT(offsetof(OwnerTag, m_id) == 0x00, OwnerTag_m_id);
DSF_LAYOUT_ASSERT(sizeof(IPropSystemListenerBase) == 0x04, IPropSystemListenerBase_size);

#endif // DSF_WORLD_PROP_FRAGMENT_COMMON_H
