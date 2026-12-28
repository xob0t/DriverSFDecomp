#ifndef DSF_SPIKE_TU04_ORBIT_STRING_ONLINE_ACCESS_H
#define DSF_SPIKE_TU04_ORBIT_STRING_ONLINE_ACCESS_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_base.h"
#include "network/NetworkEvent.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include <algorithm>
#include <new>

// =========================================================================
// External Globals & C Functions
// =========================================================================

extern void * __cdecl Orbit_Alloc(size_t size);
extern void __cdecl Orbit_Free(void *ptr);
extern void __cdecl Orbit_ThrowOutOfRange();
extern int32_t __cdecl Orbit_StrLenAnsi(const char *s);
extern int32_t __cdecl Orbit_StrLenWide(const uint16_t *s);

extern char *g_OrbitStringEmptyBuf;

extern bool8_t g_PauseMenuActiveFlag;
extern int32_t g_InvalidPlatformUserId;

extern const char *g_SignInDialogCancelBtn;   // 0x00E29158 -> "ID:219951"
extern const char *g_SignInDialogConfirmBtn;  // 0x00E29154 -> "ID:219952"
extern const char *g_SignInDialogOpt2;        // 0x00E29168 -> "ID:219965"
extern const char *g_SignInDialogOpt1;        // 0x00E29164 -> "ID:219966"

// =========================================================================
// OrbitString
// =========================================================================

// Only allocated strings have a capacity word. The empty sentinel has no prefix.
struct OrbitStringHeader {
    int32_t m_capacity;

    static char *Allocate(int32_t length) {
        OrbitStringHeader *header = static_cast<OrbitStringHeader *>(
            Orbit_Alloc(sizeof(OrbitStringHeader) + length + 1));
        return reinterpret_cast<char *>(header + 1);
    }
};
DSF_LAYOUT_ASSERT(sizeof(OrbitStringHeader) == 4, orbit_string_header);

class OrbitString {
    OrbitStringHeader *Header() const {
        return reinterpret_cast<OrbitStringHeader *>(m_data) - 1;
    }

public:
    char *m_data;

    __declspec(noinline) uint32_t GetCapacity() const;

    __forceinline int32_t GetCapacityInline() const {
        if (m_data != g_OrbitStringEmptyBuf) {
            return Header()->m_capacity;
        }
        return 0;
    }

    __forceinline void SetCapacity(int32_t cap) {
        if (m_data != g_OrbitStringEmptyBuf) {
            Header()->m_capacity = cap;
        }
    }

    __forceinline void ClearToEmpty() {
        if (m_data != g_OrbitStringEmptyBuf) {
            m_data[0] = '\0';
        }
    }

    OrbitString();
    OrbitString(const void *buf, int32_t len);
    OrbitString(const uint16_t *src);
    OrbitString(const char *src);
    OrbitString(const OrbitString &rhs);

    __forceinline void DestroyInline() {
        if (m_data != g_OrbitStringEmptyBuf) {
            Orbit_Free(Header());
            m_data = g_OrbitStringEmptyBuf;
            SetCapacity(0);
        }
    }

    char *GetCharPtr(int32_t index);
    __declspec(noinline) void Destroy();
    __declspec(noinline) void ResizePreserve(int32_t newLen);
    __declspec(noinline) void AllocZeroed(int32_t newLen);
    __declspec(noinline) OrbitString &AssignWide(const uint16_t *src);
    __declspec(noinline) OrbitString &AssignAnsi(const char *src);
};

// =========================================================================
// Intrusive Broadcast Event Listener Nodes
// =========================================================================

template <typename EventT>
struct EventListenerNode;

template <typename EventT>
struct EventListenerNode {
    typedef void (__thiscall *CallbackFn)(EventListenerNode<EventT> *self, EventT arg);

    EventListenerNode<EventT> *m_next;
    EventListenerNode<EventT> *m_prev;
    CallbackFn                 m_callback;

    static EventListenerNode<EventT> g_Head;

