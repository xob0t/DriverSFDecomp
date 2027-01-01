#ifndef DSF_SPIKE_TU04_ONLINE_SESSION_BASE_H
#define DSF_SPIKE_TU04_ONLINE_SESSION_BASE_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_base.h"
#include "citylock/GameplayTracking.h"
#include "common/PerformanceCounter.h"
#include "network/NetworkEvent.h"
#include "network/OnlineDialogOverlay.h"
#include "network/PartyBusManager.h"
#include "replay/ReplayCloudUploader.h"
#include "network/CallbackTrackerList.h"
#include "common/LoadingScreenManager.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

// =========================================================================
// Win32 Imports & External C Functions / Globals
// =========================================================================

extern void __cdecl GameAllocator_Free(void *ptr);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig);

// =========================================================================
// StdExtException (VC9 _HAS_EXCEPTIONS == 0 stdext::exception)
// =========================================================================

class StdExtException;

typedef void (__cdecl *StdRaiseHandlerFn)(const StdExtException &);
extern StdRaiseHandlerFn g_StdRaiseHandler;
extern void __cdecl NullSub_Ret_0x00598590(const StdExtException &ex);

class StdExtException {
public:
    const char *m_what; // +0x04

    virtual ~StdExtException();
    virtual const char *what() const;
    virtual void _Doraise() const {}

    void _Raise() const;
    StdExtException *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// OnlineAccessManager
// =========================================================================

#include "common/IPlatformUserListener.h"

#include "network/IOnlineErrorListener.h"

class IOnlinePassScreenListener : public IActiveLifeBehaviour {
public:
    virtual void OnOnlinePassScreenEvent() = 0;
};

class OnlineAccessManager
    : public IPlatformUserListener
    , public IOnlineErrorListener
    , public IOnlinePassScreenListener {
public:
    virtual ~OnlineAccessManager();
    virtual bool OnError(int32_t errorCode) { return false; }
    virtual bool OnPreDialog(int32_t errorCode) { return false; }
    virtual void OnOnlinePassScreenEvent() {}
    virtual void OnPlatformUserEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5, bool isActiveUser) {}

    bool HasPendingRequestType(int32_t reqType);
    OnlineAccessManager *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// OnlineDialogCallbackHandle
// =========================================================================

typedef void (__cdecl *CallbackInvokeThunkFn)(void *handle, int32_t arg);

extern void __cdecl OnlineDialogCallback_DispatchMemberEvent(void *handle, int32_t arg);

#pragma pack(push, 4)
struct CallbackHandle {
    void                  *m_target;     // +0x00
    uint32_t               m_context[2]; // +0x04..+0x0B
    CallbackInvokeThunkFn  m_thunk;      // +0x0C
    CallbackTrackerList   *m_tracker;    // +0x10
};
typedef char assert_CallbackHandle_size[sizeof(CallbackHandle) == 0x14 ? 1 : -1];
typedef char assert_CallbackHandle_tracker[offsetof(CallbackHandle, m_tracker) == 0x10 ? 1 : -1];

struct OnlineDialogCallbackHandle : public CallbackHandle {
    __declspec(noinline) OnlineDialogCallbackHandle(
        OnlineAccessManager *target,
        OnlineAccessOverlayCbFn memberFn,
        CallbackTrackerList *tracker);

    __forceinline ~OnlineDialogCallbackHandle() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_thunk = 0;
    }

    __forceinline void Clear() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_thunk = 0;
    }
};
typedef char assert_OnlineDialogCallbackHandle_size[sizeof(OnlineDialogCallbackHandle) == 0x14 ? 1 : -1];
typedef char assert_OnlineDialogCallbackHandle_tracker[offsetof(OnlineDialogCallbackHandle, m_tracker) == 0x10 ? 1 : -1];
#pragma pack(pop)

// =========================================================================
// Quazal Primitives (RefPtr, MemoryManager, ScopedLock, Subobject getters)
// =========================================================================

struct QuazalRefHolder {
    void *m_ptr; // +0x00
};

struct QuazalRefPtr {
    QuazalRefHolder *m_holder; // +0x00

    void *GetOrNull() const;
    bool IsValid() const;
};

extern void *g_QuazalMemoryManager;
extern void * __cdecl QuazalMemoryManager_Init();
extern void * __cdecl QuazalMemoryManager_EnsureInitialized();

extern bool8_t g_QuazalMutexBypassFlag;

class QuazalMutex {
public:
    void Lock();
    void Unlock();
};

class QuazalScopedLock {
public:
    bool8_t      m_locked;   // +0x00
    uint8_t      m_pad_01[3];
    QuazalMutex *m_mutex;    // +0x04

