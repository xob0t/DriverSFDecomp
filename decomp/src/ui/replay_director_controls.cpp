#include "ui/UiHudLeaves.h"

// FUNCTION: DRIVER 0x006DA4D0
void ReplayDirectorHUD::SetCurrentPlayTime(float seconds) {
    FormatTimeMMSS("currentPlayTime", seconds);
}

// FUNCTION: DRIVER 0x006DADF0
void ReplayDirectorHUD::Update(uint32_t currentTimeMs) {
    if (m_labelEnabled != 0) {
        UpdatePlayerLabels(1);
    } else {
        HideAllPlayerLabels();
    }
    MenuController::ResetAndNotifyScreens(currentTimeMs);
}

// FUNCTION: DRIVER 0x006D9D50
void ReplayDirectorHUD::SetLeftStickPos(float normalizedPos) {
    GetControllerVtable()->SetVarFloat(this, "leftStickPosPercent", normalizedPos * 100.0f);
}

// FUNCTION: DRIVER 0x006D9DA0
void ReplayDirectorHUD::SetRightStickPos(float normalizedPos) {
    GetControllerVtable()->SetVarFloat(this, "rightStickPosPercent", normalizedPos * 100.0f);
}

// FUNCTION: DRIVER 0x006DA4F0
void ReplayDirectorHUD::SetTotalPlayTime(float seconds) {
    m_totalPlayTime = seconds;
    FormatTimeMMSS("totalPlayTime", seconds);
}
