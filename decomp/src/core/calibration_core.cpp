#include "core/InputManager.h"
#include "profile/ProfileBlob.h"
#include "vehicle/VehicleCollisionConfig.h"
#include <math.h>

// FUNCTION: DRIVER 0x00503B50
int32_t ProfileBlob::ValidateSentinels() const {
    return (m_sentinel0 == kProfileSentinelMagic &&
            m_sentinel1 == kProfileSentinelMagic &&
            m_sentinel2 == kProfileSentinelMagic &&
            m_sentinel3 == kProfileSentinelMagic &&
            m_sentinel4 == kProfileSentinelMagic &&
            m_sentinel5 == kProfileSentinelMagic &&
            m_sentinel6 == kProfileSentinelMagic &&
            m_sentinel7 == kProfileSentinelMagic &&
            m_sentinel8 == kProfileSentinelMagic &&
            m_sentinel9 == kProfileSentinelMagic) ? 1 : 0;
}

// FUNCTION: DRIVER 0x0089E9B0
float VehicleCollisionConfigMgr::ComputePrimaryDamage(float speedMps) const {
    if (speedMps < m_minSpeedMps) {
        return 0.0f;
    }
    float scaled = speedMps * 0.0745680f;
    if (scaled > m_kneeScaled) {
        scaled = (scaled / m_kneeScaled) * scaled;
    }
    return m_damageScale * scaled;
}

// FUNCTION: DRIVER 0x0089EA40
float VehicleCollisionConfigMgr::InvertPrimaryDamageToDeltaV(float damage) const {
    float norm = damage / m_damageScale;
    if (norm > m_kneeScaled) {
        return sqrtf(m_kneeScaled * norm) * 13.410578f;
    }
    return norm * 13.410578f;
}

// FUNCTION: DRIVER 0x006D3FE0
bool __cdecl MmDk_TypeId_IsDerivedFrom(uint32_t derivedTypeId, uint32_t baseTypeId) {
    return (((derivedTypeId & (0xFFFFFFFFu >> ((7u - (baseTypeId >> 28)) * 4u))) ^ baseTypeId) & 0x0FFFFFFFu) == 0;
}

// FUNCTION: DRIVER 0x008505F0
bool InputManager::FindNewlyPressedXInputButton(int32_t, int32_t *outCode) {
    *outCode = 0x8000;
    for (int32_t i = 0; i < 4; ++i) {
        if (m_deviceSlots[i].type == 2 &&
            m_xinputPads[m_deviceSlots[i].index].FindNewlyPressedButton(outCode))
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00850650
bool InputManager::FindNewlyPressedDIButton(int32_t, int32_t *outCode) {
    *outCode = 0x8000;
    for (int32_t i = 0; i < 4; ++i) {
        if (m_deviceSlots[i].type == 1 &&
            m_diJoysticks[m_deviceSlots[i].index].FindNewlyPressedButton(outCode))
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0089F1A0
VehicleCollisionConfigMgr::~VehicleCollisionConfigMgr() {
    m_freeEventList.Clear();
    m_activeEventQueue.Clear();
}

// FUNCTION: DRIVER 0x008505B0
bool InputManager::FindNewlyPressedKeyboardKey(int32_t, uint32_t *outCode) {
    *outCode = 0x8000;
    return m_keyboard.FindNewlyPressedKey(outCode);
}

// FUNCTION: DRIVER 0x008505D0
bool InputManager::FindNewlyPressedMouseButton(int32_t, uint32_t *outCode) {
    *outCode = 0x8000;
    return m_mouse.FindNewlyPressedButton(outCode);
}

// FUNCTION: DRIVER 0x00850770
bool InputManager::HasXInputAxisMoved(int32_t, int32_t axis) {
    for (int32_t i = 0; i < 4; ++i) {
        if (m_deviceSlots[i].type == 2 &&
            static_cast<uint8_t>(m_xinputPads[m_deviceSlots[i].index].IsAxisMoved(axis)))
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008507C0
bool InputManager::HasDIAxisMoved(int32_t, int32_t axis) {
    for (int32_t i = 0; i < 4; ++i) {
        if (m_deviceSlots[i].type == 1 &&
            static_cast<uint8_t>(m_diJoysticks[m_deviceSlots[i].index].HasAxisChanged(axis)))
            return true;
    }
    return false;
}
