#ifndef DSF_DECOMP_FILM_DIRECTOR_UI_H
#define DSF_DECOMP_FILM_DIRECTOR_UI_H

#include "replay/ReplaySystem.h"
#include "replay/ReplayCloudUploader.h"
#include "common/InputActionMap.h"
#include "common/PerformanceCounter.h"
#include "ui/CallbackTrackerList.h"
#include "common/LoadingScreenManager.h"
#include <stddef.h>

// Forward declarations
class FilmDirectorUI;
class ReplayDirectorHUD;
class FrontendOverlayManager;
class ErrorMessageManager;
class VirtualKeyboardController;
class VirtualKeyboardBuffer;
class TransitionsManager;
class OneShotSoundManager;
class StringManager;

// =========================================================================
// ClassFactory smart pointer (matches decomp/include/zap/ZapInputController.h)
// =========================================================================
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);

#include "common/ClassFactoryPtr.h"

// =========================================================================
// DirectorShot / Handle / Range / Color4f
// =========================================================================
#include "replay/DirectorShot.h"

struct __declspec(align(8)) FloatRange {
    float m_min;
    float m_max;

    FloatRange() {}
    FloatRange(float minVal, float maxVal) : m_min(minVal), m_max(maxVal) {}
};

#include "common/Color4f.h"

#include "common/FlowStatePtrArg.h"
typedef FlowStatePtrArg FlowArgZero;

// The UI uses the same ReplaySystem prefix as ReplaySystemTail.
class ReplaySystemFull {
public:
    ReplaySystem m_system; // +0x00000

    uint32_t GetSavedStreamSize(uint32_t slot) const;
    void RefreshCameraAndVehicles(bool8_t forceCut);
    float GetClipStartTime() const;
    float GetClipEndTime() const;
    void SetPlaybackSpeed(float speed);
    bool RequestSeek(float targetTime, bool8_t flag);
};

// =========================================================================
// UI / Menu / Overlay / Platform services
// =========================================================================
class MmdkMenu {
public:
    void TriggerAction(int32_t a, int32_t b, int32_t c);
};

class MenuController {
public:
    uint8_t   m_pad_00[0x08];
    MmdkMenu *m_mmdkMenu;      // +0x08
    uint8_t   m_pad_0C[0x24];

    bool IsButtonJustPressed(int32_t buttonIdx, int32_t playerIdx);
};

// Menu 8 factory (0x006DAF70) constructs MenuController at +0 and initializes HUD variables at +0x30.
class ReplayDirectorHUD : public MenuController {
public:
    int32_t  *m_var30;         // +0x30
    int32_t  *m_var34;         // +0x34
    uint8_t   m_pad_38[0x08];
    int32_t  *m_var40;         // +0x40
    uint8_t   m_pad_44[0x2C];
    int32_t  *m_var70;         // +0x70
    uint8_t   m_pad_74[0x3A4]; // +0x74..+0x417 (PC 1.04 0x006DAF7A: new(0x418))

    void SetCurrentPlayTime(float time);
    void SetTimelineProgress(float progress);
    void EnterFootageEditorPage();
    void SetTotalPlayTime(float totalTime);
    void EnterEditCameraModePage();
    void SetCurrentCamera(uint32_t camIndex, bool8_t optionFlag);
    void SetCurrentSpeed(uint32_t speedIndex);
    void SetLeftStickIconVisible(bool8_t visible);
    void SetRightStickIconVisible(bool8_t visible);
    void SetSendFileName(const void *wideName);
    void ShowSendingFileOverlay();
    void SetUploadProgressKB(uint32_t currentKB, uint32_t totalKB);
    bool IsSendingFileActive();
    bool IsFileSentPageActive();
    bool IsProblemSendingWarningActive();
    bool IsNoAccountWarningActive();
};

extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);

class ErrorMessageManager {
public:
    uint32_t m_pad_00[0x117B0 / 4];

