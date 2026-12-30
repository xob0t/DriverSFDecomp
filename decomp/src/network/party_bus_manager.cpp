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