    QuazalScopedLock(QuazalMutex *mutex);
    void Release();
};

class QuazalObjectWithSubobjects {
public:
    uint8_t m_pad_000[0x150];
    uint8_t m_subobject150[0x150]; // +0x150
    uint8_t m_subobject2A0[0x150]; // +0x2A0

    void *GetSubobject150();
    void *GetSubobject2A0();
};

// =========================================================================
// QpcTimestamp & RepeatTimer
// =========================================================================

static __forceinline float Qpc_QueryFreqFloat() {
    LargeInteger freq;
    QueryPerformanceFrequency(&freq);
    return static_cast<float>(freq.QuadPart);
}

static __forceinline float Qpc_GetCachedFreqFloat() {
    if (!(g_QpcFreqInitGuard & 1)) {
        g_QpcFreqInitGuard |= 1;
        g_QpcFreqFloat = Qpc_QueryFreqFloat();
    }
    return g_QpcFreqFloat;
}

struct QpcTimestamp {
    int64_t m_ticks; // +0x00

    QpcTimestamp() {}
    QpcTimestamp(float seconds);
};

class RepeatTimer {
public:
    int64_t m_intervalTicks;   // +0x00
    int64_t m_baselineTicks;   // +0x08
    int64_t m_lastSampleTicks; // +0x10

    RepeatTimer();
    RepeatTimer(float intervalSeconds);
    void Reset(bool immediate);
    void Reset(int32_t flag);
    bool Tick();
};

// =========================================================================
// Network Event & Packet Types
// =========================================================================

class NetMsgPeerKick {
public:
    uint8_t m_code; // +0x04
    uint8_t m_pad_05[3];

    virtual uint32_t SerializePayload(uint8_t *outBuf) { return 0; }

    __forceinline NetMsgPeerKick() : m_code(0x65) {}
};

struct PeerSlotRef {
    uint8_t m_playerId; // +0x00
};

// =========================================================================
// OnlineSessionInviteData
// =========================================================================

struct OnlineInviteSenderIdBase {
    uint32_t m_lo; // +0x04
    uint32_t m_hi; // +0x08

    virtual void DummyVirtual() {}

    OnlineInviteSenderIdBase() : m_lo(0), m_hi(0) {}
};

struct OnlineInviteSenderId : public OnlineInviteSenderIdBase {
    virtual void DummyVirtual() {}

    OnlineInviteSenderId() {}
};

struct OnlineInviteSessionDesc {
    uint32_t m_data[8]; // size 0x20

    OnlineInviteSessionDesc();
    ~OnlineInviteSessionDesc();
    OnlineInviteSessionDesc &operator=(const OnlineInviteSessionDesc &rhs);
};

struct OnlineSessionInviteData {
    OnlineInviteSenderId    m_senderId;    // +0x00 (size 0x0C)
    int32_t                 m_userId;      // +0x0C (size 0x04)
    OnlineInviteSessionDesc m_sessionDesc; // +0x10 (size 0x20)

    OnlineSessionInviteData();
};

// =========================================================================
// Engine Subsystems referenced by OnlineSessionBaseManager
// =========================================================================

class SimClock120Hz {
public:
    uint32_t m_frameTickAccumReset; // +0x00
    float    m_interpAlpha;         // +0x04
    int32_t  m_tickCount120Hz;      // +0x08
};

struct ReplayCallbackHandle;

class ProfileTaskManager {
public:
    bool8_t HasPendingTasks();
    uint8_t EnqueueProfileSignIn(ReplayCallbackHandle *handle, uint32_t signInArg);
    uint8_t EnqueueSignInCallback(CallbackTrackerList *cbList, void *cbObj, void *cbFn, uint32_t signInArg);
};

#include "common/SplitScreenManager.h"

#include "network/NetZSessionManager.h"

class QuazalSessionBrowser {
public:
    uint8_t m_pad_0000[0x5D88];
    int32_t m_browserState; // +0x5D88

    void AbortAndResetState();
    void LeaveAndResetCallContext();
    void JoinLanSessionByIndex(int32_t index);
};

class NetworkClock {
public:
    uint8_t  m_pad_00[0x18];
    uint32_t m_simTimeMs; // +0x18
};

class NetMessenger {
public:
    void *remoteChannels[8];
    int32_t remoteChannelCount;
    void *localChannel;
    int32_t activePeerCount;

    void SetLocalChannel(void *channel);
    int32_t GetTotalChannelCount();
    void SendPacketToPlayer(uint8_t playerId, const NetMsgPeerKick *msg, int32_t arg3, int32_t arg4);
};

