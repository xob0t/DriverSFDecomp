#include "zap/ZapState.h"
#include <stddef.h>

// Compile-time layout assertions
typedef char assert_zap_state_offset[offsetof(PlayerZapController, m_zapState) == 0x39C ? 1 : -1];
typedef char assert_ZapLevelSettings_size[sizeof(ZapLevelSettings) == 0x54 ? 1 : -1];
typedef char assert_PlayerZapState_size[sizeof(PlayerZapState) == 0x30 ? 1 : -1];
typedef char assert_ZapTimeController_size[sizeof(ZapTimeController) == 0x2C ? 1 : -1];
typedef char assert_PlayerZapController_size[sizeof(PlayerZapController) == 0xEE4 ? 1 : -1];

// FUNCTION: DRIVER 0x007BAA20
PlayerZapState::PlayerZapState()
    : m_currentLevel(g_ZapLevel_Seven),
      m_requestedLevel(g_ZapLevel_Seven),
      m_level1C(g_ZapLevel_Seven),
      m_cameraLevelFloat(1.0f),
      m_committedLevel(g_ZapLevel_Three),
      m_transitionProgress(0.0f),
      m_flag2C(false),
      m_overrideAltitude(false) {}

// FUNCTION: DRIVER 0x007BAAA0
float PlayerZapState::GetTransitionProgress() const {
    return m_transitionProgress;
}

// FUNCTION: DRIVER 0x007BAAB0
inline PlayerZapState::~PlayerZapState() {}

// FUNCTION: DRIVER 0x007BAD80
void PlayerZapState::ForceLevelAndProgress(ZapLevel current, ZapLevel requested, float progress, bool abortTransition) {
    if (abortTransition) {
        m_owner->m_transitionMgr.AbortActiveTask();
    }
    m_currentLevel = current;
    m_requestedLevel = requested;
    m_cameraLevelFloat = (float)((progress <= 0.5f) ? m_currentLevel : m_requestedLevel).m_value;
    m_transitionProgress = progress;
}

// FUNCTION: DRIVER 0x007BAE30
void PlayerZapState::ForceLevelsExact(ZapLevel current, ZapLevel requested, float progress, float cameraLevelFloat, bool abortTransition) {
    if (abortTransition) {
        m_owner->m_transitionMgr.AbortActiveTask();
    }
    m_currentLevel = current;
    m_requestedLevel = requested;
    m_cameraLevelFloat = cameraLevelFloat;
    m_transitionProgress = progress;
}

// TODO(match): DRIVER 0x007BAFF0 (currently fz=90.7% in spike)

// FUNCTION: DRIVER 0x007BB1E0 SIZE 0x88
void PlayerZapState::RequestLevel(ZapLevel level) {
    if (level.value == g_ZapLevel_Six) {
        m_requestedLevel.AssignValue(g_ZapLevel_Six);
    } else if (level.value == g_ZapLevel_Seven) {
        m_requestedLevel.AssignValue(g_ZapLevel_Seven);
    } else if (level.value == g_ZapLevel_Eight) {
        m_requestedLevel.AssignValue(g_ZapLevel_Eight);
    } else {
        while (m_requestedLevel > level && StepRequestedLevelDown()) {}
        while (m_requestedLevel < level && StepRequestedLevelUp()) {}
    }
}

// FUNCTION: DRIVER 0x007BB810
void PlayerZapState::Update() {
    if (m_requestedLevel != ZapLevel::Zero) {
        ProcessZoomInput();
    }
    if (m_committedLevel != m_requestedLevel) {
        m_owner->m_callbackMgr.OnLevelChanged(m_committedLevel, m_requestedLevel);
    }
    UpdateTransitionMetrics();
}

// FUNCTION: DRIVER 0x007BD900
ZapTimeController::ZapTimeController()
    : m_slowMotionMultiplier(1.0f),
      m_desiredSimSpeed(1.0f),
      m_appliedSimSpeed(1.0f),
      m_param20(2.0f),
      m_savedLevel24(ZapLevel::Zero),
      m_timeControlDisabled(false),
      m_forceApplySpeed(false),
      m_forceSlowMoAtLevel0(false) {}

// FUNCTION: DRIVER 0x007BD960
inline ZapTimeController::~ZapTimeController() {}

// FUNCTION: DRIVER 0x007CBC60
void PlayerZapController::ForceLevelsExact(ZapLevel currentLevel, ZapLevel requestedLevel, float progress, float cameraLevel) {
    m_zapState.ForceLevelsExact(currentLevel, requestedLevel, progress, cameraLevel, true);
}

// FUNCTION: DRIVER 0x007BAAC0 SIZE 0xA
void PlayerZapState::Init(PlayerZapController *owner) {
    m_owner = owner;
}
