#include "profile/ProfileSection7.h"
#include "profile/ProfileStatistics.h"
#include "profile/ProfileExt.h"
#include "ui/MmDkMenuController.h"

// FUNCTION: DRIVER 0x00504370
void ProfileManager::SetSavingIconVisible(bool visible) {
    IHudManager *hudMgr = Engine::GetSingleton()->m_hudManager;
    MenuController *menu = MenuRegistry_GetControllerById(11);
    hudMgr->SetHudIntParam("Loading", "iSaving", visible ? 1 : 0);
    m_savingIconVisible = visible;
    if (visible) {
        LARGE_INTEGER qpc;
        QueryPerformanceCounter(&qpc);
        m_savingIconStartQpc = qpc.QuadPart;
    }
    if (menu != NULL) {
        MmDkPage *page = menu->FindPage("loading");
        if (page != NULL) {
            page->m_page.SetElementVisible("badge_saving_icon", visible);
            page->m_page.SetElementVisible("saving_ring_icon", visible);
            page->m_page.SetElementVisible("saving_background", visible);
        }
    }
}

// FUNCTION: DRIVER 0x00504700
bool ProfileManager::LoadInputControlSet(int32_t controlSetIndex) {
    char pathBuf[260];
    if (controlSetIndex == 2) {
        uint16_t vendorId = Engine_GetInputMgr(Engine::GetSingleton())->GetDeviceVendorId(3);
        uint16_t productId = Engine_GetInputMgr(Engine::GetSingleton())->GetDeviceProductId(3);
        if (vendorId == 0 && productId == 0) {
            return g_InputControlSetManagerA.LoadControlSetTextFile(2, g_InputControlSetPaths[2]);
        }
        sprintf(pathBuf, "Input\\0x%04x\\0x%04x\\ControlSet3.txt", vendorId, productId);
        return g_InputControlSetManagerA.LoadControlSetTextFile(2, pathBuf);
    }
    return g_InputControlSetManagerA.LoadControlSetTextFile(controlSetIndex, g_InputControlSetPaths[controlSetIndex]);
}

// FUNCTION: DRIVER 0x005047F0
int32_t __cdecl ProfileManager::ResolveInputDeviceType(int32_t deviceType) {
    int32_t resolved = deviceType;
    bool ok = true;
    if (deviceType == 1) {
        if (Engine::GetSingleton()->m_inputMgr->m_xiCount == 0) {
            resolved = 2;
        }
    } else if (deviceType != 2) {
        return deviceType;
    }
    if (resolved == 2) {
        InputManager *im = Engine_GetInputMgr(Engine::GetSingleton());
        ok = im->m_diCount > 0;
    }
    if (!ok) {
        return 0;
    }
    return resolved;
}

