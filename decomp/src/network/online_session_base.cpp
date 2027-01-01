#include "common/PlatformUserId.h"
#include "network/MatchmakingScoreTracker.h"
#include "network/OnlineSessionBase.h"

StdRaiseHandlerFn g_StdRaiseHandler; // 0x01224910
void *g_QuazalMemoryManager;
bool8_t g_QuazalMutexBypassFlag;

// =========================================================================
// OnlineDialogCallbackHandle & ErrorMessageManager::OpenConnectingAscii (2)
// =========================================================================

// FUNCTION: DRIVER 0x004A5B40
OnlineDialogCallbackHandle::OnlineDialogCallbackHandle(
    OnlineAccessManager *target,
    OnlineAccessOverlayCbFn memberFn,
    CallbackTrackerList *tracker)
{
    m_tracker = 0;
    m_target = 0;
    m_thunk = 0;
    memset(m_context, 0, sizeof(m_context));
    Clear();
    if (tracker != 0) {
        tracker->RegisterHandle(this);
        m_tracker = tracker;
    }
    m_target = target;
    memcpy(m_context, &memberFn, sizeof(memberFn));
    m_thunk = &OnlineDialogCallback_DispatchMemberEvent;
}

static __forceinline void AsciiToWideCopy(uint16_t *dst, const char *src, int32_t maxChars) {
    if (src == 0) {
        *dst = 0;
        return;
    }
    while (*src != '\0' && --maxChars != 0) {
        *dst++ = static_cast<uint16_t>(*src++);
    }
    *dst = 0;
}

// FUNCTION: DRIVER 0x004A5DD0
uint32_t ErrorMessageManager::OpenConnectingAscii(
    uint32_t priority,
    CallbackTrackerList *tracker,
    OnlineAccessManager *owner,
    OnlineAccessOverlayCbFn callbackFn,
    const char *title,
    const char *body,
    bool8_t allowCancel)
{
    OnlineDialogCallbackHandle cb(owner, callbackFn, tracker);
    uint16_t wideTitle[256];
    uint16_t wideBody[1024];
    AsciiToWideCopy(wideTitle, title, 256);
    AsciiToWideCopy(wideBody, body, 1024);
    return OpenConnecting(priority, cb, wideTitle, wideBody, allowCancel);
}

// =========================================================================
// OnlineAccessManager::ScalarDeletingDtor (1)
// =========================================================================

