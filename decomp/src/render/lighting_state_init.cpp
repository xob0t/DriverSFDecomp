#include "render/EnvironmentLightingState.h"
#include "common/HashCrc32.h"

// FUNCTION: DRIVER 0x0049F350
MoodState::MoodState() {
    ResetDefaults();
    discrete_threshold = 0.5f;
    ResetDefaults();
}

// FUNCTION: DRIVER 0x00498610
bool EnvironmentLightingState::CheckHash() {
    uint32_t value = Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(&m_activeMoodState), sizeof(m_activeMoodState), 0xFFFFFFFFu);
    bool changed = value != m_activeMoodCrc32;
    m_activeMoodCrc32 = value;
    return changed;
}

// FUNCTION: DRIVER 0x00498B80
void EnvironmentLightingState::ResetDefaults() {
    m_blendFromMood.ResetDefaults();
    m_blendToMood.ResetDefaults();
    m_activeMoodState.ResetDefaults();
    m_blendDuration = 0.0f;
    m_blendStartTime = 0.0f;
    m_blendDoneLuaRef = -1;
    m_isManualBlending = false;
    m_ambientIntensityScale = 1.0f;
    m_useMoodManager = false;
    m_activeMoodCrc32 = 0;
}

// FUNCTION: DRIVER 0x00498BF0
void EnvironmentLightingState::ResetThunk() { ResetDefaults(); }

// FUNCTION: DRIVER 0x00498C00
EnvironmentLightingState::EnvironmentLightingState() { ResetDefaults(); }
