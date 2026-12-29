#include "scoring/FlowStatesScoring.h"

// =========================================================================
// Scoring (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0078D670
void BoostScoring::Reset() {
    if (m_hudPromptHandle != -1) {
        Engine::GetSingleton()->m_gamerTagManager->RemovePrompt(m_hudPromptHandle, 1);
    }
    m_accumulatedWp = 0.0f;
    m_activeTimeSec = 0.0f;
    m_hudPromptHandle = -1;
}

// FUNCTION: DRIVER 0x0078D9B0
void StuntManeuverScoring::Update(GameVehicleHandle vehicle, uint32_t wheelsInContact) {
    VehicleDynamics *dyn;
    vehicle.ptr->GetVehicleDynamicsConst(&dyn);
    if (dyn != NULL) {
        m_jturn.Update(vehicle.ptr, wheelsInContact);
        m_handbrakeTurn.Update(vehicle.ptr, wheelsInContact);
        m_spinTurn.Update(vehicle.ptr, wheelsInContact);
        m_barrelRoll.Update(vehicle.ptr, wheelsInContact);
        m_boost.Update(vehicle.ptr);
        if (m_burnout.m_checkEnabled) {
            m_burnout.Update(vehicle.ptr);
        }
    }
}

// FUNCTION: DRIVER 0x0078DA30
BoostScoring::BoostScoring() {
    Reset();
}

// FUNCTION: DRIVER 0x0078DA80
StuntManeuverScoring::StuntManeuverScoring() {
    Reset();
}

// =========================================================================
// CreditsFlowState (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0078DF70
void CreditsFlowState::Stop() {
    m_credits.Stop();
    m_playbackState = 2;
}

// FUNCTION: DRIVER 0x0078DF90
CreditsFlowState::~CreditsFlowState() {
}

// FUNCTION: DRIVER 0x0078DFC0
CreditsFlowState::CreditsFlowState()
    : m_playbackState(3) {
}

// FUNCTION: DRIVER 0x0078E260
CreditsFlowState *CreditsFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->CreditsFlowState::~CreditsFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// FlowState_NoOp & FrontEndFlowState (7 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0078E2F0
void __cdecl FlowState_NoOp() {
}

// FUNCTION: DRIVER 0x0078E300
FrontEndFlowState::~FrontEndFlowState() {
    m_fsm.UnregisterStateService(0x2D);
    m_fsm.UnregisterStateService(0x2A);
    m_fsm.UnregisterStateService(0x29);
}

// FUNCTION: DRIVER 0x0078E340
FrontEndFlowState::FrontEndFlowState()
    : m_stateFlag164(0) {
    void *handle;
    m_fsm.RegisterStateService(&handle, 0x29, this);
    m_fsm.RegisterStateService(&handle, 0x2A, this);
    m_fsm.RegisterStateService(&handle, 0x2D, this);
}

