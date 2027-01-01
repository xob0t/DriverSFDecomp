#include "zap/ZapLevelConstants.h"
#include "zap/ZapVisualController.h"

// FUNCTION: DRIVER 0x007B82A0
void ZapClipPlaneController::SetTargetForLevel(const ZapLevel &fromLevel, const ZapLevel &toLevel) {
    (void)fromLevel;
    if (toLevel.value == g_ZapLevel_One || toLevel.value == g_ZapLevel_Two || toLevel.value == g_ZapLevel_Three) {
        m_nearZ[1] = m_nearZ[0];
        m_farZ[1] = m_farZ[0];
        m_nearZ[2] = m_nearZ[3];
        m_farZ[2] = m_farZ[3];
    }
    if (toLevel.value == g_ZapLevel_Four) {
        m_nearZ[1] = m_nearZ[0];
        m_farZ[1] = m_farZ[0];
        m_nearZ[2] = CameraClipPreset_GetNearPlane(4);
        m_farZ[2] = 30000.0f;
    }
    if (toLevel.value == g_ZapLevel_Five) {
        m_nearZ[1] = m_nearZ[0];
        m_farZ[1] = m_farZ[0];
        m_nearZ[2] = CameraClipPreset_GetNearPlane(5);
        m_farZ[2] = 30000.0f;
    }
}

// FUNCTION: DRIVER 0x007B8DE0
void ZapVisualController::OnLevelChanged_UpdateClipPlanes(const ZapLevel &fromLevel, const ZapLevel &toLevel) {
    m_clipPlaneCtrl.SetTargetForLevel(fromLevel, toLevel);
}

// FUNCTION: DRIVER 0x007B8DF0
void ZapVisualController::ClearHighlightedVehicleFlash() {
    if (m_highlightedVehicle != 0) {
        m_highlightedVehicle->ClearPlayerFlashEffect(m_owner->m_localId);
    }
}

// FUNCTION: DRIVER 0x007B8E40
int32_t ZapVisualController::IsShiftRenderEffectActive() const {
    if (m_enabled && m_shiftRenderEffect.m_ptr != 0 && m_shiftRenderEffect.m_ptr->m_isActive) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007B8E70
void ZapVisualController::UpdateShiftRenderEffect() {
    if (m_enabled && m_shiftRenderEffect.m_ptr != 0 && m_shiftRenderEffect.m_ptr->m_isActive) {
        m_shiftRenderEffect.m_ptr->Update();
    }
}

// FUNCTION: DRIVER 0x007B8E90
void ZapVisualController::RenderShiftEffect(RenderContextHandle renderCtx) {
    if (m_enabled && m_shiftRenderEffect.m_ptr != 0 && m_shiftRenderEffect.m_ptr->m_isActive) {
        m_shiftRenderEffect.m_ptr->Render(renderCtx);
    }
}

// FUNCTION: DRIVER 0x007B8EC0
void ZapVisualController::CreateShiftRenderEffect() {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(0xB4);
    void *obj = static_cast<void *>(factoryHandle.m_ptr);
    ZapShiftTargetVisual *eff = static_cast<ZapShiftTargetVisual *>(obj);
    ClassFactory_GetClassInfo(0xB4);
    m_shiftRenderEffect.m_ptr = eff;
}

// FUNCTION: DRIVER 0x007B8FF0
void ZapVisualController::UpdateGamerTagHUDVisibility() {
    if (m_gamerTagHudEnabled && m_owner->m_zapCamera != 0 && !m_owner->m_settings.m_flag31C) {
        Engine::GetSingleton()->m_gamerTagManager->SetZapHUDVisibility(
            true,
            m_targetBlockedFlag != 0 || m_blockedFadeTimer > 0.0f,
            m_owner->m_localId);
        return;
    }
    Engine::GetSingleton()->m_gamerTagManager->SetZapHUDVisibility(false, false, m_owner->m_localId);
}

// FUNCTION: DRIVER 0x007B9B00
void ZapVisualController::PlayZoomOutDeniedSound() {
    Engine::GetSingleton()->m_soundTransitionAmbienceService->PlayZapZoomDeniedSound(true);
}

// FUNCTION: DRIVER 0x007B9F30
void ZapVisualController::SyncClipPlanesWithCamera(WeakHandle<ZapCamera> zapCamera) {
    ZapCameraHandle handle = { zapCamera.ptr };
    m_clipPlaneCtrl.SyncWithZapCamera(handle);
}

// FUNCTION: DRIVER 0x007BA020
void ZapClipPlaneController::UpdateLerpAndApply() {
    ZapLevel cur = m_owner->m_zapState.GetCurrentLevel();
    ZapLevel req = m_owner->m_zapState.GetRequestedLevel();
    float progress = m_owner->m_zapState.GetTransitionProgress();
    m_nearZ[0] = m_nearZ[1] * (1.0f - progress) + m_nearZ[2] * progress;
    m_farZ[0] = m_farZ[1] * (1.0f - progress) + m_farZ[2] * progress;
    ApplyToViewportCamera(cur, req, progress);
}

// FUNCTION: DRIVER 0x007BA260
ZapVisualController *ZapVisualController::ScalarDeletingDtor(uint8_t flags) {
    this->ZapVisualController::~ZapVisualController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007CC310 SIZE 26
void PlayerZapController::SetLevelOneReticleScale(float scale) {
    m_settings.m_levels[g_ZapLevel_One].m_reticleScale = scale;
}

// FUNCTION: DRIVER 0x007CC330 SIZE 26
void PlayerZapController::SetLevelTwoReticleScale(float scale) {
    m_settings.m_levels[g_ZapLevel_Two].m_reticleScale = scale;
}

// FUNCTION: DRIVER 0x007CC350 SIZE 26
void PlayerZapController::SetLevelThreeReticleScale(float scale) {
    m_settings.m_levels[g_ZapLevel_Three].m_reticleScale = scale;
}