    void RequestClosePrioritySlot(int32_t priority);
    uint32_t ShowWideDialog3(uint32_t priority, CallbackTrackerList *tracker, void *owner,
                             void *callback, const char *titleId, const char *bodyId,
                             const char *okBtnId);
    uint32_t ShowWideDialog2(uint32_t priority, CallbackTrackerList *tracker, void *owner,
                             void *callback, const char *titleId, const char *bodyId,
                             uint32_t arg6);
    uint32_t OpenSelectionAscii(uint32_t priority, CallbackTrackerList *tracker, void *owner,
                                void *callback, const char *titleId, const char *bodyId,
                                const char *btn1Id, const char *btn2Id, const char *footerId,
                                uint32_t arg9, const char *cancelId);
};

class VirtualKeyboardController {
public:
    int32_t  m_state;           // +0x00 (FrontendOverlayManager + 0x117B4)
    uint8_t  m_pad_04[0x19];    // +0x04..+0x1D
    bool8_t  m_cancelled;       // +0x1D (FrontendOverlayManager + 0x117D1)
    uint8_t  m_pad_1E[0x1EA];   // +0x1E..+0x208
    uint16_t m_resultText[242]; // +0x208 (FrontendOverlayManager + 0x119BC)

    void BeginInput(uint32_t maxLen, uint32_t titleId, uint32_t descId,
                    const uint16_t *defaultText, int32_t filterMode, uint32_t minLen,
                    bool8_t allowEmpty);
};

class FrontendOverlayManager {
public:
    uint32_t                  m_vftable;             // +0x00
    ErrorMessageManager       m_errorMessageManager; // +0x04
    VirtualKeyboardController m_virtualKeyboard;     // +0x117B4
    ErrorMessageManager *GetErrorMessageManager() { return &m_errorMessageManager; }
};

class VirtualKeyboardBuffer {
public:
    char     m_ansiText[242]; // +0x00
    uint16_t m_wideText[242]; // +0xF2

    const char *ConvertWideToAscii();
};

class PauseMenuFlowManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void RegisterListener(FlowStatePtrArg listener) = 0;                                 // +0x08
    virtual void UnregisterListener(FlowStatePtrArg listener) = 0;                               // +0x0C
    virtual void BroadcastEvent(int32_t eventId, const char *arg, FlowStatePtrArg userdata) = 0; // +0x10

    void UnregisterState(void *stateMember) { UnregisterListener(stateMember); }
    void RequestState(int32_t state, const char *arg1, const FlowStatePtrArg &arg2) { BroadcastEvent(state, arg1, arg2); }
};

#include "common/GamerTagManager.h"

class MinimapLegendUiManager {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void NotifyModalOpened() = 0; // +0x18
};

class PlatformUserService {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual int32_t GetLoginState(int32_t userIndex) = 0; // +0x0C
};

class StringManager {
public:
    const void *LookupById(uint32_t stringId);
};

class TransitionsManager {
public:
    void StartTransition(int32_t slotType, const Color4f *color, int32_t audioMode,
                         float fadeTime, float holdTime, int32_t param7,
                         uint32_t flags, int32_t param9, int32_t viewportIdx,
                         int32_t param11);

    void StartTransitionColor(int32_t slotType, Color4f color, int32_t audioMode,
                              float fadeTime, float holdTime, int32_t param7,
                              uint32_t flags, int32_t param9, int32_t viewportIdx,
                              int32_t param11) {
        StartTransition(slotType, &color, audioMode, fadeTime, holdTime, param7, flags, param9, viewportIdx, param11);
    }
    void RenderLayer(void *renderCtx, int32_t layer);
};

class OneShotSoundManager {
public:
    void **m_vftable; // +0x00
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t preventDuplicate);
};

