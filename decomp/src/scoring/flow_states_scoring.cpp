#include "scoring/StatVariant.h"
#include "scoring/ScoringSystemStunts.h"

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
void FrontEndFlowState::NoOp() {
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
void **FlowStateBase::RegisterEvent(void **outHandle, int32_t eventId) {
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
    if (userSvc->GetSignInState(g_InvalidPlatformUserId) == 2) {
        if (userSvc->GetOnlineStatus(g_InvalidPlatformUserId) == 1) {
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
    if (Engine::GetSingleton()->m_platformUserService->GetActiveUserId() != g_InvalidPlatformUserId && !m_enteredFlag) {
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

// FUNCTION: DRIVER 0x007881C0
__declspec(noinline) float DriftScoring::GetBeginDriftAngle() const { return begin_drift_angle_deg; }

// FUNCTION: DRIVER 0x007881D0
__declspec(noinline) float DriftScoring::GetEndAngle() const { return end_drift_angle_deg; }

// FUNCTION: DRIVER 0x007881E0
__declspec(noinline) float DriftScoring::GetSpinOutAngle() const { return spin_out_angle_deg; }

// FUNCTION: DRIVER 0x007881F0
__declspec(noinline) float DriftScoring::GetBeginMinSpeed() const { return begin_min_speed_mps; }

// FUNCTION: DRIVER 0x00788200
__declspec(noinline) float DriftScoring::GetEndSpeed() const { return end_speed_mps; }

// FUNCTION: DRIVER 0x00788210
__declspec(noinline) void DriftScoring::SetBeginDriftAngle(float angle_deg) { begin_drift_angle_deg = angle_deg; }

// FUNCTION: DRIVER 0x00788220
__declspec(noinline) void DriftScoring::SetEndAngle(float angle_deg) { end_drift_angle_deg = angle_deg; }

// FUNCTION: DRIVER 0x00788230
__declspec(noinline) void DriftScoring::SetSpinOutAngle(float angle_deg) { spin_out_angle_deg = angle_deg; }

// FUNCTION: DRIVER 0x00788240
__declspec(noinline) void DriftScoring::SetBeginMinSpeed(float speed_mps) { begin_min_speed_mps = speed_mps; }

// FUNCTION: DRIVER 0x00788250
__declspec(noinline) void DriftScoring::SetEndSpeed(float speed_mps) { end_speed_mps = speed_mps; }

// FUNCTION: DRIVER 0x00788080
void DriftScoring::Shutdown() {}

// FUNCTION: DRIVER 0x00788260
__declspec(noinline) void DriftScoring::SetDebugGraphics(bool8_t enabled) { debug_graphics_enabled = enabled; }

// FUNCTION: DRIVER 0x00788270
__declspec(noinline) bool8_t DriftScoring::GetDebugGraphics() const { return debug_graphics_enabled; }

// FUNCTION: DRIVER 0x0078BC30
void JTurnScoring::Reset() {
    m_prevHeading = 0.0f;
    m_totalAngleChange = 0.0f;
    m_airborneTicks = 0;
    m_completionTicks = 0;
    m_active = 0;
}

// FUNCTION: DRIVER 0x0078BCE0
void HandbrakeTurnScoring::Reset() {
    m_prevHeading = 0.0f;
    m_angleTurned = 0.0f;
    m_airborneTicks = 0;
    m_active = 0;
}

// FUNCTION: DRIVER 0x0078BD90
void SpinTurnScoring::Reset() {
    m_prevHeading = 0.0f;
    m_currentAngle = 0.0f;
    m_airborneTicks = 0;
    m_graceTicks = 0;
    m_active = 0;
}

// FUNCTION: DRIVER 0x0078C090
void StuntManeuverScoring::SetBurnoutCheckEnabled(bool8_t enabled) {
    m_burnout.m_throttleDropTicks = 0;
    m_burnout.m_burnoutTicks = 0;
    m_burnout.m_armed = 0;
    m_burnout.m_active = 0;
    m_burnout.m_checkEnabled = enabled;
}

// FUNCTION: DRIVER 0x00788DC0
float JumpOverScoring::GetWidth() const {
    return narrow_gap_width;
}

// FUNCTION: DRIVER 0x00788DD0
void JumpOverScoring::SetWidth(float value) {
    narrow_gap_width = value;
}

// FUNCTION: DRIVER 0x00788DE0
float JumpOverScoring::GetTwoWheelWidth() const {
    return narrow_gap_2wheel_width;
}

// FUNCTION: DRIVER 0x00788DF0
void JumpOverScoring::SetTwoWheelWidth(float value) {
    narrow_gap_2wheel_width = value;
}

// FUNCTION: DRIVER 0x007876E0
void JumpScoring::ResetActive() {
    is_airborne = 0;
}

// FUNCTION: DRIVER 0x007879A0
void JumpScoring::Shutdown() {
    mmdk_mission_panel_2_bar = 0;
    mmdk_score_feedback_stunt_global = 0;
    is_airborne = 0;
}

// FUNCTION: DRIVER 0x007878B0
void JumpScoring::SetDare(bool8_t enabled, float distance, bool8_t reset) {
    dare_target_distance = distance;
    dare_bar_enabled = enabled;
    dare_bar_reset_per_jump = reset;
    dare_accumulated_distance = 0.0f;
}

// FUNCTION: DRIVER 0x0078B390
float ScoringSystemStunts::GetWidth(int player) {
    return jump_over[player].GetWidth();
}

// FUNCTION: DRIVER 0x0078B3B0
void ScoringSystemStunts::SetWidth(float value, int player) {
    jump_over[player].SetWidth(value);
}

// FUNCTION: DRIVER 0x0078B3D0
float ScoringSystemStunts::GetTwoWheelWidth(int player) {
    return jump_over[player].GetTwoWheelWidth();
}

// FUNCTION: DRIVER 0x0078B3F0
void ScoringSystemStunts::SetTwoWheelWidth(float value, int player) {
    jump_over[player].SetTwoWheelWidth(value);
}

// FUNCTION: DRIVER 0x0078B410
float ScoringSystemStunts::GetBeginAngle(int player) {
    return drift[player].GetBeginDriftAngle();
}

// FUNCTION: DRIVER 0x0078B430
void ScoringSystemStunts::SetBeginAngle(float value, int player) {
    drift[player].SetBeginDriftAngle(value);
}

// FUNCTION: DRIVER 0x0078B460
float ScoringSystemStunts::GetEndAngle(int player) {
    return drift[player].GetEndAngle();
}

// FUNCTION: DRIVER 0x0078B480
void ScoringSystemStunts::SetEndAngle(float value, int player) {
    drift[player].SetEndAngle(value);
}

// FUNCTION: DRIVER 0x0078B4B0
float ScoringSystemStunts::GetSpinOutAngle(int player) {
    return drift[player].GetSpinOutAngle();
}

// FUNCTION: DRIVER 0x0078B4D0
void ScoringSystemStunts::SetSpinOutAngle(float value, int player) {
    drift[player].SetSpinOutAngle(value);
}

// FUNCTION: DRIVER 0x0078B500
float ScoringSystemStunts::GetBeginMinSpeed(int player) {
    return drift[player].GetBeginMinSpeed();
}

// FUNCTION: DRIVER 0x0078B520
void ScoringSystemStunts::SetBeginMinSpeed(float value, int player) {
    drift[player].SetBeginMinSpeed(value);
}

// FUNCTION: DRIVER 0x0078B550
float ScoringSystemStunts::GetEndSpeed(int player) {
    return drift[player].GetEndSpeed();
}

// FUNCTION: DRIVER 0x0078B570
void ScoringSystemStunts::SetEndSpeed(float value, int player) {
    drift[player].SetEndSpeed(value);
}

// FUNCTION: DRIVER 0x0078B5A0
void ScoringSystemStunts::SetDebugGraphics(bool8_t value, int player) {
    drift[player].SetDebugGraphics(value);
}

// FUNCTION: DRIVER 0x0078B5C0
bool8_t ScoringSystemStunts::GetDebugGraphics(int player) {
    return drift[player].GetDebugGraphics();
}

// FUNCTION: DRIVER 0x0078B690
void ScoringSystemStunts::SetEnableFeedback(bool8_t value) {
    enable_feedback = value;
}

// FUNCTION: DRIVER 0x0078B6E0
void ScoringSystemStunts::SetPlayerVehicle(int index, GameVehicle *vehicle) {
    player_vehicles[index] = vehicle;
}

// FUNCTION: DRIVER 0x00788280
void DriftScoring::SetDare(bool8_t enabled, float distance) {
    dare_bar_enabled = enabled;
    dare_target_distance = distance;
}

// FUNCTION: DRIVER 0x004FC620
StatVariant::StatVariant(int32_t v) : type_tag(1) {
    value.i = v;
}

// FUNCTION: DRIVER 0x004FC660
StatVariant::~StatVariant() {}

// FUNCTION: DRIVER 0x004FC680
StatVariant &StatVariant::operator=(const StatVariant &other) {
    type_tag = other.type_tag;
    switch (type_tag) {
    case 1: value.i = other.value.i; break;
    case 2: value.f = other.value.f; break;
    }
    return *this;
}


// FUNCTION: DRIVER 0x004FC6F0
bool StatVariant::GreaterThan(const StatVariant *rhs) const {
    switch (type_tag) {
    case 1: return value.i > rhs->value.i;
    case 2: return value.f > rhs->value.f;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004FC730 SIZE 0x3F
bool StatVariant::GreaterOrEqual(const StatVariant *rhs) const {
    switch (type_tag) {
    case 1: return value.i >= rhs->value.i;
    case 2: return value.f >= rhs->value.f;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004FC770
bool StatVariant::LessThan(const StatVariant *rhs) const {
    switch (type_tag) {
    case 1: return value.i < rhs->value.i;
    case 2: return value.f < rhs->value.f;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004FC7B0 SIZE 0x3F
bool StatVariant::LessOrEqual(const StatVariant *rhs) const {
    switch (type_tag) {
    case 1: return value.i <= rhs->value.i;
    case 2: return value.f <= rhs->value.f;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004FC7F0 SIZE 0x43
bool StatVariant::Equals(const StatVariant *rhs) const {
    switch (type_tag) {
    case 1: return value.i == rhs->value.i;
    case 2: return value.f == rhs->value.f;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004FC840 SIZE 0x4A
float StatVariant::DivideToFloat(const StatVariant *rhs) const {
    float result = 0.0f;
    switch (type_tag) {
    case 1: result = static_cast<float>(value.i / rhs->value.i); break;
    case 2: result = value.f / rhs->value.f; break;
    }
    return result;
}

// FUNCTION: DRIVER 0x004FC890
void StatVariant::GetInt(int32_t *out) const {
    *out = value.i;
}

// FUNCTION: DRIVER 0x004FC8A0
void StatVariant::GetFloat(float *out) const {
    *out = value.f;
}

// FUNCTION: DRIVER 0x004FC900
StatVariant::StatVariant(const StatVariant &other) : type_tag(0) {
    type_tag = other.type_tag;
    switch (type_tag) {
    case 1: value.i = other.value.i; break;
    case 2: value.f = other.value.f; break;
    }
}

// FUNCTION: DRIVER 0x004FC930 SIZE 0x48
StatVariant *StatVariant::Subtract(StatVariant *out, const StatVariant *rhs) const {
    int32_t tag = type_tag;
    out->type_tag = 0;
    switch (tag) {
    case 1: {
        int32_t difference = value.i - rhs->value.i;
        out->type_tag = 1;
        out->value.i = difference;
        break;
    }
    case 2: {
        float difference = value.f - rhs->value.f;
        out->type_tag = 2;
        out->value.f = difference;
        break;
    }
    }
    return out;
}

// FUNCTION: DRIVER 0x004FC980 SIZE 0xAD
StatVariant *StatVariant::AbsDiff(StatVariant *out, const StatVariant *rhs) const {
    bool greater = false;
    switch (type_tag) {
    case 1: greater = value.i > rhs->value.i; break;
    case 2: greater = value.f > rhs->value.f; break;
    }
    if (greater) {
        int32_t tag = type_tag;
        out->type_tag = 0;
        switch (tag) {
        case 1: {
            int32_t difference = value.i - rhs->value.i;
            out->type_tag = 1;
            out->value.i = difference;
            break;
        }
        case 2: {
            float difference = value.f - rhs->value.f;
            out->type_tag = 2;
            out->value.f = difference;
            break;
        }
        }
    } else {
        int32_t tag = rhs->type_tag;
        out->type_tag = 0;
        switch (tag) {
        case 1: {
            int32_t difference = rhs->value.i - value.i;
            out->type_tag = 1;
            out->value.i = difference;
            break;
        }
        case 2: {
            float difference = rhs->value.f - value.f;
            out->type_tag = 2;
            out->value.f = difference;
            break;
        }
        }
    }
    return out;
}

// Zero-filled .data in PC 1.04.
uint8_t g_BootSyncFlagInstance = 0; // 0x01435BA0
bool8_t g_PauseMenuActiveFlag = 0; // 0x01435CF0

// PC 1.04 zero-filled storage.
uint8_t *g_BootSyncFlagPtr = 0; // 0x01435BA4
