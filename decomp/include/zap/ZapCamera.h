#ifndef DSF_DECOMP_ZAP_CAMERA_H
#define DSF_DECOMP_ZAP_CAMERA_H

#include <stddef.h>
#include "dsf_decomp.h"

// Orbit fields used by the camera controllers. The selector only stores a pointer.
class ZapCamera {
public:
    Vec4f GetPosition() const;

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

    uint8_t m_pad_00[0x4BC];
    float   m_orbitRadius;       // +0x4BC
    float   m_orbitYawRad;       // +0x4C0
    float   m_height;            // +0x4C4
    uint8_t m_pad_4C8[0x1D];     // +0x4C8..+0x4E4
    bool    m_lowLevelFlagA;     // +0x4E5
    bool    m_lowLevelFlagB;     // +0x4E6
    bool    m_preserveSlantDist; // +0x4E7
};

#define ZAPCAMERA_STATIC_ASSERT(cond, field) typedef char assert_ZapCamera_##field[(cond) ? 1 : -1]
ZAPCAMERA_STATIC_ASSERT(sizeof(ZapCamera) == 0x4E8, size);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_orbitRadius) == 0x4BC, m_orbitRadius);
ZAPCAMERA_STATIC_ASSERT(offsetof(ZapCamera, m_preserveSlantDist) == 0x4E7, m_preserveSlantDist);
#undef ZAPCAMERA_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_CAMERA_H
