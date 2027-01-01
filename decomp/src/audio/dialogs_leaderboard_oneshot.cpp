#include "audio/DialogsLeaderboardOneShot.h"

// =========================================================================
// SystemMessageDialog / ErrorMessageDialog / ConnectingDialog / ErrorMessageSlot / ErrorMessageManager
// =========================================================================

// FUNCTION: DRIVER 0x0072AFE0
void ErrorMessageDialog::ForceAbort() {
    InvokeCallbackInline(6);
    m_dialogType = -1;
}

// FUNCTION: DRIVER 0x0072B200
void ConnectingDialog::ForceAbort() {
    InvokeCallbackInline(6);
    m_state = 5;
}

// FUNCTION: DRIVER 0x0072B230
uint32_t ErrorMessageSlot::OpenSimple(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn) {
    if (m_errorDialog.IsActive()) {
        return 0;
    }
    if (title == 0) {
        return 0;
    }
    if (body == 0) {
        return 0;
    }
    if (confirmBtn == 0) {
        return 0;
    }
    g_NextSystemDialogId += 0x10;
    m_errorDialog.InitSimple(&cbDesc, g_NextSystemDialogId + 2, title, body, confirmBtn, 0);
    return m_errorDialog.m_dialogId;
}

// FUNCTION: DRIVER 0x0072B2A0
uint32_t ErrorMessageSlot::OpenSelection(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, const uint16_t *cancelBtn, int32_t defaultHighlight) {
    if (m_errorDialog.IsActive()) {
        return 0;
    }
    bool valid = (title != 0 && body != 0 && confirmBtn != 0 && opt2 != 0 && opt1 != 0);
    if (!valid) {
        return 0;
    }
    g_NextSystemDialogId += 0x10;
    m_errorDialog.InitSelection(&cbDesc, g_NextSystemDialogId + 2, title, body, opt1, opt2, confirmBtn, defaultHighlight, cancelBtn);
    return m_errorDialog.m_dialogId;
}

// FUNCTION: DRIVER 0x0072B330
uint32_t ErrorMessageSlot::OpenConnecting(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel) {
    if (m_connectingDialog.m_state != 5) {
        return 0;
    }
    if (title == 0) {
        return 0;
    }
    if (body == 0) {
        return 0;
    }
    g_NextSystemDialogId += 0x10;
    ConnectingDialog &dlg = m_connectingDialog;
    dlg.Init(&cbDesc, g_NextSystemDialogId + 1, title, body);
    dlg.m_allowCancel = allowCancel;
    dlg.m_state = 0;
    return m_connectingDialog.m_dialogId;
}

// FUNCTION: DRIVER 0x0072B3A0
int32_t ErrorMessageSlot::Tick(MenuController *menuCtrl, bool replaceTop) {
    int32_t active = 0;
    if (m_connectingDialog.IsActive()) {
        active = m_connectingDialog.Tick(menuCtrl, replaceTop);
    }
    if (m_errorDialog.IsActive()) {
        if (m_errorDialog.Tick(menuCtrl, replaceTop && active == 0) != 0 || active != 0) {
            return 1;
        }
        return 0;
    }
    return active;
}

// FUNCTION: DRIVER 0x0072B420
void ErrorMessageSlot::ForceAbortAll() {
    if (m_connectingDialog.IsActive()) {
        m_connectingDialog.ForceAbort();
    }
    if (m_errorDialog.IsActive()) {
        m_errorDialog.ForceAbort();
    }
}

// FUNCTION: DRIVER 0x0072B4A0
bool ErrorMessageManager::HasPriority4Active() {
    uint32_t *it = m_activePriorityQueue.Begin();
    uint32_t *end = m_activePriorityQueue.End();
    while (it != end) {
        if (*it == 4) {
            return true;
        }
        ++it;
    }
    return false;
}

// FUNCTION: DRIVER 0x0072B4D0
void ErrorMessageManager::RequestClosePrioritySlot(int32_t priority) {
    ErrorMessageSlot &slot = m_prioritySlots[priority];
    if (slot.IsActive()) {
        slot.m_connectingDialog.m_state = 2;
        slot.m_errorDialog.m_state = 2;
    }
}

