#include "replay/FilmDirectorUI.h"

float g_QpcFreqFloat;          // 0x00FEA750
uint32_t g_QpcFreqInitGuard;   // 0x00FEA754

static float GetQpcFrequencyFloat() {
    if (!(g_QpcFreqInitGuard & 1)) {
        g_QpcFreqInitGuard |= 1;
        LargeInteger freq;
        QueryPerformanceFrequency(&freq);
        g_QpcFreqFloat = (float)freq.QuadPart;
    }
    return g_QpcFreqFloat;
}

// FUNCTION: DRIVER 0x00740DA0
RepeatTimer::RepeatTimer() {
    const float defaultIntervalSeconds = 0.0f;
    m_intervalTicks = (int64_t)(GetQpcFrequencyFloat() * defaultIntervalSeconds);
    Reset(false);
}

// FUNCTION: DRIVER 0x00740E00
uint32_t ReplaySystemFull::GetSavedStreamSize(uint32_t slot) const {
    if (slot <= 4) {
        return m_system.m_savedStreamSizes[slot];
    }
    return 0;
}

// FUNCTION: DRIVER 0x00741200
FilmDirectorUI::~FilmDirectorUI() {
    m_inputActionMap.Release();
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (ovl != 0) {
        ErrorMessageManager *errMgr = &ovl->m_errorMessageManager;
        if (errMgr != 0) {
            errMgr->RequestClosePrioritySlot(7);
        }
    }
}

// FUNCTION: DRIVER 0x007412C0
void FilmDirectorUI::SetHudActive(bool8_t active) {
    GetEngineSingleton()->m_gamerTagManager->SetMenuActive(8, active);
    if (active) {
        if (m_inputActionMap != 0) {
            m_inputActionMap->Update();
        }
        ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
        *hud->m_var34 = 0;
    }
}

// FUNCTION: DRIVER 0x00741320
void FilmDirectorUI::RefreshReplayCamera() {
    GetEngineSingleton()->m_replaySystem->RefreshCameraAndVehicles(0);
}

static inline float MaxF(float a, float b) {
    return (a > b) ? a : b;
}

// FUNCTION: DRIVER 0x00741350
void FilmDirectorUI::UpdateTimelineWindowOrigin() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    float rawOffset = (rs->m_system.GetCurrentTime() - rs->GetClipStartTime()) - 10.0f;
    float offset = MaxF(0.0f, rawOffset);
    float windowEnd = offset + 40.0f;
    if (windowEnd > rs->GetClipEndTime() - rs->GetClipStartTime()) {
        float clamped = (rs->GetClipEndTime() - rs->GetClipStartTime()) - 40.0f;
        offset = MaxF(0.0f, clamped);
    }
    m_timelineRenderer.m_windowStartTime = rs->GetClipStartTime() + offset;
}

// FUNCTION: DRIVER 0x00741430
void FilmDirectorUI::SyncPlayheadToHud(float playTime) {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
    hud->SetCurrentPlayTime(playTime - rs->GetClipStartTime());
    TimelineWindow w = m_timelineRenderer.GetWindow();
    static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->SetTimelineProgress((playTime - w.m_start) / w.m_duration);
}

// FUNCTION: DRIVER 0x00741620
DirectorShotRef FilmDirectorUI::GetShotAtPlayhead() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    return rs->m_system.m_directorTrack.GetShotAtTime(rs->m_system.GetCurrentTime());
}

// FUNCTION: DRIVER 0x00741660
void FilmDirectorUI::EnterState1_Preview() {
    ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    hud->EnterFootageEditorPage();
    *static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->m_var30 = 1;
    *static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->m_var40 = 1;
    hud->SetTotalPlayTime(rs->GetClipEndTime() - rs->GetClipStartTime());
    m_timelineRenderer.m_timelineUiMode = 0x20;
    m_timelineRenderer.m_windowStartTime = rs->GetClipStartTime();
    m_timelineRenderer.m_windowDuration = rs->GetClipEndTime() - rs->GetClipStartTime();
    m_timelineRenderer.m_field3054 = 0.0f;
    m_timelineRenderer.m_field3058 = 0.0f;
    float s0 = rs->GetClipStartTime();
    float s1 = rs->GetClipStartTime();
    m_seekLimits = FloatRange(s0, s1);
}

