#include "zap/PlayerZapController.h"
#include <string.h>

// FUNCTION: DRIVER 0x007CBCE0
void PlayerZapController::SetTargetedVehicle(GameVehicleHandle vehicle) {
    m_targetSelector.SetTarget(vehicle.ptr, false);
}

// FUNCTION: DRIVER 0x007CBD00
GameVehicleHandle PlayerZapController::GetTargetedVehicle() const {
    return m_targetSelector.GetTarget();
}

// FUNCTION: DRIVER 0x007CBD40
void PlayerZapController::SetZapSelectionColour(const Vec4f &primaryRgba, const Vec4f &secondaryRgba) {
    m_visualController.m_primarySelectionColour = primaryRgba;
    m_visualController.m_secondarySelectionColour = secondaryRgba;
}

// FUNCTION: DRIVER 0x007CBE00
bool PlayerZapController::IsVehicleZappable(GameVehicleHandle vehicle) {
    return m_targetSelector.IsVehicleZappable(vehicle);
}

// FUNCTION: DRIVER 0x007CBE60
bool PlayerZapController::AddChallengeVehicle(GameVehicleHandle vehicle) {
    return m_vehicleLists.AddChallengeVehicle(vehicle.ptr);
}

// FUNCTION: DRIVER 0x007CBE80
bool PlayerZapController::RemoveChallengeVehicle(GameVehicleHandle vehicle) {
    return m_vehicleLists.RemoveChallengeVehicle(vehicle.ptr);
}

// FUNCTION: DRIVER 0x007CBEC0
bool PlayerZapController::AddLockedVehicle(GameVehicleHandle vehicle) {
    return m_vehicleLists.AddLockedVehicle(vehicle.ptr);
}

// FUNCTION: DRIVER 0x007CBEE0
bool PlayerZapController::RemoveLockedVehicle(GameVehicleHandle vehicle) {
    return m_vehicleLists.RemoveLockedVehicle(vehicle.ptr, false);
}

// FUNCTION: DRIVER 0x007CBF00
bool PlayerZapController::IsLockedVehicle(GameVehicleHandle vehicle) const {
    return m_vehicleLists.IsLockedVehicle(vehicle.ptr);
}

// FUNCTION: DRIVER 0x007CBF60
bool PlayerZapController::IsUnlockedVehicle(GameVehicleHandle vehicle) const {
    return m_vehicleLists.IsUnlockedVehicle(vehicle.ptr);
}

// FUNCTION: DRIVER 0x007CBF80
bool8_t PlayerZapController::GetAllVehiclesLocked() const {
    return m_vehicleLists.GetAllVehiclesLocked();
}

// FUNCTION: DRIVER 0x007CC180
void PlayerZapController::InjectAutoPilotInput(float panY, float panX, bool8_t actionPressed) {
    m_inputController.InjectOverrideInput(panY, panX, actionPressed);
}

// FUNCTION: DRIVER 0x007CC1D0
void PlayerZapController::ExitZapCB(GameVehicleHandle vehicle, bool skipFlag) {
    m_callbackMgr.OnExitZapCB(vehicle, skipFlag);
}

// FUNCTION: DRIVER 0x007CC1F0
void PlayerZapController::SetZapActionTeleport(const Vec4f &pos, float speed, float time) {
    (void)speed;
    (void)time;
    m_cameraTargetController.SetTargetPos(pos);
}

// FUNCTION: DRIVER 0x007CC220
bool PlayerZapController::IsInZapOrTransitioning() const {
    return m_zapState.GetCurrentLevel() != ZapLevel_Zero || m_zapState.GetRequestedLevel() != ZapLevel_Zero;
}

// FUNCTION: DRIVER 0x007CC270
Vec4f PlayerZapController::GetZapCameraTargetPos() const {
    return m_cameraTargetController.GetTargetPos();
}

// FUNCTION: DRIVER 0x007CC2F0
ZapLevelSettings *PlayerZapController::GetLevelSettings(ZapLevel level) {
    return &m_settings.m_levels[level.value];
}

// FUNCTION: DRIVER 0x007CC390
void PlayerZapController::ClearVisualFlashEffect() {
    m_visualController.ClearHighlightedVehicleFlash();
}

// FUNCTION: DRIVER 0x007CC3C0
bool PlayerZapController::IsZapSpawnActive() const {
    // The validator returns exactly 0 or 1 in EAX. VC9 uses the same byte in AL for bool.
    const int32_t active = m_spawnController.IsZapSpawnActive();
    bool result;
    memcpy(&result, &active, sizeof(result));
    return result;
}

// FUNCTION: DRIVER 0x007CC3D0
bool PlayerZapController::IsInputEnabled() const {
    return m_inputController.m_enabled;
}

// FUNCTION: DRIVER 0x007CC3E0
void PlayerZapController::CreateShiftVisualEffect() {
    m_visualController.CreateShiftRenderEffect();
}

