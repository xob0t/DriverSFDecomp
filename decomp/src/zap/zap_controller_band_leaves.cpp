#include "zap/ZapControllerBandLeaves.h"

// FUNCTION: DRIVER 0x007ADC30
void ZapController::RemoveChallengeVehicle(int32_t localId, GameVehicleHandle vehicle) {
    m_players[localId].RemoveChallengeVehicle(vehicle);
}

// FUNCTION: DRIVER 0x007ADC70
void ZapController::AddLockedVehicle(int32_t localId, GameVehicleHandle vehicle) {
    m_players[localId].AddLockedVehicle(vehicle);
}

// FUNCTION: DRIVER 0x007ADC90
void ZapController::RemoveLockedVehicle(int32_t localId, GameVehicleHandle vehicle) {
    m_players[localId].RemoveLockedVehicle(vehicle);
}

// FUNCTION: DRIVER 0x007ADD70
ZapLevelSettings *ZapController::GetLevelSettings(int32_t localId, ZapLevel level) {
    return m_players[localId].GetLevelSettings(level);
}

// FUNCTION: DRIVER 0x007ADFE0
void ZapController::ExitZapCBForPlayer(int32_t localId, GameVehicleHandle vehicle, bool skipFlag) {
    m_players[localId].ExitZapCB(vehicle, skipFlag);
}

// FUNCTION: DRIVER 0x007AE000
void ZapController::SetZapActionTrackVehicle(int32_t localId, GameVehicleHandle vehicle, bool stopOnInput) {
    m_players[localId].SetZapActionTrackVehicle(vehicle, stopOnInput);
}

// FUNCTION: DRIVER 0x007AE020
void ZapController::SetZapActionTeleport(int32_t localId, const Vec4f &pos, float speed, float time) {
    m_players[localId].SetZapActionTeleport(pos, speed, time);
}

// FUNCTION: DRIVER 0x007AE0F0
void ZapController::ZapCameraSetTargetPosForPlayer(int32_t localId, const Vec4f &pos) {
    m_players[localId].ZapCameraSetTargetPos(pos);
}

// FUNCTION: DRIVER 0x007AE150
void ZapController::SetZapCameraVelocities(int32_t localId, ZapLevel level, float velocity) {
    m_players[localId].m_settings.m_levels[level.value].m_panSpeed = velocity;
    m_players[localId].m_settings.m_levels[level.value].m_fovOrSpool30 = velocity;
}

// FUNCTION: DRIVER 0x007AE1C0
void ZapController::SetLevelRotationSpeed(int32_t localId, int32_t level, float rotationSpeed) {
    m_players[localId].m_settings.m_levels[level].m_zoomRate34 = rotationSpeed;
}

// FUNCTION: DRIVER 0x007AE1F0
void ZapController::SetLevelOrientationSpeed(int32_t localId, int32_t level, float orientationSpeed) {
    m_players[localId].m_settings.m_levels[level].m_zoomRate38 = orientationSpeed;
}

// FUNCTION: DRIVER 0x007AE220
void ZapController::SetMomentumFromVehicle(int32_t localId, int32_t unusedLevel, float momentum) {
    (void)unusedLevel;
    m_players[localId].m_settings.m_param310 = momentum;
}

// FUNCTION: DRIVER 0x007AE240
void ZapController::SetMomentumToVehicle(int32_t localId, int32_t unusedLevel, float momentum) {
    (void)unusedLevel;
    m_players[localId].m_settings.m_param314 = momentum;
}

// FUNCTION: DRIVER 0x007AE260
void ZapController::SetLevelTargetCollision(int32_t localId, int32_t level, bool enabled) {
    m_players[localId].m_settings.m_levels[level].m_flag50 = enabled;
}

// FUNCTION: DRIVER 0x007AE290
void ZapController::SetZapCamera(int32_t localId, ZapCamera *camera) {
    m_players[localId].SetZapCamera(camera);
}

// FUNCTION: DRIVER 0x007AE2B0
void ZapController::SetCameraCollision(int32_t localId, ZapLevel level, bool enabled) {
    m_players[localId].SetLevelCameraCollision(level, enabled);
}

// FUNCTION: DRIVER 0x007AE2E0
void ZapController::SetLevelCanReorient(int32_t localId, int32_t level, bool enabled) {
    m_players[localId].m_settings.m_levels[level].m_canAdjustZoom4E = enabled;
}

// FUNCTION: DRIVER 0x007AE310
void ZapController::SetLevelDistanceFromTarget(int32_t localId, int32_t level, float distance) {
    m_players[localId].m_settings.m_levels[level].m_targetHeight = distance;
}

// FUNCTION: DRIVER 0x007AE340
void ZapController::SetLevelCanZapUp(int32_t localId, int32_t level, bool enabled) {
    m_players[localId].m_settings.m_levels[level].m_canZoomOut = enabled;
}

// FUNCTION: DRIVER 0x007AE3B0
void ZapController::SetLevelRollMultiplier(int32_t localId, int32_t level, float rollMult) {
    m_players[localId].m_settings.m_levels[level].m_camParam08 = rollMult;
}

// FUNCTION: DRIVER 0x007AE3E0
void ZapController::SetZapInTime(int32_t localId, float durationSec) {
    m_players[localId].m_settings.m_param364 = durationSec;
}

// FUNCTION: DRIVER 0x007AE400
void ZapController::SetZapOutTime(int32_t localId, float durationSec) {
    m_players[localId].m_settings.m_leaveLevel0Param = durationSec;
}

// FUNCTION: DRIVER 0x007AE420
void ZapController::SetZapTransitionMaxSpeed(int32_t localId, float maxSpeed) {
    m_players[localId].m_settings.m_angleRateClamp = maxSpeed;
}

// FUNCTION: DRIVER 0x007AE440
Vec4f ZapController::GetApproachVelocity(int32_t localId) const {
    return m_players[localId].m_cameraTargetController.m_approachVelocity;
}

// FUNCTION: DRIVER 0x007AE480
bool ZapController::IsInputEnabled(int32_t localId) const {
    return m_players[localId].IsInputEnabled();
}
