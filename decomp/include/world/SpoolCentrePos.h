#ifndef DSF_WORLD_SPOOL_CENTRE_POS_H
#define DSF_WORLD_SPOOL_CENTRE_POS_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 8-byte aligned 2D spool centre position (x, z).
struct __declspec(align(8)) SpoolCentrePos {
    float x;
    float z;
};

DSF_LAYOUT_ASSERT(sizeof(SpoolCentrePos) == 0x08, SpoolCentrePos_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentrePos, x) == 0x00, SpoolCentrePos_x);
DSF_LAYOUT_ASSERT(offsetof(SpoolCentrePos, z) == 0x04, SpoolCentrePos_z);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(SpoolCentrePos) == 8, SpoolCentrePos_align);
#endif

#endif // DSF_WORLD_SPOOL_CENTRE_POS_H
