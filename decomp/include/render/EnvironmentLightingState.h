#ifndef DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H
#define DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H

#include "common/MoodState.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class EnvironmentLightingState {
public:
    MoodState m_blendFromMood;       // +0x000
    MoodState m_blendToMood;         // +0x24C
    MoodState m_activeMoodState;     // +0x498
    float m_blendStartTime;          // +0x6E4
    float m_blendDuration;           // +0x6E8
    float m_ambientIntensityScale;   // +0x6EC
    int32_t m_blendDoneLuaRef;       // +0x6F0
    uint32_t m_activeMoodCrc32;      // +0x6F4
    bool8_t m_isManualBlending;      // +0x6F8
    bool8_t m_useMoodManager;        // +0x6F9
    uint8_t m_pad_6FA[2];

    EnvironmentLightingState();
    void ResetDefaults();
    void ResetThunk();
    bool CheckHash();
    MoodState *GetActiveMoodState();
    Vec4f *GetSunDiffuseColor();
    Vec4f *GetSunDirection();
    Vec4f *GetSecondaryLightDirection();
    Vec4f *GetSecondaryLightColor();
    Vec4f *GetShadowSunDirection();
    void GetFogShaderParams(Vec4f *outA, Vec4f *outB);
};

DSF_LAYOUT_ASSERT(sizeof(EnvironmentLightingState) == 0x6FC, EnvironmentLightingState_size);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_blendFromMood) == 0x000, EnvironmentLightingState_blendFromMood);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_blendToMood) == 0x24C, EnvironmentLightingState_blendToMood);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_activeMoodState) == 0x498, EnvironmentLightingState_mood);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_blendStartTime) == 0x6E4, EnvironmentLightingState_blendStartTime);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_blendDuration) == 0x6E8, EnvironmentLightingState_blendDuration);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_ambientIntensityScale) == 0x6EC, EnvironmentLightingState_ambientIntensityScale);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_blendDoneLuaRef) == 0x6F0, EnvironmentLightingState_blendDoneLuaRef);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_activeMoodCrc32) == 0x6F4, EnvironmentLightingState_activeMoodCrc32);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_isManualBlending) == 0x6F8, EnvironmentLightingState_isManualBlending);
DSF_LAYOUT_ASSERT(offsetof(EnvironmentLightingState, m_useMoodManager) == 0x6F9, EnvironmentLightingState_useMoodManager);

#endif // DSF_RENDER_ENVIRONMENT_LIGHTING_STATE_H
