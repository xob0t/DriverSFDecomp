#include "vehicle/GameVehicleLeaves.h"


// ===========================================================================
// GameVehicle pure leaves (10 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x008CD220
void GameVehicle::SetRoleOverride(uint32_t role) {
    m_roleOverride = role;
}

// FUNCTION: DRIVER 0x008CD230
bool GameVehicle::IsActive() const {
    return m_isActive;
}

// FUNCTION: DRIVER 0x008CD240
void GameVehicle::SetZapAttackGlowEnabled(bool enabled) {
    m_zapAttackGlowEnabled = enabled;
}

// FUNCTION: DRIVER 0x008CD4E0
PtrHandle<TowingLink> GameVehicle::GetTowingLink() {
    return PtrHandle<TowingLink>(m_towingLink);
}

// FUNCTION: DRIVER 0x008CD530
bool8_t GameVehicle::GetHideFlagBit3() const {
    return static_cast<bool8_t>((m_hideReasonMask >> 3) & 1);
}

// FUNCTION: DRIVER 0x008CD5A0
int32_t GameVehicle::GetRaceId() const {
    return m_raceId;
}

// FUNCTION: DRIVER 0x008CDF70
void GameVehicle::ClearTrailerSyncFlags(uint8_t mask) {
    if (m_towingLink != 0) {
        m_towingLink->m_trailer->m_simModeLockMask &= static_cast<uint8_t>(~mask);
        m_towingLink->m_tractor->m_simModeLockMask &= static_cast<uint8_t>(~mask);
    } else {
        m_simModeLockMask &= static_cast<uint8_t>(~mask);
    }
}

// FUNCTION: DRIVER 0x008CE490
PtrHandleArg<SpatialRoadProxy> GameVehicle::GetSpatialRoadProxy() const {
    return PtrHandleArg<SpatialRoadProxy>(m_spatialRoadProxy);
}

// FUNCTION: DRIVER 0x008CEEC0
VehicleHandle GameVehicle::GetChildVehicle() const {
    if (m_towingLink != 0 && m_towingLink->m_tractor == this) {
        return VehicleHandle(m_towingLink->m_trailer);
    }
    return VehicleHandle(0);
}

// FUNCTION: DRIVER 0x008CEEF0
PtrHandleArg<GameVehicle> GameVehicle::GetParentVehicle() const {
    if (m_towingLink != 0 && m_towingLink->m_trailer == this) {
        return PtrHandleArg<GameVehicle>(m_towingLink->m_tractor);
    }
    return PtrHandleArg<GameVehicle>(0);
}

// FUNCTION: DRIVER 0x008CD590
void GameVehicle::SetRaceId(int32_t raceId) {
    m_raceId = raceId;
}