// FUNCTION: DRIVER 0x007CC3F0
int32_t PlayerZapController::IsShiftVisualEffectActive() const {
    return m_visualController.IsShiftRenderEffectActive();
}

// FUNCTION: DRIVER 0x007CC410
void PlayerZapController::DestroyShiftVisualEffect() {
    m_visualController.DestroyShiftRenderEffect();
}

// FUNCTION: DRIVER 0x007CC420
ZapCutsceneStateSnapshot::ZapCutsceneStateSnapshot()
    : m_componentEnabled00(false),
      m_componentEnabled01(false),
      m_componentEnabled02(false),
      m_componentEnabled03(false),
      m_componentEnabled04(false),
      m_componentEnabled05(false),
      m_componentEnabled06(false),
      m_componentEnabled07(false),
      m_componentEnabled08(false),
      m_componentEnabled09(false),
      m_componentEnabled10(false),
      m_componentEnabled11(false),
      m_componentEnabled12(false),
      m_componentEnabled13(false),
      m_componentEnabled14(false),
      m_timeControlDisabled(false),
      m_selectionSuppressed(false),
      m_savedCurrentLevel(0),
      m_savedRequestedLevel(0) {
}

// FUNCTION: DRIVER 0x007CC730
void PlayerZapController::EnableOnlineControllers(bool enable) {
    m_attackController.SetEnabled(enable);
    m_spawnController.SetEnabled(enable);
}

// FUNCTION: DRIVER 0x007CCAC0
void PlayerZapController::SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool stopOnInput) {
    m_cameraTargetController.SetZapActionTrackVehicle(vehicle, stopOnInput);
}

// FUNCTION: DRIVER 0x007CCC10
void PlayerZapController::ZapCameraSetTargetPos(const Vec4f &pos) {
    m_cameraTargetController.SetTargetPos(pos);
    SyncCameraAndGroundHeight();
}

// FUNCTION: DRIVER 0x007CCC50
void PlayerZapController::SetLevelCameraCollision(ZapLevel level, bool enable) {
    m_settings.m_levels[level.value].m_cameraCollisionEnabled = enable;
    if (level == m_zapState.GetCurrentLevel()) {
        m_zapCamera->m_cameraCollisionEnabled = enable;
    }
}

// FUNCTION: DRIVER 0x007CCC90
void PlayerZapController::SetZapCamera(ZapCamera *camera) {
    m_zapCamera = camera;
    m_visualController.SyncClipPlanesWithCamera(WeakHandle<ZapCamera>(camera));
    if (m_zapCamera != 0) {
        m_zapCamera->m_localId = m_localId;
    }
}

// FUNCTION: DRIVER 0x007CD400
PlayerZapController *PlayerZapController::ScalarDeletingDtor(uint8_t flags) {
    this->PlayerZapController::~PlayerZapController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007CC080 SIZE 0x7
float PlayerZapController::GetZapSelectionRadiusMajor() const {
    return m_visualController.m_selectionRadiusMajor;
}

// FUNCTION: DRIVER 0x007CC090 SIZE 0x11
void PlayerZapController::SetZapSelectionRadiusMajor(float value) {
    m_visualController.m_selectionRadiusMajor = value;
}

// FUNCTION: DRIVER 0x007CC0B0 SIZE 0x7
float PlayerZapController::GetZapSelectionRadiusMinor() const {
    return m_visualController.m_selectionRadiusMinor;
}

// FUNCTION: DRIVER 0x007CC0C0 SIZE 0x11
void PlayerZapController::SetZapSelectionRadiusMinor(float value) {
    m_visualController.m_selectionRadiusMinor = value;
}

// FUNCTION: DRIVER 0x007CC0E0 SIZE 0x7
float PlayerZapController::GetZapSelectionParamB4() const {
    return m_visualController.m_selectionParamB4;
}

// FUNCTION: DRIVER 0x007CC0F0 SIZE 0x11
void PlayerZapController::SetZapSelectionParamB4(float value) {
    m_visualController.m_selectionParamB4 = value;
}

// FUNCTION: DRIVER 0x007CC110 SIZE 0xB
void PlayerZapController::ZapAttackShoot() {
    m_attackController.m_state = 4;
}

// FUNCTION: DRIVER 0x007CC210 SIZE 0x8
void PlayerZapController::ZapAttackLowAbilityWarning() {
    m_attackController.m_overchargeShakeMode = 1;
}

// FUNCTION: DRIVER 0x007CC370 SIZE 0x11
void PlayerZapController::SetZapSelectionHeightOffset(float offset) {
    m_visualController.m_selectionHeightOffset = offset;
}

// FUNCTION: DRIVER 0x007CC3A0 SIZE 0x8
void PlayerZapController::SetVisualFlagD1() {
    m_visualController.m_flagD1 = 1;
}

// FUNCTION: DRIVER 0x007CC3B0 SIZE 0xF
GameVehicleHandle PlayerZapController::GetZapAttackVehicle() const {
    return GameVehicleHandle(m_attackController.m_targetVehicle);
}
