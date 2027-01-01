#include "network/PartyBusManager.h"
#include "network/NetworkEvent.h"
#include <string.h>
#include <new>

// FUNCTION: DRIVER 0x00831560
void PartyBusManager::SetCustomPlaylistMissions(const uint8_t *missionFlags, uint32_t count) {
    for (uint32_t i = 0; i < 20; ++i) {
        if (i < count) {
            m_customPlaylistMissions[i] = missionFlags[i];
        } else {
            m_customPlaylistMissions[i] = 0;
        }
    }
}

// FUNCTION: DRIVER 0x008315A0 SIZE 0x3B
int32_t PartyBusManager::CountCustomPlaylistMissions() const {
    int32_t total = 0;
    for (int32_t i = 0; i < 20; ++i) {
        if (m_customPlaylistMissions[i] != 0) {
            ++total;
        }
    }
    return total;
}

// FUNCTION: DRIVER 0x00831630
void PartyBusManager::ApplySyncedPlaylistPacket(
    const uint32_t *missionFlags20b,
    uint8_t playlistIdx,
    uint8_t optionsBitmask
) {
    memcpy(m_customPlaylistMissions, missionFlags20b, 20);
    m_selectedPlaylistIdx = playlistIdx;
    int8_t bits = static_cast<int8_t>(optionsBitmask);
    m_optFaceOffEnabled = static_cast<bool8_t>((bits & 1) != 0);
    m_optAllowVoiceChat = static_cast<bool8_t>((static_cast<uint32_t>(bits) >> 1) & 1);
    m_optBalancedAbilities = static_cast<bool8_t>((static_cast<uint32_t>(bits) >> 2) & 1);
    m_optAllowSwap = static_cast<bool8_t>((static_cast<uint32_t>(bits) >> 3) & 1);
    m_optAllowSpawn = static_cast<bool8_t>((static_cast<uint32_t>(bits) >> 4) & 1);
    m_optAllowImpulse = static_cast<bool8_t>((static_cast<uint32_t>(bits) >> 5) & 1);
}

// FUNCTION: DRIVER 0x00831950
void PartyBusManager::ResetSessionUiFlags() {
    m_flag15B5 = 0;
    m_isInPartyBus = 0;
    m_flag15B7 = 0;
    m_isInLobbyMenu = 0;
    m_flag15B9 = 0;
    m_playerListRefreshFlag = 0;
    m_flag15BB = 1;
    m_isConnectingParam = 0;
    m_sessionOverlayActive = 0;
    m_isConnectingScreenActive = 0;
}

// FUNCTION: DRIVER 0x00831D00
const char *PartyBusManager::GetCoopMissionKey(int32_t coopIdx) const {
    int32_t hi = m_coopMissionCount - 1;
    int32_t idx = (hi < coopIdx) ? hi : coopIdx;
    int32_t z = 0;
    int32_t r = (idx < z) ? z : idx;
    return m_coopMissionNames[r];
}

// FUNCTION: DRIVER 0x00831F80
int32_t PartyBusManager::GetPlaylistMaxPlayers(int32_t playlistIdx) const {
    if (playlistIdx == 0) {
        return 0;
    }
    return m_playlists[playlistIdx - 1].m_maxPlayers;
}

// FUNCTION: DRIVER 0x00831FA0
int32_t PartyBusManager::GetPlaylistMinPlayers(int32_t playlistIdx) const {
    if (playlistIdx == 0) {
        return 0;
    }
    return m_playlists[playlistIdx - 1].m_minPlayers;
}

// FUNCTION: DRIVER 0x00831FC0
int32_t PartyBusManager::GetPlaylistIdealPlayers(int32_t playlistIdx) const {
    if (playlistIdx == 0) {
        return 0;
    }
    return m_playlists[playlistIdx - 1].m_idealPlayers;
}

