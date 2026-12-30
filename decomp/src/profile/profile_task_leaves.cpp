#include "profile/ProfileTaskLeaves.h"

// FUNCTION: DRIVER 0x00836180
bool8_t ProfileLoadTask::HandleCancelEvent(int32_t dialogEvent, SystemMessageDialog *dialogObj) {
    if (m_state == 10 || dialogEvent == 6) {
        dialogObj->SetResponseAndDismiss(-1);
        m_state = 0xC;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x008361B0
void ProfileLoadTask::OnRetryDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj) {
    if (HandleCancelEvent(dialogEvent, dialogObj)) {
        return;
    }
    if (dialogEvent == 4) {
        int32_t resp = dialogObj->m_responseCode;
        if (resp == 0) {
            m_state = 0xB;
        } else if (resp == 1) {
            m_state = 1;
        }
    }
}

// FUNCTION: DRIVER 0x00836210
void ProfileLoadTask::OnLoadFailDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj) {
    if (HandleCancelEvent(dialogEvent, dialogObj)) {
        return;
    }
    if (dialogEvent == 4) {
        m_state = 5;
    }
}

// FUNCTION: DRIVER 0x00836250
void ProfileLoadTask::OnSaveFailDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj) {
    if (HandleCancelEvent(dialogEvent, dialogObj)) {
        return;
    }
    if (dialogEvent == 4) {
        m_state = 0xC;
    }
}

// FUNCTION: DRIVER 0x008369B0
void ProfileSaveTaskBase::OnDialogCallback(int32_t dialogEvent, SystemMessageDialog *dialogObj) {
    int32_t state = m_state;
    if (state == 10 || dialogEvent == 6) {
        dialogObj->SetResponseAndDismiss(-1);
        m_state = 0xD;
        return;
    }
    if (dialogEvent == 4) {
        int32_t resp = dialogObj->m_responseCode;
        if (state == 5) {
            m_state = (resp == 1) ? 3 : 1;
        } else if (state == 6) {
            m_state = 0xC;
        } else if (state == 7) {
            m_state = (resp == 1) ? 3 : 0xC;
        } else if (state == 8 || state == 9) {
            m_state = (resp == 0) ? 0xB : 1;
        }
    }
}

// FUNCTION: DRIVER 0x00836160
uint32_t __cdecl ProfileTask_IsStorageDeviceError(int32_t status) {
    return status == 3 || status == 4;
}
