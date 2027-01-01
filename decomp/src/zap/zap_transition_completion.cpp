#include "zap/ZapEventsTasks.h"

// FUNCTION: DRIVER 0x007C5950 SIZE 0x2F
void ZapTransitionTask_LeaveLevel5::OnComplete() {
    m_owner->m_zapState.SetCurrentLevel(ZapLevel(g_ZapLevel_Four));
    m_owner->m_cameraMovementCtrl.RestoreCameraTransitionMode();
}

// FUNCTION: DRIVER 0x007C5CC0 SIZE 0x1C
void IZapTransitionTask::OnComplete() {
    PlayerZapController *owner = m_owner;
    owner->m_zapState.SetCurrentLevel(owner->m_zapState.GetRequestedLevel());
}

// FUNCTION: DRIVER 0x007C66A0 SIZE 0x2F
void ZapTransitionTask_EnterLevel5::OnComplete() {
    m_owner->m_zapState.SetCurrentLevel(ZapLevel(g_ZapLevel_Five));
    m_owner->m_cameraMovementCtrl.RestoreCameraTransitionMode();
}