// FUNCTION: DRIVER 0x0072B510
SystemMessageDialog::SystemMessageDialog()
    : m_responseCode(-1)
    , m_textDirty(0)
    , m_cbDismissFlag(0) {
    WStr_CopySafe(m_titleWide, 0x100, &k_EmptyWideString);
    WStr_CopySafe(m_bodyWide, 0x400, &k_EmptyWideString);
}

// FUNCTION: DRIVER 0x0072B570
ErrorMessageDialog::ErrorMessageDialog() {
    m_defaultHighlight = -1;
    m_dialogType = -1;
    m_mmdkResponseVar = 0;
    m_state = 5;
    WStr_CopySafe(m_opt2Wide, 0x100, &k_EmptyWideString);
    WStr_CopySafe(m_opt1Wide, 0x100, &k_EmptyWideString);
    WStr_CopySafe(m_confirmBtnWide, 0x40, &k_EmptyWideString);
    WStr_CopySafe(m_cancelBtnWide, 0x40, &k_EmptyWideString);
}

// FUNCTION: DRIVER 0x0072B600
ConnectingDialog::ConnectingDialog() {
    m_state = 5;
    m_allowCancel = 0;
}

// FUNCTION: DRIVER 0x0072B630
uint32_t ErrorMessageManager::OpenConnecting(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel) {
    if (m_menuHost != 0 && priority <= 10) {
        ErrorMessageSlot *slot = &m_prioritySlots[priority];
        int32_t wasActive = slot->IsActive();
        uint32_t id = slot->OpenConnecting(cbDesc, title, body, allowCancel);
        if (id != 0 && wasActive == 0) {
            m_activePriorityQueue.PushBack(priority);
        }
        return id;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072B6C0
uint32_t ErrorMessageManager::OpenSimple(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn) {
    if (m_menuHost != 0 && priority <= 10) {
        ErrorMessageSlot *slot = &m_prioritySlots[priority];
        int32_t wasActive = slot->IsActive();
        uint32_t id = slot->OpenSimple(cbDesc, title, body, confirmBtn);
        if (id != 0 && wasActive == 0) {
            m_activePriorityQueue.PushBack(priority);
        }
        return id;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072B750
uint32_t ErrorMessageManager::OpenSelection(uint32_t priority, const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, const uint16_t *cancelBtn, int32_t defaultHighlight) {
    if (m_menuHost != 0 && priority <= 10) {
        ErrorMessageSlot *slot = &m_prioritySlots[priority];
        int32_t wasActive = slot->IsActive();
        uint32_t id = slot->OpenSelection(cbDesc, title, body, opt1, opt2, confirmBtn, cancelBtn, defaultHighlight);
        if (id != 0 && wasActive == 0) {
            m_activePriorityQueue.PushBack(priority);
        }
        return id;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072B800 SIZE 0x69
ErrorMessageManager::~ErrorMessageManager() {
    m_menuHost = 0;
}

// FUNCTION: DRIVER 0x0072B870
ErrorMessageManager::ErrorMessageManager() {
    m_menuHost = 0;
    m_field117AC = 0;
}

// FUNCTION: DRIVER 0x0072BA20 SIZE 0x85
void ErrorMessageManager::AbortAll() {
    if (m_activePriorityQueue.m_count != 0) {
        FrontendMenuManager *overlay = GetEngine()->m_frontendOverlayManager;
        uint32_t *it = m_activePriorityQueue.Begin();
        uint32_t *end = m_activePriorityQueue.End();
        for (; it != end; ++it) {
            m_prioritySlots[*it].ForceAbortAll();
        }
        m_activePriorityQueue.m_count = 0;
        _ReadWriteBarrier();
        MenuController *host = m_menuHost;
        m_field117AC = 0;
        overlay->SetLayerInputBlocked(host->m_layerId, 0);
        m_menuHost->m_isVisible = 0;
    }
}

// FUNCTION: DRIVER 0x0072BBE0
template <>
ErrorMessagePriorityQueue::Iterator ErrorMessagePriorityQueue::EraseAt(ErrorMessagePriorityQueue::Iterator pos) {
    uint32_t *dst = pos.m_ptr;
    uint32_t *src = dst + 1;
    uint32_t *end = End();
    if (src != end) {
        do {
            *dst = *src;
            ++src;
            ++dst;
        } while (src != end);
    }
    --m_count;
    return pos;
}

// =========================================================================
// VirtualKeyboardController
// =========================================================================

// FUNCTION: DRIVER 0x0072BC20
VirtualKeyboardController::~VirtualKeyboardController() {
}

// FUNCTION: DRIVER 0x0072BC50
void VirtualKeyboardController::ResetState() {
    m_state = 0;
}

// FUNCTION: DRIVER 0x0072BC60
VirtualKeyboardController::VirtualKeyboardController()
    : m_state(0)
    , m_minLen(0)
    , m_titleId(0)
    , m_descId(0)
    , m_defaultText(0)
    , m_filterMode(0)
    , m_allowEmpty(0)
    , m_cancelled(0)
    , m_confirmed(0)
    , m_filterTable(0)
    , m_maxLen(0xF1) {
}

// FUNCTION: DRIVER 0x0072BCC0
void VirtualKeyboardController::OpenPlatformKeyboard() {
    StringManager *strMgr = GetEngine()->m_stringManager;
    const uint16_t *title = strMgr->LookupById(m_titleId);
    const uint16_t *desc = strMgr->LookupById(m_descId);
    uint32_t modeFlags = g_VirtualKeyboardModeFlags[m_filterMode];
    PlatformKeyboardHost *kbHost = GetEngine()->m_platformKeyboardHost;
    kbHost->Open(m_maxLen, title, desc, m_inputWide, static_cast<bool8_t>(modeFlags & 1), static_cast<bool8_t>((modeFlags >> 3) & 1), 0);
    m_state = 1;
    m_cancelled = 0;
    m_confirmed = 0;
}

static inline uint32_t ClampU32(uint32_t val, uint32_t hi) {
    if (val > hi) {
        return hi;
    }
    return val;
}

// FUNCTION: DRIVER 0x0072BDB0
void VirtualKeyboardController::BeginInput(uint32_t maxLen, uint32_t titleId, uint32_t descId, const uint16_t *defaultText, int32_t filterMode, uint32_t minLen, bool8_t allowEmpty) {
    if (m_state == 0) {
        m_maxLen = ClampU32(maxLen, 0xF1);
        m_minLen = ClampU32(minLen, m_maxLen);
        m_titleId = titleId;
        Game_Snwprintf(m_titleKeyWide, 0x22, g_FormatIdWide, titleId);
        m_descId = descId;
        m_defaultText = defaultText;
        m_filterMode = filterMode;
        m_allowEmpty = allowEmpty;
        int32_t tableIdx = (filterMode < 4) ? filterMode : 0;
        m_filterTable = g_VirtualKeyboardFilterTables[tableIdx];
        WStr_CopySafe(m_inputWide, 0xF2, defaultText);
        OpenPlatformKeyboard();
    }
}

// FUNCTION: DRIVER 0x0072BE50
void VirtualKeyboardController::ShowValidationError(int32_t errorCode) {
    ErrorMessageManager *errMgr = GetEngine()->m_frontendOverlayManager->GetErrorMessageManager();
    const uint16_t *title;
    if (m_titleId != 0) {
        title = m_titleKeyWide;
    } else {
        title = g_VirtualKeyboardErrorTitleIds[errorCode];
    }
    const uint16_t *okBtn = g_OkButtonIdWide;
    const uint16_t *body = g_VirtualKeyboardErrorBodyIds[errorCode];
    {
        CallbackHandle cb(this, reinterpret_cast<void *>(&VirtualKeyboardController_OnValidationDialogEvent), &m_callbackTracker);
        errMgr->OpenSimple(9, cb, title, body, okBtn);
    }
    GetEngine()->m_overlayFeedbackService->OnValidationError();
    m_state = 4;
}

// =========================================================================
// ChallengeLeaderboardController & ChallengeLeaderboardFriendList
// =========================================================================

// FUNCTION: DRIVER 0x0072C360
ChallengeLeaderboardController::~ChallengeLeaderboardController() {
}

// FUNCTION: DRIVER 0x0072C9D0
void ChallengeLeaderboardController::ExitLeaderboard() {
    if (m_menuHost->m_layerId == 2) {
        CallLuaFunction("exitInGameLeaderboard", ">");
        return;
    }
    if (m_menuHost->m_mmdkMenu != 0) {
        m_menuHost->m_mmdkMenu->PopScreen(1, 1, 0);
    }
}

// FUNCTION: DRIVER 0x0072CA80
ChallengeLeaderboardController::ChallengeLeaderboardController()
    : m_field1B58(0)
    , m_field1B5C(0) {
    m_field1AFC = 1;
    m_scrollOffset = 1;
    m_pageStartRank = 1;
    m_flag1BBF = 1;
    m_field08 = 0;
    m_flag1BBB = 0;
    m_field1AE0 = 0;
    m_flag1BB8 = 0;
    m_flag1BB9 = 0;
    m_field1ADC = 0;
    m_flag1ABC = 0;
    m_field1AEC = 0;
    m_flag1BBA = 0;
    m_field1AF8 = 0;
    m_flag1BBD = 0;
    m_menuHost = 0;
    m_flag1BBC = 0;
}

template <typename T>
struct OnlineServiceRef {
    T *ptr;
};

static inline OnlineServiceRef<PresenceService> GetPresenceSlotRef(Engine *eng) {
    OnlineServiceRef<PresenceService> ref;
    ref.ptr = eng->m_presenceService;
    return ref;
}

// FUNCTION: DRIVER 0x0072CCC0
void __cdecl ChallengeLeaderboardController::StaticRowsCallback(void *rowsData, uint32_t arg2, bool8_t failed) {
    ChallengeLeaderboardController *ctrl = GetEngine()->m_challengeLeaderboardController;
    _ReadWriteBarrier();
    ctrl->OnLeaderboardRowsReceived(rowsData, arg2, failed);
}

// FUNCTION: DRIVER 0x0072CF30
void ChallengeLeaderboardController::OpenSelectedGamercard() {
    if (m_rowCount > 0) {
        int32_t selected;
        m_menuHost->GetIntVar("challengeLeaderboardIndex", &selected);
        if (m_rows[(selected - m_pageStartRank) + m_scrollOffset - 1].m_rank > 0) {
            GetPresenceSlotRef(GetEngine()).ptr->RequestUserPresence(m_rows[(selected - m_pageStartRank) + m_scrollOffset - 1].m_userId);
        }
    }
}

// FUNCTION: DRIVER 0x0072D7E0
void *ChallengeLeaderboardController::ScalarDeletingDtor(uint8_t flags) {
    this->ChallengeLeaderboardController::~ChallengeLeaderboardController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x0072D820
ChallengeLeaderboardFriendList::ChallengeLeaderboardFriendList(const ChallengeLeaderboardFriendList &other)
    : FixedPoolStorage<Node, 101>(other)
    , IntrusiveListBase<uint32_t>(other) {
    Link *end = &sentinel;
    sentinel.next = end;
    sentinel.prev = end;
    Link *prev = end;
    for (const Link *it = other.sentinel.next;
         it != &other.sentinel;
         it = it->next) {
        Node *node = pool_free_head;
        if (free_count != 0) {
            Node *nextFree = node->nextFree;
            new (&node->value) uint32_t(static_cast<const Node *>(it)->value);
            --free_count;
            pool_free_head = nextFree;
        } else {
            new (&node->value) uint32_t(static_cast<const Node *>(it)->value);
            ++pool_free_head;
        }
        ++active_count;
        node->prev = prev;
        node->next = end;
        prev->next = node;
        end->prev = node;
        prev = node;
    }
}

// =========================================================================
// OneShotSoundManager
// =========================================================================

// FUNCTION: DRIVER 0x0072D960
void OneShotSoundManager::SetMotionRTPCById(AkRtpcID rtpcId, AkRtpcValue value, int32_t playerIndex) {
    m_motionEmitters[playerIndex]->SetRTPC(rtpcId, value);
}

// FUNCTION: DRIVER 0x0072D980
void OneShotSoundManager::SetMotionRTPC(const char *rtpcName, AkRtpcValue value, int32_t playerIndex) {
    AkUniqueID rtpcId = AK::SoundEngine::GetIDFromString(rtpcName);
    m_motionEmitters[playerIndex]->SetRTPC(rtpcId, value);
}

// FUNCTION: DRIVER 0x0072D9B0 SIZE 0x79
void OneShotSoundManager::SetRTPC(AkRtpcID rtpcId, AkRtpcValue value) {
    for (int32_t i = 0; i < 2; ++i) {
        m_player2dEmitters[i]->SetRTPC(rtpcId, value);
    }
    m_guiEmitter->SetRTPC(rtpcId, value);
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_activeSoundsSentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = m_activeSoundsSentinel.next; it != end; it = it->next) {
        if (it->value.m_playingId != 0 && it->value.m_emitter != 0) {
            it->value.m_emitter->SetRTPC(rtpcId, value);
        }
    }
}

static __forceinline void StopActiveSoundInList(IntrusiveListSentinel<OneShotSoundEntry> *sentinel, AkPlayingID playingId) {
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(sentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = sentinel->next; it != end; it = it->next) {
        if (it->value.m_playingId == playingId) {
            it->value.m_emitter->StopPlayingID(playingId);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0072DC00
void OneShotSoundManager::Stop(AkPlayingID playingId) {
    for (int32_t i = 0; i < 2; ++i) {
        if (m_player2dEmitters[i]->IsPlayingID(playingId)) {
            m_player2dEmitters[i]->StopPlayingID(playingId);
            return;
        }
    }
    if (m_guiEmitter->IsPlayingID(playingId)) {
        m_guiEmitter->StopPlayingID(playingId);
        return;
    }
    StopActiveSoundInList(&m_activeSoundsSentinel, playingId);
}

// FUNCTION: DRIVER 0x0072DC90 SIZE 0x97
void OneShotSoundManager::PostStopEvent(AkPlayingID playingId, AkUniqueID stopEventId) {
    for (int32_t i = 0; i < 2; ++i) {
        if (m_player2dEmitters[i]->IsPlayingID(playingId)) {
            m_player2dEmitters[i]->PostEventSimple(stopEventId);
            return;
        }
    }
    if (m_guiEmitter->IsPlayingID(playingId)) {
        m_guiEmitter->PostEventSimple(stopEventId);
        return;
    }
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_activeSoundsSentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = m_activeSoundsSentinel.next; it != end; it = it->next) {
        if (it->value.m_playingId == playingId) {
            it->value.m_emitter->PostEventSimple(stopEventId);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x0072DD30
void OneShotSoundManager::StopAll() {
    for (int32_t i = 0; i < 2; ++i) {
        m_player2dEmitters[i]->StopAll();
    }
    m_guiEmitter->StopAll();
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_activeSoundsSentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = m_activeSoundsSentinel.next; it != end; it = it->next) {
        it->value.m_emitter->StopAll();
    }
}

// FUNCTION: DRIVER 0x0072DD80 SIZE 0x65
bool OneShotSoundManager::IsPlaying(AkPlayingID playingId) {
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_activeSoundsSentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = m_activeSoundsSentinel.next; it != end; it = it->next) {
        if (it->value.m_playingId == playingId) {
            return true;
        }
    }
    for (int32_t i = 0; i < 2; ++i) {
        if (m_player2dEmitters[i]->IsPlayingID(playingId)) {
            return true;
        }
    }
    return m_guiEmitter->IsPlayingID(playingId);
}

// FUNCTION: DRIVER 0x0072DDF0
bool OneShotSoundManager::IsPlayingEvent(AkUniqueID eventId, int32_t playerIndex) {
    IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_activeSoundsSentinel);
    for (IntrusiveNode<OneShotSoundEntry> *it = m_activeSoundsSentinel.next; it != end; it = it->next) {
        if (it->value.m_playingId != 0 && it->value.m_emitter->IsPlayingEventId(eventId)) {
            return true;
        }
    }
    for (int32_t i = 0; i < 2; ++i) {
        if (playerIndex == -1 || playerIndex == i) {
            AudioEmitter *emitter = m_player2dEmitters[i];
            if (emitter->IsPlayingEventId(eventId)) {
                return true;
            }
        }
    }
    return m_guiEmitter->IsPlayingEventId(eventId);
}

// FUNCTION: DRIVER 0x0072DEF0
void OneShotSoundManager::ResetMotionListenerMasks() {
    m_motionEmitters[0]->SetActiveListeners(4);
    m_motionEmitters[1]->SetActiveListeners(8);
}

static inline AkPlayingID PlayOnEmitter(AudioEmitter *emitter, AkUniqueID eventId, bool8_t preventDuplicate) {
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// FUNCTION: DRIVER 0x0072DF50
AkPlayingID OneShotSoundManager::PlayByEventId(AkUniqueID eventId, int32_t playerIndex, bool8_t preventDuplicate) {
    if (playerIndex < 2) {
        return PlayOnEmitter(m_player2dEmitters[playerIndex], eventId, preventDuplicate);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072DFA0
AkPlayingID OneShotSoundManager::Play(const char *eventName, int32_t playerIndex, bool8_t preventDuplicate) {
    AkUniqueID eventId = AK::SoundEngine::GetIDFromString(eventName);
    if (playerIndex < 2) {
        AudioEmitter *emitter = m_player2dEmitters[playerIndex];
        if (eventId != 0) {
            if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
                return 0;
            }
            return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072E000
AkPlayingID OneShotSoundManager::PlayMotionByEventId(AkUniqueID eventId, int32_t playerIndex, bool8_t preventDuplicate) {
    m_motionEmitters[playerIndex]->SetActiveListeners(1 << (playerIndex + 2));
    AudioEmitter *emitter = m_motionEmitters[playerIndex];
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// FUNCTION: DRIVER 0x0072E060
AkPlayingID OneShotSoundManager::PlayGUIByEventId(AkUniqueID eventId, bool8_t preventDuplicate) {
    AudioEmitter *emitter = m_guiEmitter;
    if (eventId == 0) {
        return 0;
    }
    if (preventDuplicate != 0 && emitter->IsPlayingEventId(eventId)) {
        return 0;
    }
    return emitter->PostEvent(eventId, AudioEmitterUserCallback(), 0, 5);
}

// Zero-filled .data in PC 1.04.
uint32_t g_NextSystemDialogId = 0; // 0x0124A7B0

extern const uint16_t k_KeyboardAlphanumeric[] = {
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L',
    'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X',
    'Y', 'Z', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v',
    'w', 'x', 'y', 'z', '0', '1', '2', '3', '4', '5', '6', '7',
    '8', '9', ' ', 0
};
extern const uint16_t k_KeyboardId243756[] = { 'I', 'D', ':', '2', '4', '3', '7', '5', '6', 0 };
extern const uint16_t k_KeyboardId221591[] = { 'I', 'D', ':', '2', '2', '1', '5', '9', '1', 0 };
extern const uint16_t k_KeyboardId243757[] = { 'I', 'D', ':', '2', '4', '3', '7', '5', '7', 0 };
extern const uint16_t k_KeyboardId243758[] = { 'I', 'D', ':', '2', '4', '3', '7', '5', '8', 0 };
extern const uint16_t k_KeyboardId243759[] = { 'I', 'D', ':', '2', '4', '3', '7', '5', '9', 0 };
extern const uint16_t k_KeyboardId248723[] = { 'I', 'D', ':', '2', '4', '8', '7', '2', '3', 0 };
extern const uint16_t k_KeyboardId221771[] = { 'I', 'D', ':', '2', '2', '1', '7', '7', '1', 0 };

const uint32_t g_VirtualKeyboardModeFlags[4] = { 0, 12, 12, 3 };
const uint16_t *g_VirtualKeyboardFilterTables[4] = {
    &k_EmptyWideString,
    k_KeyboardAlphanumeric,
    k_KeyboardAlphanumeric,
    &k_EmptyWideString
};
const uint16_t *g_VirtualKeyboardErrorTitleIds[6] = {
    k_KeyboardId243756,
    k_KeyboardId243756,
    k_KeyboardId243756,
    k_KeyboardId243756,
    k_KeyboardId221591,
    k_KeyboardId221591
};
const uint16_t *g_VirtualKeyboardErrorBodyIds[6] = {
    k_KeyboardId243757,
    k_KeyboardId243758,
    k_KeyboardId243759,
    k_KeyboardId248723,
    k_KeyboardId221771,
    0
};

const uint16_t k_EmptyWideString = L'\0';