class Engine {
public:
    uint8_t                       m_pad_000[0x30];
    PauseMenuFlowManager         *m_pauseMenuFlowManager;   // +0x030
    uint8_t                       m_pad_034[0xE8];
    StringManager * volatile      m_stringManager;          // +0x11C
    uint8_t                       m_pad_120[0x10C];
    ReplaySystemFull             *m_replaySystem;           // +0x22C
    uint8_t                       m_pad_230[0x94];
    MinimapLegendUiManager       *m_minimapLegendUiManager; // +0x2C4
    uint8_t                       m_pad_2C8[0x8C];
    TransitionsManager * volatile  m_transitionsManager;     // +0x354
    uint8_t                       m_pad_358[0x08];
    VirtualKeyboardBuffer        *m_virtualKeyboardBuffer;  // +0x360
    uint8_t                       m_pad_364[0x04];
    LoadingScreenManager         *m_loadingScreenManager;   // +0x368
    uint8_t                       m_pad_36C[0x04];
    PlatformUserService          *m_platformUserService;    // +0x370
    uint8_t                       m_pad_374[0x28C];
    ReplayCloudUploader * volatile m_replayCloudUploader;   // +0x600
    uint8_t                       m_pad_604[0x114];
    GamerTagManager              *m_gamerTagManager;        // +0x718
    FrontendOverlayManager       *m_frontendOverlayManager; // +0x71C
    uint8_t                       m_pad_720[0x08];
    OneShotSoundManager * volatile m_oneShotSoundManager;   // +0x728

    ReplaySystemFull *GetReplaySystemVol() const {
        return *const_cast<ReplaySystemFull * const volatile *>(&m_replaySystem);
    }
};

struct TimelineWindow {
    float m_start;
    float m_duration;

    TimelineWindow() {}
    TimelineWindow(float start, float duration) : m_start(start), m_duration(duration) {}
};

// =========================================================================
// ReplayTimelineRenderer (embedded at FilmDirectorUI + 0x150)
// =========================================================================
class ReplayTimelineRenderer {
public:
    uint8_t  m_pad_0000[0x3038];
    uint32_t m_timelineUiMode;  // +0x3038 (FilmDirectorUI + 0x3188)
    float    m_windowStartTime; // +0x303C (FilmDirectorUI + 0x318C)
    float    m_windowDuration;  // +0x3040 (FilmDirectorUI + 0x3190)
    uint8_t  m_pad_3044[0x10];
    float    m_field3054;       // +0x3054 (FilmDirectorUI + 0x31A4)
    float    m_field3058;       // +0x3058 (FilmDirectorUI + 0x31A8)
    uint8_t  m_pad_305C[0x10];  // -> total 0x306C (ends at FilmDirectorUI + 0x31BC)

    TimelineWindow GetWindow() const {
        return TimelineWindow(m_windowStartTime, m_windowDuration);
    }

    ~ReplayTimelineRenderer();
};

// =========================================================================
// FilmDirectorUI (aka ReplayDirectorUI)
// =========================================================================
class FilmDirectorUI {
public:
    int32_t                         m_curState;                // +0x0000
    int32_t                         m_nextState;               // +0x0004
    ClassFactoryPtr<InputActionMap> m_inputActionMap;          // +0x0008
    uint8_t                         m_pad_000C[0x144];
    ReplayTimelineRenderer          m_timelineRenderer;        // +0x0150..+0x31BC
    uint8_t                         m_pad_31BC[0x04];
    float                           m_savedTrimStart;          // +0x31C0
    float                           m_savedTrimEnd;            // +0x31C4
    bool8_t                         m_reloadSaveOk;            // +0x31C8 (also allow_save)
    bool8_t                         m_saveClipOk;              // +0x31C9 (also allow_upload)
    uint8_t                         m_pad_31CA[2];
    uint32_t                        m_saveResultSlot;          // +0x31CC
    DirectorShotRef                 m_selectedShot;            // +0x31D0
    DirectorShot                    m_shotEditBackup;          // +0x31D4 (0x38 bytes)
    uint8_t                         m_shotsUndoSnapshot[5120]; // +0x320C (0x1400 bytes)
    uint32_t                        m_shotsUndoCount;          // +0x460C
    bool8_t                         m_hasUnsavedEdits;         // +0x4610
    uint8_t                         m_pad_4611[3];
    ReplayFreeCamController         m_freeCamController;       // +0x4614 (0xCC bytes)
    uint8_t                         m_pad_46E0[0x08];
    FloatRange                      m_resizeBounds;            // +0x46E8
    FloatRange                      m_seekLimits;              // +0x46F0
    CallbackTrackerList             m_callbackTrackerList;     // +0x46F8 (0x44 bytes)
    float                           m_savedTrimBounds[2];      // +0x473C
    int32_t                         m_pendingSaveDest;         // +0x4744
    bool8_t                         m_dialogActive;            // +0x4748
    bool8_t                         m_dialogBlocksUpdate;      // +0x4749
    uint8_t                         m_pad_474A[2];
    void                           *m_okDialogCallback;        // +0x474C
    void                           *m_confirmDialogCallback;   // +0x4750

