#include "scoring/GameModeManager.h"
#include "scoring/FlowStatesTail.h"

// =========================================================================
// PauseMenuFlowState (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x00792D60
PauseMenuFlowState *PauseMenuFlowState::ScalarDeletingDestroy(uint8_t flags) {
    this->PauseMenuFlowState::~PauseMenuFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// EvidenceBoardFlowState & EBoard (11 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00792DE0
void EvidenceBoardFlowState::SetSelectedIndex(uint32_t itemIndex) {
    if (itemIndex < g_EvidenceBoardDb->m_boardCount) {
        m_pendingBoardIdx = static_cast<int32_t>(itemIndex);
    } else {
        m_pendingBoardIdx = g_InvalidBoardIndex;
    }
    m_playDebriefIntro = 0;
    m_flag2DE1 = 0;
}

// FUNCTION: DRIVER 0x00792E10
void EvidenceBoardFlowState::SelectBoardByName(const char *boardName) {
    uint32_t hash = Hash_ComputeCrc32DefaultSeed(boardName, static_cast<uint32_t>(strlen(boardName)));
    m_pendingBoardIdx = g_EvidenceBoardDb->FindBoardByHash(hash);
    m_playDebriefIntro = 0;
    m_flag2DE1 = 0;
}

// FUNCTION: DRIVER 0x00792E90
void EvidenceBoardFlowState::SetLuaCallbackRef(int32_t ref) {
    if (m_luaCallbackRef != -1) {
        LuaCallback_ReleaseRef(g_lua_State, m_luaCallbackRef);
    }
    m_luaCallbackRef = ref;
}

// FUNCTION: DRIVER 0x00792ED0
void EvidenceBoardFlowState::UnloadCurrentBoard() {
    if (m_loadedBoardIdx != g_InvalidBoardIndex) {
        EvidenceBoardData_SpoolUnloadBoard(&g_EvidenceBoardDb->m_boards[m_loadedBoardIdx]);
    }
    m_loadedBoardIdx = g_InvalidBoardIndex;
    EvidenceBoardDb_Reset();
    m_state = 0;
}

// FUNCTION: DRIVER 0x00792F20
EvidenceBoardFlowState::~EvidenceBoardFlowState() {
    if (m_luaCallbackRef != -1) {
        LuaCallback_ReleaseRef(g_lua_State, m_luaCallbackRef);
    }
    m_luaCallbackRef = -1;
}

// FUNCTION: DRIVER 0x00792F90
EvidenceBoardFlowState::EvidenceBoardFlowState()
    : m_state(0)
    , m_field14(0)
    , m_pendingBoardIdx(g_InvalidBoardIndex)
    , m_loadedBoardIdx(g_InvalidBoardIndex)
    , m_luaCallbackRef(-1)
    , m_playDebriefIntro(0)
    , m_flag2DE1(0)
    , m_audioMuted(0) {
    m_inputWatcher = InputButtonWatcher(0xC, 0);
}

// FUNCTION: DRIVER 0x00793170
void EvidenceBoardFlowState::BeginLoadBoard(int32_t boardIdx) {
    m_scene.StartFade(1.0f, 0.0f);
    if (m_loadedBoardIdx != g_InvalidBoardIndex) {
        EvidenceBoardData_SpoolUnloadBoard(&g_EvidenceBoardDb->m_boards[m_loadedBoardIdx]);
    }
    m_loadedBoardIdx = boardIdx;
    if (boardIdx != g_InvalidBoardIndex) {
        EvidenceBoardData_SpoolLoadBoard(&g_EvidenceBoardDb->m_boards[boardIdx]);
        Engine::GetSpoolSystemStatic().ptr->Update(0);
    }
    m_prompt.Reset();
    Engine::GetSingleton()->m_gamerTagManager->SetHudVariable("Loading", "iLoading", 2);
    m_state = 1;
}

// FUNCTION: DRIVER 0x00793250
void EvidenceBoardFlowState::SetAudioMute(bool8_t mute) {
    if (m_audioMuted == mute) {
        return;
    }
    m_audioMuted = mute;
    if (mute) {
        Engine::GetSingleton()->m_audioManager->PauseAudio(0);
        Engine::GetSubtitleManager().ptr->SetPaused(true);
    } else {
        Engine::GetSingleton()->m_audioManager->ResumeAudio(0);
        Engine::GetSubtitleManager().ptr->SetPaused(false);
    }
}

// FUNCTION: DRIVER 0x007935E0
void EvidenceBoardFlowState::EnterInteractiveState() {
    m_scene.StartFade(0.0f, 0.5f);
    if (m_loadedBoardIdx != g_InvalidBoardIndex) {
        EvidenceBoardDef *def = &g_EvidenceBoardDb->m_boards[m_loadedBoardIdx];
        m_ui.m_boardData = def;
        m_ui.Refresh();
        m_scene.m_boardDef = def;
        m_scene.ResetCameraAndTimeline(0, 1, 0);
        if (!m_playDebriefIntro) {
            m_scene.SkipIntroAnimations();
        }
    }
    m_prompt.Reset();
    Engine::GetSingleton()->m_oneShotSoundManager->PlayUIOrCountdown("HUD_EB_Ambience_Play", 1);
    m_state = 3;
}

// FUNCTION: DRIVER 0x00793B70
bool EvidenceBoardScene::IsTransitionOrDialogActive() {
    return m_activeAnimCount != 0 || m_zoomTween.m_active != 0 || m_panTween.m_active != 0;
}

// FUNCTION: DRIVER 0x00793BA0
EvidenceBoardFlowState *EvidenceBoardFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->EvidenceBoardFlowState::~EvidenceBoardFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// PauseMapFlowState / PauseFlow (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007944C0
void PauseMapFlowState::PrepareEnter(int32_t initialMode) {
    Engine::GetSingleton()->m_gameSoundManager->m_pauseMapFlag0C = 1;
    m_initialMode = initialMode;
}

// FUNCTION: DRIVER 0x007944F0
void PauseMapFlowState::RequestExit() {
    MenuController *ctrl = static_cast<MenuController *>(MenuRegistry_GetControllerById(9));
    ctrl->SetInputEnabled(0);
    Engine::GetOneShotSoundManagerRef().ptr->PlayGUIByEventId(0xA348B650u, 0);
    m_state = 4;
}

// FUNCTION: DRIVER 0x00794B80
void PauseMapFlowState::RenderDispatch(FlowStatePtrArg renderCtx) {
    m_worldMap3D.Render(renderCtx.ptr);
}

// FUNCTION: DRIVER 0x007950B0
PauseMapFlowState *PauseMapFlowState::ScalarDeletingDtor(uint8_t flags) {
    m_worldMap3D.WorldMap3DRenderer::~WorldMap3DRenderer();
    this->IActiveLifeBehaviour::~IActiveLifeBehaviour();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// SplitScreenFlowState & FlowEventListenerList (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007951B0
SplitScreenFlowState::SplitScreenFlowState()
    : m_field10(-1)
    , m_field14(-1)
    , m_field18(0x28)
    , m_field1C(0) {
    Engine::GetSingleton()->m_pauseMenuFlowManager->RegisterListener(static_cast<ICameraEffectListener *>(this));
}

// FUNCTION: DRIVER 0x00795210
SplitScreenFlowState::~SplitScreenFlowState() {
    Engine::GetSingleton()->m_pauseMenuFlowManager->UnregisterListener(static_cast<ICameraEffectListener *>(this));
}

// FUNCTION: DRIVER 0x007954E0
void __cdecl FlowEventListenerList_Broadcast(void *arg) {
    if (FlowEventListenerNode::g_Head.m_next != &FlowEventListenerNode::g_Head) {
        FlowEventListenerNode cursor;
        cursor.m_callback = NULL;
        cursor.InsertBefore(FlowEventListenerNode::g_Head.m_next);
        while (cursor.m_next != &FlowEventListenerNode::g_Head) {
            if (cursor.m_next->m_callback != NULL) {
                cursor.m_next->m_callback(cursor.m_next, arg);
            }
            cursor.Unlink();
            cursor.InsertAfter(cursor.m_next);
        }
        cursor.Unlink();
    }
}

// FUNCTION: DRIVER 0x007955A0
SplitScreenFlowState *SplitScreenFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->SplitScreenFlowState::~SplitScreenFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// ReplayDirectorFlowState / ReplaySystem (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00796610
void ReplaySystem::SetLoadedFileSource() {
    ReplaySaveBufferPtr buf;
    SetPlaybackSourceData(4, &buf, g_ReplayLoadedFileFormat);
}

// FUNCTION: DRIVER 0x00796640
void ReplaySystem::SetDefaultMemorySource() {
    ReplaySaveBufferPtr buf;
    SetPlaybackSourceData(2, &buf, NULL);
}

// =========================================================================
// TimeMgr & Engine_DestroyServiceSlot (7 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00796F20
void TimeMgr::OnExit() {
    m_fsm.ExitCurrentState();
    m_simTask.Unregister();
}

// FUNCTION: DRIVER 0x00797520
void TimeMgr::SetRate(float rate) {
    bool isPaused = m_simTask.m_isPaused;
    if (!isPaused) {
        if (rate == 0.0f) {
            Engine::GetSingleton()->m_pauseMenuFlowManager->BroadcastEvent(0xF, "", FlowStatePtrArg(NULL));
        }
    } else if (rate != 0.0f) {
        Engine::GetSingleton()->m_pauseMenuFlowManager->BroadcastEvent(0x10, "", FlowStatePtrArg(NULL));
    }
    m_simTask.SetSpeedScale(rate);
    Engine::GetGameSoundManager().ptr->SetSimTimeScale(rate);
}

// FUNCTION: DRIVER 0x007975E0
void __cdecl TimeMgr_SetGlobalSimRate(float rate) {
    Engine::GetSingleton()->m_timeMgr->SetRate(rate);
}

template <typename T>
static __forceinline void ReleaseEngineServiceSlotImpl(int32_t slotIndex) {
    T *obj = static_cast<T *>(Engine::GetSingleton()->m_serviceSlots[slotIndex]);
    uint32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        if (obj != NULL) {
            obj->~T();
            operator delete(obj);
        }
    }
    Engine::GetSingleton()->m_serviceSlots[slotIndex] = NULL;
}

// FUNCTION: DRIVER 0x00797610
void __cdecl Engine_DestroyServiceSlot_ReplayMgr(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ReplaySystem>(slotIndex);
}

// FUNCTION: DRIVER 0x00797690
void __cdecl Engine_DestroyServiceSlot_CutsceneDirector(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<CutsceneDirector>(slotIndex);
}

// FUNCTION: DRIVER 0x00797710
void __cdecl Engine_DestroyServiceSlot_0xED(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<GameWorldCoordinator>(slotIndex);
}

// FUNCTION: DRIVER 0x007977A0
TimeMgr *TimeMgr::ScalarDeletingDtor(uint8_t flags) {
    this->TimeMgr::~TimeMgr();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// GameplayFlow (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00797820
__declspec(noinline) bool GameplayFlow::IsControllerConnected(int32_t padIndex) {
    int32_t status[2];
    Engine::GetInputMgr().ptr->CheckControllerStatus(padIndex, status);
    return status[0] != 0 && status[0] != 1;
}

// FUNCTION: DRIVER 0x00797870
bool GameplayFlow::CheckSplitScreenDisconnect() {
    bool result = false;
    if (!SplitScreen_getIsDisconnectPopupShowing() && g_SplitScreenMainMenuActive) {
        IFlowOwner *flowOwner = Engine::GetSingleton()->m_splitScreenFlowOwner;
        if (!IsControllerConnected(0)) {
            SplitScreenPause_SetState(2);
            flowOwner->ChangeSubState(0x3F);
            result = true;
        } else if (!IsControllerConnected(1)) {
            SplitScreenPause_SetState(3);
            flowOwner->ChangeSubState(0x3F);
            result = true;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x007978F0
bool __cdecl GameplayFlow_CheckPendingCutscene() {
    if (Engine::GetSingleton()->m_cutsceneDirector->m_activeScene != NULL) {
        Engine::GetSingleton()->m_gameplayFlowState->m_flowOwner->ChangeSubState(0x3A);
        return true;
    }
    return false;
}

// =========================================================================
// FmvFlowState (6 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00797A60
FmvFlowState::~FmvFlowState() {
    if (m_field50 != 0) {
        Engine::GetSingleton()->m_moviePlayer->StopAndClose();
    }
}

// FUNCTION: DRIVER 0x00797BC0
void FmvFlowState::StopAndCleanup() {
    if (m_isPlaying != 0) {
        Engine::GetSingleton()->m_moviePlayer->StopAndClose();
        m_isPlaying = 0;
        Engine::GetSingleton()->m_overlayRenderLayer->RemoveOverlay(this);
        Engine::GetSingleton()->m_musicManager->m_subController.SetCutsceneDuck(0);
        Engine::GetSingleton()->m_audioManager->PostDefaultEvent(m_finishAudioEventId);
        m_finishAudioEventId = 0;
        LuaCallback_InvokeVoid(g_lua_State, m_luaOnFinishRef);
        LuaCallback_ReleaseRef(g_lua_State, m_luaOnFinishRef);
        m_luaOnFinishRef = -1;
    }
    m_field50 = 0;
}

// FUNCTION: DRIVER 0x00797CF0
void FmvFlowState::OnExit(int32_t reason) {
    (void)reason;
    if (m_isPlaying != 0) {
        StopAndCleanup();
        m_flowOwner->OnChildFinishExit28();
    }
}

// FUNCTION: DRIVER 0x00797D10
void FmvOverlayBase::Render(void *renderCtx) {
    RenderStateStack_PushLayerB(0xC);
    MoviePlayer *mp = Engine::GetSingleton()->m_moviePlayer;
    if (mp->m_isPreparing != 0 || mp->m_isPlaying != 0) {
        float h = ReadViewportVolatile(3);
        float w = ReadViewportVolatile(2);
        float y = ReadViewportVolatile(1);
        float x = ReadViewportVolatile(0);
        MovieDrawParams params;
        mp->DrawWithIdentity(renderCtx, x, y, w, h, reinterpret_cast<uint32_t>(&params), 0);
    }
    RenderStateStack_PopLayerB();
}

// FUNCTION: DRIVER 0x00797DC0
void FmvFlowState::Update() {
    if (m_isPlaying != 0) {
        MoviePlayer *mp = Engine::GetSingleton()->m_moviePlayer;
        if (m_startCallbackFired == 0) {
            if (mp->GetCurrentFrame() >= 0) {
                m_startCallbackFired = 1;
                LuaCallback_InvokeVoid(g_lua_State, m_luaOnStartRef);
                LuaCallback_ReleaseRef(g_lua_State, m_luaOnStartRef);
                m_luaOnStartRef = -1;
            }
        }
        if ((mp->m_isPreparing != 0 || mp->m_isPlaying != 0) && mp->m_completedNaturally == 0) {
            return;
        }
        StopAndCleanup();
        m_flowOwner->OnChildFinishExit28();
    } else {
        m_flowOwner->OnChildFinishExit28();
    }
}

// FUNCTION: DRIVER 0x00797FF0
FmvFlowState *FmvFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->FmvFlowState::~FmvFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// SplitScreenLobbyFlow, OnlinePauseFlow, OnlineConnectionFlow, FrontendOverlayFlow (10 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00798110
__declspec(noinline) bool SplitScreenLobbyFlowState::IsControllerConnected(int32_t padIndex) {
    int32_t status[2];
    Engine::GetInputMgr().ptr->CheckControllerStatus(padIndex, status);
    return status[0] != 0 && status[0] != 1;
}

// FUNCTION: DRIVER 0x00798450
bool SplitScreenLobbyFlowState::CheckDisconnect() {
    bool result = false;
    if (!SplitScreen_getIsDisconnectPopupShowing()) {
        Engine *eng = Engine::GetSingleton();
        IFlowOwner *flowOwner = eng->m_splitScreenFlowOwner;
        int32_t status[2];
        Engine::GetInputMgr(eng).ptr->CheckControllerStatus(0, status);
        bool connected0 = (status[0] != 0 && status[0] != 1);
        if (!connected0) {
            SplitScreenPause_SetState(2);
            flowOwner->ChangeSubState(0x3F);
            result = true;
        } else if (!IsControllerConnected(1)) {
            SplitScreenPause_SetState(3);
            flowOwner->ChangeSubState(0x3F);
            result = true;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x007984E0
bool SplitScreenLobbyFlowState::CheckPauseInput() {
    bool triggered = false;
    if (!SplitScreen_getIsDisconnectPopupShowing() && g_SplitScreenSessionActive) {
        IFlowOwner *flowOwner = Engine::GetSingleton()->m_splitScreenFlowOwner;
        if (m_pauseBtnP1.m_slot->IsPressed() && !m_pauseBtnP1.m_wasPressed) {
            SplitScreenPause_SetState(0);
            flowOwner->ChangeSubState(0x3F);
            triggered = true;
        } else if (m_pauseBtnP2.m_slot->IsPressed() && !m_pauseBtnP2.m_wasPressed) {
            SplitScreenPause_SetState(1);
            flowOwner->ChangeSubState(0x3F);
            triggered = true;
        }
    }
    m_pauseBtnP1.WriteWasPressedVolatile(m_pauseBtnP1.m_slot->IsPressed());
    m_pauseBtnP2.m_wasPressed = m_pauseBtnP2.ReadSlotVolatile()->IsPressed();
    return triggered;
}

// FUNCTION: DRIVER 0x00798570
SplitScreenLobbyFlowState::SplitScreenLobbyFlowState()
    : m_callbackA(&SplitScreenLobbyFlow_CheckPlayerDisconnect)
    , m_callbackB(&SplitScreenLobbyFlow_CheckSignOutCondition) {
    InitButtonWatcher(Engine::GetSingleton()->m_inputActionManager, &m_pauseBtnP1, 5, 0);
    InitButtonWatcher(Engine::GetSingleton()->m_inputActionManager, &m_pauseBtnP2, 5, 1);
    m_flag20 = 1;
    m_flag21 = 1;
}

// FUNCTION: DRIVER 0x007986E0
OnlinePauseFlowState::OnlinePauseFlowState() {
    m_pauseBtn = InputButtonWatcher(5, 0);
}

// FUNCTION: DRIVER 0x00798950
void OnlinePauseFlowState::Update() {
    if (m_pauseBtn.m_slot->IsPressed()) {
        bool wasPressed = m_pauseBtn.ReadWasPressedVolatile();
        if (!wasPressed) {
            Engine::GetSingleton()->m_pauseMenuFlowManager->BroadcastEvent(7, "", FlowStatePtrArg(NULL));
        }
    }
    m_pauseBtn.m_wasPressed = m_pauseBtn.m_slot->IsPressed();
}

// FUNCTION: DRIVER 0x00798A30
void OnlineConnectionFlowState::CancelToFreedrive() {
    if (m_state == 2 || m_state == 11 || m_state == 14 || m_state == 15) {
        Engine::GetSingleton()->m_loadingScreenManager->Deactivate();
    }
    m_state = 0;
    m_flowOwner->ChangeSubState(0x34);
}

// FUNCTION: DRIVER 0x007992B0
OnlineConnectionFlowState * __cdecl OnlineConnectionFlowState_Create() {
    return new OnlineConnectionFlowState();
}

// FUNCTION: DRIVER 0x00799350
bool8_t __cdecl FrontendOverlayFlow_IsOverlayActive() {
    FrontendOverlaySubSystem *sub = &Engine::GetSingleton()->m_frontendOverlayManager->m_sub;
    if (sub != NULL) {
        return sub->m_activeOverlayCount != 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00799380
bool __cdecl FrontendOverlayFlow_IsPlatformServiceBusy() {
    return Engine::GetSingleton()->m_platformUserService->IsPlatformServiceBusy();
}

// FUNCTION: DRIVER 0x008400F0
int32_t EvidenceBoardDatabase::FindBoardByHash(uint32_t hash) {
    for (uint32_t i = 0; i < m_boardCount; ++i) {
        const char *name = m_boards[i].m_name;
        if (Hash_ComputeCrc32DefaultSeed(name, static_cast<uint32_t>(strlen(name))) == hash) {
            return static_cast<int32_t>(i);
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x0085C7D0
void FlowStateMachine::ExitCurrentState() {
    static_cast<FlowStateBehaviourBase *>(m_currentState)->OnExit();
    m_currentState = 0;
}

// Zero-filled .data in PC 1.04.
bool8_t g_SplitScreenSessionActive = 0; // 0x012493F0

bool8_t g_SplitScreenMainMenuActive = 0; // 0x01249B58

// FUNCTION: DRIVER 0x00841CF0
EvidenceBoardPrompt::EvidenceBoardPrompt()
    : state(0), visible(0), alpha(0.0f), secondaryVisible(0), secondaryAlpha(0.0f),
      buttonGlyph(0xE06F), actionLabel(0x3C026) {
}

const char *g_ReplayLoadedFileFormat = "HDD:%s\\replays\\loaded.replay"; // 0x00F28AAC

struct AdvtZoneEntry;
AdvtZoneEntry *g_AdvtZoneTable = 0; // 0x014367E0
int32_t g_AdvtZoneTableCount = 0;   // 0x014367E4

// FUNCTION: DRIVER 0x0079FC20 SIZE 0x5
void GameModeManager::StopCleanupPhase() {
    m_cleanupPhase = 0;
}

// FUNCTION: DRIVER 0x0079FC30 SIZE 0x4
uint32_t GameModeManager::GetSplitScreenMissionMode() const {
    return m_splitscreenMissionMode;
}

// FUNCTION: DRIVER 0x0079FC40 SIZE 0xA
void GameModeManager::SetSplitScreenMissionMode(uint32_t mode) {
    m_splitscreenMissionMode = mode;
}

// FUNCTION: DRIVER 0x0079EA70 SIZE 0x12
AdvtZoneEntry *__cdecl AdvtZoneTable_GetEntries(int32_t *outCount) {
    *outCount = g_AdvtZoneTableCount;
    return g_AdvtZoneTable;
}