// FUNCTION: DRIVER 0x00831FE0 SIZE 0x58
void PartyBusManager::CopyPlaylistMissionMask(
    int32_t playlistIdx,
    uint8_t *outMask,
    uint32_t customCount
) const {
    if (playlistIdx == 0) {
        for (uint32_t i = 0; i < customCount; ++i) {
            outMask[i] = m_customPlaylistMissions[i];
        }
    } else {
        for (int32_t i = 0; i < 20; ++i) {
            outMask[i] = m_playlists[playlistIdx - 1].m_missionEnabled[i];
        }
    }
}

// FUNCTION: DRIVER 0x00832080
LanSessionEntryPtr PartyBusManager::GetLANSessionByIndex(int32_t index) const {
    int32_t i = 0;
    for (LanSessionNode *it = m_lanSessionsPool.m_sentinel.next;
         it != reinterpret_cast<const LanSessionNode *>(&m_lanSessionsPool.m_sentinel);
         it = it->next) {
        if (i == index) {
            return LanSessionEntryPtr(&it->value);
        }
        ++i;
    }
    return LanSessionEntryPtr(0);
}

// FUNCTION: DRIVER 0x00832260
void __cdecl PartyBusManager_BroadcastEvent0C() {
    NetworkEvent ev(0x0C);
    NetworkEventListeners_Broadcast(&ev);
}

// FUNCTION: DRIVER 0x00832280
void __cdecl PartyBusManager_BroadcastEvent04() {
    NetworkEvent ev(0x04);
    NetworkEventListeners_Broadcast(&ev);
}

