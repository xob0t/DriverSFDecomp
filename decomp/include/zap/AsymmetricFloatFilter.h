#ifndef DSF_ZAP_ASYMMETRIC_FLOAT_FILTER_H
#define DSF_ZAP_ASYMMETRIC_FLOAT_FILTER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace asymmetric float smoothing filter (size 0x10).
struct AsymmetricFloatFilter {
    float m_current;  // +0x00
    float m_target;   // +0x04
    float m_lerpUp;   // +0x08
    float m_lerpDown; // +0x0C

    AsymmetricFloatFilter() {}
    AsymmetricFloatFilter(float lerpUp, float lerpDown)
        : m_current(0.0f), m_target(0.0f), m_lerpUp(lerpUp), m_lerpDown(lerpDown) {}

    void SetTarget(const float &val) {
        m_target = val;
    }

    void SnapToTarget() {
        m_current = m_target;
    }

    void StepTo(float target) {
        m_target = target;
        float rate = (target - m_current > 0.0f) ? m_lerpUp : m_lerpDown;
        m_current = m_current - (m_current - target) * rate;
    }

    void Update(const float &targetVal);
};

DSF_LAYOUT_ASSERT(sizeof(AsymmetricFloatFilter) == 0x10, AsymmetricFloatFilter_size);
DSF_LAYOUT_ASSERT(offsetof(AsymmetricFloatFilter, m_current) == 0x00, AsymmetricFloatFilter_m_current);
DSF_LAYOUT_ASSERT(offsetof(AsymmetricFloatFilter, m_target) == 0x04, AsymmetricFloatFilter_m_target);
DSF_LAYOUT_ASSERT(offsetof(AsymmetricFloatFilter, m_lerpUp) == 0x08, AsymmetricFloatFilter_m_lerpUp);
DSF_LAYOUT_ASSERT(offsetof(AsymmetricFloatFilter, m_lerpDown) == 0x0C, AsymmetricFloatFilter_m_lerpDown);

#endif // DSF_ZAP_ASYMMETRIC_FLOAT_FILTER_H
