#ifndef DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H
#define DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct MoodState;

// Shared global-namespace EnvironmentLightingState (size 0x6FC).
class EnvironmentLightingState {
public:
    uint8_t m_data[0x6FC];

    EnvironmentLightingState();
    void ResetDefaults();
    MoodState *GetActiveMoodState();
    void GetFogShaderParams(Vec4f *outA, Vec4f *outB);
};

DSF_LAYOUT_ASSERT(sizeof(EnvironmentLightingState) == 0x6FC, EnvironmentLightingState_size);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_data) == 0x00, EnvironmentLightingState_m_data);

#endif // DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H
