#include "network/MoodLoadingOnlineError.h"

// =========================================================================
// Group 1: MoodManager, MoodState, ZapLevel (0x004A0720..0x004A0C90)
// =========================================================================

// FUNCTION: DRIVER 0x004A0720
void MoodManager::UpdateAndGetBlendedState(MoodState *outState, int32_t playerIdx) {
    if (g_PauseMenuActiveFlag != m_playerMoodStacks[playerIdx].pause_override_active) {
        SetGlobalOverrideActive(g_PauseMenuActiveFlag, playerIdx);
    }
    if (Engine::Get()->m_playerVehicleMgr != 0) {
        CameraHandle cam = Engine::Get()->m_playerVehicleMgr->GetViewportCamera(playerIdx);
        int32_t behaviour = cam.ptr->GetBehaviourType();
        if (behaviour >= 4 && behaviour <= 5) {
            SetInCarCameraActive(true, playerIdx);
        } else {
            SetInCarCameraActive(false, playerIdx);
        }
    }
    if (CheckNeedsReblend(playerIdx)) {
        m_playerMoodStacks[playerIdx].cached_zap_level_float = GetEffectiveZapLevelFloat(playerIdx);
        EvaluateAndBlendStack(&m_playerMoodStacks[playerIdx].blended_state, playerIdx);
        CapturePlayerPosAndZapLevel(playerIdx);
        m_playerMoodStacks[playerIdx].is_dirty = 0;
        FlushLuaCallbacks();
    }
    *outState = m_playerMoodStacks[playerIdx].blended_state;
}

// FUNCTION: DRIVER 0x004A0950
void MoodCallbackQueue::Push(const int32_t &val) {
    new (&m_items[m_count]) int32_t(val);
    ++m_count;
}

// FUNCTION: DRIVER 0x004A0970
ZapLevel &ZapLevel::AssignValidated(const ZapLevel &rhs) {
    if (this != &rhs) {
        int32_t v = rhs.m_level;
        if ((v >= 0 && v <= g_ZapLevel_Five) ||
            v == g_ZapLevel_Six ||
            v == g_ZapLevel_Seven ||
            v == g_ZapLevel_Eight) {
            m_level = v;
        }
    }
    return *this;
}

// FUNCTION: DRIVER 0x004A09B0
MoodEntryMeta::MoodEntryMeta(const MoodEntryMeta &rhs)
    : params(rhs.params)
    , mood_type(rhs.mood_type)
    , weight(rhs.weight)
    , is_fading_out(rhs.is_fading_out)
    , is_finished(rhs.is_finished)
    , name(rhs.name) {}

struct MoodListIter {
    TU04PoolNode<MoodEntry> *m_node;

    __forceinline bool operator!=(const MoodListIter &rhs) const { return m_node != rhs.m_node; }
    __forceinline MoodListIter &operator++() { m_node = m_node->next; return *this; }
    __forceinline MoodEntry &operator*() const { return m_node->value; }
};

struct MoodNameMatchesPred {
    FixedString28 m_name;
    __forceinline bool operator()(MoodEntry &entry) {
        const char *target = m_name.c_str();
        return strcmp(entry.meta.name.c_str(), target) == 0;
    }
};

// FUNCTION: DRIVER 0x004A0A50
MoodListIter __cdecl MoodList_FindNodeByName(
    MoodListIter first,
    MoodListIter last,
    MoodNameMatchesPred pred)
{
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x004A0AC0 SIZE 0xD1
void MoodState::ZeroAll() {
    std::fill(group_weights, group_weights + 14, 0.0f);
    std::fill(scalar_params, scalar_params + 48, 0.0f);
    Vec4f zeroVec;
    zeroVec.x = 0.0f;
    zeroVec.y = 0.0f;
    zeroVec.z = 0.0f;
    zeroVec.w = 0.0f;
    std::fill(vec4_params, vec4_params + 20, zeroVec);
    std::fill(blend_slots, blend_slots + 2, MakeMoodBlendSlot(0, 0, 0.0f));
}

// FUNCTION: DRIVER 0x004A0BA0
MoodManager *MoodManager::ScalarDeletingDtor(uint8_t flags) {
    this->MoodManager::~MoodManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004A0C10
template <>
TU04PoolNode<MoodEntry> *TU04FixedPoolList<MoodEntry, 16>::AllocNode(const MoodEntry &val) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->prev;
        new (&node->value) MoodEntry(val);
        --free_count;
        ++active_count;
        pool_free_head = nextFree;
        return node;
    }
    new (&node->value) MoodEntry(val);
    ++pool_free_head;
    ++active_count;
    return node;
}