// FUNCTION: DRIVER 0x007418F0
void FilmDirectorUI::UpdateState3_ErrorExit() {
    if (!m_dialogActive) {
        GetEngineSingleton()->m_pauseMenuFlowManager->RequestState(10, "", FlowArgZero());
        m_nextState = 0;
    }
}

// FUNCTION: DRIVER 0x00741940
void FilmDirectorUI::BeginEditShotsMode() {
    static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->EnterEditCameraModePage();
    *static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->m_var40 = 0;
    ReplaySystemFull *rs1 = GetEngineSingleton()->GetReplaySystemVol();
    rs1->SetPlaybackSpeed(0.0f);
    ReplaySystemFull *rs2 = GetEngineSingleton()->GetReplaySystemVol();
    rs2->RefreshCameraAndVehicles(0);
    m_nextState = 9;
}

static uint32_t FindCameraCycleIndex(int32_t camMode) {
    for (uint32_t i = 0; i < 6; ++i) {
        if (g_DirectorCameraCycleTable[i] == camMode) {
            return i;
        }
    }
    return 0xFFFFFFFFu;
}

// FUNCTION: DRIVER 0x007419C0
void FilmDirectorUI::CycleShotCameraMode() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    DirectorShotRef shot = rs->m_system.m_directorTrack.GetShotAtTime(rs->m_system.GetCurrentTime());
    if (shot.m_ptr != 0) {
        uint32_t idx = FindCameraCycleIndex(shot.m_ptr->m_cameraMode);
        do {
            ++idx;
            if (idx >= 6) {
                idx = 0;
            }
        } while (g_DirectorCameraCycleTable[idx] == 6);
        shot.m_ptr->m_cameraMode = g_DirectorCameraCycleTable[idx];
    } else {
        shot = GetOrCreateShotAtPlayhead();
    }
    if (shot.m_ptr != 0) {
        m_hasUnsavedEdits = 1;
        DirectorShot *s = shot.m_ptr;
        uint32_t idx = FindCameraCycleIndex(s->m_cameraMode);
        ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
        hud->SetCurrentCamera(idx, s->m_cameraOptionFlag);
        ReplaySystemFull *rs2 = GetEngineSingleton()->GetReplaySystemVol();
        rs2->RefreshCameraAndVehicles(0);
    }
}

// FUNCTION: DRIVER 0x00741AC0
void FilmDirectorUI::ToggleShotCameraOption() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    DirectorShotRef shot = rs->m_system.m_directorTrack.GetShotAtTime(rs->m_system.GetCurrentTime());
    if (shot.m_ptr != 0) {
        shot.m_ptr->m_cameraOptionFlag = (shot.m_ptr->m_cameraOptionFlag == 0);
        m_hasUnsavedEdits = 1;
        DirectorShot *s = shot.m_ptr;
        uint32_t idx = FindCameraCycleIndex(s->m_cameraMode);
        ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
        hud->SetCurrentCamera(idx, s->m_cameraOptionFlag);
        ReplaySystemFull *rs2 = GetEngineSingleton()->GetReplaySystemVol();
        rs2->RefreshCameraAndVehicles(0);
    }
}

static uint32_t FindSpeedCycleIndex(int32_t speedPreset) {
    for (uint32_t i = 0; i < 3; ++i) {
        if (g_DirectorSpeedCycleTable[i] == speedPreset) {
            return i;
        }
    }
    return 0xFFFFFFFFu;
}

// FUNCTION: DRIVER 0x00741B80 SIZE 0x76
void FilmDirectorUI::CycleShotSpeedPreset() {
    DirectorShotRef shot = GetOrCreateShotAtPlayhead();
    if (shot.m_ptr != 0) {
        uint32_t idx = FindSpeedCycleIndex(shot.m_ptr->m_speedPreset);
        ++idx;
        if (idx >= 3) {
            idx = 0;
        }
        shot.m_ptr->m_speedPreset = g_DirectorSpeedCycleTable[idx];
        m_hasUnsavedEdits = 1;
        static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->SetCurrentSpeed(idx);
    } else {
        static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->SetCurrentSpeed(0);
    }
}