__forceinline bool FrontEndFlowState::IsSpoolReadyInner() {
    bool ready = true;
    SpoolSystem *spool = Engine::GetSingleton()->m_spoolSystem;
    if (spool != NULL) {
        uint32_t stalled = spool->IsStalled();
        ready = (stalled == 2 || stalled == 4);
    }
    if (!Engine::GetSingleton()->m_asyncFChunkLoader->m_isBusy && ready) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0078E4B0
bool FrontEndFlowState::IsSpoolReady() {
    ScopedGraphicsPoolStack poolGuard(0, 0, 0, 0);
    return IsSpoolReadyInner();
}

// FUNCTION: DRIVER 0x0078E660
void FrontEndFlowState::UnloadGuiFrontEndChunk() {
    Engine::GetSingleton()->m_asyncFChunkLoader->ReleaseRequest(&m_guiFrontEndChunkHandle);
    Engine::GetSingleton()->m_spoolSystem->RequestShutdown();
}

// FUNCTION: DRIVER 0x0078E7E0
void **FrontEndFlowState::RegisterEvent(void **outHandle, int32_t eventId) {
    m_fsm.RegisterStateService(outHandle, eventId, this);
    return outHandle;
}

// FUNCTION: DRIVER 0x0078E880
FrontEndFlowState *FrontEndFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->FrontEndFlowState::~FrontEndFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// LuaSessionFlowState (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0078E910
LuaSessionFlowState::~LuaSessionFlowState() {
    if (g_lua_State != NULL) {
        DeleteLuaState();
    }
}

// FUNCTION: DRIVER 0x0078EAA0
LuaSessionFlowState *LuaSessionFlowState::ScalarDeletingDtor(uint8_t flags) {
    this->LuaSessionFlowState::~LuaSessionFlowState();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// =========================================================================
// FrontEndMenuFlowState & Language Vars (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0078F520
void FrontEndMenuFlowState::OnExit() {
    m_fsm.ExitCurrentState();
    UnregisterMenuEvent(0x2B);
    UnregisterMenuEvent(0x2C);
    AsyncSpoolJobManager_CancelAll();
    Engine::GetSingleton()->m_gameSoundManager->OnMenuExitStub();
    Engine::GetSingleton()->m_pauseMenuFlowManager->UnregisterState(&m_pauseRegistrationMember);
    Engine::GetSingleton()->m_onlineNewsService->OnMenuExitStub();
    Engine::GetSingleton()->m_frontEndSplashController->OnExit();
}

// FUNCTION: DRIVER 0x0078F770
void __cdecl FrontEndMenu_SyncSpokenLanguageVars(int32_t languageIndex) {
    MenuController *ctrl = static_cast<MenuController *>(MenuRegistry_GetControllerById(5));
    if (ctrl != NULL) {
        ctrl->SetIntVar("spokenLanguageSelected", languageIndex);
        ctrl->SetIntVar("spokenLanguageSavedSelection", languageIndex);
        int32_t state = 0;
        if (languageIndex > 5) {
            state = languageIndex - 5;
        }
        ctrl->SetIntVar("currentSpokenMenuState", state);
        ctrl->SetIntVar("spokenLanguageSavedState", state);
    }
}

// FUNCTION: DRIVER 0x0078F7E0
void __cdecl FrontEndMenu_SyncTextLanguageVars(int32_t languageIndex) {
    MenuController *ctrl = static_cast<MenuController *>(MenuRegistry_GetControllerById(5));
    if (ctrl != NULL) {
        ctrl->SetIntVar("textLanguageSelected", languageIndex);
        ctrl->SetIntVar("textLanguageSavedSelection", languageIndex);
        int32_t state = 0;
        if (languageIndex > 5) {
            state = languageIndex - 5;
        }
        ctrl->SetIntVar("currentTextlangMenuState", state);
        ctrl->SetIntVar("textLanguageSavedState", state);
    }
}

// =========================================================================
// TitleScreenFlowState (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007901A0
bool TitleScreenSubState::HasActiveOnlineSession() {
    PlatformUserService *userSvc = Engine::GetSingleton()->m_platformUserService;
    if (userSvc->GetSignInState(g_InvalidUserId) == 2) {
        if (userSvc->GetOnlineStatus(g_InvalidUserId) == 1) {
            OnlineSessionBaseManager *sessionMgr = Engine::GetSingleton()->m_onlineSessionBaseManager;
            int32_t state = sessionMgr->m_inviteState;
            if (state != 0 && state != 3 && state != 1) {
                // The title screen tests AL even though the callee returns an int.
                if (static_cast<bool8_t>(sessionMgr->CanProceedFromTitleScreen()) &&
                    sessionMgr->m_pendingInviteUserId == userSvc->m_activeUserId) {
                    return true;
                }
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00790230
void TitleScreenSubState::ActivateFrontEndMenu() {
    if (!m_activated) {
        m_activated = 1;
        m_menuController = static_cast<FrontEndMenuController *>(MenuRegistry_GetControllerById(5));
        if (m_menuController != NULL) {
            m_menuController->OnReturnFromGameplay();
        }
        PresenceParams params;
        PresenceService *ps = Engine::GetSingleton()->m_presenceService;
        ps->SetLocalUserRawPresence(2, params);
        Engine::GetSingleton()->m_gameSoundManager->EnterFrontendAudio();
    }
}

// FUNCTION: DRIVER 0x007902C0
void TitleScreenSubState::Update() {
    if (!HasActiveOnlineSession()) {
        ActivateFrontEndMenu();
    }
}

// FUNCTION: DRIVER 0x00790370
void TitleScreenFlowState::OnEnter() {
    m_enteredFlag = 0;
    MenuController *ctrl10 = static_cast<MenuController *>(MenuRegistry_GetControllerById(10));
    if (ctrl10 != NULL) {
        ctrl10->m_flag1D = 0;
    }
    if (Engine::GetSingleton()->m_platformUserService->GetActiveUserId() != g_InvalidUserId && !m_enteredFlag) {
        m_flowOwner->OnChildTransition24();
        g_TitleScreenEnteredFlag = 1;
        return;
    }
    m_menuController = static_cast<FrontEndMenuController *>(MenuRegistry_GetControllerById(5));
    if (m_menuController != NULL) {
        m_menuController->ReturnToPressStart();
    }
    m_state50 = 0;
    ReplaySystem::InvalidateLiveReplayFile();
    g_TitleScreenEnteredFlag = 1;
}

// =========================================================================
// ProfileTaskManager, ScriptLoadTask, BootSync (5 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007905F0
uint8_t ProfileTaskManager::EnqueueSignInCallback(
    CallbackTrackerList *cbList, void *cbObj, void *cbFn, uint32_t signInArg) {
    ReplayCallbackHandle handle;
    handle.Bind(cbObj, cbFn, cbList);
    return EnqueueProfileSignIn(&handle, signInArg);
}

// FUNCTION: DRIVER 0x00790640
ScriptLoadTask *ScriptLoadTask::ScalarDeletingDtor(uint8_t flags) {
    this->ScriptLoadTask::~ScriptLoadTask();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00790670
ScriptLoadTask * __cdecl ScriptLoadTask_Create() {
    return new ScriptLoadTask();
}

static inline SingletonDestructorNode *&GetSingletonDestructorListHead() {
    static SingletonDestructorNode *s_head =
        (atexit(&SingletonRegistry_RunDestructors), static_cast<SingletonDestructorNode *>(NULL));
    return s_head;
}

// FUNCTION: DRIVER 0x007907E0
__declspec(noinline) uint8_t * __cdecl BootSyncFlag_GetInstance() {
    g_BootSyncFlagTeardownNode.m_fn = &BootSyncFlag_Teardown;
    g_BootSyncFlagTeardownNode.m_next = GetSingletonDestructorListHead();
    GetSingletonDestructorListHead() = &g_BootSyncFlagTeardownNode;
    return &g_BootSyncFlagInstance;
}

// FUNCTION: DRIVER 0x00791720
void __cdecl BootSync_RunAsyncTaskBlocking(AsyncTaskHandle task) {
    if (g_BootSyncFlagPtr == NULL) {
        g_BootSyncFlagPtr = BootSyncFlag_GetInstance();
    }
    if (*g_BootSyncFlagPtr != 0) {
        while (!task.ptr->IsStep1Complete()) {
            LoadingPump_TickOnce();
        }
        task.ptr->BeginStep2();
        while (!task.ptr->IsStep2Complete()) {
            LoadingPump_TickOnce();
        }
    }
}

// =========================================================================
// Engine_ReleaseServiceSlot & ShiftAsrdAtrdOwner & initialise (6 functions)
// =========================================================================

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

// FUNCTION: DRIVER 0x00791790
void __cdecl Engine_ReleaseServiceSlot_0059F770(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<SpoolCentreManager>(slotIndex);
}

// FUNCTION: DRIVER 0x00791810
void __cdecl Engine_ReleaseServiceSlot_0048AF80(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<LevelChunkLoader>(slotIndex);
}

// FUNCTION: DRIVER 0x00791890
void __cdecl Engine_ReleaseServiceSlot_006B5CF0(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<EngineServiceNoOp>(slotIndex);
}

// FUNCTION: DRIVER 0x00791910
void __cdecl Engine_ReleaseServiceSlot_00861710(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<AnimResourceBanks>(slotIndex);
}

// FUNCTION: DRIVER 0x007919F0
void __cdecl ShiftAsrdAtrdOwner_ReleaseService(int32_t slotIndex) {
    ReleaseEngineServiceSlotImpl<ShiftAsrdAtrdOwner>(slotIndex);
}

// FUNCTION: DRIVER 0x00791A70
void InitialiseState::SetAllLoadingComplete(bool8_t complete) {
    m_allLoadingComplete = complete;
}

// =========================================================================
// PauseFlowWatcher & PauseMenuFlowState (10 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00792640
PauseFlowWatcher * __cdecl PauseFlowWatcher_Create() {
    return new PauseFlowWatcher();
}

// FUNCTION: DRIVER 0x007926A0
void PauseMenuFlowState::FinishExit() {
    m_flowOwner->OnChildFinishExit28();
}

// FUNCTION: DRIVER 0x007926B0
void PauseMenuFlowState::CloseSubmenuAndResume(bool8_t notifyOwner) {
    InputControllers_FlushState();
    ChangeSubState(0x3C);
    if (notifyOwner) {
        m_flowOwner->OnChildFinishExit28();
    }
}

// FUNCTION: DRIVER 0x007926E0
inline PauseMenuFlowState::~PauseMenuFlowState() {
    m_fsm.UnregisterStateService(0x3E);
    m_fsm.UnregisterStateService(0x3D);
    m_fsm.UnregisterStateService(0x3C);
}

// FUNCTION: DRIVER 0x00792720
PauseMenuFlowState::PauseMenuFlowState()
    : m_isPausedActive(0)
    , m_returnToPauseMenuFlag(0) {
    void *handle;
    m_fsm.RegisterStateService(&handle, 0x3C, this);
    m_fsm.RegisterStateService(&handle, 0x3D, this);
    m_fsm.RegisterStateService(&handle, 0x3E, this);
}

// FUNCTION: DRIVER 0x00792B60
void PauseMenuFlowState::TriggerGarageOrShop(int32_t garageOrShopId) {
    Engine::GetSingleton()->m_pauseMapFlowState->PrepareEnter(garageOrShopId);
    Engine::GetSingleton()->m_gamerTagManager->SetHudVariable("Loading", "iLoading", 4);
    m_returnToPauseMenuFlag = g_PauseMenuActiveFlag;
    ChangeSubState(0x3D);
}

// FUNCTION: DRIVER 0x00792BD0
void PauseMenuFlowState::EnterGarageShop(int32_t unused) {
    (void)unused;
    Engine::GetSingleton()->m_pauseMapFlowState->RequestExit();
    Engine::GetSingleton()->m_gamerTagManager->SetHudVariable("Loading", "iLoading", 4);
}

// FUNCTION: DRIVER 0x00792C20
void PauseMenuFlowState::EnterEvidenceBoard(bool8_t modeFlag) {
    m_returnToPauseMenuFlag = g_PauseMenuActiveFlag;
    EvidenceBoardFlowState *eboard = Engine::GetSingleton()->m_eboardManager;
    eboard->m_playDebriefIntro = modeFlag;
    eboard->m_flag2DE1 = modeFlag;
    ChangeSubState(0x3E);
}

// FUNCTION: DRIVER 0x00792C70
void PauseMenuFlowState::EnterEvidenceBoardActiveMission(bool8_t modeFlag) {
    Engine *eng = Engine::GetSingleton();
    uint32_t idx = eng->m_profileManager->m_activeBlob.m_progression.m_activeMissionIndex;
    eng->m_eboardManager->SetSelectedIndex(idx);
    EnterEvidenceBoard(modeFlag);
}

// FUNCTION: DRIVER 0x00792CF0
void PauseMenuFlowState::ExitEvidenceBoard() {
    Engine::GetSingleton()->m_profileManager->m_activeBlob.m_progression.m_eboardFlags &= ~1u;
    InputControllers_FlushState();
    ChangeSubState(0x3C);
    Engine::GetSingleton()->m_commentaryManager->m_eboardActiveFlag = 0;
    if (!m_returnToPauseMenuFlag) {
        m_flowOwner->OnChildFinishExit28();
    }
}