// FUNCTION: DRIVER 0x00833D00
void FixedPoolList32_LanSession::PushBack(const LanSessionEntry *entry) {
    LanSessionNode *node = m_poolFreeHead;
    if (m_freeCount != 0) {
        LanSessionNode *nextFree = node->prev;
        new (&node->value) LanSessionEntry(*entry);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) LanSessionEntry(*entry);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    LanSessionNode *end = reinterpret_cast<LanSessionNode *>(&m_sentinel);
    node->prev = m_sentinel.prev;
    node->next = end;
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00831990 SIZE 0xD
void PartyBusManager::SetPartyBusActive(bool8_t value) {
    m_flag15B5 = value;
}

// FUNCTION: DRIVER 0x008319A0
bool8_t PartyBusManager::IsPartyBusActive() const {
    return m_flag15B5;
}

// FUNCTION: DRIVER 0x008319B0 SIZE 0xD
void PartyBusManager::SetInPartyBus(bool8_t value) {
    m_isInPartyBus = value;
}

// FUNCTION: DRIVER 0x008319C0
bool8_t PartyBusManager::IsInPartyBus() const {
    return m_isInPartyBus;
}

// FUNCTION: DRIVER 0x008319D0
void PartyBusManager::SetFlag15B7(bool8_t value) {
    m_flag15B7 = value;
}

// FUNCTION: DRIVER 0x008319E0
bool8_t PartyBusManager::GetFlag15B7() const {
    return m_flag15B7;
}

// FUNCTION: DRIVER 0x008319F0
void PartyBusManager::SetFlag15B9(bool8_t value) {
    m_flag15B9 = value;
}

// FUNCTION: DRIVER 0x00831A10
void PartyBusManager::SetPlayerListRefreshFlag(bool8_t value) {
    m_playerListRefreshFlag = value;
}

// FUNCTION: DRIVER 0x00831A20
bool8_t PartyBusManager::GetPlayerListRefreshFlag() const {
    return m_playerListRefreshFlag;
}

// FUNCTION: DRIVER 0x00831A30 SIZE 0xD
void PartyBusManager::SetManageProfileAvailability(bool8_t value) {
    m_flag15BB = value;
}

// FUNCTION: DRIVER 0x00831A40
bool8_t PartyBusManager::GetManageProfileAvailability() const {
    return m_flag15BB;
}

// FUNCTION: DRIVER 0x00831A50
void PartyBusManager::SetConnectingParam(bool8_t value) {
    m_isConnectingParam = value;
}

// FUNCTION: DRIVER 0x00831A60
bool8_t PartyBusManager::GetConnectingParam() const {
    return m_isConnectingParam;
}

// FUNCTION: DRIVER 0x00831790
int32_t PartyBusManager::GetMissionIdByDisplayOrder(int32_t index) const {
    return m_missionsOrder[index];
}

// FUNCTION: DRIVER 0x008317A0
int32_t PartyBusManager::GetDisplayOrderByMissionId(int32_t id) const {
    return m_missionOrderInverse[id];
}

// FUNCTION: DRIVER 0x00831610
void PartyBusManager::SetMenuSelectionState(uint32_t state, uint32_t) {
    m_menuSelectionState = state;
}

// FUNCTION: DRIVER 0x00837720
SaveDevicePromptConfig::SaveDevicePromptConfig(
    const char *title,
    const char *bodyPrimary,
    const char *bodySecondary,
    const char *altBtn,
    uint32_t extra)
    : m_title(title)
    , m_bodyPrimary(bodyPrimary)
    , m_bodySecondary(bodySecondary)
    , m_altBtn(altBtn)
    , m_extra(extra) {
}

// FUNCTION: DRIVER 0x0083AAA0
uint32_t CompetitiveImageSpooler::MapSubCategoryToId_4A(int32_t index) {
    uint32_t table[4] = { 0x32, 0x20, 0x21, 0x22 };
    return table[index];
}

// FUNCTION: DRIVER 0x0083AAD0
uint32_t CompetitiveImageSpooler::MapSubCategoryToId_6(int32_t index) {
    uint32_t table[6] = { 0x2F, 0x29, 0x2A, 0x24, 0x27, 0x23 };
    return table[index];
}

// FUNCTION: DRIVER 0x0083AB10
uint32_t CompetitiveImageSpooler::MapSubCategoryToId_4B(int32_t index) {
    uint32_t table[4] = { 0x30, 0x26, 0x25, 0x28 };
    return table[index];
}

// FUNCTION: DRIVER 0x0083B2E0
void OnlineVehicleSmallImageSpooler::ClearSecondarySlot(int32_t slotIndex) {
    m_slots[slotIndex].m_secondarySlot = 0;
}

// FUNCTION: DRIVER 0x00840260
bool __cdecl ColorRGBA_NotEqual(const ColorRGBA &lhs, const ColorRGBA &rhs) {
    return !(lhs == rhs);
}

extern void __cdecl CallLuaFunction(const char *name, const char *signature, ...);

// FUNCTION: DRIVER 0x00831260
const char *PartyBusManager::GetPartyBusString(const char *key) {
    const char *result = 0;
    CallLuaFunction("getPartyBusString", "s>s", key, &result);
    return result;
}

// FUNCTION: DRIVER 0x00831310
int PartyBusManager::GetSelectedCoopDifficulty() {
    int result;
    CallLuaFunction("getSelectedCoopDifficulty", ">i", &result);
    return result;
}

// FUNCTION: DRIVER 0x00831330
void PartyBusManager::SetSelectedCoopDifficulty(int difficulty) {
    CallLuaFunction("setSelectedCoopDifficulty", "i", difficulty);
}

// FUNCTION: DRIVER 0x00831370
void PartyBusManager::SetSelectedLocation(int location) {
    CallLuaFunction("setSelectedLocation", "i", location);
}

// FUNCTION: DRIVER 0x00831390
int PartyBusManager::GetSelectedDuration() {
    int result;
    CallLuaFunction("getSelectedDuration", ">i", &result);
    return result;
}

// FUNCTION: DRIVER 0x008313B0
void PartyBusManager::SetSelectedDuration(int duration) {
    CallLuaFunction("setSelectedDuration", "i", duration);
}

// FUNCTION: DRIVER 0x008313D0
void PartyBusManager::GetSplitScreenMissionResults(int mission, int *a, int *b, int *c) {
    CallLuaFunction("getSSMissionResults", "i>iii", mission, a, b, c);
}

// FUNCTION: DRIVER 0x008315E0
bool8_t PartyBusManager::GetOptFaceOffEnabled() const {
    return m_optFaceOffEnabled;
}

// FUNCTION: DRIVER 0x008316F0
void PartyBusManager::LaunchSplitScreenMenu() {
    CallLuaFunction("launchSplitScreenMenu", "");
}
