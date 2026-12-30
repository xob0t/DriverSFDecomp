#ifndef DSF_COMMON_OBB_H
#define DSF_COMMON_OBB_H

#include "dsf_decomp.h"
#include <stddef.h>

struct OBB {
    Vec4f m_origin; // +0x00
    Vec4f m_axisX;  // +0x10
    Vec4f m_axisY;  // +0x20
    Vec4f m_axisZ;  // +0x30

    void SetOriginAndAxes(Vec4f origin, Vec4f axisX, Vec4f axisY, Vec4f axisZ);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif
DSF_LAYOUT_ASSERT(sizeof(OBB) == 0x40, OBB_size);
DSF_LAYOUT_ASSERT(offsetof(OBB, m_origin) == 0x00, OBB_origin);
DSF_LAYOUT_ASSERT(offsetof(OBB, m_axisX) == 0x10, OBB_axisX);
DSF_LAYOUT_ASSERT(offsetof(OBB, m_axisY) == 0x20, OBB_axisY);
DSF_LAYOUT_ASSERT(offsetof(OBB, m_axisZ) == 0x30, OBB_axisZ);

#endif