// FUNCTION: DRIVER 0x004A0C90
MoodEntryMeta &MoodEntryMeta::operator=(const MoodEntryMeta &rhs) {
    params = rhs.params;
    mood_type = rhs.mood_type;
    weight = rhs.weight;
    is_fading_out = rhs.is_fading_out;
    is_finished = rhs.is_finished;
    name = rhs.name;
    return *this;
}

// =========================================================================
// Group 2: ReplayVec4, ReplayMoodState & STL transform (0x004A0D60..0x004A14B0)
// =========================================================================

// FUNCTION: DRIVER 0x004A0D60 SIZE 0x5F
__declspec(noinline) ReplayVec4 * __cdecl Stl_Transform_Vec4Range_Pack(
    const Vec4f *first,
    const Vec4f *last,
    ReplayVec4 *dest,
    ReplayVec4 (__cdecl *func)(const Vec4f &),
    std::forward_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; first != last; ++first, ++dest) {
        *dest = func(*first);
    }
    return dest;
}

// FUNCTION: DRIVER 0x004A0DC0
ReplayVec4 __cdecl ReplayVec4_PackFromVec4(const Vec4f &v) {
    ReplayVec4 out;
    out.SetX(v.x);
    out.SetY(v.y);
    out.SetZ(v.z);
    out.SetW(v.w);
    return out;
}

// FUNCTION: DRIVER 0x004A0DF0
__declspec(noinline) Vec4f * __cdecl Stl_Transform_Vec4Range_Unpack(
    const ReplayVec4 *first,
    const ReplayVec4 *last,
    Vec4f *dest,
    std::const_mem_fun_ref_t<Vec4f, ReplayVec4> func,
    std::forward_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; first != last; ++first, ++dest) {
        *dest = func(*first);
    }
    return dest;
}

