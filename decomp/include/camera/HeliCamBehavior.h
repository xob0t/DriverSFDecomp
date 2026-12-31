#ifndef DSF_CAMERA_HELICAMBEHAVIOR_H
#define DSF_CAMERA_HELICAMBEHAVIOR_H

#include "common/dsf_base.h"

// Flight behavior, separate from the engine camera service.
struct Mat4LerpFilter {
    uint8_t m_pad00[0x80];
    float m_catchupFactor;
};

class HeliCamBehavior {
public:
    uint8_t m_pad000[0x448];
    Mat4LerpFilter m_transformLerpFilter;
    float m_pathTimeSec;
    Mat44f m_cachedFlightMatrix;
    uint8_t m_pad510[0x34];
    Vec4f m_wobbleMax;

    Mat44f *GetCachedFlightMatrix(Mat44f *out) const;
    void SetWobbleMax(const Vec4f *value);
    void SetCameraCatchupFactor(float value);
};

DSF_LAYOUT_ASSERT(offsetof(Mat4LerpFilter, m_catchupFactor) == 0x80, Mat4LerpFilter_m_catchupFactor);
DSF_LAYOUT_ASSERT(offsetof(HeliCamBehavior, m_transformLerpFilter) == 0x448, HeliCamBehavior_m_transformLerpFilter);
DSF_LAYOUT_ASSERT(offsetof(HeliCamBehavior, m_pathTimeSec) == 0x4CC, HeliCamBehavior_m_pathTimeSec);
DSF_LAYOUT_ASSERT(offsetof(HeliCamBehavior, m_cachedFlightMatrix) == 0x4D0, HeliCamBehavior_m_cachedFlightMatrix);
DSF_LAYOUT_ASSERT(offsetof(HeliCamBehavior, m_wobbleMax) == 0x544, HeliCamBehavior_m_wobbleMax);

#endif