// FUNCTION: DRIVER 0x00741C00
void FilmDirectorUI::SplitShotAtPlayhead() {
    DirectorShotRef shot = GetOrCreateShotAtPlayhead();
    if (shot.m_ptr != 0) {
        ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
        if (rs->m_system.m_directorTrack.SplitShotAtTime(rs->m_system.GetCurrentTime())) {
            m_hasUnsavedEdits = 1;
        }
    }
}

// FUNCTION: DRIVER 0x00741E00
void FilmDirectorUI::EnterState9_EditShots() {
    ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    *hud->m_var70 = 0;
    hud->SetLeftStickIconVisible(0);
    hud->SetRightStickIconVisible(0);
    m_seekLimits = FloatRange(-3.402823466e+38f, 3.402823466e+38f);
    rs->m_system.m_directorTrack.ResetPlaybackShotState();
    if (m_shotsUndoCount == 0 && !m_hasUnsavedEdits) {
        m_shotsUndoCount = rs->m_system.m_directorTrack.SerializeCustomShots(
            m_shotsUndoSnapshot, rs->GetClipStartTime()
        );
    }
}

// FUNCTION: DRIVER 0x00741FE0
void FilmDirectorUI::EnterState10_ResizeShot() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    m_selectedShot = GetShotAtPlayhead();
    if (m_selectedShot.m_ptr == 0) {
        MenuController *hud = MenuRegistry_GetControllerById(8);
        if (hud->m_mmdkMenu != 0) {
            hud->m_mmdkMenu->TriggerAction(1, 0, 0);
        }
        GetEngineSingleton()->m_replaySystem->RefreshCameraAndVehicles(0);
        m_nextState = 9;
        return;
    }
    m_timelineRenderer.m_timelineUiMode = 0x5F;
    m_resizeBounds = rs->m_system.m_directorTrack.GetShotResizeBounds(
        m_selectedShot, rs->GetClipStartTime(), rs->GetClipEndTime()
    );
}

// FUNCTION: DRIVER 0x007422A0
void FilmDirectorUI::BackupShotBeforeEdit() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    DirectorShotRef shot = rs->m_system.m_directorTrack.GetShotAtTime(rs->m_system.GetCurrentTime());
    if (shot.m_ptr != 0) {
        m_shotEditBackup = *shot.m_ptr;
        return;
    }
    m_shotEditBackup.m_cameraMode = 0;
}

// FUNCTION: DRIVER 0x00742300
void FilmDirectorUI::RestoreShotBackup(DirectorShot *shot) {
    if (shot != 0) {
        if (m_shotEditBackup.m_cameraMode != 0) {
            *shot = m_shotEditBackup;
            return;
        }
        ReplaySystemFull *rs = GetEngineSingleton()->GetReplaySystemVol();
        rs->m_system.m_directorTrack.RemoveShot(&shot);
    }
}

// FUNCTION: DRIVER 0x00742360
void FilmDirectorUI::EnterState12_PromptClipName() {
    Engine *engine = GetEngineSingleton();
    FrontendOverlayManager *ovl = engine->m_frontendOverlayManager;
    StringManager *sm = engine->m_stringManager;
    ovl->m_virtualKeyboard.BeginInput(
        0xF, 0x39AD4, 0x39AD5,
        static_cast<const uint16_t *>(sm->LookupById(0x3B7E4)),
        2, 1, 1
    );
}

// FUNCTION: DRIVER 0x007423B0
void FilmDirectorUI::UpdateState12_PromptClipName() {
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (!m_dialogActive && ovl->m_virtualKeyboard.m_state == 0) {
        if (ovl->m_virtualKeyboard.m_cancelled) {
            m_nextState = 2;
            return;
        }
        static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->SetSendFileName(ovl->m_virtualKeyboard.m_resultText);
        m_nextState = 13;
    }
}

// FUNCTION: DRIVER 0x00742410
void FilmDirectorUI::EnterState14_CommitSavedClip() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    uint32_t byteSize = rs->m_system.m_savedStreamSizes[1];
    ReplaySaveBufferRef bufRef;
    rs->m_system.ConsumeSavedBuffer(bufRef);
    Engine *engine2 = GetEngineSingleton();
    VirtualKeyboardBuffer *vk = engine2->m_virtualKeyboardBuffer;
    ReplayCloudUploader *uploader = engine2->m_replayCloudUploader;
    uploader->QueueClipUpload(&bufRef, byteSize, vk->ConvertWideToAscii());
    static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->ShowSendingFileOverlay();
}