    ~FilmDirectorUI();
    void SetHudActive(bool8_t active);
    void RefreshReplayCamera();
    void UpdateTimelineWindowOrigin();
    void SyncPlayheadToHud(float playTime);
    DirectorShotRef GetShotAtPlayhead();
    DirectorShotRef GetOrCreateShotAtPlayhead();
    void EnterState1_Preview();
    void UpdateState3_ErrorExit();
    void BeginEditShotsMode();
    void CycleShotCameraMode();
    void ToggleShotCameraOption();
    void CycleShotSpeedPreset();
    void SplitShotAtPlayhead();
    void EnterState9_EditShots();
    void EnterState10_ResizeShot();
    void BackupShotBeforeEdit();
    void RestoreShotBackup(DirectorShot *shot);
    void EnterState12_PromptClipName();
    void UpdateState12_PromptClipName();
    void EnterState14_CommitSavedClip();
    void EnterState16_PrepareUpload();
    void ReloadPlaybackAfterSave(bool8_t resetTransitions);
    void DestroyInputMap();
    void PlayErrorSound();
    void ShowOkDialog(int32_t msgId, void *callback);
    void ShowConfirmDialog(void *callback, int32_t msgId, int32_t btn1Idx, int32_t btn2Idx);
    void ShowProgressDialog(int32_t msgId);
    void EnterState3_ShowError();
    void SeekToClipStart();
    void SeekToClipEnd();
    void StepPrevSeekPoint();
    void StepNextSeekPoint();
    void RequestSaveClip();
    void RequestUploadClip();
    void UpdateStateSaveClip();
    void UpdateStateReloadClip();
    void UpdateStateTrimExport1();
    void UpdateStateSaveForUpload();
    void UpdateStateUploading();
    void UpdateStateUploadFinish();
    void ShowConfirmDialog(void *callback, int32_t msgId);
};

// External globals & dialog callbacks
extern int32_t     g_DirectorCameraCycleTable[6];
extern int32_t     g_DirectorSpeedCycleTable[3];
extern const char *g_FilmDirectorDialogTitleIds[];
extern const char *g_FilmDirectorDialogBodyIds[];
extern const char *g_FilmDirectorDialogButtonIds[];

extern const char *g_DialogStr_Ok;           // 0x00E2915C ("ID:219333")
extern const char *g_DialogStr_Cancel;       // 0x00E29158 ("ID:219951")
extern const char *g_DialogStr_FooterSelect; // 0x00E29160 ("ID:219345")
extern const char *g_DialogStr_FooterYesNo;  // 0x00E29154 ("ID:219952")
extern const char *g_DialogStr_Yes;          // 0x00E29164 ("ID:219966")
extern const char *g_DialogStr_No;           // 0x00E29168 ("ID:219965")
extern int32_t     g_InvalidUserIndex;       // 0x00DE2240 (-1)
extern float       g_TimelineLeadOffsetSec;  // 0x00E2A1E8 (10.0f)
extern float       g_TimelineWindowWidthSec; // 0x00E2A1E4 (40.0f)
extern uint32_t    g_QpcFreqInitGuard;       // 0x00FEA754
extern float       g_QpcFreqFloat;           // 0x00FEA750

extern void __cdecl FilmDirectorUI_OnOkDialogClosed();
extern void __cdecl FilmDirectorUI_OnConfirmDialogClosed();
extern void __cdecl FilmDirectorUI_OnSaveOverwriteConfirmed();
extern void __cdecl FilmDirectorUI_OnSaveRetryConfirmed();
extern void __cdecl FilmDirectorUI_OnCancelUploadConfirmed();

// Static layout assertions
#define DSF_CHECK_OFF(T, F, OFF) typedef char check_##T##_##F[(offsetof(T, F) == (OFF)) ? 1 : -1]

