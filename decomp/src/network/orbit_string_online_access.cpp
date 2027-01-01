#include "network/OrbitStringOnlineAccess.h"
#include "network/SlrrTable.h"
#include "ui/MmDkMenuController.h"

AllocFn g_QuazalAllocator_AllocFn;
FreeFn g_QuazalAllocator_FreeFn;

// =========================================================================
// OrbitString (10 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A3440
char *OrbitString::GetCharPtr(int32_t index) {
    if (index < 0) {
        Orbit_ThrowOutOfRange();
    }
    if (index != 0 && index >= static_cast<int32_t>(GetCapacity())) {
        Orbit_ThrowOutOfRange();
    }
    return m_data + index;
}

// FUNCTION: DRIVER 0x004A3470
OrbitString::OrbitString() {
    m_data = g_OrbitStringEmptyBuf;
}

// FUNCTION: DRIVER 0x004A3480
void OrbitString::Destroy() {
    DestroyInline();
}

// FUNCTION: DRIVER 0x004A34C0
void OrbitString::ResizePreserve(int32_t newLen) {
    if (newLen + 1 > GetCapacityInline()) {
        char *buf = OrbitStringHeader::Allocate(newLen);
        memset(buf, 0, newLen + 1);
        char *oldData = m_data;
        if (oldData != 0) {
            int32_t copyLen = Orbit_StrLenAnsi(oldData);
            if (newLen < copyLen) {
                _ReadWriteBarrier();
                copyLen = newLen;
            }
            memcpy(buf, oldData, copyLen);
            Destroy();
        }
        m_data = buf;
        SetCapacity(newLen + 1);
    }
    m_data[newLen] = '\0';
}

// FUNCTION: DRIVER 0x004A3560
void OrbitString::AllocZeroed(int32_t newLen) {
    if (newLen + 1 > GetCapacityInline()) {
        DestroyInline();
        m_data = OrbitStringHeader::Allocate(newLen);
        SetCapacity(newLen + 1);
    }
    memset(m_data, 0, newLen + 1);
}

// =========================================================================
// NetworkErrorListeners / NetworkEventListeners Broadcast (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A35E0
void __cdecl NetworkErrorListeners_Broadcast(NetworkErrorEvent *ev) {
    typedef EventListenerNode<NetworkErrorEvent *> Node;
    if (Node::g_Head.m_next != &Node::g_Head) {
        Node cursor;
        cursor.m_callback = 0;
        cursor.InsertBefore(Node::g_Head.m_next);
        while (cursor.m_next != &Node::g_Head) {
            if (cursor.m_next->m_callback != 0) {
                cursor.m_next->m_callback(cursor.m_next, ev);
            }
            cursor.Unlink();
            cursor.InsertAfter(cursor.m_next);
        }
        cursor.Unlink();
    }
}

// FUNCTION: DRIVER 0x004A3690
void __cdecl NetworkEventListeners_Broadcast(NetworkEvent *ev) {
    typedef EventListenerNode<NetworkEvent *> Node;
    if (Node::g_Head.m_next != &Node::g_Head) {
        Node cursor;
        cursor.m_callback = 0;
        cursor.InsertBefore(Node::g_Head.m_next);
        while (cursor.m_next != &Node::g_Head) {
            if (cursor.m_next->m_callback != 0) {
                cursor.m_next->m_callback(cursor.m_next, ev);
            }
            cursor.Unlink();
            cursor.InsertAfter(cursor.m_next);
        }
        cursor.Unlink();
    }
}

// =========================================================================
// OnlineSessionInvite_Reset (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x004A3740
void OnlineSessionBaseManager::ResetInvite() {
    m_inviteData = OnlineSessionInviteData();
    m_inviteState = 0;
}

// =========================================================================
// OrbitString Constructors & Assignments (6 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A37D0
OrbitString::OrbitString(const void *buf, int32_t len) {
    m_data = g_OrbitStringEmptyBuf;
    if (buf != 0 && len > 0) {
        AllocZeroed(len);
        memcpy(m_data, buf, len);
    }
}

