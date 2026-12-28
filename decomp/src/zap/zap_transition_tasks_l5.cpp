#include "zap/ZapEventsTasks.h"

// Separate TU matching Driver.exe's natural TU split for Level-5 transition tasks
// (keeps IZapTransitionTask::IZapTransitionTask / ~IZapTransitionTask out-of-TU for VC9 IPRA).

// FUNCTION: DRIVER 0x007C58F0
ZapTransitionTask_LeaveLevel5::ZapTransitionTask_LeaveLevel5()
    : m_elapsedTime(0.0f)
    , m_stateFlag10(0) {}

ZapTransitionTask_LeaveLevel5::~ZapTransitionTask_LeaveLevel5() {
    m_owner->m_cameraMovementCtrl.RestoreCameraTransitionMode();
}

// FUNCTION: DRIVER 0x007C5C30
ZapTransitionTask_LeaveLevel5 *ZapTransitionTask_LeaveLevel5::ScalarDeletingDtor(uint32_t flags) {
    this->ZapTransitionTask_LeaveLevel5::~ZapTransitionTask_LeaveLevel5();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007C6640
ZapTransitionTask_EnterLevel5::ZapTransitionTask_EnterLevel5()
    : m_elapsedTime(0.0f) {}

ZapTransitionTask_EnterLevel5::~ZapTransitionTask_EnterLevel5() {
    m_owner->m_cameraMovementCtrl.RestoreCameraTransitionMode();
}

// FUNCTION: DRIVER 0x007C6990
ZapTransitionTask_EnterLevel5 *ZapTransitionTask_EnterLevel5::ScalarDeletingDtor(uint32_t flags) {
    this->ZapTransitionTask_EnterLevel5::~ZapTransitionTask_EnterLevel5();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}