DSF_CHECK_OFF(Engine, m_pauseMenuFlowManager, 0x030);
DSF_CHECK_OFF(Engine, m_stringManager, 0x11C);
DSF_CHECK_OFF(Engine, m_replaySystem, 0x22C);
DSF_CHECK_OFF(Engine, m_minimapLegendUiManager, 0x2C4);
DSF_CHECK_OFF(Engine, m_transitionsManager, 0x354);
DSF_CHECK_OFF(Engine, m_virtualKeyboardBuffer, 0x360);
DSF_CHECK_OFF(Engine, m_loadingScreenManager, 0x368);
DSF_CHECK_OFF(Engine, m_platformUserService, 0x370);
DSF_CHECK_OFF(Engine, m_replayCloudUploader, 0x600);
DSF_CHECK_OFF(Engine, m_gamerTagManager, 0x718);
DSF_CHECK_OFF(Engine, m_frontendOverlayManager, 0x71C);
DSF_CHECK_OFF(Engine, m_oneShotSoundManager, 0x728);

DSF_CHECK_OFF(ReplaySystemFull, m_system, 0x00000);
DSF_CHECK_OFF(ReplaySystem, m_directorTrack, 0x43D18);
DSF_CHECK_OFF(ReplaySystem, m_mode, 0x4E588);
DSF_CHECK_OFF(ReplaySystem, m_playbackSpeed, 0x4E99C);
DSF_CHECK_OFF(ReplaySystem, m_savedStreamSizes, 0x4E9C0);
DSF_CHECK_OFF(ReplaySystem, m_trimDeltaSec, 0x4E9D4);
DSF_CHECK_OFF(ReplaySystem, m_saveCompleteFlag, 0x4E9DE);
DSF_CHECK_OFF(ReplaySystem, m_skipAutoFilmDirectorUi, 0x4E9EC);

DSF_CHECK_OFF(MenuController, m_mmdkMenu, 0x08);
DSF_CHECK_OFF(ReplayDirectorHUD, m_var30, 0x30);

DSF_CHECK_OFF(FrontendOverlayManager, m_errorMessageManager, 0x04);
DSF_CHECK_OFF(FrontendOverlayManager, m_virtualKeyboard, 0x117B4);

DSF_CHECK_OFF(FilmDirectorUI, m_inputActionMap, 0x0008);
DSF_CHECK_OFF(FilmDirectorUI, m_timelineRenderer, 0x0150);
DSF_CHECK_OFF(FilmDirectorUI, m_reloadSaveOk, 0x31C8);
DSF_CHECK_OFF(FilmDirectorUI, m_saveClipOk, 0x31C9);
DSF_CHECK_OFF(FilmDirectorUI, m_saveResultSlot, 0x31CC);
DSF_CHECK_OFF(FilmDirectorUI, m_selectedShot, 0x31D0);
DSF_CHECK_OFF(FilmDirectorUI, m_shotEditBackup, 0x31D4);
DSF_CHECK_OFF(FilmDirectorUI, m_shotsUndoSnapshot, 0x320C);
DSF_CHECK_OFF(FilmDirectorUI, m_shotsUndoCount, 0x460C);
DSF_CHECK_OFF(FilmDirectorUI, m_hasUnsavedEdits, 0x4610);
DSF_CHECK_OFF(FilmDirectorUI, m_freeCamController, 0x4614);
DSF_CHECK_OFF(FilmDirectorUI, m_resizeBounds, 0x46E8);
DSF_CHECK_OFF(FilmDirectorUI, m_seekLimits, 0x46F0);
DSF_CHECK_OFF(FilmDirectorUI, m_callbackTrackerList, 0x46F8);
DSF_CHECK_OFF(FilmDirectorUI, m_savedTrimBounds, 0x473C);
DSF_CHECK_OFF(FilmDirectorUI, m_dialogActive, 0x4748);
DSF_CHECK_OFF(FilmDirectorUI, m_dialogBlocksUpdate, 0x4749);
DSF_CHECK_OFF(FilmDirectorUI, m_okDialogCallback, 0x474C);
DSF_CHECK_OFF(FilmDirectorUI, m_confirmDialogCallback, 0x4750);