// FUNCTION: DRIVER 0x004A6030
OnlineAccessManager *OnlineAccessManager::ScalarDeletingDtor(uint8_t flags) {
    this->OnlineAccessManager::~OnlineAccessManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// QuazalRefPtr (2)
// =========================================================================

// FUNCTION: DRIVER 0x004A6080
void *QuazalRefPtr::GetOrNull() const {
    if (m_holder != 0) {
        return m_holder->m_ptr;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004A6090
bool QuazalRefPtr::IsValid() const {
    return m_holder != 0;
}

// =========================================================================
// StdExtException (4)
// =========================================================================

// FUNCTION: DRIVER 0x004A60A0
const char *StdExtException::what() const {
    return (m_what != 0) ? m_what : "unknown exception";
}

// FUNCTION: DRIVER 0x004A60B0
void StdExtException::_Raise() const {
    if (g_StdRaiseHandler != 0) {
        (*g_StdRaiseHandler)(*this);
    }
    _Doraise();
    NullSub_Ret_0x00598590(*this);
}

// FUNCTION: DRIVER 0x004A60E0
StdExtException::~StdExtException() {
}

// FUNCTION: DRIVER 0x004A60F0
StdExtException *StdExtException::ScalarDeletingDtor(uint8_t flags) {
    this->StdExtException::~StdExtException();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// QuazalMemoryManager / QuazalScopedLock / QuazalObject Subobjects (5)
// =========================================================================

// FUNCTION: DRIVER 0x004A6110
void * __cdecl QuazalMemoryManager_EnsureInitialized() {
    if (g_QuazalMemoryManager == 0) {
        return QuazalMemoryManager_Init();
    }
    return g_QuazalMemoryManager;
}

// FUNCTION: DRIVER 0x004A6120
QuazalScopedLock::QuazalScopedLock(QuazalMutex *mutex) {
    m_locked = 1;
    m_mutex = mutex;
    if (!g_QuazalMutexBypassFlag) {
        mutex->Lock();
    }
}

// FUNCTION: DRIVER 0x004A6150
void QuazalScopedLock::Release() {
    if (m_locked) {
        if (!g_QuazalMutexBypassFlag) {
            m_mutex->Unlock();
        }
        m_locked = 0;
    }
}

// FUNCTION: DRIVER 0x004A6170
void *QuazalObjectWithSubobjects::GetSubobject150() {
    return &m_subobject150;
}

// FUNCTION: DRIVER 0x004A6180
void *QuazalObjectWithSubobjects::GetSubobject2A0() {
    return &m_subobject2A0;
}

// =========================================================================
// QpcTimestamp & RepeatTimer (2)
// =========================================================================

// FUNCTION: DRIVER 0x004A6190
QpcTimestamp::QpcTimestamp(float seconds) {
    m_ticks = static_cast<int64_t>(Qpc_GetCachedFreqFloat() * seconds);
}

// FUNCTION: DRIVER 0x004A61E0
RepeatTimer::RepeatTimer(float intervalSeconds) {
    m_intervalTicks = static_cast<int64_t>(Qpc_GetCachedFreqFloat() * intervalSeconds);
    Reset(0);
}

// =========================================================================
// PartyBusManager & PartySessionService Helpers (2)
// =========================================================================

// FUNCTION: DRIVER 0x004A6240
void PartyBusManager::SelectRandomUnlockedPlaylist() {
    uint32_t count = GetUnlockedPlaylistCount();
    uint64_t qpc;
    QueryPerformanceCounter(&qpc);
    m_rng.Seed(static_cast<uint32_t>(qpc));
    m_selectedPlaylistIdx = (m_rng.Random() % count) + 1;
}

// FUNCTION: DRIVER 0x004A6290
int32_t PartySessionService::IsIdleOrDisconnected() {
    if (m_partyState != 0 && m_partyState != 6) {
        return 0;
    }
    return 1;
}

// =========================================================================
// OnlineSessionBaseManager (30)
// =========================================================================

// FUNCTION: DRIVER 0x004A62B0
void OnlineSessionBaseManager::ResetToIdleOrLanInit() {
    if (m_onlineSessionActive == 2) {
        m_sessionState = 1;
    } else if (m_sessionState != 0) {
        m_sessionState = 0;
    }
}

// FUNCTION: DRIVER 0x004A62D0
void OnlineSessionBaseManager::EnterState23() {
    m_sessionState = 0x23;
}

// FUNCTION: DRIVER 0x004A62F0
void OnlineSessionBaseManager::EnterState16_Disconnect() {
    m_sessionState = 0x16;
}

// FUNCTION: DRIVER 0x004A6300
void OnlineSessionBaseManager::BeginLANSearch() {
    m_sessionState = 0x1C;
}

// FUNCTION: DRIVER 0x004A6310
bool OnlineSessionBaseManager::ConfirmPendingInvite(int32_t userId) {
    if (m_inviteData.m_userId == userId) {
        m_inviteState = 3;
        m_field40 = 1;
        return true;
    }
    ResetInvite();
    return false;
}

// FUNCTION: DRIVER 0x004A6360
void OnlineSessionBaseManager::OnConfigLoaded() {
    if (m_sessionState == 3) {
        m_sessionState = 0x10;
    } else {
        m_sessionState = 4;
        if (m_onlineSessionActive != 0) {
            Engine::Get()->m_loadingScreenManager->SetStatusComplete();
            if (!Engine::Get()->m_matchmakingSearchMgr->LoadBandConfigFromLua() ||
                !Engine::Get()->m_netZSessionManager->LoadSyncConfigFromLua()) {
                m_sessionState = 0x10;
            }
        }
    }
    if (m_onlineSessionActive != 0 || Engine::Get()->m_splitScreenManager->m_splitscreenEnabled != 0) {
        if (!m_flag9A) {
            Engine::Get()->m_partyBusManager->OnConfigLoaded();
        }
    }
}

// FUNCTION: DRIVER 0x004A6430
bool8_t OnlineSessionBaseManager::ShouldUseLanguageFilter() {
    switch (m_currentSearchAttempt) {
    case 1:
        return Engine::Get()->m_onlineGameConfig->GetBoolConfig("Matchmaking", "UseLanguageOn1stQuery");
    case 2:
        return Engine::Get()->m_onlineGameConfig->GetBoolConfig("Matchmaking", "UseLanguageOn2ndQuery");
    case 3:
        return Engine::Get()->m_onlineGameConfig->GetBoolConfig("Matchmaking", "UseLanguageOn3rdQuery");
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x004A64C0
bool OnlineSessionBaseManager::IsInPartySession() {
    return Engine::Get()->m_partySessionService->m_partyState > 3;
}

// FUNCTION: DRIVER 0x004A64F0
int32_t OnlineSessionBaseManager::IsLANGame() {
    MatchmakingSearchMgr *mgr = Engine::Get()->m_matchmakingSearchMgr;
    if (QuazalLanManager::GetInstance()->IsLanActive() || mgr->m_opState == 0xD) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004A6530
bool8_t OnlineSessionBaseManager::IsSessionHostOrOffline() {
    if (m_onlineSessionActive != 0) {
        Engine::Get();
        return QuazalSessionHostCheck::IsSessionHost() == 1;
    }
    return 1;
}

// FUNCTION: DRIVER 0x004A6560
void OnlineSessionBaseManager::HandlePartyDisband() {
    if (m_sessionState != 0x28 && m_sessionState != 0x29 && m_sessionState != 0xB) {
        if (Engine::Get()->m_quazalSessionBrowser->m_browserState != 0) {
            Engine::Get()->m_quazalSessionBrowser->AbortAndResetState();
        }
        m_sessionState = 0x28;
        m_isBusyTransitioning = 0;
        if (!m_inConnectionTransition) {
            if (!Engine::GetPartySessionServiceFrom(Engine::Get()).ptr->m_isPartyLeader) {
                NetworkEvent ev;
                ev.m_eventId = 0x10;
                NetworkEventListeners_Broadcast(&ev);
            }
        }
        Engine::Get()->m_partySessionService->ResetReadyList();
    }
}

// FUNCTION: DRIVER 0x004A6620
void OnlineSessionBaseManager::SendPeerKickPacket(const PeerSlotRef *peer) {
    NetMsgPeerKick msg;
    NetMessenger *messenger = Engine::Get()->m_netMessenger;
    _ReadWriteBarrier();
    messenger->SendPacketToPlayer(peer->m_playerId, &msg, 1, 1);
}

// FUNCTION: DRIVER 0x004A6670
void OnlineSessionBaseManager::HandleDisconnectQuit() {
    Engine::Get()->m_partyBusManager->OnDisconnectQuit();
    Engine::Get()->m_gameplayTracking->MarkQuitReasonDisconnect();
}

// FUNCTION: DRIVER 0x004A66E0
void OnlineSessionBaseManager::LeaveMatchSession(bool flag) {
    Engine::Get()->m_quazalSessionBrowser->LeaveAndResetCallContext();
    if (m_sessionState == 0xF) {
        m_sessionState = 0xC;
        m_isBusyTransitioning = 0;
    }
    Engine::GetServiceRef(&Engine::m_gameplayTracking).ptr->StopLobbyTimer(flag);
}

// FUNCTION: DRIVER 0x004A6740
void OnlineSessionBaseManager::ShutdownAllSessions() {
    Engine::GetServiceRef(&Engine::m_matchmakingSearchMgr).ptr->LeaveSession(false);
    Engine::GetServiceRef(&Engine::m_partySessionService).ptr->LeaveParty(false);
    Engine::GetServiceRef(&Engine::m_quazalSessionBrowser).ptr->LeaveAndResetCallContext();
    m_sessionState = 0xB;
    m_isBusyTransitioning = 0;
}

// FUNCTION: DRIVER 0x004A67C0
void OnlineSessionBaseManager::LeaveToShutdown() {
    if (m_sessionState == 0xF || m_sessionState == 0xD) {
        LeaveMatchSession(true);
    } else {
        if (Engine::Get()->m_quazalSessionBrowser->m_browserState != 0) {
            Engine::Get()->m_quazalSessionBrowser->AbortAndResetState();
            Engine::Get()->m_netZSessionManager->ShutdownSession();
        }
    }
    Engine::GetServiceRef(&Engine::m_partySessionService).ptr->LeaveParty(false);
    m_sessionState = 0xB;
    m_isBusyTransitioning = 0;
}

// FUNCTION: DRIVER 0x004A6850
void OnlineSessionBaseManager::JoinLANSession(int32_t index) {
    QuazalSessionBrowser *browser = Engine::Get()->m_quazalSessionBrowser;
    _ReadWriteBarrier();
    browser->JoinLanSessionByIndex(index);
    m_sessionState = 0x2C;
    m_isBusyTransitioning = 1;
}

// FUNCTION: DRIVER 0x004A6890
void OnlineSessionBaseManager::LeaveToState1B() {
    Engine::Get()->m_quazalSessionBrowser->LeaveAndResetCallContext();
    m_sessionState = 0x1B;
}

// FUNCTION: DRIVER 0x004A68C0
void OnlineSessionBaseManager::ShutdownForModeChange(bool flag) {
    if (Engine::GetServiceRef(&Engine::m_splitScreenManager).ptr->m_splitscreenEnabled != 0) {
        CallLuaFunction("closeSplitscreenIntro", ">");
    }
    if (m_onlineSessionActive != 0) {
        Engine::GetServiceRef(&Engine::m_gameplayTracking).ptr->StopLobbyTimer(true);
    }
    Engine::GetServiceRef(&Engine::m_quazalSessionBrowser).ptr->LeaveAndResetCallContext();
    if (m_onlineSessionActive != 0) {
        Engine::GetServiceRef(&Engine::m_matchmakingSearchMgr).ptr->LeaveSession(flag);
        Engine::GetServiceRef(&Engine::m_partySessionService).ptr->LeaveParty(flag);
    }
    *reinterpret_cast<volatile bool8_t *>(&m_isBusyTransitioning) = 1;
    *reinterpret_cast<volatile int32_t *>(&m_sessionState) = 0x2F;
}

// FUNCTION: DRIVER 0x004A69A0
int32_t OnlineSessionBaseManager::CanProceedFromTitleScreen() {
    bool8_t loadingActive = 0;
    if (Engine::Get()->m_loadingScreenManager != 0) {
        loadingActive = Engine::Get()->m_loadingScreenManager->m_isActive;
    }

    bool8_t cloudUploading = 0;
    if (Engine::Get()->m_replayCloudUploader != 0) {
        cloudUploading = (Engine::Get()->m_replayCloudUploader->m_uploadFsmState != 3);
    }

    bool8_t dialogOrProfileBusy = 0;
    FrontendOverlayManager *overlay = Engine::Get()->m_frontendOverlayManager;
    if (overlay != 0 && overlay->GetErrorMessageManager() != 0) {
        dialogOrProfileBusy = (overlay->m_errorMsgMgr.HasPriority4Active() != 0);
    }
    if (Engine::Get()->m_profileTaskManager != 0) {
        dialogOrProfileBusy = (dialogOrProfileBusy != 0) || (Engine::Get()->m_profileTaskManager->HasPendingTasks() != 0);
    }

    bool8_t accessPending = 0;
    if (Engine::GetServiceRef(&Engine::m_onlineAccessManager).ptr != 0) {
        accessPending = Engine::GetServiceRef(&Engine::m_onlineAccessManager).ptr->HasPendingRequestType(13);
    }

    if (!loadingActive && !cloudUploading && !dialogOrProfileBusy && !accessPending) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004A6A80
void OnlineSessionBaseManager::QueueSessionInvite(const OnlineSessionInviteData *invite) {
    if (!Engine::GetServiceRef(&Engine::m_partySessionService).ptr->IsEventFromLocalPartyMember(invite)) {
        m_inviteState = 1;
        m_inviteData = *invite;
    }
}

// FUNCTION: DRIVER 0x004A6AE0
void OnlineSessionBaseManager::BeginConnectionTransition(bool param) {
    m_inConnectionTransition = 1;
    Engine::GetServiceRef(&Engine::m_matchmakingSearchMgr).ptr->BeginConnectionTransition();
    Engine::GetServiceRef(&Engine::m_partyBusManager).ptr->BeginConnection(param);
    PartySessionService *party = Engine::GetServiceRef(&Engine::m_partySessionService).ptr;
    if (!party->m_isPartyLeader) {
        party->RefreshActiveMemberPrincipalIds();
    }
    m_wasPartyHostOnTransition = party->m_isPartyLeader;
}

// FUNCTION: DRIVER 0x004A6B80
void OnlineSessionBaseManager::EndConnectionTransition(bool param) {
    m_inConnectionTransition = 0;
    Engine::Get()->m_matchmakingSearchMgr->EndConnectionTransition();
    Engine::GetServiceRef(&Engine::m_partyBusManager).ptr->EndConnection(param);
}

// FUNCTION: DRIVER 0x004A6BD0
void OnlineSessionBaseManager::EnablePartyBusOverlay() {
    Engine::Get()->m_partyBusManager->EnableOverlay();
}

// FUNCTION: DRIVER 0x004A6BF0
void OnlineSessionBaseManager::DisablePartyBusOverlay() {
    Engine::Get()->m_partyBusManager->DisableOverlay();
}

// FUNCTION: DRIVER 0x004A6C10 SIZE 0x25
void OnlineSessionBaseManager::RequestCancelMatchmaking() {
    m_cancelMatchmakingRequested = 1;
    Engine::Get()->m_matchmakingTelemetry->NoOpStub_004F7B20();
}

// FUNCTION: DRIVER 0x004A6C40
void OnlineSessionBaseManager::FinishCancelMatchmaking() {
    m_cancelMatchmakingRequested = 0;
    m_inConnectionTransition = 0;
    Engine::GetServiceRef(&Engine::m_matchmakingSearchMgr).ptr->EndConnectionTransition();
    Engine::GetServiceRef(&Engine::m_partyBusManager).ptr->EndConnection(true);
    if (m_sessionState != 0x1C && m_sessionState != 0x1D) {
        NetworkEvent ev(0x10);
        NetworkEventListeners_Broadcast(&ev);
        m_flagA3 = 0;
        m_transitionTimestampSec = static_cast<float>(Engine::GetServiceRef(&Engine::m_simClock120Hz).ptr->m_tickCount120Hz) * (1.0f / 120.0f);
        m_sessionState = 0xA;
    } else {
        CallLuaFunction("transitionIntoMultiplayerBus", "");
        m_sessionState = 0xF;
        int32_t privacy = Engine::Get()->m_partyBusManager->m_partyPrivacyType;
        Engine::GetServiceRef(&Engine::m_partySessionService).ptr->SetPartyPrivacyType(privacy, false);
    }
}

// FUNCTION: DRIVER 0x004A6D40
uint32_t OnlineSessionBaseManager::GetQuazalPulseTimestamp() {
    return Engine::Get()->GetNetworkClockVolatile()->m_simTimeMs;
}

// FUNCTION: DRIVER 0x004A6D60
int32_t OnlineSessionBaseManager::GetSearchResultCount() {
    return Engine::GetMatchmakingSearchMgrVolatile()->m_searchResultCount;
}

// FUNCTION: DRIVER 0x004A6D80
void OnlineSessionBaseManager::SetConnection(int32_t mode, bool8_t shutdownIfActive) {
    if (m_onlineSessionActive != mode) {
        m_onlineSessionActive = mode;
        if (shutdownIfActive != 0) {
            if (!Engine::Get()->m_netZSessionManager->m_bShuttingDown) {
                Engine::Get()->m_netZSessionManager->ShutdownSession();
            }
        }
    }
}

// FUNCTION: DRIVER 0x004C38F0
int32_t OnlineGameConfig::IsLoading() const {
    return state == 1 || state == 2 || state == 3;
}

// FUNCTION: DRIVER 0x004C39F0
bool OnlineGameConfig::IsReady() const {
    return state == 4;
}

// FUNCTION: DRIVER 0x004E1820
void NetMessenger::SetLocalChannel(void *channel) {
    localChannel = channel;
}

// FUNCTION: DRIVER 0x004E1930
int32_t NetMessenger::GetTotalChannelCount() {
    int32_t count = remoteChannelCount;
    if (localChannel != 0) ++count;
    return count;
}

// FUNCTION: DRIVER 0x004EB940
int32_t MatchmakingScoreTracker::GetAvgXP(int kind) {
    switch (kind) {
    case 0: return current_avg_xp;
    case 1: return baseline_metrics[0];
    case 2: return published_metrics[0];
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x004EB970
int32_t MatchmakingScoreTracker::GetTimeToJoinScore(int kind) {
    switch (kind) {
    case 0: return current_time_to_join_score;
    case 1: return baseline_metrics[1];
    case 2: return published_metrics[1];
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x004EB9A0
int32_t MatchmakingScoreTracker::GetMaxPlayerMetric(int kind) {
    switch (kind) {
    case 0: return current_max_player_metric;
    case 1: return baseline_metrics[2];
    case 2: return published_metrics[2];
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x004F7B00
void MatchmakingTelemetry::SetTimeNoWait(uint32_t, int32_t value) {
    search_stats_record.time_no_wait = value;
}

// FUNCTION: DRIVER 0x004F7B10
void MatchmakingTelemetry::AddMergeCount(int32_t value) {
    search_stats_record.merge_count += value;
}

// FUNCTION: DRIVER 0x004F7B30
void MatchmakingTelemetry::RecordJoinFailure(int32_t reason) {
    ++search_stats_record.join_failures;
    search_stats_record.failure_reason = reason;
}

// FUNCTION: DRIVER 0x004F7B50
void MatchmakingTelemetry::RecordPublicSessionCreation(const char *tag) {
    ++search_stats_record.creations;
    search_stats_record.access = 0;
    search_stats_record.session_tag = tag;
}

// FUNCTION: DRIVER 0x004F7B70
void MatchmakingTelemetry::RecordPrivateSessionCreation(const char *tag) {
    ++search_stats_record.creations;
    search_stats_record.session_tag = tag;
    search_stats_record.access = 1;
}

// FUNCTION: DRIVER 0x004B86E0
void MatchmakingSearchMgr::ResetAsyncAndJoinFlag() {
    send_join_packet_after_url_update = 0;
    m_opState = 0;
    primary_async_result.status = 4;
    primary_async_result.error_code = 0;
    primary_async_result.error_subcode = 0;
}

// FUNCTION: DRIVER 0x004B66A0
void HermesAsyncResult::NotifyCallbackIfDone() {
    if (completion_callback && status != 1 && status != 4)
        static_cast<HermesResultCallback *>(completion_callback)->Notify(this);
}

// FUNCTION: DRIVER 0x004BA370
HermesMatchmakingParam *HermesMatchmakingParamVector::GetOrNull(uint32_t index) {
    if (index >= count) return 0;
    return &data[index];
}

const UserId g_InvalidPlatformUserId = { -1 }; // 0x00DE2240
