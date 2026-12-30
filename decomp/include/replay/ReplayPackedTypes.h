#ifndef DSF_REPLAY_PACKED_TYPES_H
#define DSF_REPLAY_PACKED_TYPES_H

#include "dsf_decomp.h"
#include "common/Vec3f.h"
#include "common/Mat34f.h"
#include <stddef.h>

struct PackedVec4 {
    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        uint32_t bits[4];
    };
};

inline PackedVec4 PackVec4(const Vec4f &v) {
    PackedVec4 p;
    p.x = v.x;
    p.y = v.y;
    p.z = v.z;
    p.w = v.w;
    return p;
}

struct ReplayPackedTransform {
    PackedVec4 m_rot;
    Vec3f      m_pos;

    void ToMatrix(Mat44f *outMat) const;
    void PackFromQuatPos(const Mat34f *rot, const Vec4f *pos);
    void PackFromMatrix(const Mat44f *mat);
};

DSF_LAYOUT_ASSERT(sizeof(PackedVec4) == 0x10, PackedVec4_size);
DSF_LAYOUT_ASSERT(offsetof(PackedVec4, bits) == 0, PackedVec4_bits);
DSF_LAYOUT_ASSERT(offsetof(PackedVec4, w) == 0x0C, PackedVec4_w);
DSF_LAYOUT_ASSERT(sizeof(ReplayPackedTransform) == 0x1C, ReplayPackedTransform_shared_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayPackedTransform, m_rot) == 0, ReplayPackedTransform_shared_rot);
DSF_LAYOUT_ASSERT(offsetof(ReplayPackedTransform, m_pos) == 0x10, ReplayPackedTransform_shared_pos);

#endif
