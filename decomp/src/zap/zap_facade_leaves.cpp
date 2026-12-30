#include "zap/ZapFacadeLeaves.h"

// FUNCTION: DRIVER 0x007AD420
void ZapEventDispatcher::OnTargetSelected() {
    m_owner->m_highlightParam = 1.0f;
}

// FUNCTION: DRIVER 0x007AD680
bool ZapVehiclePreviewInfo::IsVehicleValid() const {
    if (m_vehicle != 0 && m_vehicle->IsActive()) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x007AD8B0
bool8_t ZapController::IsShiftVisualEffectActive(int32_t localId) const {
    return static_cast<bool8_t>(m_players[localId].IsShiftVisualEffectActive());
}

// FUNCTION: DRIVER 0x007AD980
void ZapController::EnterZapLevelForPlayer(int32_t localId, ZapLevel targetLevel) {
    m_players[localId].EnterZapLevel(targetLevel);
}

// FUNCTION: DRIVER 0x007AD9A0
void ZapController::ForceZapLevelsExact(int32_t localId, ZapLevel currentLevel, ZapLevel requestedLevel, float progress, float cameraLevel) {
    m_players[localId].ForceLevelsExact(currentLevel, requestedLevel, progress, cameraLevel);
}

// FUNCTION: DRIVER 0x007ADA00
void ZapController::SetTargetedGameVehicle(int32_t localId, GameVehicleHandle vehicle) {
    m_players[localId].SetTargetedVehicle(vehicle);
}

// FUNCTION: DRIVER 0x007ADB60
void ZapController::SetZapSelectionColourForPlayer(int32_t localId, const Vec4f &primaryRgba, const Vec4f &secondaryRgba) {
    m_players[localId].SetZapSelectionColour(primaryRgba, secondaryRgba);
}

// FUNCTION: DRIVER 0x007ADBA0
bool ZapController::IsTargetedVehicleZappable(int32_t localId) {
    return m_players[localId].IsVehicleZappable(m_players[localId].GetTargetedVehicle());
}

// FUNCTION: DRIVER 0x007ADBD0
bool ZapController::IsVehicleZappable(int32_t localId, const GameVehicleHandle &vehicle) {
    return m_players[localId].IsVehicleZappable(vehicle);
}

// FUNCTION: DRIVER 0x007ADC10
void ZapController::AddChallengeVehicle(int32_t localId, GameVehicleHandle vehicle) {
    m_players[localId].AddChallengeVehicle(vehicle);
}
