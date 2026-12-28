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