struct HermesAsyncResult;

struct HermesResultCallback {
    virtual void Reserved00() = 0;
    virtual void Notify(HermesAsyncResult *result) = 0;
};

struct HermesAsyncResult {
    void **vftable;
    int32_t status;
    int32_t error_code;
    int32_t error_subcode;
    uint8_t pad10[0x18];
    void *completion_callback;

    void NotifyCallbackIfDone();
};

class MatchmakingSearchMgr {
public:
    uint8_t  m_pad_000[0x488];
    int32_t  m_opState;           // +0x488
    uint32_t is_private_session;
    HermesAsyncResult primary_async_result;
    HermesAsyncResult join_response_async_result;
    uint32_t m_searchResPad[2];   // +0x4E8..+0x4EF
    int32_t  m_searchResultCount; // +0x4F0
    uint8_t  m_pad_4F4[0x13D];
    bool8_t  send_join_packet_after_url_update;

    void ResetAsyncAndJoinFlag();

    bool8_t LoadBandConfigFromLua();
    void LeaveSession(bool flag);
    void BeginConnectionTransition();
    void EndConnectionTransition();
};

class PartySessionService {
public:
    uint8_t m_pad_000[0x16C];
    int32_t m_partyState;    // +0x16C
    uint8_t m_pad_170[0x3AA];
    bool8_t m_isPartyLeader; // +0x51A

    int32_t IsIdleOrDisconnected();
    void ResetReadyList();
    void LeaveParty(bool flag);
    bool8_t IsEventFromLocalPartyMember(const OnlineSessionInviteData *invite);
    void RefreshActiveMemberPrincipalIds();
    void SetPartyPrivacyType(int32_t privacyType, bool flag);
};

class OnlineGameConfig {
public:
    int32_t state;

    int32_t IsLoading() const;
    bool IsReady() const;
    bool8_t GetBoolConfig(const char *section, const char *key);
};

#include "network/MatchmakingTelemetry.h"

class QuazalLanManager {
public:
    static QuazalLanManager * __cdecl GetInstance();
    bool8_t IsLanActive();
};

class QuazalSessionHostCheck {
public:
    static uint8_t __cdecl IsSessionHost();
};

// =========================================================================
// ServiceSlotRef & Engine
// =========================================================================

#include "common/ServiceSlotRef.h"

class Engine;
extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

class Engine {
public:
    uint8_t                 m_pad_000[0x7C];
    SimClock120Hz          *m_simClock120Hz;          // +0x7C
    uint8_t                 m_pad_080[0x2E8];
    LoadingScreenManager   *m_loadingScreenManager;   // +0x368
    uint8_t                 m_pad_36C[0x8];
    ProfileTaskManager     *m_profileTaskManager;     // +0x374
    uint8_t                 m_pad_378[0x34];
    PartyBusManager        *m_partyBusManager;        // +0x3AC
    SplitScreenManager     *m_splitScreenManager;     // +0x3B0
    uint8_t                 m_pad_3B4[0x1C8];
    NetZSessionManager     *m_netZSessionManager;     // +0x57C
    QuazalSessionBrowser   *m_quazalSessionBrowser;   // +0x580
    NetworkClock           *m_networkClock;           // +0x584
    uint8_t                 m_pad_588[0x10];
    NetMessenger           *m_netMessenger;           // +0x598
    uint8_t                 m_pad_59C[0x20];
    MatchmakingSearchMgr   *m_matchmakingSearchMgr;   // +0x5BC
    uint8_t                 m_pad_5C0[0xC];
    PartySessionService    *m_partySessionService;    // +0x5CC
    uint8_t                 m_pad_5D0[0x30];
    ReplayCloudUploader    *m_replayCloudUploader;    // +0x600
    OnlineGameConfig       *m_onlineGameConfig;       // +0x604
    uint8_t                 m_pad_608[0x10];
    MatchmakingTelemetry   *m_matchmakingTelemetry;   // +0x618
    uint8_t                 m_pad_61C[0x2C];
    OnlineAccessManager    *m_onlineAccessManager;    // +0x648
    uint8_t                 m_pad_64C[0x6C];
    GameplayTracking       *m_gameplayTracking;       // +0x6B8
    uint8_t                 m_pad_6BC[0x60];
    FrontendOverlayManager *m_frontendOverlayManager; // +0x71C


    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    template <typename T>
    static inline ServiceSlotRef<T> GetServiceRef(T * Engine::*member) {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        ServiceSlotRef<T> r;
        r.ptr = g_Engine->*member;
        return r;
    }