// FUNCTION: DRIVER 0x007424F0
void FilmDirectorUI::EnterState16_PrepareUpload() {
    ReplayDirectorHUD *hud = static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8));
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    m_savedTrimBounds[0] = rs->GetClipStartTime();
    m_savedTrimBounds[1] = rs->GetClipEndTime();
    *hud->m_var40 = 0;
    rs->SetPlaybackSpeed(0.0f);
}

// FUNCTION: DRIVER 0x00742660
void FilmDirectorUI::DestroyInputMap() {
    if (m_inputActionMap != 0) {
        m_inputActionMap.Release();
        m_inputActionMap = 0;
    }
}

// FUNCTION: DRIVER 0x007428F0
void FilmDirectorUI::PlayErrorSound() {
    GetEngineSingleton()->m_oneShotSoundManager->PlayUIOrCountdownByEventId(0x53DD8780u, 1);
}

// FUNCTION: DRIVER 0x00742950
void FilmDirectorUI::ShowOkDialog(int32_t msgId, void *callback) {
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (ovl != 0 && ovl->GetErrorMessageManager() != 0) {
        m_okDialogCallback = callback;
        ovl->m_errorMessageManager.ShowWideDialog3(
            7, &m_callbackTrackerList, this, (void *)&FilmDirectorUI_HandleOkDialogEvent,
            g_FilmDirectorDialogTitleIds[msgId], g_FilmDirectorDialogBodyIds[msgId], g_DialogStr_Ok
        );
        GetEngineSingleton()->m_minimapLegendUiManager->NotifyModalOpened();
        m_dialogActive = 1;
        m_dialogBlocksUpdate = 1;
    }
}

// FUNCTION: DRIVER 0x007429F0
void FilmDirectorUI::ShowConfirmDialog(void *callback, int32_t msgId, int32_t btn1Idx, int32_t btn2Idx) {
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (ovl != 0 && ovl->GetErrorMessageManager() != 0) {
        m_confirmDialogCallback = callback;
        ovl->m_errorMessageManager.OpenSelectionAscii(
            7, &m_callbackTrackerList, this, (void *)&FilmDirectorUI_HandleConfirmDialogEvent,
            g_FilmDirectorDialogTitleIds[msgId], g_FilmDirectorDialogBodyIds[msgId],
            g_FilmDirectorDialogButtonIds[btn1Idx], g_FilmDirectorDialogButtonIds[btn2Idx],
            g_DialogStr_FooterSelect, 0, g_DialogStr_Cancel
        );
        GetEngineSingleton()->m_minimapLegendUiManager->NotifyModalOpened();
        m_dialogActive = 1;
        m_dialogBlocksUpdate = 1;
    }
}

// FUNCTION: DRIVER 0x00742AB0
void FilmDirectorUI::ShowProgressDialog(int32_t msgId) {
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (ovl != 0 && ovl->GetErrorMessageManager() != 0) {
        ovl->m_errorMessageManager.ShowWideDialog2(
            7, &m_callbackTrackerList, this, (void *)&FilmDirectorUI_HandleOkDialogEvent,
            g_FilmDirectorDialogTitleIds[msgId], g_FilmDirectorDialogBodyIds[msgId], 0
        );
        GetEngineSingleton()->m_minimapLegendUiManager->NotifyModalOpened();
        m_dialogActive = 1;
        m_dialogBlocksUpdate = 0;
    }
}

static inline void StartBlackFadeIn(Color4f color) {
    TransitionsManager *tm = GetEngineSingleton()->m_transitionsManager;
    tm->StartTransition(0, &color, 3, -1.0f, 0.0f, 0, 0, -1, -1, 0);
}

// FUNCTION: DRIVER 0x00742B40
void FilmDirectorUI::EnterState3_ShowError() {
    Color4f color(0.0f, 0.0f, 0.0f, 1.0f);
    StartBlackFadeIn(color);
    GetEngineSingleton()->m_loadingScreenManager->Deactivate();
    ShowOkDialog(5, 0);
}

