#ifndef DSF_COMMON_CAMERA_MATRIX_OPS_H
#define DSF_COMMON_CAMERA_MATRIX_OPS_H

#include "common/dsf_base.h"

struct Vec4fUnion {
    union {
        struct {
            float x;
            float y;
            float z;
            float w;
        };
        float f[4];
    };
};

struct Mat44fOps : public Mat44f {
    void SetIdentity();
    Mat44fOps Multiply(const Mat44f &rhs) const;
    void InvertRigidAffine(const Mat44f &src);
    Vec4fUnion TransformVec4Union(const Vec4f &v) const;
    Vec4f TransformVec4(const Vec4f &v) const;
};

DSF_LAYOUT_ASSERT(sizeof(Mat44fOps) == 0x40, camera_matrix_ops_size);
DSF_LAYOUT_ASSERT(sizeof(Vec4fUnion) == 0x10, camera_union_size);

#endif
