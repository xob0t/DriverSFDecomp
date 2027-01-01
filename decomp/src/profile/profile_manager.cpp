#include "profile/ProfileManager.h"

// FUNCTION: DRIVER 0x00503BB0
void __cdecl ProfilePath_SanitizeTrailingDot(char *dst, uint32_t dstCap, const char *src) {
    Str_CopySafe(dst, dstCap, src);
    size_t len = strlen(dst);
    if (len != 0 && dst[len - 1] == '.') {
        dst[len - 1] = '@';
    }
}

// FUNCTION: DRIVER 0x00503C20
int32_t ProfileManager::GetIOStateOrStatus() const {
    if (m_ioState == 0) {
        return 0;
    }
    if (m_ioState != 3) {
        return 1;
    }
    if (m_ioDisabledOrReadonly != 0) {
        return 0;
    }
    return m_ioStatus;
}

// FUNCTION: DRIVER 0x00503C60
FixedString68 *ProfileManager::GetName() {
    return &m_profileName;
}

// FUNCTION: DRIVER 0x00503CB0
int32_t ProfileManager::GetProfileCount() const {
    return static_cast<int32_t>(m_profileList.size());
}

// FUNCTION: DRIVER 0x00503CD0
void ProfileManager::SaveControlsAndQueueProfileWrite() {
    char prevDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, prevDir);
    SetCurrentDirectoryA(m_activeProfileDir.c_str());
    g_InputControlSetManagerA.SaveActionsCtrlFile(g_ActionsCtrlFilename);
    SetCurrentDirectoryA(prevDir);
    m_isLoadedFromDisk = 1;
    m_stagingBlob = m_activeBlob;
    m_ioState = 6;
}

// FUNCTION: DRIVER 0x00503D80
bool ProfileManager::CreateProfileDirectory(const char *profileName) {
    char prevDir[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, prevDir);
    SetCurrentDirectoryA(m_saveRootDir.c_str());
    char sanitized[1024];
    ProfilePath_SanitizeTrailingDot(sanitized, 1024, profileName);
    if (CreateDirectoryA(sanitized, NULL)) {
        m_activeBlob = ProfileBlob();
    }
    SetCurrentDirectoryA(prevDir);
    return true;
}

// FUNCTION: DRIVER 0x00503E50
const char *ProfileManager::GetProfileNameByIndex(uint32_t index) {
    const char *result = NULL;
    if (index < m_profileList.size()) {
        result = m_profileList[index].c_str();
    }
    return result;
}

// FUNCTION: DRIVER 0x00503ED0
int32_t ProfileManager::FindProfileIndexByName(const char *profileName) {
    char sanitized[1024];
    ProfilePath_SanitizeTrailingDot(sanitized, 1024, profileName);
    uint32_t count = m_profileList.size();
    int32_t found = -1;
    for (uint32_t i = 0; found == -1 && i < count; ++i) {
        if (_strnicmp(sanitized, m_profileList[i].c_str(), 64) == 0) {
            found = i;
        }
    }
    return found;
}

// FUNCTION: DRIVER 0x00503FB0
void ProfileManager::SelectSaveDevice(uint32_t userOrDevice) {
    Engine::GetSingleton()->m_saveSystem->SelectSaveDevice(userOrDevice);
    m_hasSaveDevice = 1;
    m_ioState = 1;
    m_ioStatus = 1;
}