    __forceinline void Unlink() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
    }

    __forceinline void InsertBefore(EventListenerNode<EventT> *pos) {
        m_prev = pos->m_prev;
        m_next = pos;
        pos->m_prev->m_next = this;
        pos->m_prev = this;
    }

    __forceinline void InsertAfter(EventListenerNode<EventT> *pos) {
        m_prev = pos;
        m_next = pos->m_next;
        m_next->m_prev = this;
        m_prev->m_next = this;
    }
};

struct NetworkErrorEvent;
struct OnlineConnectEvent;

// =========================================================================
// OnlineSessionInvite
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

    __forceinline OnlineSessionInviteData() {
        m_userId = 0;
        memset(&m_sessionDesc, 0, sizeof(m_sessionDesc));
    }
};

class OnlineSessionBaseManager {
public:
    OnlineSessionInviteData m_inviteData;   // +0x00 (size 0x30)
    int32_t                 m_inviteState;  // +0x30
    uint32_t                m_pad_34;       // +0x34
    int32_t                 m_sessionState; // +0x38

    void ResetInvite();
};

// =========================================================================
// CallbackTrackerList & CallbackHandle & ErrorMessageManager
// =========================================================================

struct CallbackHandle;

class CallbackTrackerList {
public:
    struct Node {
        Node *prev;
        Node *next;
        void *value;
    };
    struct Sentinel {
        Node *prev;
        Node *next;
    };

    Node    *m_poolFreeHead; // +0x00
    uint32_t m_freeCount;    // +0x04
    uint32_t m_activeCount;  // +0x08
    uint8_t  m_storage[4 * sizeof(Node)]; // +0x0C (0x30 bytes)
    Sentinel m_sentinel;     // +0x3C (0x08 bytes)

    __forceinline CallbackTrackerList() {
        m_freeCount = 0;
        m_activeCount = 0;
        m_poolFreeHead = reinterpret_cast<Node *>(m_storage);
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    ~CallbackTrackerList() {
        ClearAndInvalidateAll();
    }

    void UnregisterHandle(CallbackHandle *handle);
    void ClearAndInvalidateAll();
};

struct CallbackHandle {
    void                *m_target;     // +0x00
    uint32_t             m_context[2]; // +0x04..+0x0B
    void                *m_fn;         // +0x0C
    CallbackTrackerList *m_tracker;    // +0x10

    CallbackHandle(void *target, void *memberFn, CallbackTrackerList *tracker);

    ~CallbackHandle() {
        if (m_tracker != 0) {
            m_tracker->UnregisterHandle(this);
            m_tracker = 0;
        }
        m_fn = 0;
    }
};

class ErrorMessageManager {
public:
    uint32_t OpenSimple(
        uint32_t priority,
        const CallbackHandle &cbDesc,
        const uint16_t *title,
        const uint16_t *body,
        const uint16_t *confirmBtn);

    uint32_t OpenSimpleWithCallback(
        uint32_t priority,
        CallbackTrackerList *tracker,
        void *owner,
        void *callbackFn,
        const uint16_t *title,
        const uint16_t *body,
        const uint16_t *confirmBtn);

    template <typename T>
    uint32_t OpenConnectingAscii(
        uint32_t priority,
        CallbackTrackerList *tracker,
        T *owner,
        void (T::*callbackFn)(int32_t),
        const char *title,
        const char *body,
        bool8_t allowCancel);
};

class FrontendOverlayManager {
public:
    uint32_t            m_pad_00;       // +0x00
    ErrorMessageManager m_errorMsgMgr;  // +0x04
};

// =========================================================================
// MspaceTable & NetworkMemoryAllocator
// =========================================================================

class MspaceTable {
public:
    void *m_mspaces[7];