// FUNCTION: DRIVER 0x00742C00
void FilmDirectorUI::SeekToClipStart() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (!rs->RequestSeek(0.0f, 0)) {
        OneShotSoundManager *sm = GetEngineSingleton()->m_oneShotSoundManager;
        sm->PlayUIOrCountdownByEventId(0x53DD8780u, 1);
    }
}

// FUNCTION: DRIVER 0x00742C60
void FilmDirectorUI::SeekToClipEnd() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (!rs->RequestSeek(rs->GetClipEndTime(), 0)) {
        OneShotSoundManager *sm = GetEngineSingleton()->m_oneShotSoundManager;
        sm->PlayUIOrCountdownByEventId(0x53DD8780u, 1);
    }
}

// FUNCTION: DRIVER 0x00742CC0
void FilmDirectorUI::StepPrevSeekPoint() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    float curTime = rs->m_system.GetCurrentTime();
    float targetTime;
    if (rs->m_system.m_playbackSpeed > 0.0f) {
        targetTime = rs->m_system.GetPrevSeekTime(curTime, true);
        if (curTime - targetTime < 1.0f) {
            targetTime = rs->m_system.GetPrevSeekTime(targetTime - 0.01f, false);
        }
    } else {
        targetTime = rs->m_system.GetPrevSeekTime(curTime, false);
    }
    if (targetTime >= m_seekLimits.m_min && rs->RequestSeek(targetTime, 0)) {
        return;
    }
    PlayErrorSound();
}

// FUNCTION: DRIVER 0x00742DA0
void FilmDirectorUI::StepNextSeekPoint() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    float targetTime = rs->m_system.GetNextSeekTime(rs->m_system.GetCurrentTime(), false);
    if (targetTime <= m_seekLimits.m_max) {
        if (!GetEngineSingleton()->GetReplaySystemVol()->RequestSeek(targetTime, 0)) {
            OneShotSoundManager *sm = GetEngineSingleton()->m_oneShotSoundManager;
            sm->PlayUIOrCountdownByEventId(0x53DD8780u, 1);
        }
    } else {
        OneShotSoundManager *sm = GetEngineSingleton()->m_oneShotSoundManager;
        sm->PlayUIOrCountdownByEventId(0x53DD8780u, 1);
    }
}

// FUNCTION: DRIVER 0x00742E40
void FilmDirectorUI::RequestSaveClip() {
    if (!m_reloadSaveOk) {
        ShowConfirmDialog((void *)&FilmDirectorUI_HandleSaveOverwriteChoice, 3, 2, 1);
        return;
    }
    m_nextState = 12;
}

// FUNCTION: DRIVER 0x00742E70
void FilmDirectorUI::RequestUploadClip() {
    if (!m_saveClipOk) {
        ShowConfirmDialog((void *)&FilmDirectorUI_HandleSaveOverwriteChoice, 4, 2, 1);
        return;
    }
    if (GetEngineSingleton()->m_platformUserService->GetLoginState(g_InvalidPlatformUserId.value) != 2) {
        ShowOkDialog(6, 0);
        return;
    }
    m_nextState = 16;
}

// FUNCTION: DRIVER 0x00742ED0
void FilmDirectorUI::UpdateStateSaveClip() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (rs->m_system.m_mode == 0) {
        m_saveClipOk = rs->m_system.m_saveCompleteFlag;
        m_saveResultSlot = m_saveClipOk ? rs->m_system.m_savedStreamSizes[4] : 0;
        ReloadPlaybackAfterSave(1);
        if (!rs->m_system.m_skipAutoFilmDirectorUi && !m_saveClipOk) {
            ShowConfirmDialog((void *)&FilmDirectorUI_HandleSaveRetryChoice, 4, 0, 2);
            return;
        }
        m_nextState = 5;
    }
}

// FUNCTION: DRIVER 0x00742F50
void FilmDirectorUI::UpdateStateReloadClip() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (rs->m_system.m_mode == 0) {
        m_reloadSaveOk = rs->m_system.m_saveCompleteFlag;
        ReloadPlaybackAfterSave(1);
        if (!rs->m_system.m_skipAutoFilmDirectorUi) {
            m_dialogActive = 0;
            m_nextState = 2;
        }
    }
}