// FUNCTION: DRIVER 0x00504AE0
bool ProfileManager::BeginSaveSecondaryData2Arg(uint32_t p1, void *p2, const wchar_t *description, bool showSavingIcon) {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            FormatSaveMetadataStrings(description);
            saveSys->BeginSaveSecondary2Arg(p1, p2, m_saveTitleWide, m_saveSubtitleWide, m_saveDescriptionWide);
            m_ioState = 10;
            if (showSavingIcon) {
                SetSavingIconVisible(true);
            }
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x00504BA0
bool ProfileManager::BeginSaveSecondaryData3Arg(uint32_t p1, uint32_t p2, void *p3, const wchar_t *description, bool showSavingIcon) {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            FormatSaveMetadataStrings(description);
            saveSys->BeginSaveSecondary3Arg(p1, p2, p3, m_saveTitleWide, m_saveSubtitleWide, m_saveDescriptionWide);
            m_ioState = 10;
            if (showSavingIcon) {
                SetSavingIconVisible(true);
            }
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x00504D40
ProfileManager::~ProfileManager() {
    Engine::GetSingleton()->m_saveSystem->Shutdown();
    Engine_DestroyServiceSlot(0x1B);
    Engine::GetSingleton()->m_platformUserService->UnregisterListener(this);
}

// The range constructor uses this specialization before its definition.
template <> template <>
void std::basic_string<wchar_t>::_Construct<wchar_t *>(
    wchar_t *, wchar_t *, std::forward_iterator_tag);

// FUNCTION: DRIVER 0x00504E20
std::wstring ProfileManager::GetActiveProfileNameWString() {
    const char *name = m_profileName.c_str();
    wchar_t wideBuf[64] = { 0 };
    int len = MultiByteToWideChar(CP_ACP, 0, name, static_cast<int>(strlen(name)), wideBuf, 64);
    return std::wstring(wideBuf, wideBuf + len);
}

// FUNCTION: DRIVER 0x00505A10
bool ProfileManager::LoadProfile() {
    char msg[256];
    if (static_cast<bool8_t>(m_stagingBlob.ValidateSentinels())) {
        if (m_stagingBlob.m_profileVersion != 1) {
            sprintf(msg, "Invalid Profile version %d. Version %d required.", m_stagingBlob.m_profileVersion, 1);
            MessageBoxA(NULL, msg, "Driver San Francisco", MB_ICONEXCLAMATION);
            return false;
        }
        m_activeBlob = m_stagingBlob;
        m_isLoadedFromDisk = 1;
        CallLuaFunction("profileLoadedCallback", ">");
        ApplySettingsToEngine();
        int32_t resolvedDevice = ResolveInputDeviceType(m_activeBlob.m_playerSettings[0].m_inputDeviceType);
        LoadOrResetControlsAndFFB();
        m_activeBlob.m_playerSettings[0].m_inputDeviceType = resolvedDevice;
        m_isReady = 1;
        Engine::GetSingleton()->m_inputMgr->ApplyDeadzonesFromProfile();
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00505EF0
void ProfileManager::OnInputDeviceHotPlug() {
    LoadOrResetControlsAndFFB();
    ApplySettingsToEngine();
}

// VC9 <memory> and <xutility> overloads used by the profile containers.
namespace std {
    template<class T>
    inline T * __cdecl _Allocate(size_t, T *);
}
namespace stdext {
    template<class In, class Out>
    inline Out __cdecl unchecked_copy(In, In, Out);
}

// FUNCTION: DRIVER 0x00505F00
template <>
FixedString68 * __cdecl std::_Allocate(size_t count, FixedString68 *) {
    if (count <= 0) {
        count = 0;
    } else if ((static_cast<size_t>(-1) / count) < sizeof(FixedString68)) {
        _THROW_NCEE(std::bad_alloc, NULL);
    }
    return static_cast<FixedString68 *>(::operator new(count * sizeof(FixedString68)));
}

// FUNCTION: DRIVER 0x00505F70
template <>
void std::basic_string<wchar_t>::_Chassign(size_type off, size_type count, wchar_t ch) {
    if (count == 1) {
        traits_type::assign(*(_Myptr() + off), ch);
    } else {
        traits_type::assign(_Myptr() + off, count, ch);
    }
}

// FUNCTION: DRIVER 0x00505FE0
template <>
wchar_t * __cdecl std::_Allocate(size_t count, wchar_t *) {
    if (count <= 0) {
        count = 0;
    } else if ((static_cast<size_t>(-1) / count) < sizeof(wchar_t)) {
        _THROW_NCEE(std::bad_alloc, NULL);
    }
    return static_cast<wchar_t *>(::operator new(count * sizeof(wchar_t)));
}

// FUNCTION: DRIVER 0x00506060
void __cdecl VectorFixedString68_Fill(FixedString68 *first, FixedString68 *last, const FixedString68 &val) {
    for (; first != last; ++first) {
        *first = val;
    }
}

// FUNCTION: DRIVER 0x005060A0
template <>
void std::basic_string<wchar_t>::_Copy(size_type newsize, size_type oldlen) {
    size_type newres = newsize | _ALLOC_MASK;
    if (max_size() < newres) {
        newres = newsize;
    } else if (newres / 3 < _Myres / 2 && _Myres <= max_size() - _Myres / 2) {
        newres = _Myres + _Myres / 2;
    }
    wchar_t *ptr = 0;
    ptr = _Mybase::_Alval.allocate(newres + 1);
    if (0 < oldlen) {
        std::_Traits_helper::copy_s<traits_type>(ptr, newres + 1, _Myptr(), oldlen);
    }
    _Tidy(true);
    _Bx._Ptr = ptr;
    _Myres = newres;
    _Eos(oldlen);
}

// VC9 <xutility> and <memory> overloads specialized for FixedString68 below.
namespace std {
    template<class In, class Out, class Category>
    inline Out __cdecl _Copy_opt(In, In, Out, Category,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

    template<class In, class Out, class Category>
    inline Out __cdecl _Copy_backward_opt(In, In, Out, Category,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

    template<class In, class Out>
    inline Out __cdecl _Copy_backward_opt(In, In, Out, random_access_iterator_tag,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

    template<class In, class Fwd, class Alloc>
    inline Fwd _Uninit_copy(In, In, Fwd, Alloc &,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);

    template<class Fwd, class Diff, class Value, class Alloc>
    inline void _Uninit_fill_n(Fwd, Diff, const Value &, Alloc &,
        _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag);
}

// FUNCTION: DRIVER 0x00506160
template <>
FixedString68 * __cdecl std::_Copy_opt(
    FixedString68 *first,
    FixedString68 *last,
    FixedString68 *dest,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; first != last; ++dest, ++first) {
        *dest = *first;
    }
    return dest;
}

// FUNCTION: DRIVER 0x005061A0
template <>
FixedString68 * __cdecl std::_Copy_backward_opt(
    FixedString68 *first,
    FixedString68 *last,
    FixedString68 *dest,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    while (first != last) {
        *--dest = *--last;
    }
    return dest;
}

// FUNCTION: DRIVER 0x005061E0
template <>
FixedString68 * __cdecl std::_Uninit_copy(
    FixedString68 *first,
    FixedString68 *last,
    FixedString68 *dest,
    std::allocator<FixedString68> &al,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; first != last; ++dest, ++first) {
        al.construct(dest, *first);
    }
    return dest;
}

// FUNCTION: DRIVER 0x00506220
template <>
void __cdecl std::_Uninit_fill_n(
    FixedString68 *first,
    size_t count,
    const FixedString68 &val,
    std::allocator<FixedString68> &al,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; 0 < count; --count, ++first) {
        al.construct(first, val);
    }
}

// FUNCTION: DRIVER 0x00506260
template <>
bool std::basic_string<wchar_t>::_Grow(size_type newsize, bool trim) {
    if (max_size() < newsize) {
        std::_String_base::_Xlen();
    }
    if (_Myres < newsize) {
        _Copy(newsize, _Mysize);
    } else if (trim && newsize < _BUF_SIZE) {
        _Tidy(true, newsize < _Mysize ? newsize : _Mysize);
    } else if (newsize == 0) {
        _Eos(0);
    }
    return 0 < newsize;
}

// FUNCTION: DRIVER 0x00506330
template <>
FixedString68 * __cdecl std::_Copy_backward_opt(
    FixedString68 *first,
    FixedString68 *last,
    FixedString68 *dest,
    std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    FixedString68 *result = dest - (last - first);
    std::_Copy_backward_opt(first, last, _CHECKED_BASE(dest),
        std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x00506390
template <>
std::string::iterator std::basic_string<char>::erase(const_iterator first, const_iterator last) {
    size_type count = _Pdif(first, begin());
    erase(count, _Pdif(last, first));
    return iterator(_Myptr() + count, this);
}

// FUNCTION: DRIVER 0x00506470
template <>
FixedString68 * __cdecl stdext::unchecked_copy(
    FixedString68 *first,
    FixedString68 *last,
    FixedString68 *dest)
{
    FixedString68 *result = dest + (last - first);
    std::_Copy_opt(first, last, _CHECKED_BASE(dest),
        std::forward_iterator_tag(), std::_Nonscalar_ptr_iterator_tag(), std::_Range_checked_iterator_tag());
    return result;
}

// FUNCTION: DRIVER 0x005064D0
template <>
std::wstring &std::basic_string<wchar_t>::append(size_type count, wchar_t ch) {
    if (npos - _Mysize <= count) {
        std::_String_base::_Xlen();
    }
    size_type num;
    if (0 < count && _Grow(num = _Mysize + count)) {
        _Chassign(_Mysize, count, ch);
        _Eos(num);
    }
    return *this;
}

// FUNCTION: DRIVER 0x00506590
void StringMatch::ClearViaEraseRange() {
    erase(begin(), end());
}

// FUNCTION: DRIVER 0x00506630
VectorFixedString68Match::iterator VectorFixedString68Match::EraseRange(const_iterator firstArg, const_iterator lastArg) {
    iterator first = _Make_iter(firstArg);
    iterator last = _Make_iter(lastArg);
    if (first != last) {
        pointer ptr = stdext::unchecked_copy(_VEC_ITER_BASE(last), _Mylast, _VEC_ITER_BASE(first));
        _Destroy(ptr, _Mylast);
        _Mylast = ptr;
    }
    return first;
}

// FUNCTION: DRIVER 0x005066B0
VectorFixedString68Match::pointer VectorFixedString68Match::UfillWrapper(pointer ptr, size_type count, const FixedString68 &val) {
    stdext::unchecked_uninitialized_fill_n(ptr, count, val, this->_Alval);
    return ptr + count;
}

// FUNCTION: DRIVER 0x005066F0
FixedString68 * __cdecl VectorFixedString68_MoveBackwardWrapper(FixedString68 *first, FixedString68 *last, FixedString68 *dest) {
    return std::_Move_backward_opt(_CHECKED_BASE(first), _CHECKED_BASE(last), dest,
        std::_Iter_random(first, dest), std::_Move_cat(dest), std::_Range_checked_iterator_tag());
}

// FUNCTION: DRIVER 0x00506720
template <> template <>
void std::basic_string<wchar_t>::_Construct<wchar_t *>(wchar_t *first, wchar_t *last, std::forward_iterator_tag) {
    size_type count = 0;
    std::_Distance(first, last, count);
    reserve(count);
    for (; first != last; ++first) {
        append(static_cast<size_type>(1), *first);
    }
}

// FUNCTION: DRIVER 0x00506790
VectorFixedString68Match::pointer VectorFixedString68Match::UcopyWrapper(pointer first, pointer last, pointer ptr) {
    return stdext::_Unchecked_uninitialized_move(first, last, ptr, this->_Alval);
}

// FUNCTION: DRIVER 0x00506A40
ProfileManager *ProfileManager::ScalarDeletingDtor(uint8_t flags) {
    this->ProfileManager::~ProfileManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00506A60
void IfstreamMatch::Close() {
    if (rdbuf()->close() == 0) {
        _Myios::setstate(std::ios_base::failbit);
    }
}

// FUNCTION: DRIVER 0x00506AE0
template <>
std::vector<FixedString68>::iterator std::vector<FixedString68>::insert(const_iterator where, const FixedString68 &val) {
    size_type off = size() == 0 ? 0 : where - begin();
    _Insert_n(where, static_cast<size_type>(1), val);
    return begin() + off;
}

// FUNCTION: DRIVER 0x00506BB0
void VectorFixedString68Match::PushBack(const FixedString68 &val) {
    if (size() < capacity()) {
        _Mylast = _Ufill(_Mylast, 1, val);
    } else {
        insert(end(), val);
    }
}

// FUNCTION: DRIVER 0x00506C80
ProfileSection1AudioDefaults::ProfileSection1AudioDefaults() {
    m_vol0 = 70;
    m_vol1 = 70;
    m_vol2 = 70;
    m_vol3 = 70;
}

// FUNCTION: DRIVER 0x00506DE0
void __cdecl InputBinding_CopyActionSlot(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) {
    ActionBindingSlot *dst = g_InputControlSetManagerA.GetActionBindingSlotPtr(deviceType, groupIdx, actionId, isPrimary);
    ActionBindingSlot *src = g_InputControlSetManagerB.GetActionBindingSlotPtr(deviceType, groupIdx, actionId, isPrimary);
    *dst = *src;
}

// FUNCTION: DRIVER 0x00507000
ProfileSection2MiscDefaults::ProfileSection2MiscDefaults() {
    m_default70Byte = 70;
}

// FUNCTION: DRIVER 0x00507010
void PlatformUserService::BroadcastEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5) {
    int32_t activeUserId = m_activeUserId;
    ProfileListenerList::Link *end = &m_listeners.sentinel;
    for (ProfileListenerList::Link *it = m_listeners.sentinel.next; it != end; it = it->next) {
        static_cast<ProfileListenerList::Node *>(it)->value.m_ptr->OnPlatformUserEvent(p1, p2, userId, p4, p5, userId == activeUserId);
    }
}

// FUNCTION: DRIVER 0x00507070
void PlatformUserService::BroadcastEventBatch(PlatformUserEventBatch *batch) {
    int32_t activeUserId = m_activeUserId;
    PlatformUserEvent *evEnd = batch->m_events + batch->m_count;
    for (PlatformUserEvent *ev = batch->m_events; ev != evEnd; ++ev) {
        ProfileListenerList::Link *end = &m_listeners.sentinel;
        for (ProfileListenerList::Link *it = m_listeners.sentinel.next; it != end; it = it->next) {
            static_cast<ProfileListenerList::Node *>(it)->value.m_ptr->OnPlatformUserEvent(ev->m_field00, ev->m_field04, ev->m_userId, ev->m_field0C, ev->m_field10, ev->m_userId == activeUserId);
        }
    }
}

// FUNCTION: DRIVER 0x00507100
PlatformUserService::~PlatformUserService() {
}

// FUNCTION: DRIVER 0x00507130
void PlatformUserService::UnregisterListener(PlatformUserListenerPtr listener) {
    m_listeners.Remove(listener);
}

// FUNCTION: DRIVER 0x00507140
PlatformUserService::PlatformUserService() {
    m_activeUserId = 0;
}

// FUNCTION: DRIVER 0x00507170
int32_t PlatformUserService::FindPadForUser(int32_t userId) {
    if (userId != -1) {
        InputManager *inputMgr = Engine::GetSingleton()->m_inputMgr;
        for (int32_t padIdx = 0; padIdx < 2; ++padIdx) {
            PadBindingInfo binding;
            if (inputMgr->GetPadBindingForUser(padIdx, &binding) && binding.m_userId == userId) {
                return padIdx;
            }
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x005097B0
int32_t ProfileStatistics::CountEntries2558(bool requireFlagB) const {
    int32_t count = 0;
    const ProfileActivityEntry12 *entry = activity_entries_40;
    for (int32_t i = 0; i < 40; ++i, ++entry) {
        if (entry->id != -1 && entry->flagA && (!requireFlagB || entry->flagB))
            ++count;
    }
    return count;
}

// FUNCTION: DRIVER 0x00509920
int32_t ProfileStatistics::CountCompletedEntries2738() const {
    int32_t count = 0;
    const ProfileChallengeEntry12 *entry = challenge_entries_50;
    for (int32_t i = 0; i < 50; ++i, ++entry) {
        if (entry->id != -1 && entry->completed)
            ++count;
    }
    return count;
}

// FUNCTION: DRIVER 0x00509B30
uint32_t ProfileStatistics::CountPopulatedSlots0A9C() const {
    uint32_t count = 0;
    for (int32_t i = 0; i < 10; ++i) {
        if (usage_count_id_table[i].id != 0xFFFFFFFFu)
            ++count;
    }
    return count;
}

// FUNCTION: DRIVER 0x00509C00
int32_t ProfileStatistics::GetMostUsedVehicleIndex() const {
    int32_t index = -1;
    int32_t highest = 0;
    for (int32_t i = 0; i < 304; ++i) {
        if (vehicle_usage_counts[i] > highest) {
            index = i;
            highest = vehicle_usage_counts[i];
        }
    }
    return index;
}

// FUNCTION: DRIVER 0x00507360
void ProfileSection7::SetWideString0(const uint16_t *source) {
    WStr_CopySafe(wide_str_0, 64, source);
}

// FUNCTION: DRIVER 0x00507380
void ProfileSection7::SetWideString1(const uint16_t *source) {
    WStr_CopySafe(wide_str_1, 64, source);
}

const char *g_InputControlSetPaths[3] = { // 0x00F04CE4
    "Media\\InputControlSet1.txt",
    "Media\\InputControlSet2.txt",
    "Media\\InputControlSet3.txt"
};

// The caller supplies a vehicle index in the 320-bit set.
// FUNCTION: DRIVER 0x0050A170 SIZE 0x21
void ProfileStatistics::SetVehicleTakeARide(uint32_t id) {
    uint32_t mask = 1u << (id & 31);
    uint32_t index = id >> 5;
    vehicleBitsets[3][index] |= mask;
}

template <typename Entry, unsigned N>
static __forceinline const Entry *FindProfileEntryById(const Entry (&entries)[N], int32_t id) {
    const Entry *entry = entries;
    for (unsigned i = 0; i < N; ++i, ++entry) {
        if (entry->id == id) {
            return entry;
        }
    }
    return 0;
}

template <typename Entry, unsigned N>
static __forceinline const Entry *FindProfileEntryByIdBreak(const Entry (&entries)[N], int32_t id) {
    const Entry *result = 0;
    const Entry *entry = entries;
    for (unsigned i = 0; i < N; ++i, ++entry) {
        if (entry->id == id) {
            result = entry;
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00508640
int32_t ProfileProgression::CountVehiclesWithFlagBit(uint32_t bit) const {
    return CountVehiclesWithFlagMask(1u << bit);
}

// FUNCTION: DRIVER 0x00508660
uint32_t ProfileProgression::CountGaragesWithFlagBit(uint32_t bit) const {
    return CountGaragesWithFlagMask(1u << bit);
}

// FUNCTION: DRIVER 0x00508680
int32_t ProfileProgression::CountAbilitiesWithFlagBit(uint32_t bit) const {
    return CountAbilitiesWithFlagMask(1u << bit);
}

// FUNCTION: DRIVER 0x005086C0
int32_t ProfileProgression::CountDaresWithFlagBit(uint32_t bit) const {
    return CountDaresWithFlagMask(1u << bit);
}

// FUNCTION: DRIVER 0x00508700
int32_t ProfileProgression::CountChallengesWithFlagBits(const int32_t *bitIndices, int32_t bitCount) const {
    uint32_t mask = 0;
    for (int32_t i = 0; i < bitCount; ++i) {
        mask |= 1u << bitIndices[i];
    }
    return CountChallengesWithFlagMask(mask);
}

// FUNCTION: DRIVER 0x00508740
int32_t ProfileProgression::CountCollectablesWithFlagBit(uint32_t bit) const {
    return CountCollectablesWithFlagMask(1u << bit);
}

// FUNCTION: DRIVER 0x005096C0
float ProfileStatistics::GetChallengeTimeStat(int32_t statId) const {
    const ProfileChallengeTimeEntry *entry = FindChallengeTimeEntry(statId);
    if (entry != 0) {
        return entry->time;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00509D60
int32_t ProfileStatistics::GetTotalMissionsCompleted() const {
    int32_t count = 0;
    int32_t i = 0;
    const int32_t *entry = completed_mission_ids;
    for (; i < 84; ++i, ++entry) {
        if (*entry == -1) {
            return count;
        }
        ++count;
    }
    return count;
}

// FUNCTION: DRIVER 0x00509E20
int32_t ProfileStatistics::CountRecordedVehicles() const {
    int32_t count = 0;
    const int32_t *entry = recorded_vehicle_ids;
    for (int32_t i = 0; i < 304; ++i, ++entry) {
        if (*entry != -1) {
            ++count;
        }
    }
    return count;
}

// FUNCTION: DRIVER 0x0050A2B0
void ProfileStatistics::ClearChallengeSyncBit(uint32_t slotIndex) {
    uint32_t mask = 1u << (slotIndex & 31);
    uint32_t index = slotIndex >> 5;
    challenge_sync_bitset[index] &= ~mask;
}

// FUNCTION: DRIVER 0x0050A400
ProfileAchievementEntry *ProfileAchievementTable::FindOrInsert(int32_t achievementId) {
    ProfileAchievementEntry *entry = entries;
    ProfileAchievementEntry *freeEntry = 0;
    for (unsigned i = 0; i < 50; ++i, ++entry) {
        if (entry->id == achievementId) {
            return entry;
        }
        if (freeEntry == 0 && entry->id == -1) {
            freeEntry = entry;
        }
    }
    freeEntry->id = achievementId;
    return freeEntry;
}

// FUNCTION: DRIVER 0x0050A440
bool ProfileStatistics::IsAchievementUnlocked(int32_t achievementId) const {
    return FindProfileEntryById(achievements.entries, achievementId) != 0;
}

// FUNCTION: DRIVER 0x0050A470
void ProfileStatistics::RecordAchievementUnlocked(int32_t achievementId, int32_t value) {
    achievements.FindOrInsert(achievementId)->value = value;
}

// FUNCTION: DRIVER 0x0050A720
bool ProfileStatistics::HasEntry2558FlagA(int32_t entryId) const {
    const ProfileActivityEntry12 *entry = FindProfileEntryByIdBreak(activity_entries_40, entryId);
    if (entry != 0 && entry->flagA != 0) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0050AC60
void ProfileStatistics::SetDistanceTravelled(float distance) {
    if (!Engine::GetSingleton()->m_splitScreenManager->m_splitscreenEnabled) {
        distance_travelled_sp = distance;
    }
}

// FUNCTION: DRIVER 0x0050ACA0
void ProfileStatistics::SetDistanceTravelledAlt(float distance) {
    if (!Engine::GetSingleton()->m_splitScreenManager->m_splitscreenEnabled) {
        distance_travelled_alt = distance;
    }
}

// FUNCTION: DRIVER 0x0050AEF0
void ProfileStatistics::SetWillpowerSpent(int32_t newSpent) {
    int32_t delta = newSpent - willpower_totals[0];
    willpower_totals[0] = newSpent;
    Engine::GetSingleton()->m_profileManager->m_activeBlob.m_telemetryWillpowerSpent += delta;
}

// FUNCTION: DRIVER 0x0050AF30
void ProfileStatistics::SetNumZaps(uint32_t count) {
    if (!Engine::GetSplitScreenManagerRef()->m_splitscreenEnabled) {
        num_zaps = count;
    }
}

// FUNCTION: DRIVER 0x0050B040
ProfileSection6::ProfileSection6()
    : m_count(0)
{
    memset(m_data, 0, sizeof(m_data));
}