#define DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(cond, name) typedef char dsf_film_director_ui_sa_##name[(cond) ? 1 : -1]
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(DirectorShot) == 0x38, DirectorShot_size);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(DirectorShot, m_startTime) == 0, DirectorShot_m_startTime);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(DirectorShot, m_position) == 0x10, DirectorShot_m_position);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(DirectorShot, m_fov) == 0x30, DirectorShot_m_fov);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(DirectorShot, m_cameraOptionFlag) == 0x35, DirectorShot_m_cameraOptionFlag);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(MenuController, m_mmdkMenu) == 0x08, MenuController_m_mmdkMenu);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, ErrorMessageManager_size);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(VirtualKeyboardController, m_state) == 0, VirtualKeyboardController_m_state);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(VirtualKeyboardController, m_cancelled) == 0x1D, VirtualKeyboardController_m_cancelled);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(VirtualKeyboardController, m_resultText) == 0x208, VirtualKeyboardController_m_resultText);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FrontendOverlayManager, m_errorMessageManager) == 0x04, FrontendOverlayManager_m_errorMessageManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FrontendOverlayManager, m_virtualKeyboard) == 0x117B4, FrontendOverlayManager_m_virtualKeyboard);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(VirtualKeyboardBuffer) == 0x2D6, VirtualKeyboardBuffer_size);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(VirtualKeyboardBuffer, m_ansiText) == 0, VirtualKeyboardBuffer_m_ansiText);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(VirtualKeyboardBuffer, m_wideText) == 0xF2, VirtualKeyboardBuffer_m_wideText);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_pauseMenuFlowManager) == 0x30, Engine_m_pauseMenuFlowManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_stringManager) == 0x11C, Engine_m_stringManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_replaySystem) == 0x22C, Engine_m_replaySystem);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_transitionsManager) == 0x354, Engine_m_transitionsManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_virtualKeyboardBuffer) == 0x360, Engine_m_virtualKeyboardBuffer);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_loadingScreenManager) == 0x368, Engine_m_loadingScreenManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_platformUserService) == 0x370, Engine_m_platformUserService);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_replayCloudUploader) == 0x600, Engine_m_replayCloudUploader);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_gamerTagManager) == 0x718, Engine_m_gamerTagManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(Engine, m_oneShotSoundManager) == 0x728, Engine_m_oneShotSoundManager);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(ReplayTimelineRenderer, m_timelineUiMode) == 0x3038, ReplayTimelineRenderer_m_timelineUiMode);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(ReplayTimelineRenderer, m_windowStartTime) == 0x303C, ReplayTimelineRenderer_m_windowStartTime);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(ReplayTimelineRenderer, m_windowDuration) == 0x3040, ReplayTimelineRenderer_m_windowDuration);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(ReplayTimelineRenderer, m_field3054) == 0x3054, ReplayTimelineRenderer_m_field3054);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(ReplayTimelineRenderer, m_field3058) == 0x3058, ReplayTimelineRenderer_m_field3058);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(FilmDirectorUI) == 0x4758, FilmDirectorUI_size);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FilmDirectorUI, m_timelineRenderer) == 0x150, FilmDirectorUI_m_timelineRenderer);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FilmDirectorUI, m_shotEditBackup) == 0x31D4, FilmDirectorUI_m_shotEditBackup);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FilmDirectorUI, m_shotsUndoSnapshot) == 0x320C, FilmDirectorUI_m_shotsUndoSnapshot);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FilmDirectorUI, m_freeCamController) == 0x4614, FilmDirectorUI_m_freeCamController);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(offsetof(FilmDirectorUI, m_confirmDialogCallback) == 0x4750, FilmDirectorUI_m_confirmDialogCallback);
DSF_FILM_DIRECTOR_UI_STATIC_ASSERT(sizeof(ReplayDirectorHUD) == 0x418, ReplayDirectorHUD_size);
#undef DSF_FILM_DIRECTOR_UI_STATIC_ASSERT

#endif // DSF_DECOMP_FILM_DIRECTOR_UI_H