    bool CreateSlot(uint32_t capacity, int32_t slot, bool threadSafe);
    void SetSlotThreadSafe(int32_t slot, int32_t threadSafe);
};

extern MspaceTable *g_HeapManager;

typedef void *(__cdecl *AllocFn)(size_t);
typedef void *(__cdecl *ReallocFn)(void *, size_t);
typedef void  (__cdecl *FreeFn)(void *);

extern void __cdecl Hermes_SetAllocators(AllocFn allocFn, ReallocFn reallocFn, FreeFn freeFn);
extern void __cdecl Quazal_SetAllocators(AllocFn allocFn, ReallocFn reallocFn, FreeFn freeFn);

extern void * __cdecl NetAlloc_HermesAlloc(size_t size);
extern void * __cdecl NetAlloc_HermesRealloc(void *ptr, size_t size);
extern void   __cdecl NetAlloc_HermesFree(void *ptr);

extern void * __cdecl NetAlloc_QuazalAlloc(size_t size);
extern void * __cdecl NetAlloc_QuazalRealloc(void *ptr, size_t size);
extern void   __cdecl NetAlloc_QuazalFree(void *ptr);

extern void * __cdecl QuazalSlot2_Alloc(size_t size);
extern void   __cdecl QuazalSlot2_Free(void *ptr);

extern AllocFn g_QuazalAllocator_AllocFn;
extern FreeFn  g_QuazalAllocator_FreeFn;

class NetworkMemoryAllocator {
public:
    NetworkMemoryAllocator();
    void SetSlot2Param(int32_t threadSafe);
};

// =========================================================================
// SystemDialogClient, OnlinePassCheckResult, MenuScreenWrapper
// =========================================================================

class SystemDialogClient {
public:
    CallbackTrackerList m_callbackTracker; // +0x00..+0x43
    int32_t             m_priority;        // +0x44
    uint32_t            m_dialogId;        // +0x48
    int32_t             m_response;        // +0x4C
    bool8_t             m_flag50;          // +0x50
    uint8_t             m_pad_51[3];

    SystemDialogClient();
    ~SystemDialogClient() {
        Dismiss();
    }

    int32_t IsActive() const;
    bool8_t ShowSelectionDialog(
        int32_t priority,
        const char *title,
        const char *body,
        const char *opt1,
        const char *opt2,
        const char *confirmBtn,
        int32_t defaultHighlight,
        const char *cancelBtn);
    void Dismiss();
};

struct OnlinePassCheckResult {
    bool8_t m_checkComplete;       // +0x00
    bool8_t m_hasFullPass;         // +0x01
    uint8_t m_pad_02[2];           // +0x02
    int32_t m_errorCode;           // +0x04
    bool8_t m_trialAvailable;      // +0x08
    uint8_t m_pad_09[3];           // +0x09
    int32_t m_trialDaysRemaining;  // +0x0C

    OnlinePassCheckResult()
        : m_checkComplete(0)
        , m_hasFullPass(0)
        , m_errorCode(0)
        , m_trialAvailable(0)
        , m_trialDaysRemaining(0) {}

    int32_t HasActivePassOrTrial() const;
};

extern OnlinePassCheckResult g_OnlinePassCheckResult;

class MmDkMenu;

class MenuScreenWrapper {
public:
    uint8_t   m_pad_00[8];
    MmDkMenu *m_menu; // +0x08

    void CloseScreen(int32_t arg1, bool arg2);
};

// =========================================================================
// OnlineAccessManager & Supporting Interfaces/Services
// =========================================================================

class IPlatformUserListener {
public:
    virtual ~IPlatformUserListener() {}
};

class IOnlineErrorListener {
public:
    virtual ~IOnlineErrorListener() {}
};

class IOnlinePassScreenListener {
public:
    virtual ~IOnlinePassScreenListener() {}
};

struct PlatformUserListenerPtr {
    IPlatformUserListener *m_ptr;
    PlatformUserListenerPtr() {}
    PlatformUserListenerPtr(IPlatformUserListener *p) : m_ptr(p) {}
};

struct PlatformUserListenerPtrArg {
    IPlatformUserListener *m_ptr;
    PlatformUserListenerPtrArg(IPlatformUserListener *p) : m_ptr(p) {}
    PlatformUserListenerPtrArg(const PlatformUserListenerPtrArg &rhs) : m_ptr(rhs.m_ptr) {}
};

class PlatformUserService {
public:
    uint8_t m_pad_04[0x8C];
    int32_t m_activeUserId; // +0x90

    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void ShowSignInUI(int32_t arg) = 0; // +0x08