    static inline ServiceSlotRef<PartySessionService> GetPartySessionServiceFrom(Engine *eng) {
        ServiceSlotRef<PartySessionService> r;
        r.ptr = eng->m_partySessionService;
        return r;
    }

    static inline MatchmakingSearchMgr *GetMatchmakingSearchMgrVolatile() {
        MatchmakingSearchMgr * const volatile *slot = &Get()->m_matchmakingSearchMgr;
        return *slot;
    }

    NetworkClock *GetNetworkClockVolatile() const {
        NetworkClock * const volatile *slot = &m_networkClock;
        return *slot;
    }
};

typedef char assert_session_party_slot[offsetof(Engine, m_partyBusManager) == 0x3AC ? 1 : -1];

// =========================================================================
// OnlineSessionBaseManager
// =========================================================================

class OnlineSessionBaseManager {
public:
    OnlineSessionInviteData m_inviteData;                 // +0x00 (size 0x30)
    int32_t                 m_inviteState;                // +0x30
    uint32_t                m_disconnectPulseTimestamp;   // +0x34
    int32_t                 m_sessionState;               // +0x38
    int32_t                 m_onlineSessionActive;        // +0x3C
    int32_t                 m_field40;                    // +0x40
    uint8_t                 m_pad_44[0x8];
    float                   m_transitionTimestampSec;     // +0x4C
    uint8_t                 m_pad_50[0x14];
    int32_t                 m_currentSearchAttempt;       // +0x64
    uint8_t                 m_pad_68[0x32];
    bool8_t                 m_flag9A;                     // +0x9A
    uint8_t                 m_pad_9B[0x3];
    bool8_t                 m_inConnectionTransition;     // +0x9E
    bool8_t                 m_wasPartyHostOnTransition;   // +0x9F
    uint8_t                 m_pad_A0;                     // +0xA0
    bool8_t                 m_isBusyTransitioning;        // +0xA1
    bool8_t                 m_cancelMatchmakingRequested; // +0xA2
    bool8_t                 m_flagA3;                     // +0xA3
    uint8_t                 m_pad_A4[0x34];               // +0xA4..+0xD7 (PC 1.04 0x004A9E00: new(0xD8))

    void ResetInvite();

    void ResetToIdleOrLanInit();
    void EnterState23();
    void EnterState16_Disconnect();
    void BeginLANSearch();
    bool ConfirmPendingInvite(int32_t userId);
    void OnConfigLoaded();
    bool8_t ShouldUseLanguageFilter();
    bool IsInPartySession();
    int32_t IsLANGame();
    bool8_t IsSessionHostOrOffline();
    void HandlePartyDisband();
    void SendPeerKickPacket(const PeerSlotRef *peer);
    void HandleDisconnectQuit();
    __declspec(noinline) void LeaveMatchSession(bool flag);
    void ShutdownAllSessions();
    void LeaveToShutdown();
    void JoinLANSession(int32_t index);
    void LeaveToState1B();
    void ShutdownForModeChange(bool flag);
    int32_t CanProceedFromTitleScreen();
    void QueueSessionInvite(const OnlineSessionInviteData *invite);
    void BeginConnectionTransition(bool param);
    void EndConnectionTransition(bool param);
    void EnablePartyBusOverlay();
    void DisablePartyBusOverlay();
    void RequestCancelMatchmaking();
    void FinishCancelMatchmaking();
    uint32_t GetQuazalPulseTimestamp();
    int32_t GetSearchResultCount();
    void SetConnection(int32_t mode, bool8_t shutdownIfActive);
};