// Both assignments recheck capacity on the clamp path. Reusing cap folds away
// the second empty-buffer check and the prefix reload in VC9.
// FUNCTION: DRIVER 0x004A3810
OrbitString &OrbitString::AssignWide(const uint16_t *src) {
    if (reinterpret_cast<const void *>(m_data) == reinterpret_cast<const void *>(src)) {
        return *this;
    }
    if (src != 0) {
        int32_t len = Orbit_StrLenWide(src);
        if (len != 0) {
            if (reinterpret_cast<const void *>(src) != reinterpret_cast<const void *>(m_data)) {
                ResizePreserve(len);
                char *dst = m_data;
                int32_t cap = GetCapacityInline();
                if (len >= cap - 1) {
                    len = GetCapacityInline() - 1;
                }
                for (int32_t i = 0; i < len; ++i) {
                    uint16_t wc = src[i];
                    char ch = (wc > 0xFF) ? ' ' : static_cast<char>(wc);
                    dst[i] = ch;
                }
                dst[len] = '\0';
            }
            return *this;
        }
    }
    ClearToEmpty();
    return *this;
}

// FUNCTION: DRIVER 0x004A38B0
OrbitString &OrbitString::AssignAnsi(const char *src) {
    if (m_data == src) {
        return *this;
    }
    if (src != 0) {
        int32_t len = Orbit_StrLenAnsi(src);
        if (len != 0) {
            if (src != m_data) {
                ResizePreserve(len);
                char *dst = m_data;
                int32_t cap = GetCapacityInline();
                if (len >= cap - 1) {
                    len = GetCapacityInline() - 1;
                }
                for (int32_t i = 0; i < len; ++i) {
                    dst[i] = src[i];
                }
                dst[len] = '\0';
            }
            return *this;
        }
    }
    ClearToEmpty();
    return *this;
}

// FUNCTION: DRIVER 0x004A3940
uint32_t ErrorMessageManager::OpenSimpleWithCallback(
    uint32_t priority,
    CallbackTrackerList *tracker,
    void *owner,
    void *callbackFn,
    const uint16_t *title,
    const uint16_t *body,
    const uint16_t *confirmBtn)
{
    CallbackHandle cb(owner, callbackFn, tracker);
    return OpenSimple(priority, cb, title, body, confirmBtn);
}

// FUNCTION: DRIVER 0x004A39A0
OrbitString::OrbitString(const uint16_t *src) {
    m_data = g_OrbitStringEmptyBuf;
    AssignWide(src);
}

// FUNCTION: DRIVER 0x004A39C0
OrbitString::OrbitString(const char *src) {
    m_data = g_OrbitStringEmptyBuf;
    AssignAnsi(src);
}

// FUNCTION: DRIVER 0x004A39E0
OrbitString::OrbitString(const OrbitString &rhs) {
    m_data = g_OrbitStringEmptyBuf;
    if (this != &rhs) {
        AssignAnsi(rhs.m_data);
    }
}

// =========================================================================
// NetworkMemoryAllocator (2 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A3B40
void NetworkMemoryAllocator::SetSlot2Param(bool threadSafe) {
    g_HeapManager->SetSlotThreadSafe(2, threadSafe);
}

// FUNCTION: DRIVER 0x004A3B60
NetworkMemoryAllocator::NetworkMemoryAllocator() {
    g_HeapManager->CreateSlot(0xA2800, 1, true);
    Hermes_SetAllocators(&MspaceAlloc_HermesCallback, &MspaceRealloc_HermesCallback, &NetAlloc_HermesFree);
    g_HeapManager->CreateSlot(0x7D000, 0, true);
    Quazal_SetAllocators(&MspaceAlloc_QuazalCallback, &MspaceRealloc_QuazalCallback, &NetAlloc_QuazalFree);
    g_HeapManager->CreateSlot(0x145000, 2, true);
    g_QuazalAllocator_AllocFn = &QuazalSlot2_Alloc;
    g_QuazalAllocator_FreeFn = &QuazalSlot2_Free;
    g_HeapManager->SetSlotThreadSafe(2, false);
}