    void UnregisterListener(PlatformUserListenerPtr listener);
    void RegisterListener(PlatformUserListenerPtrArg listener);
};

class OnlineAccountService {
public:
    void StartLogin(int32_t arg);
};

class OnlinePassManager {
public:
    void CancelActiveCheck();
    void InvokeCallbackActivated(void *callbackFn);
};

class OnlineErrorManager {
public:
    void UnregisterListener(IOnlineErrorListener *listener);
    void RegisterListener(IOnlineErrorListener *listener);
};

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
};

class Engine {
public:
    uint8_t                   m_pad_000[0x370];
    PlatformUserService      *m_platformUserService;    // +0x370
    uint8_t                   m_pad_374[0x240];
    OnlineAccountService     *m_onlineAccountService;   // +0x5B4
    uint8_t                   m_pad_5B8[0x68];
    OnlinePassManager        *m_onlinePassManager;      // +0x620
    uint8_t                   m_pad_624[0x0C];
    OnlineSessionBaseManager *m_onlineSessionBaseMgr;   // +0x630
    uint8_t                   m_pad_634[0x18];
    OnlineErrorManager       *m_onlineErrorManager;     // +0x64C
    uint8_t                   m_pad_650[0xCC];
    FrontendOverlayManager   *m_frontendOverlayManager; // +0x71C

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static __forceinline Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    static inline ServiceSlotRef<PlatformUserService> GetPlatformUserService() {
        ServiceSlotRef<PlatformUserService> r;
        r.ptr = Get()->m_platformUserService;
        return r;
    }

    static inline ServiceSlotRef<OnlinePassManager> GetOnlinePassManager() {
        ServiceSlotRef<OnlinePassManager> r;
        r.ptr = Get()->m_onlinePassManager;
        return r;
    }

    static inline ServiceSlotRef<OnlineSessionBaseManager> GetOnlineSessionBaseMgr() {
        ServiceSlotRef<OnlineSessionBaseManager> r;
        r.ptr = Get()->m_onlineSessionBaseMgr;
        return r;
    }

    static inline ServiceSlotRef<FrontendOverlayManager> GetFrontendOverlayManager() {
        ServiceSlotRef<FrontendOverlayManager> r;
        r.ptr = Get()->m_frontendOverlayManager;
        return r;
    }
};

typedef void (__cdecl *OnlineAccessCallbackFn)(int32_t result, int32_t errorCode);

extern void __cdecl OnlineAccessManager_OnConnectingOverlayCb();
extern void __cdecl OnlineAccessManager_OnOnlinePassCheckCb();
extern void __cdecl OnlineAccessManager_BackgroundConnectCb1(int32_t result, int32_t errorCode); // 0x004A3E00
extern void __cdecl OnlineAccessManager_BackgroundConnectCb2(int32_t result, int32_t errorCode); // 0x004A3E10

struct PlatformDateTime {
    uint16_t m_year;        // +0x00
    uint8_t  m_month;       // +0x02
    uint8_t  m_day;         // +0x03
    uint8_t  m_hour;        // +0x04
    uint8_t  m_minute;      // +0x05
    uint8_t  m_second;      // +0x06
    uint8_t  m_dayOfWeek;   // +0x07
    uint16_t m_millisecond; // +0x08
    uint8_t  m_pad_0A[2];   // +0x0A

    __forceinline PlatformDateTime()
        : m_year(0)
        , m_month(0)
        , m_day(0)
        , m_hour(0)
        , m_minute(0)
        , m_second(0)
        , m_dayOfWeek(0)
        , m_millisecond(0) {}
};

struct OnlineAccessRequest {
    int32_t                m_type;      // +0x00
    OnlineAccessCallbackFn m_callback;  // +0x04
    int32_t                m_userId;    // +0x08
    PlatformDateTime       m_startTime; // +0x0C..+0x17

    OnlineAccessRequest() {}
    __forceinline OnlineAccessRequest(int32_t type, OnlineAccessCallbackFn cb, int32_t userId)
        : m_type(type)
        , m_callback(cb)
        , m_userId(userId) {}
};

struct OnlineAccessRequestIter {
    OnlineAccessRequest *m_ptr;

