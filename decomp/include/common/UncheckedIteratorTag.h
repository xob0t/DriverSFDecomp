#ifndef DSF_COMMON_UNCHECKED_ITERATOR_TAG_H
#define DSF_COMMON_UNCHECKED_ITERATOR_TAG_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 1-byte VC9 STL unchecked-iterator dispatch tag.
struct UncheckedIteratorTag {
    uint8_t m_dummy;
};

DSF_LAYOUT_ASSERT(sizeof(UncheckedIteratorTag) == 0x01, UncheckedIteratorTag_size);
DSF_LAYOUT_ASSERT(offsetof(UncheckedIteratorTag, m_dummy) == 0x00, UncheckedIteratorTag_m_dummy);

#endif // DSF_COMMON_UNCHECKED_ITERATOR_TAG_H
