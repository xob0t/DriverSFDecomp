#ifndef DSF_COMMON_PENDING_UID_PAIR_H
#define DSF_COMMON_PENDING_UID_PAIR_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 64-bit resource UID split pair (lo/hi 32-bit words).
struct PendingUidPair {
    uint32_t lo;
    uint32_t hi;
};

DSF_LAYOUT_ASSERT(sizeof(PendingUidPair) == 0x08, PendingUidPair_size);
DSF_LAYOUT_ASSERT(offsetof(PendingUidPair, lo) == 0x00, PendingUidPair_lo);
DSF_LAYOUT_ASSERT(offsetof(PendingUidPair, hi) == 0x04, PendingUidPair_hi);

#endif // DSF_COMMON_PENDING_UID_PAIR_H