// FUNCTION: DRIVER 0x00742FB0
void FilmDirectorUI::UpdateStateTrimExport1() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (rs->m_system.m_mode == 0) {
        if (!rs->m_system.m_saveCompleteFlag && rs->m_system.m_trimDeltaSec > 0.0f) {
            m_savedTrimBounds[1] = m_savedTrimBounds[0] + rs->m_system.m_trimDeltaSec;
        }
        ReloadPlaybackAfterSave(0);
        m_nextState = 8;
    }
}

// FUNCTION: DRIVER 0x00743270
void FilmDirectorUI::UpdateStateSaveForUpload() {
    ReplaySystemFull *rs = GetEngineSingleton()->m_replaySystem;
    if (rs->m_system.m_mode == 0) {
        if (rs->m_system.m_saveCompleteFlag) {
            static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->SetUploadProgressKB(0, rs->m_system.m_savedStreamSizes[1]);
            m_nextState = 14;
            return;
        }
        ReloadPlaybackAfterSave(1);
        m_nextState = 3;
    }
}

// FUNCTION: DRIVER 0x007432E0
void FilmDirectorUI::UpdateStateUploading() {
    if (!static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->IsSendingFileActive()) {
        if (m_dialogActive) {
            m_dialogActive = 0;
        }
        m_nextState = 15;
        return;
    }
    if (!m_dialogActive) {
        MenuController *hud = MenuRegistry_GetControllerById(8);
        if (hud->IsButtonJustPressed(2, 0)) {
            ShowConfirmDialog((void *)&FilmDirectorUI_HandleCancelUploadChoice, 8, 3, 4);
        }
    }
}

// FUNCTION: DRIVER 0x00743350
void FilmDirectorUI::UpdateStateUploadFinish() {
    if (!m_dialogActive) {
        if (!static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->IsFileSentPageActive() &&
            !static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->IsProblemSendingWarningActive() &&
            !static_cast<ReplayDirectorHUD *>(MenuRegistry_GetControllerById(8))->IsNoAccountWarningActive()) {
            ReloadPlaybackAfterSave(1);
            m_nextState = 2;
        }
    }
}

// FUNCTION: DRIVER 0x007435F0
void FilmDirectorUI::ShowConfirmDialog(void *callback, int32_t msgId) {
    FrontendOverlayManager *ovl = GetEngineSingleton()->m_frontendOverlayManager;
    if (ovl != 0 && ovl->GetErrorMessageManager() != 0) {
        m_confirmDialogCallback = callback;
        ovl->m_errorMessageManager.OpenSelectionAscii(
            7, &m_callbackTrackerList, this, (void *)&FilmDirectorUI_HandleConfirmDialogEvent,
            g_FilmDirectorDialogTitleIds[msgId], g_FilmDirectorDialogBodyIds[msgId],
            g_DialogStr_Yes, g_DialogStr_No, g_DialogStr_FooterYesNo, 0, g_DialogStr_Cancel
        );
        GetEngineSingleton()->m_minimapLegendUiManager->NotifyModalOpened();
        m_dialogActive = 1;
        m_dialogBlocksUpdate = 1;
    }
}

const char *g_FilmDirectorDialogTitleIds[] = { // 0x00F28E74
    "ID:236235",
    "ID:236237",
    "ID:236238",
    "ID:236239",
    "ID:236239",
    0,
    "ID:220977",
    "ID:243670",
    "ID:243764",
    "ID:235385",
    "ID:243712"
};

const char *g_FilmDirectorDialogBodyIds[] = { // 0x00F28EA0
    "ID:236240",
    "ID:236241",
    "ID:236242",
    "ID:243674",
    "ID:236243",
    0,
    "ID:246700",
    "ID:246702",
    "ID:243765",
    "ID:248670",
    "ID:248670"
};

const int32_t g_DirectorCameraCycleTable[6] = { 2, 3, 4, 5, 6, 10 }; // 0x00E2A21C
const int32_t g_DirectorSpeedCycleTable[3] = { 0, 3, 4 };           // 0x00E2A234