// =========================================================================
// SystemDialogClient / OnlinePassCheckResult / MenuScreenWrapper (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A3C30
int32_t SystemDialogClient::IsActive() const {
    if (m_priority != 11 && m_dialogId != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004A3C50
int32_t OnlinePassCheckResult::HasActivePassOrTrial() const {
    if (m_hasFullPass || (m_trialAvailable && m_trialDaysRemaining > 0)) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x004A3C70
void MenuScreenWrapper::CloseScreen(int32_t arg1, bool arg2) {
    if (m_menu != 0) {
        m_menu->PopScreen(arg1, arg2, 0);
    }
}

// =========================================================================
// OnlineAccessRequest Switch Table Queries (12 functions)
// =========================================================================

// FUNCTION: DRIVER 0x004A3CC0 SIZE 0x50
bool OnlineAccessManager::RequiresPlatformSignIn(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return true;
    case 4: return true;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return true;
    case 10: return true;
    case 11: return true;
    case 12: return false;
    case 13: return false;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3D10 SIZE 0x50
bool OnlineAccessManager::RequiresFullOnlinePass(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return false;
    case 3: return false;
    case 4: return false;
    case 5: return false;
    case 6: return false;
    case 7: return false;
    case 8: return false;
    case 9: return false;
    case 10: return false;
    case 11: return false;
    case 12: return false;
    case 13: return true;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3D60 SIZE 0x50
bool OnlineAccessManager::RequiresServerConnection(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return false;
    case 4: return false;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return true;
    case 10: return true;
    case 11: return true;
    case 12: return true;
    case 13: return true;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3DB0 SIZE 0x50
bool OnlineAccessManager::RequiresUplayOrOnlinePass(int32_t reqType) {
    switch (reqType) {
    case 1: return false;
    case 2: return false;
    case 3: return false;
    case 4: return false;
    case 5: return false;
    case 6: return false;
    case 7: return false;
    case 8: return false;
    case 9: return false;
    case 10: return false;
    case 11: return false;
    case 12: return true;
    case 13: return true;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3E20 SIZE 0x50
bool OnlineAccessManager::ShowConnectionErrorDialog(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return false;
    case 4: return false;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return true;
    case 10: return true;
    case 11: return true;
    case 12: return false;
    case 13: return false;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3E70 SIZE 0x50
bool OnlineAccessManager::ShowPrivilegeDeniedDialog(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return false;
    case 4: return true;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return true;
    case 10: return true;
    case 11: return true;
    case 12: return false;
    case 13: return false;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3EC0 SIZE 0x50
bool OnlineAccessManager::ShowUplayAccountPrompt(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return false;
    case 4: return false;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return false;
    case 10: return true;
    case 11: return true;
    case 12: return false;
    case 13: return true;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3F10 SIZE 0x50
bool OnlineAccessManager::ShowSignInConfirmationDialog(int32_t reqType) {
    switch (reqType) {
    case 1: return true;
    case 2: return true;
    case 3: return false;
    case 4: return true;
    case 5: return true;
    case 6: return true;
    case 7: return true;
    case 8: return true;
    case 9: return true;
    case 10: return true;
    case 11: return true;
    case 12: return false;
    case 13: return false;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3F60 SIZE 0x50
bool OnlineAccessManager::RequiresOnlinePassCheck(int32_t reqType) {
    switch (reqType) {
    case 1: return false;
    case 2: return false;
    case 3: return false;
    case 4: return false;
    case 5: return false;
    case 6: return true;
    case 7: return false;
    case 8: return false;
    case 9: return false;
    case 10: return false;
    case 11: return false;
    case 12: return false;
    case 13: return false;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x004A3FB0 SIZE 0x9C
const char *OnlineAccessManager::GetDialogTitleId(int32_t reqType) {
    switch (reqType) {
    case 1:
    case 2:
        return "ID:219326";
    case 5:
        return "ID:236657";
    case 7:
        return "ID:243670";
    case 6:
        return "ID:245704";
    case 8:
        return "ID:235529";
    case 12:
    case 13:
        return "";
    case 11:
        return "ID:223408";
    case 9:
        return "ID:219933";
    case 10:
        return "ID:248629";
    case 4:
        return "ID:221591";
    case 3:
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x004A4060 SIZE 0x70
int32_t OnlineAccessManager::GetPrivilegeType(int32_t reqType) {
    switch (reqType) {
    case 1: return 0;
    case 2: return 0;
    case 3: return 6;
    case 4: return 1;
    case 5: return 2;
    case 6: return 1;
    case 7: return 5;
    case 8: return 5;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 1;
    default: return -1;
    }
}

// FUNCTION: DRIVER 0x004A4180 SIZE 0x54
int32_t OnlineAccessManager::GetConnectTimeoutSec(int32_t reqType) {
    switch (reqType) {
    case 1: return 0;
    case 2: return 0;
    case 3: return 0;
    case 4: return 0;
    case 5: return 0;
    case 6: return 0;
    case 7: return 0;
    case 8: return 0;
    case 9: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 20;
    case 13: return 20;
    default: return 0;
    }
}

// =========================================================================
// OnlineAccessManager (15 functions) + OnlineAccessRequestQueue + Broadcast
// =========================================================================

// FUNCTION: DRIVER 0x004A41E0
void OnlineAccessManager::SetUserConnectionState(int32_t userId, int32_t state) {
    if (state != m_userConnectState[userId]) {
        if (m_requestQueue.m_count == 0) {
            m_fsmState = 0;
        }
        m_userConnectState[userId] = state;
    }
}

// FUNCTION: DRIVER 0x004A4210
bool OnlineAccessManager::HasPendingRequestType(int32_t reqType) {
    for (OnlineAccessRequest *it = m_requestQueue.Begin(); it != m_requestQueue.End(); ++it) {
        if (reqType == it->m_type) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x004A4290
OnlineAccessManager::OnlineAccessManager()
    : m_connectingOverlayDismissed(0) {
    for (int i = 0; i < 4; ++i) {
        m_userField0C[i] = 0;
        m_userSignedIn[i] = 0;
        m_userConnectState[i] = 0;
    }
    m_fsmState = 0;
    m_requestQueue.m_count = 0;
}

// FUNCTION: DRIVER 0x004A4320
OnlineAccessManager::~OnlineAccessManager() {
    m_requestQueue.ClearVolatile();
    Engine::Get()->m_platformUserService->UnregisterListener(this);
    Engine::Get()->m_onlineErrorManager->UnregisterListener(static_cast<IOnlineErrorListener *>(this));
}

// FUNCTION: DRIVER 0x004A43C0
void OnlineAccessManager::RegisterListeners() {
    Engine::Get()->m_platformUserService->RegisterListener(PlatformUserListenerPtrArg(this));
    Engine::Get()->m_onlineErrorManager->RegisterListener(static_cast<IOnlineErrorListener *>(this));
}

// FUNCTION: DRIVER 0x004A4420 SIZE 0x83
bool OnlineAccessManager::CancelActiveStep(OnlineAccessRequest req) {
    (void)req;
    switch (m_fsmState) {
    case 1:
    case 2:
    case 8:
    case 9:
    case 10:
    case 11:
        m_dialogClient.Dismiss();
        return true;
    case 7: {
        MenuController *ctrl = MenuRegistry_GetControllerById(11);
        if (ctrl->m_mmdkMenu != 0) {
            ctrl->m_mmdkMenu->PopScreen(1, 1, 0);
        }
        return true;
    }
    case 5:
    case 6:
        Engine::Get()->m_onlinePassManager->CancelActiveCheck();
        break;
    default:
        break;
    }
    return true;
}

// FUNCTION: DRIVER 0x004A44B0
void OnlineAccessManager::ShowConnectingOverlay(int32_t reqType) {
    if (Engine::GetOnlineSessionBaseMgr()->m_sessionState != 0x30 ||
        g_PauseMenuActiveFlag != 0 ||
        reqType != 12) {
        FrontendOverlayManager *overlay = Engine::GetFrontendOverlayManager().ptr;
        if (overlay != 0 && overlay->GetErrorMessageManager() != 0) {
            overlay->m_errorMsgMgr.OpenConnectingAscii(
                3,
                &m_dialogCallbackTracker,
                this,
                &OnlineAccessManager::OnConnectingOverlayDialogEvent,
                "ID:231348",
                "ID:231349",
                0);
            m_connectingOverlayDismissed = 0;
        }
    }
}

// FUNCTION: DRIVER 0x004A4530
void OnlineAccessManager::BeginServerConnect(uint32_t userId) {
    if (userId < 4) {
        if (static_cast<uint32_t>(Engine::GetPlatformUserService()->m_activeUserId) == userId) {
            m_fsmState = 4;
            int32_t state = m_userConnectState[userId];
            if (state == 0 || state == 3) {
                Engine::Get()->m_onlineAccountService->StartLogin(1);
                ShowConnectingOverlay(m_requestQueue.Front().m_type);
            } else if (state == 2) {
                ShowConnectingOverlay(m_requestQueue.Front().m_type);
            }
        }
    }
}

// FUNCTION: DRIVER 0x004A4740
void OnlineAccessManager::BeginPlatformSignIn(int32_t userId) {
    m_fsmState = 3;
    if (m_userSignedIn[userId] == 0) {
        Engine::Get()->m_platformUserService->ShowSignInUI(1);
    }
}

// FUNCTION: DRIVER 0x004A4780
void OnlineAccessManager::BeginOnlinePassCheck() {
    ShowConnectingOverlay(m_requestQueue.Front().m_type);
    g_OnlinePassCheckResult = OnlinePassCheckResult();
    Engine::GetOnlinePassManager()->InvokeCallbackActivated(
        reinterpret_cast<void *>(&OnlineAccessManager_StoreOnlinePassCheckResult));
    m_fsmState = 5;
}

// FUNCTION: DRIVER 0x004A4800
void OnlineAccessManager::CancelRequestsByType(int32_t reqType) {
    if (!m_requestQueue.Empty()) {
        if (m_requestQueue.Front().m_type == reqType) {
            m_connectingOverlayDismissed = 1;
            m_requestQueue.Front().m_callback(0, 7);
            if (CancelActiveStep(m_requestQueue.Front())) {
                m_fsmState = 0;
                m_requestQueue.EraseAt(m_requestQueue.Begin());
            }
        } else {
            OnlineAccessRequest *it = m_requestQueue.Begin();
            while (it != m_requestQueue.End()) {
                if (it->m_type == reqType) {
                    it->m_callback(0, 7);
                    it = m_requestQueue.EraseAt(it).m_ptr;
                } else {
                    ++it;
                }
            }
        }
    }
}

// FUNCTION: DRIVER 0x004A5590
void OnlineAccessManager::StartRequest(int32_t reqType, int32_t userId) {
    if (m_userSignedIn[userId] == 0) {
        if (ShowSignInConfirmationDialog(reqType)) {
            m_dialogClient.ShowSelectionDialog(
                5,
                GetDialogTitleId(reqType),
                "ID:246353",
                g_DialogStr_Yes,
                g_DialogStr_No,
                g_DialogStr_FooterYesNo,
                1,
                g_DialogStr_Cancel);
            m_fsmState = 1;
        } else if (RequiresPlatformSignIn(reqType)) {
            BeginPlatformSignIn(userId);
        } else {
            m_fsmState = 3;
        }
    } else {
        BeginPlatformSignIn(userId);
    }
}

// FUNCTION: DRIVER 0x004A5820
void OnlineAccessManager::EnqueueRequest(int32_t reqType, OnlineAccessCallbackFn cb, int32_t userId) {
    m_requestQueue.PushBack(OnlineAccessRequest(reqType, cb, userId));
    if (m_fsmState == 0) {
        StartRequest(reqType, userId);
    }
}

// FUNCTION: DRIVER 0x004A58B0
void OnlineAccessManager::RequestBackgroundConnect(int32_t userId, bool8_t flag) {
    if (userId == g_InvalidPlatformUserId.value) {
        userId = Engine::Get()->m_platformUserService->m_activeUserId;
        if (userId == g_InvalidPlatformUserId.value) {
            return;
        }
    }
    if (m_fsmState == 0) {
        if (flag != 0) {
            EnqueueRequest(13, &OnlineAccessManager_BackgroundConnectCb2, userId);
        } else {
            EnqueueRequest(12, &OnlineAccessManager_BackgroundConnectCb1, userId);
        }
    }
}

// FUNCTION: DRIVER 0x004A5A10
OnlineAccessRequestIter OnlineAccessRequestQueue::EraseAt(OnlineAccessRequest * volatile pos) {
    OnlineAccessRequest *dst = pos;
    OnlineAccessRequest *src = dst + 1;
    OnlineAccessRequest *end = End();
    if (src != end) {
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
        dst = pos;
    }
    --m_count;
    return OnlineAccessRequestIter(dst);
}

// FUNCTION: DRIVER 0x004A5A90
void __cdecl OnlineConnectListeners_Broadcast(OnlineConnectEvent *ev) {
    typedef EventListenerNode<OnlineConnectEvent *> Node;
    if (Node::g_Head.m_next != &Node::g_Head) {
        Node cursor;
        cursor.m_callback = 0;
        cursor.InsertBefore(Node::g_Head.m_next);
        while (cursor.m_next != &Node::g_Head) {
            if (cursor.m_next->m_callback != 0) {
                cursor.m_next->m_callback(cursor.m_next, ev);
            }
            cursor.Unlink();
            cursor.InsertAfter(cursor.m_next);
        }
        cursor.Unlink();
    }
}

// FUNCTION: DRIVER 0x008357E0
SlrrEntry *SlrrTable::BinarySearchEntry(uint32_t stringId) const {
    int32_t count = *m_headerPtr;
    if (count > 0) {
        int32_t lo = 0;
        int32_t hi = count;
        int32_t mid = count >> 1;
        while (lo < hi) {
            if (mid < 0) {
                return 0;
            }
            if (mid >= count) {
                break;
            }
            int64_t diff = static_cast<int64_t>(m_entriesPtr[mid].m_stringId) - static_cast<int64_t>(stringId);
            if (diff == 0) {
                return &m_entriesPtr[mid];
            }
            if (diff < 0) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
            mid = (lo + hi) >> 1;
        }
        if (mid >= 0 && mid < count && m_entriesPtr[mid].m_stringId == stringId) {
            return &m_entriesPtr[mid];
        }
    }
    return 0;
}

char g_OrbitEmptyStringStorage; // 0x016EC230
char *g_OrbitStringEmptyBuf = &g_OrbitEmptyStringStorage; // 0x00FD1610
