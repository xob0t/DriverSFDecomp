#include "core/PlatformConfigBase.h"
#include "core/CoreInputSchedulerLeaves.h"
#include "core/InputDevicesLeaves.h"

#pragma comment(linker, "/alternatename:?GetPadBindingForUser@InputManager@@QAE_NIPAUPadBinding@@@Z=?GetPadBindingForUser@InputManager@@QAE_NHPAUPadBindingInfo@@@Z")
#pragma comment(linker, "/alternatename:?UnregisterTask@FrameScheduler@@QAEXPAVScheduledTask@@@Z=?UnregisterTask@FrameScheduler@@QAEXPAVFrameSchedulerTaskBase@@@Z")
#pragma comment(linker, "/alternatename:?LookupUidByHash@UidlManager@@QAE_KPBUNameHash@@@Z=?LookupUidByHash@UidlManager@@QAE_KPBI@Z")


// FUNCTION: DRIVER 0x00850810
bool InputManager::GetPadBindingForUser(int32_t padIndex, PadBindingInfo *outInfo) {
    if (m_initialized != 0 && padIndex < 2) {
        outInfo->m_field00 = 0;
        outInfo->m_userId = padIndex;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0085D9B0
void FrameScheduler::UnregisterTask(FrameSchedulerTaskBase *task) {
    FrameSchedulerTaskLink *link = static_cast<FrameSchedulerTaskLink *>(task);
    link->m_next->m_prev = link->m_prev;
    link->m_prev->m_next = link->m_next;
    link->m_prev = link;
    link->m_next = link;
}

// FUNCTION: DRIVER 0x004E52F0
void NetworkController::RegisterObjectManager(ObjPtrHandle<NetObjectMgrBase> mgr) {
    NetObjMgrListNode *node = object_mgr_pool_free;
    if (object_mgr_free_count != 0) {
        NetObjMgrListNode *nextFree = static_cast<NetObjMgrListNode *>(node->m_prev);
        new (&node->m_value) ObjPtrHandle<NetObjectMgrBase>(mgr);
        --object_mgr_free_count;
        object_mgr_pool_free = nextFree;
    } else {
        new (&node->m_value) ObjPtrHandle<NetObjectMgrBase>(mgr);
        ++object_mgr_pool_free;
    }
    ++object_mgr_active_count;

    NetObjMgrListLink *end = &object_mgr_list_head;
    node->m_prev = end->m_prev;
    node->m_next = end;
    end->m_prev->m_next = node;
    end->m_prev = node;
}

// FUNCTION: DRIVER 0x004945F0
uint64_t UidlManager::LookupUidByHash(const uint32_t *hash) {
    UidlTableSlot *it = m_tables;
    UidlTableSlot *end = it + m_tableCount;
    for (; it != end; ++it) {
        UidlHashTable *table = it->m_table;
        if (table != 0) {
            UidlHashNode *node = table->Find(*hash);
            if (node != 0) {
                return node->m_uid;
            }
        }
    }
    return ~0ULL;
}

// FUNCTION: DRIVER 0x0049A2D0
float __cdecl CameraClipPreset_GetNearPlane(int32_t level) {
    const float kNearPlanes[16] = {
        0.02f,   0.0035f, 0.0026f, 0.014f,
        2.5f,    2.5f,    0.05f,   0.05f,
        25.0f,   0.05f,   0.05f,   0.05f,
        1.5f,    0.25f,   0.0035f, 0.0026f
    };
    return kNearPlanes[level];
}

// =========================================================================
// DIJoystick (5 functions: 0x00854120..0x00854B20)
// =========================================================================

// FUNCTION: DRIVER 0x00854120
float DIJoystick::GetAxisValue(int32_t axisIdx) const {
    if (axisIdx < 0) {
        return 0.0f;
    } else if (axisIdx <= 7) {
        return m_currAxes[axisIdx];
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00854140
bool DIJoystick::FindNewlyPressedButton(int32_t *outCode) const {
    for (uint32_t i = 0; i < 48; ++i) {
        if (m_currButtons[i] != 0 && m_prevButtons[i] == 0) {
            *outCode = static_cast<int32_t>(i + 0x1000);
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00854A70
float DIJoystick::GetButtonValue(uint32_t buttonCode) const {
    return (m_currButtons[buttonCode - 0x1000] != 0) ? 1.0f : 0.0f;
}

// FUNCTION: DRIVER 0x00854AB0
bool DIJoystick::FindMovedAxis(uint32_t *outAxis, uint8_t *outPositive) const {
    for (uint32_t i = 0; i < 8; ++i) {
        if (fabs(m_currAxes[i]) >= 0.5f && fabs(m_prevAxes[i]) < 0.5f) {
            *outAxis = i;
            *outPositive = (m_currAxes[i] < 0.0f) ? false : true;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00854B20
int32_t DIJoystick::HasAxisChanged(int32_t axisIdx) const {
    if (fabs(m_currAxes[axisIdx] - m_prevAxes[axisIdx]) > static_cast<float>(m_defaultDeadzone / 10000)) {
        return 1;
    }
    return 0;
}

// =========================================================================
// XInputPad (8 functions: 0x00855EF0..0x008563D0)
// =========================================================================

// FUNCTION: DRIVER 0x00855EF0
bool XInputPad::FindNewlyPressedButton(int32_t *outCode) const {
    for (int32_t i = 0; i < 19; ++i) {
        if (m_currButtons[i] != 0 && m_prevButtons[i] == 0) {
            *outCode = i + 0x4000;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00856020
float XInputPad::ApplyThumbstickDeadzone20(float rawAxis) const {
    if (rawAxis < -0.2f) {
        if (rawAxis > -0.8f) {
            return (rawAxis + 0.2f) / 0.6f;
        }
        return -1.0f;
    }
    if (rawAxis > 0.2f) {
        if (rawAxis < 0.8f) {
            return (rawAxis - 0.2f) / 0.6f;
        }
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00856090
float XInputPad::ApplyThumbstickDeadzone40(float rawAxis) const {
    if (rawAxis < -0.4f) {
        if (rawAxis > -0.8f) {
            return (rawAxis + 0.4f) / 0.4f;
        }
        return -1.0f;
    }
    if (rawAxis > 0.4f) {
        if (rawAxis < 0.8f) {
            return (rawAxis - 0.4f) / 0.4f;
        }
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008562B0
bool XInputPad::FindMovedAxis(int32_t *outAxis, uint8_t *outPositive) const {
    for (int32_t i = 0; i < 4; ++i) {
        if (fabs(m_thumbAxes[i]) >= 0.5f) {
            *outAxis = i + 0x0B;
            *outPositive = (m_thumbAxes[i] < 0.0f) ? false : true;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00856310
int32_t XInputPad::IsAxisMoved(int32_t axisCode) const {
    if (fabs(m_thumbAxes[axisCode - 0x0B]) >= 0.5f) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00856340
bool8_t XInputPad::IsButtonDown(int32_t buttonCode) const {
    int32_t idx;
    if (buttonCode == 0x8000) {
        idx = 17;
    } else if (buttonCode == 0x8001) {
        idx = 18;
    } else {
        idx = buttonCode - 0x4000;
    }
    return m_currButtons[idx];
}

// FUNCTION: DRIVER 0x00856380
bool XInputPad::WasButtonDown(int32_t buttonCode) const {
    int32_t idx;
    if (buttonCode == 0x8000) {
        idx = 17;
    } else if (buttonCode == 0x8001) {
        idx = 18;
    } else {
        idx = buttonCode - 0x4000;
    }
    return m_prevButtons[idx] ? true : false;
}

// FUNCTION: DRIVER 0x008563D0
float XInputPad::GetButtonValue(int32_t buttonCode) const {
    int32_t idx;
    if (buttonCode == 0x8000) {
        idx = 17;
    } else if (buttonCode == 0x8001) {
        idx = 18;
    } else {
        idx = buttonCode - 0x4000;
    }
    return m_buttonValues[idx];
}

// =========================================================================
// DIKeyboard (3 functions: 0x00856B00..0x00856B70)
// =========================================================================

// FUNCTION: DRIVER 0x00856B00
float DIKeyboard::GetKeyValue(uint8_t dikCode) const {
    if ((m_currKeys[dikCode] & 0x80) != 0) {
        return 1.0f;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00856B20
uint8_t *DIKeyboard::SetSyntheticKeyState(uint8_t dikCode, float value) {
    m_syntheticOverrideDirty = 1;
    if (value > 0.0f) {
        m_currKeys[dikCode] |= 0x80;
        return &m_currKeys[dikCode];
    }
    m_currKeys[dikCode] &= 0x7F;
    return &m_currKeys[dikCode];
}

// FUNCTION: DRIVER 0x00856B70
bool DIKeyboard::FindNewlyPressedKey(uint32_t *outDikCode) const {
    for (uint32_t i = 0; i < 256; ++i) {
        if (IsKeyDownInline(static_cast<uint8_t>(i)) && !WasKeyDownInline(static_cast<uint8_t>(i))) {
            *outDikCode = i;
            return true;
        }
    }
    return false;
}

// =========================================================================
// DIMouse (5 functions: 0x00857030..0x00857110)
// =========================================================================

// FUNCTION: DRIVER 0x00857030
uint8_t DIMouse::IsButtonDown(int32_t buttonCode) const {
    if (buttonCode >= 0x2000 && buttonCode <= 0x2007) {
        return static_cast<uint8_t>((m_currButtons[buttonCode - 0x2000] & 0x80) != 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00857060
uint8_t DIMouse::WasButtonDown(int32_t buttonCode) const {
    if (buttonCode >= 0x2000 && buttonCode <= 0x2007) {
        return static_cast<uint8_t>((m_prevButtons[buttonCode - 0x2000] & 0x80) != 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00857090
float DIMouse::GetButtonValue(int32_t buttonCode) const {
    if (buttonCode >= 0x2000 && buttonCode <= 0x2007) {
        return ((m_currButtons[buttonCode - 0x2000] & 0x80) != 0) ? 1.0f : 0.0f;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008570E0
float DIMouse::GetAxisValue(int32_t axisCode) const {
    switch (axisCode) {
    case 8:
        return static_cast<float>(m_currDeltaXYZ[0]);
    case 9:
        return static_cast<float>(m_currDeltaXYZ[1]);
    case 10:
        return static_cast<float>(m_currDeltaXYZ[2]);
    default:
        return 0.0f;
    }
}

// FUNCTION: DRIVER 0x00857110
bool DIMouse::FindNewlyPressedButton(uint32_t *outCode) const {
    for (uint32_t code = 0x2000; code <= 0x2007; ++code) {
        if ((m_currButtons[code - 0x2000] & 0x80) != 0 &&
            (m_prevButtons[code - 0x2000] & 0x80) == 0) {
            *outCode = code;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00854550
uint16_t DIJoystick::GetVendorId() const { return m_vendorId; }

// FUNCTION: DRIVER 0x00854560
uint16_t DIJoystick::GetProductId() const { return m_productId; }

// FUNCTION: DRIVER 0x008509E0
uint16_t InputManager::GetDeviceVendorId(int32_t deviceIndex) {
    if (m_deviceSlots[static_cast<uint16_t>(deviceIndex)].type == 1)
        return m_diJoysticks[m_deviceSlots[static_cast<uint16_t>(deviceIndex)].index].GetVendorId();
    return 0;
}

// FUNCTION: DRIVER 0x00850A20
uint16_t InputManager::GetDeviceProductId(int32_t deviceIndex) {
    if (m_deviceSlots[static_cast<uint16_t>(deviceIndex)].type == 1)
        return m_diJoysticks[m_deviceSlots[static_cast<uint16_t>(deviceIndex)].index].GetProductId();
    return 0;
}

// FUNCTION: DRIVER 0x00856AD0
uint8_t DIKeyboard::IsKeyDown(uint8_t key) const {
    uint8_t value = m_currKeys[key];
    value >>= 7;
    return value;
}

// FUNCTION: DRIVER 0x00856AE0
uint8_t DIKeyboard::WasKeyDown(uint8_t key) const {
    uint8_t value = m_prevKeys[key];
    value >>= 7;
    return value;
}

// FUNCTION: DRIVER 0x00854A30
bool8_t DIJoystick::IsButtonDown(uint32_t code) const {
    return m_currButtons[code - 4096] != 0;
}

// FUNCTION: DRIVER 0x00854A50
bool8_t DIJoystick::WasButtonDown(uint32_t code) const {
    return m_prevButtons[code - 4096] != 0;
}

// FUNCTION: DRIVER 0x00856410
float XInputPad::GetAxisValue(int32_t axis) const {
    return m_thumbAxes[axis - 11];
}

// FUNCTION: DRIVER 0x00856DE0
DIMouse::DIMouse() {
    m_diDevice = 0;
    m_isConnected = 0;
}

// FUNCTION: DRIVER 0x00851320
void InputManager::SetSyntheticKeyState(int32_t, uint32_t code, float value) {
    if ((code & 0xF000) == 0)
        m_keyboard.SetSyntheticKeyState(static_cast<uint8_t>(code), value);
}

// FUNCTION: DRIVER 0x00856910
void DIKeyboard::Unacquire() {
    if (m_diDevice)
        m_diDevice->lpVtbl->Unacquire(m_diDevice);
}

// FUNCTION: DRIVER 0x00856930
void DIKeyboard::Acquire() {
    if (m_diDevice)
        m_diDevice->lpVtbl->Acquire(m_diDevice);
}

// FUNCTION: DRIVER 0x00856E20
void DIMouse::Unacquire() {
    if (m_diDevice)
        m_diDevice->lpVtbl->Unacquire(m_diDevice);
}

// FUNCTION: DRIVER 0x00856E40
void DIMouse::Acquire() {
    if (m_diDevice)
        m_diDevice->lpVtbl->Acquire(m_diDevice);
}

// FUNCTION: DRIVER 0x00854100
void DIJoystick::Unacquire() {
    m_diDevice->lpVtbl->Unacquire(m_diDevice);
}

// FUNCTION: DRIVER 0x00854110
void DIJoystick::Acquire() {
    m_diDevice->lpVtbl->Acquire(m_diDevice);
}

// FUNCTION: DRIVER 0x008508E0 SIZE 84
void InputManager::UnacquireAllDevices(int32_t) {
    m_keyboard.Unacquire();
    m_mouse.Unacquire();
    for (uint16_t i = 0; i < m_diCount; ++i)
        m_diJoysticks[i].Unacquire();
}

// FUNCTION: DRIVER 0x00850940 SIZE 84
void InputManager::AcquireAllDevices(int32_t) {
    m_keyboard.Acquire();
    m_mouse.Acquire();
    for (uint16_t i = 0; i < m_diCount; ++i)
        m_diJoysticks[i].Acquire();
}

// FUNCTION: DRIVER 0x00867A80 SIZE 0x4
uint32_t PlatformConfigBase::GetTerritoryId() const {
    return territory_id;
}

// FUNCTION: DRIVER 0x00867BA0 SIZE 0x4
int32_t PlatformConfigBase::GetDefaultTextLanguage() const {
    return default_text_language;
}

// FUNCTION: DRIVER 0x00867BB0 SIZE 0x4
int32_t PlatformConfigBase::GetDefaultAudioLanguage() const {
    return default_audio_language;
}

// FUNCTION: DRIVER 0x00867BC0 SIZE 0x4
int32_t PlatformConfigBase::GetDefaultSubtitleLanguage() const {
    return default_subtitle_language;
}

// FUNCTION: DRIVER 0x00867C10 SIZE 0x7
uint8_t PlatformConfigBase::GetFlag2F1() const {
    return flag_2f1;
}

// FUNCTION: DRIVER 0x00867C20 SIZE 0x4
uint32_t PlatformConfigBase::GetField0C() const {
    return field_0c;
}

// FUNCTION: DRIVER 0x00867C30 SIZE 0x4
uint32_t PlatformConfigBase::GetDisplayAspectMode() const {
    return display_aspect_mode;
}

// FUNCTION: DRIVER 0x00867C50 SIZE 0x4
float PlatformConfigBase::GetFontScale() const {
    return font_scale;
}

// FUNCTION: DRIVER 0x00868640 SIZE 0x7
uint8_t PlatformConfigBase::GetFlag2F3() const {
    return flag_2f3;
}

// FUNCTION: DRIVER 0x00868650 SIZE 0x7
uint8_t PlatformConfigBase::GetFlag2F4() const {
    return flag_2f4;
}

// FUNCTION: DRIVER 0x00868660 SIZE 0x4
int32_t PlatformConfigBase::GetSubtitleLanguage() const {
    return active_subtitle_language;
}

// FUNCTION: DRIVER 0x00867C00 SIZE 0xD
void PlatformConfigBase::SetFlag2F1(uint8_t value) {
    flag_2f1 = value;
}

// FUNCTION: DRIVER 0x00850F20
void ForceFeedbackMgr::AddCollisionDamage(float damage) {
    m_collisionDamageAccum += damage;
}

// FUNCTION: DRIVER 0x008540D0
void DIJoystick::Release() {
    if (m_diDevice != 0) {
        m_diDevice->lpVtbl->Unacquire(m_diDevice);
        m_diDevice->lpVtbl->Release(m_diDevice);
        m_diDevice = 0;
    }
    m_isConnected = 0;
}

// FUNCTION: DRIVER 0x008568E0
void DIKeyboard::Release() {
    if (m_diDevice != 0) {
        m_diDevice->lpVtbl->Unacquire(m_diDevice);
        m_diDevice->lpVtbl->Release(m_diDevice);
        m_diDevice = 0;
    }
    m_isConnected = 0;
}

// FUNCTION: DRIVER 0x00856DF0
void DIMouse::Release() {
    if (m_diDevice != 0) {
        m_diDevice->lpVtbl->Unacquire(m_diDevice);
        m_diDevice->lpVtbl->Release(m_diDevice);
        m_diDevice = 0;
    }
    m_isConnected = 0;
}