static __forceinline Vec4f MakeVec4fHelper(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x004A0E50
Vec4f ReplayVec4::UnpackToVec4() const {
    return MakeVec4fHelper(x, y, z, w);
}

// FUNCTION: DRIVER 0x004A0FE0
const char * __cdecl ReplayMoodLayer_GetEndianSwapDescriptor() {
    static char s_desc[89];
    static bool8_t s_init = 0;
    if (!s_init) {
        s_init = 1;
        memset(s_desc, 'v', 20);
        memset(s_desc + 20, 't', 48);
        s_desc[68] = 's';
        s_desc[69] = 's';
        s_desc[70] = 't';
        s_desc[71] = 's';
        s_desc[72] = 's';
        s_desc[73] = 't';
        memset(s_desc + 74, 't', 14);
        s_desc[88] = '\0';
    }
    return s_desc;
}

// Forward declarations of checked transform wrappers used by ReplayMoodState
__declspec(noinline) stdext::checked_array_iterator<ReplayVec4 *> __cdecl Stl_CheckedTransform_Vec4Range_Pack(
    const Vec4f *first,
    const Vec4f *last,
    stdext::checked_array_iterator<ReplayVec4 *> dest,
    ReplayVec4 (__cdecl *func)(const Vec4f &),
    std::random_access_iterator_tag,
    std::_Range_checked_iterator_tag);

__declspec(noinline) stdext::checked_array_iterator<Vec4f *> __cdecl Stl_CheckedTransform_Vec4Range_Unpack(
    const ReplayVec4 *first,
    const ReplayVec4 *last,
    stdext::checked_array_iterator<Vec4f *> dest,
    std::const_mem_fun_ref_t<Vec4f, ReplayVec4> func,
    std::random_access_iterator_tag,
    std::_Range_checked_iterator_tag);

__declspec(noinline) ReplayVec4 * __cdecl Stl_CheckedTransform_Vec4Array20_Pack(
    const Vec4f *first,
    const Vec4f *last,
    ReplayVec4 (&dest)[20],
    ReplayVec4 (__cdecl *func)(const Vec4f &));

__declspec(noinline) Vec4f * __cdecl Stl_CheckedTransform_Vec4Array20_Unpack(
    const ReplayVec4 *first,
    const ReplayVec4 *last,
    Vec4f (&dest)[20],
    std::const_mem_fun_ref_t<Vec4f, ReplayVec4> func);

// FUNCTION: DRIVER 0x004A11C0
ReplayMoodState::ReplayMoodState(const MoodState &src) {
    Stl_CheckedCopy_Float48(src.scalar_params, src.scalar_params + 48, scalar_params);
    Stl_CheckedTransform_Vec4Array20_Pack(src.vec4_params, src.vec4_params + 20, vec4_params, &ReplayVec4_PackFromVec4);
    Stl_CheckedCopy_MoodBlendSlot2(src.blend_slots, src.blend_slots + 2, blend_slots);
    Stl_CheckedCopy_Float14(src.group_weights, src.group_weights + 14, group_weights);
}

// FUNCTION: DRIVER 0x004A1230
MoodState ReplayMoodState::UnpackToRuntime() const {
    MoodState out;
    Stl_CheckedCopy_Float48(scalar_params, scalar_params + 48, out.scalar_params);
    Stl_CheckedTransform_Vec4Array20_Unpack(
        vec4_params, vec4_params + 20, out.vec4_params, std::mem_fun_ref(&ReplayVec4::UnpackToVec4));
    Stl_CheckedCopy_MoodBlendSlot2(blend_slots, blend_slots + 2, out.blend_slots);
    Stl_CheckedCopy_Float14(group_weights, group_weights + 14, out.group_weights);
    return out;
}

// FUNCTION: DRIVER 0x004A12A0
__declspec(noinline) stdext::checked_array_iterator<ReplayVec4 *> __cdecl Stl_CheckedTransform_Vec4Range_Pack(
    const Vec4f *first,
    const Vec4f *last,
    stdext::checked_array_iterator<ReplayVec4 *> dest,
    ReplayVec4 (__cdecl *func)(const Vec4f &),
    std::random_access_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    stdext::checked_array_iterator<ReplayVec4 *> result = dest + (last - first);
    Stl_Transform_Vec4Range_Pack(first, last, _CHECKED_BASE(dest), func,
        std::forward_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x004A1330
__declspec(noinline) stdext::checked_array_iterator<Vec4f *> __cdecl Stl_CheckedTransform_Vec4Range_Unpack(
    const ReplayVec4 *first,
    const ReplayVec4 *last,
    stdext::checked_array_iterator<Vec4f *> dest,
    std::const_mem_fun_ref_t<Vec4f, ReplayVec4> func,
    std::random_access_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    stdext::checked_array_iterator<Vec4f *> result = dest + (last - first);
    Stl_Transform_Vec4Range_Unpack(first, last, _CHECKED_BASE(dest), func,
        std::forward_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x004A1450
__declspec(noinline) ReplayVec4 * __cdecl Stl_CheckedTransform_Vec4Array20_Pack(
    const Vec4f *first,
    const Vec4f *last,
    ReplayVec4 (&dest)[20],
    ReplayVec4 (__cdecl *func)(const Vec4f &))
{
    stdext::checked_array_iterator<ReplayVec4 *> destIt = stdext::make_checked_array_iterator(dest, 20);
    stdext::checked_array_iterator<ReplayVec4 *> res = Stl_CheckedTransform_Vec4Range_Pack(
        first, last, destIt, func,
        std::_Iter_random(first, destIt), std::_Range_checked_iterator_tag());
    return res.base();
}

// FUNCTION: DRIVER 0x004A14B0
__declspec(noinline) Vec4f * __cdecl Stl_CheckedTransform_Vec4Array20_Unpack(
    const ReplayVec4 *first,
    const ReplayVec4 *last,
    Vec4f (&dest)[20],
    std::const_mem_fun_ref_t<Vec4f, ReplayVec4> func)
{
    stdext::checked_array_iterator<Vec4f *> destIt = stdext::make_checked_array_iterator(dest, 20);
    stdext::checked_array_iterator<Vec4f *> res = Stl_CheckedTransform_Vec4Range_Unpack(
        first, last, destIt, func,
        std::_Iter_random(first, destIt), std::_Range_checked_iterator_tag());
    return res.base();
}

// =========================================================================
// Group 3: LoadingScreenManager (0x004A1EE0..0x004A2230)
// =========================================================================

// FUNCTION: DRIVER 0x004A1EE0
void LoadingScreenManager::UnloadGuiPermanentChunk() {
    m_iLoadingVarPtr = 0;
    Engine::GetAsyncFChunkLoader().ptr->ReleaseRequest(&m_fchunkRequest);
}

// FUNCTION: DRIVER 0x004A1F10
void LoadingScreenManager::MarkMenuLoadingActive(int32_t unused) {
    (void)unused;
    if (!m_menuLoadingFlagSet) {
        if (m_iLoadingVarPtr != 0) {
            *m_iLoadingVarPtr = 1;
            m_menuLoadingFlagSet = 1;
            return;
        }
        if (Engine::Get()->m_hudManager->SetHudIntParam("Loading", "iLoading", 1) == 0) {
            m_menuLoadingFlagSet = 1;
        }
    }
}

// FUNCTION: DRIVER 0x004A1F70
void LoadingScreenManager::SuspendGameplaySystems() {
    if (Engine::Get()->m_frontendOverlayManager != 0) {
        Engine::Get()->m_frontendOverlayManager->SetLayerInputBlocked(11, true);
    }
    if (Engine::Get()->m_controller != 0) {
        Engine::Get()->m_controller->Suspend();
    }
    if (Engine::Get()->m_cameraSubController != 0) {
        Engine::Get()->m_cameraSubController->Suspend();
    }
}

// FUNCTION: DRIVER 0x004A1FF0
void LoadingScreenManager::ResumeGameplaySystems() {
    if (Engine::Get()->m_frontendOverlayManager != 0) {
        Engine::Get()->m_frontendOverlayManager->SetLayerInputBlocked(11, false);
    }
    if (Engine::Get()->m_controller != 0) {
        Engine::Get()->m_controller->Resume();
    }
    if (Engine::Get()->m_cameraSubController != 0) {
        Engine::Get()->m_cameraSubController->Resume();
    }
}

// FUNCTION: DRIVER 0x004A2070
void LoadingScreenManager::SetStatus(int32_t status) {
    if (m_loadingStatus != status) {
        m_loadingStatus = status;
        Engine::Get()->m_hudManager->SetHudIntParam("Loading", "loadingStatus", m_loadingStatus == 0);
    }
}

// NOTE: 0x004A20C0 (LoadingScreenManager::Begin) moved to wip.cpp (2-byte coalescing diff at +087)

// FUNCTION: DRIVER 0x004A2170
void LoadingScreenManager::Deactivate() {
    if (m_isActive) {
        m_isActive = 0;
        Engine::Get()->m_overlayRenderLayer->RemoveOverlay(OverlayPtrArg(this));
        ResumeGameplaySystems();
        Engine::GetAudioManager().ptr->SetLoadingScreen(false);
        Engine::Get()->m_gameSoundManager->StopFrontendEvent();
        if (m_iLoadingVarPtr != 0) {
            *m_iLoadingVarPtr = 0;
            m_menuLoadingFlagSet = 0;
            return;
        }
        Engine::Get()->m_hudManager->SetHudIntParam("Loading", "iLoading", 0);
        m_menuLoadingFlagSet = 0;
    }
}

// FUNCTION: DRIVER 0x004A2230
void LoadingScreenManager::SetStatusComplete() {
    if (m_loadingStatus != 1) {
        m_loadingStatus = 1;
        Engine::Get()->m_hudManager->SetHudIntParam("Loading", "loadingStatus", m_loadingStatus == 0);
    }
}

// =========================================================================
// Group 4: Hermes, NetworkManager, OnlineErrorManager, OrbitString (0x004A22C0..0x004A3420)
// =========================================================================

// FUNCTION: DRIVER 0x004A22C0
HermesAsyncCallContextBase::HermesAsyncCallContextBase()
    : m_callback(0) {}

// FUNCTION: DRIVER 0x004A22D0
HermesAsyncCallContextWithData::HermesAsyncCallContextWithData(void *userData)
    : m_userData(userData) {}

// FUNCTION: DRIVER 0x004A22F0
bool NetworkManager::IsLANMode() {
    return Hermes_GetLANService()->IsLANMode() || m_lobbyState == 13;
}

// FUNCTION: DRIVER 0x004A2340 SIZE 0x12C
const wchar_t *OnlineErrorManager::GetBodyStringId(int32_t errorCode) {
    switch (errorCode) {
    case 25: return L"";
    case 4:  return L"ID:221771";
    case 5:  return L"ID:249127";
    case 8:
    case 17: return L"ID:221778";
    case 10:
    case 11: return L"ID:221775";
    case 12: return L"ID:221609";
    case 13: return L"ID:221608";
    case 7:  return L"ID:242006";
    case 6:
    case 14:
    case 23: return L"ID:221602";
    case 15: return L"ID:221603";
    case 16: return L"ID:233136";
    case 18: return L"ID:221728";
    case 24: return L"ID:247134";
    case 19: return L"ID:246218";
    case 20: return L"ID:248261";
    case 21: return L"ID:246219";
    case 22: return L"ID:246653";
    case 9:  return L"Trial Period Ended";
    case 2:  return L"ID:249084";
    case 1:  return L"ID:249085";
    case 0:  return L"ID:249086";
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x004A2470 SIZE 0x98
const wchar_t *OnlineErrorManager::GetTitleStringId(int32_t errorCode) {
    switch (errorCode) {
    case 0:  return L"ID:221591";
    case 1:  return L"ID:221591";
    case 2:  return L"ID:221591";
    case 4:  return L"ID:221591";
    case 5:  return L"ID:221591";
    case 6:  return L"ID:221591";
    case 7:  return L"ID:221591";
    case 8:  return L"ID:221591";
    case 9:  return L"ID:221591";
    case 10: return L"ID:221591";
    case 11: return L"ID:221591";
    case 12: return L"ID:221591";
    case 13: return L"ID:221591";
    case 14: return L"ID:221591";
    case 15: return L"ID:221591";
    case 16: return L"ID:221591";
    case 17: return L"ID:221591";
    case 18: return L"ID:221591";
    case 19: return L"ID:221591";
    case 20: return L"ID:221591";
    case 21: return L"ID:246305";
    case 22: return L"ID:246656";
    case 23: return L"ID:221591";
    case 24: return L"ID:221591";
    case 25: return L"ID:221591";
    default: return 0;
    }
}

// FUNCTION: DRIVER 0x004A2510 SIZE 0x78
int32_t OnlineErrorManager::GetRecoveryAction(int32_t errorCode) {
    switch (errorCode) {
    case 15:
    case 16:
    case 17:
    case 21:
    case 22:
    case 24:
        return 0;
    case 19:
    case 20:
        return 1;
    case 23:
        return 3;
    case 1:
        return 5;
    case 2:
        return 4;
    default:
        return 2;
    }
}

// FUNCTION: DRIVER 0x004A25A0
void OnlineErrorManager::UnregisterListener(IOnlineErrorListener *listener) {
    m_listeners.Remove(OnlineErrorListenerPtr(listener));
}

// FUNCTION: DRIVER 0x004A2630
void OnlineErrorManager::RegisterListener(IOnlineErrorListener *listener) {
    OnlineErrorListenerList::Node *node = m_listeners.pool_free_head;
    if (m_listeners.free_count != 0) {
        OnlineErrorListenerList::Node *nextFree = node->nextFree;
        new (&node->value) OnlineErrorListenerPtr(listener);
        --m_listeners.free_count;
        m_listeners.pool_free_head = nextFree;
    } else {
        new (&node->value) OnlineErrorListenerPtr(listener);
        ++m_listeners.pool_free_head;
    }
    ++m_listeners.active_count;
    OnlineErrorListenerList::Link *end = &m_listeners.sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x007F0620
__declspec(noinline)
TU04FixedPoolList<OnlineErrorListenerPtr, 10>::TU04FixedPoolList(const OnlineErrorListenerList &rhs)
    : TU04PoolStorage<OnlineErrorListenerPtr, 10>(),
      TU04PoolSentinel<OnlineErrorListenerPtr>(rhs) {
    Link *end = &sentinel;
    sentinel.next = end;
    sentinel.prev = end;
    Link *tail = end;
    for (const Link *it = rhs.sentinel.next; it != &rhs.sentinel; it = it->next) {
        Node *node = pool_free_head;
        if (free_count != 0) {
            Node *nextFree = node->nextFree;
            new (&node->value) OnlineErrorListenerPtr(static_cast<const Node *>(it)->value);
            --free_count;
            pool_free_head = nextFree;
        } else {
            new (&node->value) OnlineErrorListenerPtr(static_cast<const Node *>(it)->value);
            pool_free_head = pool_free_head + 1;
        }
        ++active_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x004A2680
bool OnlineErrorManager::AnyListenerSuppressesError(int32_t errorCode) {
    OnlineErrorListenerList copy(m_listeners);
    const OnlineErrorListenerList::Link *end = &copy.sentinel;
    for (const OnlineErrorListenerList::Link *it = end->next; it != end; it = it->next) {
        const OnlineErrorListenerList::Node *node = static_cast<const OnlineErrorListenerList::Node *>(it);
        if (node->value.m_ptr->SuppressesError(errorCode)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x004A26F0
bool OnlineErrorManager::NotifyListenersOnError(int32_t errorCode) {
    OnlineErrorListenerList copy(m_listeners);
    bool handled = false;
    const OnlineErrorListenerList::Link *end = &copy.sentinel;
    for (const OnlineErrorListenerList::Link *it = end->next; it != end; it = it->next) {
        const OnlineErrorListenerList::Node *node = static_cast<const OnlineErrorListenerList::Node *>(it);
        handled |= node->value.m_ptr->OnError(errorCode);
    }
    return handled;
}

// FUNCTION: DRIVER 0x004A2750
OnlineErrorManager::OnlineErrorManager()
    : m_hasDeferredError(0)
    , m_isDialogOpen(0)
    , m_suppressDialogFlag(0)
    , m_deferErrorsFlag(0)
    , m_fatalErrorLatched(0)
    , m_pendingErrorCode(25)
{
    RegisterListener(&m_defaultListener);
}

// FUNCTION: DRIVER 0x004A28D0
void OnlineErrorManager::ShowErrorDialog(int32_t errorCode, uint32_t flags) {
    if (!m_isDialogOpen) {
        FrontendMenuManager *overlayMgr = Engine::Get()->m_frontendOverlayManager;
        ErrorMessageManager *dialogHost = (overlayMgr != 0) ? &overlayMgr->m_dialogHost : 0;
        if (dialogHost != 0) {
            int32_t handle;
            if (errorCode == 2) {
                handle = static_cast<int32_t>(dialogHost->OpenSimpleWithCallback(
                    flags, &m_dialogCallbackTracker, this,
                    reinterpret_cast<void *>(&OnlineErrorManager_OnErrorDialogEvent),
                    reinterpret_cast<const uint16_t *>(GetTitleStringId(errorCode)),
                    reinterpret_cast<const uint16_t *>(GetBodyStringId(errorCode)),
                    reinterpret_cast<const uint16_t *>(g_CancelButtonIdWide)));
            } else {
                handle = static_cast<int32_t>(dialogHost->OpenSimpleWithCallback(
                    flags, &m_dialogCallbackTracker, this,
                    reinterpret_cast<void *>(&OnlineErrorManager_OnErrorDialogEvent),
                    reinterpret_cast<const uint16_t *>(GetTitleStringId(errorCode)),
                    reinterpret_cast<const uint16_t *>(GetBodyStringId(errorCode)),
                    reinterpret_cast<const uint16_t *>(g_OnlineErrorButtonOkId)));
            }
            m_activeDialogHandle = handle;
            m_isDialogOpen = (handle != 0);
        }
    }
}

// FUNCTION: DRIVER 0x004A2980
void OnlineErrorManager::ResetSessionAndExitToMenu() {
    OnlineSessionBaseManager *sessionMgr = Engine::Get()->m_onlineSessionBaseManager;
    sessionMgr->m_isSessionReady = 0;
    sessionMgr->ResetInvite();
    Engine::Get()->m_pauseMenuFlowManager->TransitionTo(11, "", FlowStatePtrArg(0));
}

// FUNCTION: DRIVER 0x004A29E0
bool OnlineErrorManager::NotifyListenersPreDialog(int32_t errorCode) {
    OnlineErrorListenerList copy(m_listeners);
    bool handled = false;
    const OnlineErrorListenerList::Link *end = &copy.sentinel;
    for (const OnlineErrorListenerList::Link *it = end->next; it != end; it = it->next) {
        const OnlineErrorListenerList::Node *node = static_cast<const OnlineErrorListenerList::Node *>(it);
        handled |= node->value.m_ptr->OnPreDialog(errorCode);
    }
    return handled;
}

// FUNCTION: DRIVER 0x004A2A90
void OnlineErrorManager::ShowPendingErrorIfSignedIn() {
    if (Engine::GetPlatformUserService().ptr->m_activeUserId == g_InvalidPlatformUserId.value ||
        m_pendingErrorCode == 3) {
        m_pendingErrorCode = 25;
        m_hasDeferredError = 0;
    } else if (m_pendingErrorCode != 25) {
        ShowErrorDialog(m_pendingErrorCode, 1);
    }
}

// FUNCTION: DRIVER 0x004A2AE0
void OnlineErrorManager::ShowPendingErrorOnMenuEnter() {
    if (m_pendingErrorCode == 3) {
        m_pendingErrorCode = 25;
        m_hasDeferredError = 0;
        return;
    }
    if (m_pendingErrorCode != 25) {
        ShowErrorDialog(m_pendingErrorCode, 1);
    }
}

// FUNCTION: DRIVER 0x004A2B00 SIZE 0xC0
void OnlineErrorManager::DispatchRecoveryAction() {
    // The direct actions share a slot. The LAN and online paths each use their own.
    NetworkEvent events[3];
    switch (GetRecoveryAction(m_pendingErrorCode)) {
    case 0: {
        events[0].m_eventId = 20;
        NetworkEventListeners_Broadcast(&events[0]);
        break;
    }
    case 1: {
        events[0].m_eventId = 16;
        NetworkEventListeners_Broadcast(&events[0]);
        break;
    }
    case 3:
        if (Engine::Get()->m_networkManager->IsLANMode()) {
            events[1].m_eventId = 20;
            NetworkEventListeners_Broadcast(&events[1]);
        } else {
            events[2].m_eventId = 17;
            NetworkEventListeners_Broadcast(&events[2]);
        }
        break;
    case 4:
    case 5:
        break;
    default:
        ResetSessionAndExitToMenu();
        break;
    }
}

// FUNCTION: DRIVER 0x004A2DD0
void OnlineErrorManager::FlushDeferredError() {
    if (Engine::Get()->m_onlineSessionBaseManager->m_onlineSessionActive != 0) {
        if (m_hasDeferredError) {
            if (GetRecoveryAction(m_pendingErrorCode) != 2) {
                ShowErrorDialog(m_pendingErrorCode, 0);
            }
            DispatchRecoveryAction();
        }
        m_hasDeferredError = 0;
    }
}

// FUNCTION: DRIVER 0x004A33F0
HermesSessionDescriptor *HermesSessionDescriptor::ScalarDeletingDtor(uint8_t flags) {
    this->HermesSessionDescriptor::~HermesSessionDescriptor();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004A3420
uint32_t OrbitString::GetCapacity() const {
    if (m_data != g_OrbitStringEmptyBuf) {
        return reinterpret_cast<const uint32_t *>(m_data)[-1];
    }
    return 0;
}

// FUNCTION: DRIVER 0x0049F7A0
void MoodManager::SetInCarCameraActive(bool active, int32_t playerIdx) {
    if (static_cast<bool8_t>(active) != m_playerMoodStacks[playerIdx].in_car_camera_active) {
        TU04PoolNode<MoodEntry> *end = m_playerMoodStacks[playerIdx].active_moods.End();
        for (TU04PoolNode<MoodEntry> *it = m_playerMoodStacks[playerIdx].active_moods.prev; it != end; it = it->prev) {
            if (it->value.meta.mood_type == 5) {
                it->value.meta.is_fading_out = 0;
                it->value.meta.weight = active ? 1.0f : 0.0f;
            }
        }
        m_playerMoodStacks[playerIdx].in_car_camera_active = static_cast<bool8_t>(active);
    }
}
