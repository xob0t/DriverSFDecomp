#define _HAS_EXCEPTIONS 0
#include "vehicle/VehicleContainersLeaves.h"
#include "vehicle/CharacterOccupantModelMgr.h"
#include "vehicle/VehicleControlAndCallbacks.h"
#include "vehicle/VehicleRenderDamageComponent.h"

// FUNCTION: DRIVER 0x008CD160
void OccupantModelIdSet::Add(int16_t modelId) {
    for (int32_t i = 0; i < static_cast<int32_t>(m_numEntries); ++i) {
        if (modelId == m_modelIds[i]) {
            return;
        }
    }
    if (m_numEntries < 100) {
        m_modelIds[m_numEntries] = modelId;
        ++m_numEntries;
    }
}

// FUNCTION: DRIVER 0x008E60B0 SIZE 0x35
bool VehicleRenderDamageComponent::HasSignificantDamage() const {
    if (m_detachedPartMask != 0) {
        return true;
    }
    for (uint32_t i = 0; i < 4; ++i) {
        if (m_zoneDamage[i] > 0.15f) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x008E65B0
bool VehicleLightSlot::Break() {
    bool wasIntact = (flags & 1) == 0;
    flags |= 0x201;
    current_intensity = 0.0f;
    return wasIntact;
}

extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);

// FUNCTION: DRIVER 0x008E4940
void __cdecl VehicleControlProxyPool_Create() {
    ObjectPool_Create(0x4A, 700);
}