#define DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(cond, name) typedef char dsf_online_session_base_sa_##name[(cond) ? 1 : -1]
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(CallbackHandle) == 0x14, CallbackHandle_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(CallbackHandle, m_target) == 0, CallbackHandle_m_target);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(CallbackHandle, m_context) == 0x4, CallbackHandle_m_context);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(CallbackHandle, m_thunk) == 0xC, CallbackHandle_m_thunk);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(CallbackHandle, m_tracker) == 0x10, CallbackHandle_m_tracker);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(QuazalScopedLock) == 0x8, QuazalScopedLock_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(QuazalScopedLock, m_locked) == 0, QuazalScopedLock_m_locked);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(QuazalScopedLock, m_mutex) == 0x4, QuazalScopedLock_m_mutex);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(QuazalObjectWithSubobjects, m_subobject150) == 0x150, QuazalObjectWithSubobjects_m_subobject150);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(QuazalObjectWithSubobjects, m_subobject2A0) == 0x2A0, QuazalObjectWithSubobjects_m_subobject2A0);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(RepeatTimer) == 0x18, RepeatTimer_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(RepeatTimer, m_intervalTicks) == 0, RepeatTimer_m_intervalTicks);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(RepeatTimer, m_baselineTicks) == 0x8, RepeatTimer_m_baselineTicks);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(RepeatTimer, m_lastSampleTicks) == 0x10, RepeatTimer_m_lastSampleTicks);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(NetMsgPeerKick) == 0x8, NetMsgPeerKick_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(OnlineSessionInviteData) == 0x30, OnlineSessionInviteData_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(NetZSessionManager, m_bShuttingDown) == 0x179, NetZSessionManager_m_bShuttingDown);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(QuazalSessionBrowser, m_browserState) == 0x5D88, QuazalSessionBrowser_m_browserState);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(NetworkClock, m_simTimeMs) == 0x18, NetworkClock_m_simTimeMs);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(HermesAsyncResult, completion_callback) == 0x28, hermes_callback);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(HermesAsyncResult) == 0x2C, hermes_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(HermesAsyncResult, status) == 0x4, HermesAsyncResult_status);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(HermesAsyncResult, error_code) == 0x8, HermesAsyncResult_error_code);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(HermesAsyncResult, error_subcode) == 0xC, HermesAsyncResult_error_subcode);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(MatchmakingSearchMgr, primary_async_result) == 0x490, MatchmakingSearchMgr_primary_async_result);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(MatchmakingSearchMgr, join_response_async_result) == 0x4BC, MatchmakingSearchMgr_join_response_async_result);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(MatchmakingSearchMgr, send_join_packet_after_url_update) == 0x631, MatchmakingSearchMgr_send_join_packet_after_url_update);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(MatchmakingSearchMgr, m_opState) == 0x488, MatchmakingSearchMgr_m_opState);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(MatchmakingSearchMgr, m_searchResultCount) == 0x4F0, MatchmakingSearchMgr_m_searchResultCount);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(PartySessionService, m_partyState) == 0x16C, PartySessionService_m_partyState);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(PartySessionService, m_isPartyLeader) == 0x51A, PartySessionService_m_isPartyLeader);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_simClock120Hz) == 0x7C, Engine_m_simClock120Hz);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_loadingScreenManager) == 0x368, Engine_m_loadingScreenManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_profileTaskManager) == 0x374, Engine_m_profileTaskManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_partyBusManager) == 0x3AC, Engine_m_partyBusManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_splitScreenManager) == 0x3B0, Engine_m_splitScreenManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_netZSessionManager) == 0x57C, Engine_m_netZSessionManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_quazalSessionBrowser) == 0x580, Engine_m_quazalSessionBrowser);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_networkClock) == 0x584, Engine_m_networkClock);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_netMessenger) == 0x598, Engine_m_netMessenger);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_matchmakingSearchMgr) == 0x5BC, Engine_m_matchmakingSearchMgr);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_partySessionService) == 0x5CC, Engine_m_partySessionService);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_replayCloudUploader) == 0x600, Engine_m_replayCloudUploader);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_onlineGameConfig) == 0x604, Engine_m_onlineGameConfig);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_matchmakingTelemetry) == 0x618, Engine_m_matchmakingTelemetry);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_onlineAccessManager) == 0x648, Engine_m_onlineAccessManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_gameplayTracking) == 0x6B8, Engine_m_gameplayTracking);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(sizeof(OnlineSessionBaseManager) == 0xD8, OnlineSessionBaseManager_size);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(NetMessenger, remoteChannelCount) == 0x20, net_remote_count);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(NetMessenger, localChannel) == 0x24, net_local_channel);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(NetMessenger, activePeerCount) == 0x28, net_active_peers);
DSF_ONLINE_SESSION_BASE_STATIC_ASSERT(offsetof(OnlineGameConfig, state) == 0, online_config_state);
#undef DSF_ONLINE_SESSION_BASE_STATIC_ASSERT

struct HermesMatchmakingParam {
    uint32_t words[8];
};

struct HermesMatchmakingParamVector {
    HermesMatchmakingParam *data;
    uint32_t field04;
    uint32_t count;

    HermesMatchmakingParam *GetOrNull(uint32_t index);
};

DSF_LAYOUT_ASSERT(sizeof(HermesMatchmakingParam) == 0x20, matchmaking_param_size);
DSF_LAYOUT_ASSERT(offsetof(HermesMatchmakingParamVector, count) == 8, matchmaking_param_count);

#endif // DSF_SPIKE_TU04_ONLINE_SESSION_BASE_H