    OnlineAccessRequestIter(OnlineAccessRequest *p) : m_ptr(p) {}
    OnlineAccessRequest &operator*() const { return *m_ptr; }
    OnlineAccessRequestIter &operator++() { ++m_ptr; return *this; }
    bool operator!=(const OnlineAccessRequestIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

class OnlineAccessRequestQueue {
public:
    uint8_t m_storage[4 * sizeof(OnlineAccessRequest)]; // +0x00..+0x5F
    int32_t m_count;                                    // +0x60

    __forceinline OnlineAccessRequest *Items() { return reinterpret_cast<OnlineAccessRequest *>(m_storage); }
    __forceinline OnlineAccessRequest *Begin() { return Items(); }
    __forceinline OnlineAccessRequest *End() { return &Items()[m_count]; }
    __forceinline bool Empty() const { return m_count == 0; }
    __forceinline OnlineAccessRequest &Front() { return Items()[0]; }
    __forceinline void Clear() { m_count = 0; }
    __forceinline void ClearVolatile() {
        *reinterpret_cast<volatile int32_t *>(&m_count) = 0;
    }

    __forceinline void PushBack(const OnlineAccessRequest &req) {
        OnlineAccessRequest *slot = &Items()[m_count];
        if (slot != 0) {
            new (slot) OnlineAccessRequest(req);
        }
        ++m_count;
    }

    __declspec(noinline) OnlineAccessRequestIter EraseAt(OnlineAccessRequest * volatile pos);
};

class OnlineAccessManager
    : public IPlatformUserListener
    , public IOnlineErrorListener
    , public IOnlinePassScreenListener {
public:
    int32_t                  m_userField0C[4];             // +0x0C
    int32_t                  m_userSignedIn[4];            // +0x1C
    int32_t                  m_userConnectState[4];        // +0x2C
    int32_t                  m_fsmState;                   // +0x3C
    SystemDialogClient       m_dialogClient;               // +0x40 (size 0x54)
    int32_t                  m_onlinePassScreenResult;     // +0x94
    OnlineAccessRequestQueue m_requestQueue;               // +0x98 (size 0x64)
    CallbackTrackerList      m_dialogCallbackTracker;      // +0xFC (size 0x44)
    bool8_t                  m_connectingOverlayDismissed; // +0x140
    uint8_t                  m_pad_141[3];

    OnlineAccessManager();
    virtual ~OnlineAccessManager();

    __declspec(noinline) bool RequiresPlatformSignIn(int32_t reqType);
    __declspec(noinline) bool RequiresFullOnlinePass(int32_t reqType);
    __declspec(noinline) bool RequiresServerConnection(int32_t reqType);
    __declspec(noinline) bool RequiresUplayOrOnlinePass(int32_t reqType);
    __declspec(noinline) bool ShowConnectionErrorDialog(int32_t reqType);
    __declspec(noinline) bool ShowPrivilegeDeniedDialog(int32_t reqType);
    __declspec(noinline) bool ShowUplayAccountPrompt(int32_t reqType);
    __declspec(noinline) bool ShowSignInConfirmationDialog(int32_t reqType);
    __declspec(noinline) bool RequiresOnlinePassCheck(int32_t reqType);
    __declspec(noinline) const char *GetDialogTitleId(int32_t reqType);
    __declspec(noinline) int32_t GetPrivilegeType(int32_t reqType);
    __declspec(noinline) int32_t GetConnectTimeoutSec(int32_t reqType);

    void OnConnectingOverlayCb(int32_t eventCode);

    void SetUserConnectionState(int32_t userId, int32_t state);
    bool HasPendingRequestType(int32_t reqType);
    void RegisterListeners();
    __declspec(noinline) bool CancelActiveStep(OnlineAccessRequest req);
    __declspec(noinline) void ShowConnectingOverlay(int32_t reqType);
    void BeginServerConnect(uint32_t userId);
    void BeginPlatformSignIn(int32_t userId);
    void BeginOnlinePassCheck();
    void CancelRequestsByType(int32_t reqType);
    __declspec(noinline) void StartRequest(int32_t reqType, int32_t userId);
    __declspec(noinline) void EnqueueRequest(int32_t reqType, OnlineAccessCallbackFn cb, int32_t userId);
    void RequestBackgroundConnect(int32_t userId, bool8_t flag);
};

#endif // DSF_SPIKE_TU04_ORBIT_STRING_ONLINE_ACCESS_H
