#include "replay/ReplayUiPlayerLeaves.h"

// Linker aliases for FilmDirectorUI.h ShowWideDialog2/3 caller declarations:
#pragma comment(linker, "/alternatename:?ShowWideDialog3@ErrorMessageManager@@QAEIIPAVCallbackTrackerList@@PAX1PBD22@Z=?OpenSimpleAscii@ErrorMessageManager@@QAEIHPAX0P6AX00HPAVSystemMessageDialog@@@ZPBD33@Z")
#pragma comment(linker, "/alternatename:?ShowWideDialog2@ErrorMessageManager@@QAEIIPAVCallbackTrackerList@@PAX1PBD2I@Z=?OpenConnectingAscii@ErrorMessageManager@@QAEIHPAX0P6AX00HPAVSystemMessageDialog@@@ZPBD3I@Z")


static __forceinline void WidenAsciiToWide(uint16_t *dst, uint32_t maxChars, const char *src) {
    if (src == 0) {
        *dst = 0;
    } else {
        while (*src != '\0' && --maxChars != 0) {
            *dst = static_cast<uint16_t>(static_cast<int16_t>(*src));
            ++src;
            ++dst;
        }
        *dst = 0;
    }
}

// FUNCTION: DRIVER 0x00744E80 SIZE 0x134
uint32_t ErrorMessageManager::OpenSimpleAscii(
    int32_t priority,
    void *trackerList,
    void *cbTarget,
    SystemDialogCallbackFn cbFn,
    const char *title,
    const char *body,
    const char *confirmBtn) {
    CallbackHandle cb(cbTarget, reinterpret_cast<void *>(cbFn), static_cast<CallbackTrackerList *>(trackerList));
    uint16_t confirmBtnW[128];
    uint16_t titleW[256];
    uint16_t bodyW[1024];
    WidenAsciiToWide(titleW, 256, title);
    WidenAsciiToWide(bodyW, 1024, body);
    WidenAsciiToWide(confirmBtnW, 128, confirmBtn);
    return OpenSimple(static_cast<uint32_t>(priority), cb, titleW, bodyW, confirmBtnW);
}

// FUNCTION: DRIVER 0x00744FC0
uint32_t ErrorMessageManager::OpenConnectingAscii(
    int32_t priority,
    void *trackerList,
    void *cbTarget,
    SystemDialogCallbackFn cbFn,
    const char *title,
    const char *body,
    uint32_t allowCancel) {
    CallbackHandle cb(cbTarget, reinterpret_cast<void *>(cbFn), static_cast<CallbackTrackerList *>(trackerList));
    uint16_t titleW[256];
    uint16_t bodyW[1024];
    WidenAsciiToWide(titleW, 256, title);
    WidenAsciiToWide(bodyW, 1024, body);
    return OpenConnecting(static_cast<uint32_t>(priority), cb, titleW, bodyW, static_cast<bool8_t>(allowCancel));
}

// FUNCTION: DRIVER 0x007459D0
void ReplayPlayerTracker::ActivateSlot(uint8_t slotIndex) {
    ReplayPlayerSlot &slot = m_slots[slotIndex];
    slot.m_isActive = 1;
    slot.m_vehicleId = 0xFFFFFFFFu;
    slot.m_playerName[0] = '\0';
}

// FUNCTION: DRIVER 0x007459F0
void ReplayPlayerTracker::DeactivateSlot(uint8_t slotIndex) {
    m_slots[slotIndex].m_isActive = 0;
}

// FUNCTION: DRIVER 0x00745A70 SIZE 0x23
void ReplayPlayerTracker::ClearAll() {
    for (int32_t i = 0; i < 8; ++i) {
        m_slots[i].m_isActive = 0;
        m_slots[i].m_vehicleId = 0xFFFFFFFFu;
        m_slots[i].m_playerName[0] = '\0';
    }
}

// FUNCTION: DRIVER 0x00745B50 SIZE 0x28
ReplayPlayerTracker::ReplayPlayerTracker() {
    for (int32_t i = 0; i < 8; ++i) {
        m_slots[i].m_isActive = 0;
        m_slots[i].m_vehicleId = 0xFFFFFFFFu;
        m_slots[i].m_playerName[0] = '\0';
    }
}

static __forceinline Vec4f MakeColorVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x00745B80
void ReplayPlayerTracker::DeserializeSnapshot(const ReplayPlayerSlot *inSlots) {
    const ReplayPlayerSlot *in = inSlots;
    for (int32_t i = 0, wordOff = 0; i < 8; wordOff += 16, ++in, ++i) {
        m_slots[i].m_vehicleId = (&inSlots->m_vehicleId)[wordOff];
        const Vec4f &c = in->m_color;
        m_slots[i].m_color = MakeColorVec4(c.x, c.y, c.z, c.w);
        m_slots[i].m_isActive = (in->m_isActive != 0);
        Str_CopySafe(m_slots[i].m_playerName, sizeof(m_slots[i].m_playerName), in->m_playerName);
    }
}