// FUNCTION: DRIVER 0x00503FF0
bool ProfileManager::BeginAsyncLoadProfile() {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsStorageReady()) {
            m_stagingBlob = ProfileBlob();
            m_ioState = 4;
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x00504090
bool ProfileManager::BeginAsyncSaveProfile(bool snapshotActive, bool commitToDisk) {
    if (m_ioState != 3) {
        return false;
    }
    m_ioStatus = 0;
    if (!m_ioDisabledOrReadonly) {
        if (snapshotActive) {
            m_isLoadedFromDisk = 1;
            m_stagingBlob = m_activeBlob;
        }
        if (m_hasSaveDevice && commitToDisk) {
            if (!Engine::GetSingleton()->m_saveSystem->IsStorageReady()) {
                m_ioStatus = 3;
                return false;
            }
            m_ioState = 6;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x00504130
bool ProfileManager::BeginEnumerateSecondaryFiles() {
    if (m_ioState == 3) {
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            saveSys->EnumerateSecondary();
            m_ioState = 8;
            m_lastSecondaryOpResult = 0;
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x005041A0
bool ProfileManager::BeginLoadSecondaryDataB(uint32_t param1, void *param2) {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            saveSys->BeginLoadSecondaryB(param1, param2);
            m_ioState = 9;
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x00504220
bool ProfileManager::BeginDeleteSecondaryData(uint32_t param1) {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            saveSys->BeginDeleteSecondary(param1);
            m_ioState = 11;
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x005042A0
void ProfileManager::BeginMountOrCheckDevice(uint32_t param1, uint32_t param2) {
    Engine::GetSingleton()->m_saveSystem->BeginMountOrCheckDevice(param1, param2);
    m_hasSaveDevice = 1;
    m_ioState = 2;
    m_ioStatus = 1;
}

// FUNCTION: DRIVER 0x005042F0
bool ProfileManager::BeginLoadSecondaryDataA(uint32_t param1, void *param2) {
    if (m_ioState == 3) {
        m_ioStatus = 0;
        if (m_ioDisabledOrReadonly) {
            return true;
        }
        ISaveSystem *saveSys = Engine::GetSingleton()->m_saveSystem;
        if (saveSys->IsSecondaryReady()) {
            saveSys->BeginLoadSecondaryA(param1, param2);
            m_ioState = 9;
            return true;
        }
        m_ioStatus = saveSys->GetLastError();
    }
    return false;
}

// FUNCTION: DRIVER 0x00504530
void ProfileManager::ResetBonusContentAndOnlineFlags() {
    Engine::GetSingleton()->m_uplayManager->ResetRewardsSyncState();
    Engine::GetSingleton()->m_uniqueKeysManager->m_luaRewardsSynced = 0;
}

// FUNCTION: DRIVER 0x00504690
void ProfileManager::FormatSaveMetadataStrings(const wchar_t *description) {
    const wchar_t *subtitle = Engine::GetSingleton()->m_stringManager->LookupByStr("ID:235423");
    WStr_CopySafe(m_saveTitleWide, 32, L"DRIVER San Francisco");
    WStr_CopySafe(m_saveSubtitleWide, 32, subtitle);
    WStr_CopySafe(m_saveDescriptionWide, 96, description);
}

// FUNCTION: DRIVER 0x005047C0
bool ProfileManager::LoadAllInputControlSets() {
    bool ok = true;
    for (int32_t i = 0; i < 3; ++i) {
        ok &= LoadInputControlSet(i);
    }
    return ok;
}

// FUNCTION: DRIVER 0x00504C60
void ProfileManager::InitDefaultProfile() {
    Engine::GetSingleton()->m_platformHost->OnInitDefaultProfile();
    m_activeBlob = ProfileBlob();
    m_isLoadedFromDisk = 0;
    m_pendingFlag = 0;
    CallLuaFunction("initialiseProfileData", ">");
    ApplySettingsToEngine();
}

// FUNCTION: DRIVER 0x00504CE0
void ProfileManager::ClearProgressionAndResetOnline() {
    m_activeBlob.m_progression = ProfileProgression();
    ResetBonusContentAndOnlineFlags();
}

// FUNCTION: DRIVER 0x00504D20
void ProfileManager::ResetStoryModeAndOnline() {
    m_activeBlob.m_progression.ResetStoryMode();
    ResetBonusContentAndOnlineFlags();
}

// FUNCTION: DRIVER 0x00505270
bool ProfileManager::SelectProfileByName(const char *profileName) {
    int32_t idx = FindProfileIndexByName(profileName);
    if (idx == -1) {
        return false;
    }
    return SelectProfileByIndex(idx);
}

// FUNCTION: DRIVER 0x00505590
bool ProfileManager::DeleteProfileByIndex(uint32_t profileIndex) {
    if (m_activeProfileIndex == static_cast<int32_t>(profileIndex)) {
        return false;
    }
    m_profileName = m_profileList[m_activeProfileIndex];
    mg_OrbitClient_ExecuteAction(mg_OrbitClient_GetSingleton(GetActiveProfileNameWString().c_str()));
    EnumerateProfileDirs();
    m_activeProfileIndex = FindProfileIndexByName(m_profileName.c_str());
    return true;
}

// FUNCTION: DRIVER 0x00835250
bool8_t StringManager::ParseIdStr(const char *str, int32_t *outId) const {
    if (str != 0 && str[0] == 'I' && str[1] == 'D' && str[2] == ':') {
        const char *p = str + 3;
        *outId = 0;
        for (char c = *p; c >= '0' && c <= '9'; c = *++p) {
            *outId = *outId * 10 + (c - '0');
        }
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x005077C0
uint32_t ProfileProgression::GetMissionFlagsBySlot(int index) const { return missions[index].flags; }

// FUNCTION: DRIVER 0x005077D0
uint32_t ProfileProgression::GetChallengeFlagsBySlot(int index) const { return challenges[index].flags; }

// FUNCTION: DRIVER 0x005077E0
uint32_t ProfileProgression::GetDareFlagsBySlot(int index) const { return dares[index].flags; }

// FUNCTION: DRIVER 0x00507810
int ProfileProgression::GetDareIdBySlot(int index) const { return dares[index].id; }

// FUNCTION: DRIVER 0x00507820
int ProfileProgression::GetChallengeIdBySlot(int index) const { return challenges[index].id; }

// FUNCTION: DRIVER 0x00507830
int ProfileProgression::GetMissionIdBySlot(int index) const { return missions[index].id; }

// FUNCTION: DRIVER 0x00507D80
int32_t ProfileProgression::CountVehiclesWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 304; ++i) {
        if ((vehicles[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x00507ED0
uint32_t ProfileProgression::CountGaragesWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 10; ++i) {
        if ((garages[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x00508030
int32_t ProfileProgression::CountAbilitiesWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 30; ++i) {
        if ((abilities[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x005082F0
int32_t ProfileProgression::CountDaresWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 80; ++i) {
        if ((dares[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x00508450
int32_t ProfileProgression::CountChallengesWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 100; ++i) {
        if ((challenges[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x00508590
int32_t ProfileProgression::CountCollectablesWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int i = 0; i < 130; ++i) {
        if ((collectables[i].flags & mask) == mask) ++total;
    }
    return total;
}

// FUNCTION: DRIVER 0x00507710
void ProfileProgression::ClearGaragesAndLastGarageId() {
    for (int i = 0; i < 10; ++i) {
        garages[i].id = -1;
        garages[i].flags = 0;
    }
    last_garage_or_tail_id = -1;
}

// Each table uses -1 as the free ID. A new ID requires a free slot.
template <unsigned N>
static __forceinline ProfileProgressionEntry *FindOrClaimEntry(
        ProfileProgressionEntry (&entries)[N], int id) {
    ProfileProgressionEntry *freeEntry = 0;
    ProfileProgressionEntry *entry = entries;
    for (unsigned i = 0; i < N; ++i, ++entry) {
        if (entry->id == id)
            return entry;
        if (!freeEntry && entry->id == -1)
            freeEntry = entry;
    }
    freeEntry->id = id;
    return freeEntry;
}

template <unsigned N>
static __forceinline const ProfileProgressionEntry *FindProgressionEntry(
        const ProfileProgressionEntry (&entries)[N], int id) {
    const ProfileProgressionEntry *result = 0;
    const ProfileProgressionEntry *entry = entries;
    for (unsigned i = 0; i < N; ++i, ++entry) {
        if (entry->id == id) {
            result = entry;
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00507CF0
ProfileProgressionEntry * ProfileProgression::GetVehicleFlagSlot(int id) {
    return FindOrClaimEntry(vehicles, id);
}

// FUNCTION: DRIVER 0x00507D30
bool ProfileProgression::TestVehicleFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(vehicles, id);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00507E40
bool8_t ProfileProgression::TestGarageFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(garages, id);
    if (entry)
        return ((1u << bit) & entry->flags) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00507FE0
bool ProfileProgression::TestAbilityFlag(int id, unsigned variant, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(abilities, 3u * id + variant);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00508100
bool ProfileProgression::TestMissionFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(missions, id);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00508250
bool ProfileProgression::TestDareFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(dares, id);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x005083B0
bool ProfileProgression::TestChallengeFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(challenges, id);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00507E80
void ProfileProgression::SetGarageFlag(int id, unsigned bit, bool value) {
    ProfileProgressionEntry *entry = FindOrClaimEntry(garages, id);
    if (value)
        entry->flags |= 1u << bit;
    else
        entry->flags &= ~(1u << bit);
}

// FUNCTION: DRIVER 0x00508400
void ProfileProgression::SetChallengeFlag(int id, unsigned bit, bool value) {
    ProfileProgressionEntry *entry = FindOrClaimEntry(challenges, id);
    if (value)
        entry->flags |= 1u << bit;
    else
        entry->flags &= ~(1u << bit);
}

// FUNCTION: DRIVER 0x005080C0 SIZE 54
ProfileProgressionEntry *ProfileProgression::GetMissionFlagSlot(int id) {
    return FindOrClaimEntry(missions, id);
}

// FUNCTION: DRIVER 0x005084D0 SIZE 54
ProfileProgressionEntry *ProfileProgression::GetCollectableFlagSlot(int id) {
    return FindOrClaimEntry(collectables, id);
}

// FUNCTION: DRIVER 0x00508510 SIZE 67
bool ProfileProgression::TestCollectableFlag(int id, unsigned bit) const {
    const ProfileProgressionEntry *entry = FindProgressionEntry(collectables, id);
    if (entry)
        return (entry->flags & (1u << bit)) != 0;
    return false;
}

// FUNCTION: DRIVER 0x00508150 SIZE 42
void ProfileProgression::SetMissionFlag(int id, unsigned bit, bool value) {
    ProfileProgressionEntry *entry = GetMissionFlagSlot(id);
    if (value)
        entry->flags |= 1u << bit;
    else
        entry->flags &= ~(1u << bit);
}

// FUNCTION: DRIVER 0x00508560 SIZE 42
void ProfileProgression::SetCollectableFlag(int id, unsigned bit, bool value) {
    ProfileProgressionEntry *entry = GetCollectableFlagSlot(id);
    if (value)
        entry->flags |= 1u << bit;
    else
        entry->flags &= ~(1u << bit);
}

// FUNCTION: DRIVER 0x005082A0 SIZE 80
void ProfileProgression::SetDareFlag(int id, unsigned bit, bool value) {
    ProfileProgressionEntry *entry = FindOrClaimEntry(dares, id);
    if (value)
        entry->flags |= 1u << bit;
    else
        entry->flags &= ~(1u << bit);
}

// FUNCTION: DRIVER 0x00508180 SIZE 89
int32_t ProfileProgression::CountMissionsWithFlagMask(uint32_t mask) const {
    int32_t total = 0;
    for (int32_t i = 0; i < 180; ++i) {
        if ((missions[i].flags & mask) == mask)
            ++total;
    }
    return total;
}

const char *g_ActionsCtrlFilename = "actions.ctrl"; // 0x00F04CF0

// FUNCTION: DRIVER 0x008353A0
const wchar_t *StringManager::LookupByStr(const char *str) {
    int32_t id = 0;
    if (ParseIdStr(str, &id) == 1) {
        const uint8_t *result = NULL;
        SlrrTable *table = &m_primary;
        if (table->m_headerPtr && table->m_entriesPtr && table->m_stringDataPtr)
            result = table->FindById(id);
        if (result)
            return reinterpret_cast<const wchar_t *>(result);
        table = &m_secondary;
        if (table->m_headerPtr && table->m_entriesPtr && table->m_stringDataPtr)
            result = table->FindById(id);
        return reinterpret_cast<const wchar_t *>(result);
    }
    return NULL;
}
