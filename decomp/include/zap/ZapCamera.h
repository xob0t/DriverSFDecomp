#ifndef DSF_DECOMP_ZAP_CAMERA_H
#define DSF_DECOMP_ZAP_CAMERA_H

#include <stddef.h>
#include "dsf_decomp.h"

// Orbit fields used by the camera controllers. The selector only stores a pointer.
class ZapCamera {
public:
    Vec4f GetPosition() const;
    Vec4f GetSmoothedPosition() const;

    void ComputeClampedOrbitPosition(
        float orbitRadius,
        float yawRad,
        float height,
        bool lowLevelFlagA,
        bool lowLevelFlagB,
        bool preserveSlantDist,
        Vec4f *outPos,
        float *outParam9,
        float *outParam10);

    void EvaluateOrbitPositionAtYaw(float yawRad, Vec4f *outPos);

    uint8_t m_pad_00[0x108];       // +0x000..+0x107
    Mat44f  m_matrix;              // +0x108..+0x147
    uint8_t m_pad_148[0x2F4];      // +0x148..+0x43B
    float   m_eyePosFilters[3][4]; // +0x43C..+0x46B (+0x43C, +0x44C, +0x45C)
    uint8_t m_pad_46C[0x50];       // +0x46C..+0x4BB
    float   m_orbitRadius;         // +0x4BC
    float   m_orbitYawRad;         // +0x4C0
    float   m_height;              // +0x4C4
    uint8_t m_pad_4C8[0x1C];       // +0x4C8..+0x4E3
    bool8_t m_flag4E4;             // +0x4E4
    bool    m_lowLevelFlagA;       // +0x4E5
    bool    m_lowLevelFlagB;       // +0x4E6
    bool    m_preserveSlantDist;   // +0x4E7
    uint8_t m_pad_4E8[0x14];       // +0x4E8..+0x4FB (PC 1.04 0x00D48041: pool 0x20 size 0x4FC)
};

#define ZAPCAMERA_STATIC_ASSERT(cond, field) typedef char assert_ZapCamera_##field[(cond) ? 1 : -1]
ZAPCAMERA_STATIC_ASSERT(sizeof(ZapCamera) == 0x4FC, size);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_matrix) == 0x108, m_matrix);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_eyePosFilters) == 0x43C, m_eyePosFilters);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_orbitRadius) == 0x4BC, m_orbitRadius);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_flag4E4) == 0x4E4, m_flag4E4);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_preserveSlantDist) == 0x4E7, m_preserveSlantDist);
#undef ZAPCAMERA_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_CAMERA_H
