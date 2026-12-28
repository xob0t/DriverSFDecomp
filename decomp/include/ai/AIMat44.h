#ifndef DSF_AI_MAT44_H
#define DSF_AI_MAT44_H

#include "vehicle/TrajectoryVector.h"
#include <stddef.h>

#define DSF_AI2_STATIC_ASSERT(cond, name) typedef char dsf_ai2_static_assert_##name[(cond) ? 1 : -1]

struct RawTrajectorySample {
    uint8_t m_pad_00[0x10];
    Vec4    m_position; // +0x10
    Vec4    m_up;       // +0x20
    Vec4    m_right;    // +0x30
};
DSF_AI2_STATIC_ASSERT(offsetof(RawTrajectorySample, m_right) == 0x30, raw_sample_right);

struct AIMat44 {
    Vec4 row0;
    Vec4 row1;
    Vec4 row2;
    Vec4 row3;

    void SetIdentity(); // extern 0x0040A4F0
    void BuildPoseFromRaw(const RawTrajectorySample &raw);
    void SetRotationX(float angle);
    void SetRotationZ(float angle);
};

DSF_AI2_STATIC_ASSERT(offsetof(RawTrajectorySample, m_position) == 0x10, raw_sample_position);
DSF_AI2_STATIC_ASSERT(offsetof(RawTrajectorySample, m_up) == 0x20, raw_sample_up);
DSF_AI2_STATIC_ASSERT(sizeof(AIMat44) == 0x40, kf_pose_size);
DSF_AI2_STATIC_ASSERT(offsetof(AIMat44, row0) == 0x00, kf_position);
DSF_AI2_STATIC_ASSERT(offsetof(AIMat44, row1) == 0x10, kf_forward);
DSF_AI2_STATIC_ASSERT(offsetof(AIMat44, row2) == 0x20, kf_tangent);
DSF_AI2_STATIC_ASSERT(offsetof(AIMat44, row3) == 0x30, kf_up);

#endif
