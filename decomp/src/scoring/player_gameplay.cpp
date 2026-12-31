#include "scoring/PlayerGamePlay.h"
#include "scoring/EvidenceBoardSubB.h"

const int32_t g_InvalidBoardIndex = -1; // 0x00E366A0

// ===========================================================================
// TrafficLaneTrack / FixedPoolList helpers (0x00781B80..0x00781C20)
// ===========================================================================

// FUNCTION: DRIVER 0x00781B80
template <>
PoolListIter<void *> FixedPoolListTU19<void *, 100>::RBegin() const {
    return PoolListIter<void *>(sentinel.prev);
}

// FUNCTION: DRIVER 0x00781B90
template <>
PoolListIter<void *> FixedPoolListTU19<void *, 100>::End() {
    return PoolListIter<void *>(reinterpret_cast<PoolListNode<void *> *>(&sentinel));
}

// FUNCTION: DRIVER 0x00781BA0
template <>
PoolListIter<void *> PoolListIter<void *>::CopyNodePtr() const {
    return PoolListIter<void *>(node);
}

// FUNCTION: DRIVER 0x00781BB0
template <>
PoolListIter<void *> FixedPoolListTU19<void *, 50>::End() {
    return PoolListIter<void *>(reinterpret_cast<PoolListNode<void *> *>(&sentinel));
}

// FUNCTION: DRIVER 0x00781BC0
template <>
PoolListIter<void *> &PoolListIter<void *>::Next() {
    node = node->next;
    return *this;
}

// FUNCTION: DRIVER 0x00781BD0
template <>
PoolListIter<void *> &PoolListIter<void *>::Prev() {
    node = node->prev;
    return *this;
}

// FUNCTION: DRIVER 0x00781BE0
template <>
bool __cdecl PoolListIter_NotEqual<void *>(PoolListIter<void *> a, PoolListIter<void *> b) {
    return a.node != b.node;
}

// FUNCTION: DRIVER 0x00781BF0
template <>
bool __cdecl PoolListIter_Equal<void *>(PoolListIter<void *> a, PoolListIter<void *> b) {
    return a.node == b.node;
}

// FUNCTION: DRIVER 0x00781C00
template <>
void FixedPoolListTU19<void *, 50>::Clear() {
    pool_free_head = nodes;
    free_count = 0;
    active_count = 0;
    PoolListNode<void *> *end = reinterpret_cast<PoolListNode<void *> *>(&sentinel);
    sentinel.prev = end;
    sentinel.next = end;
}

// FUNCTION: DRIVER 0x00781C20
template <>
void FixedPoolListTU19<void *, 50>::PushBack(void *const &val) {
    PoolListNode<void *> *node = pool_free_head;
    if (free_count != 0) {
        PoolListNode<void *> *nextFree = node->next;
        new (&node->value) void *(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) void *(val);
        ++pool_free_head;
    }
    ++active_count;
    PoolListNode<void *> *end = reinterpret_cast<PoolListNode<void *> *>(&sentinel);
    node->next = end;
    node->prev = sentinel.prev;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// ===========================================================================
// PlayerCoreStats (0x00781C80..0x00782150)
// ===========================================================================

// FUNCTION: DRIVER 0x00781C80
void PlayerCoreStats::ResetPlayerSlot(uint8_t playerId) {
    m_playerIcons[playerId] = -1;
    m_playerZapSpawnCars[playerId] = -1;
    m_playerTotalXP[playerId] = -1;
    for (int32_t i = 0; i < 2; ++i) {
        if (playerId == m_localPlayerIds[i]) {
            m_localStat4 = 0;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x00781CC0 SIZE 0x5C
void PlayerCoreStats::SetStatByType(uint8_t playerId, int32_t statType, int32_t value) {
    switch (statType) {
    case 1:
        m_playerTotalXP[playerId] = value;
        break;
    case 2:
        m_playerIcons[playerId] = value;
        break;
    case 3:
        m_playerZapSpawnCars[playerId] = value;
        break;
    case 4:
        m_localStat4 = value;
        break;
    }
}

// FUNCTION: DRIVER 0x00781D30
int32_t PlayerCoreStats::GetPlayerIcon(uint8_t playerId) const {
    return m_playerIcons[playerId];
}

// FUNCTION: DRIVER 0x00781D40
int32_t PlayerCoreStats::GetPlayerZapSpawnCars(uint8_t playerId) const {
    return m_playerZapSpawnCars[playerId];
}

// FUNCTION: DRIVER 0x00781D50
int32_t PlayerCoreStats::GetPlayerTotalXP(uint8_t playerId) const {
    return m_playerTotalXP[playerId];
}

// FUNCTION: DRIVER 0x00781DA0 SIZE 0x54
PlayerCoreStats::PlayerCoreStats() {
    m_localStatsReceived = 0;
    for (uint8_t i = 0; i < 8; ++i) {
        ResetPlayerSlot(i);
    }
}

// FUNCTION: DRIVER 0x00781E00
void PlayerCoreStats::OnPlayerLeft(uint8_t playerId) {
    ResetPlayerSlot(playerId);
    if (playerId == m_localPlayerIds[0]) {
        m_localStatsReceived = 0;
    }
    GetEngine()->m_onlineIconSpooler->OnPlayerLeft(playerId);
}

// FUNCTION: DRIVER 0x00781E40
void PlayerCoreStats::RequestLocalStats() {
    StatisticsManager *stats = GetEngine()->m_statisticsManager;
    stats->ReadStat(1);
    stats->ReadStat(2);
    stats->ReadStat(3);
    stats->ReadStat(4);
    stats->DispatchRead(2, 0, 0);
}

// FUNCTION: DRIVER 0x00781F80
void PlayerCoreStats::SendLocalStatsToPlayer(uint8_t targetPlayerId) {
    NetMsg_CoreStatsSnapshot msg;
    uint8_t localId = m_localPlayerIds[0];
    msg.m_msgType = 0x53;
    msg.m_totalXP = m_playerTotalXP[localId];
    msg.m_icon = m_playerIcons[localId];
    msg.m_zapSpawnCars = m_playerZapSpawnCars[localId];
    GetNetworkControllerProxy()->DBGSendMSG(&msg, 1, targetPlayerId);
}

// FUNCTION: DRIVER 0x007820E0
void PlayerCoreStats::UpdateLocalIcon(int32_t iconId) {
    uint8_t localId = m_localPlayerIds[0];
    m_playerIcons[localId] = iconId;
    GetStatisticsManagerProxy()->WriteIntStat(2, iconId, 1);
    GetOnlineIconSpoolerProxy()->SetPlayerIcon(localId, iconId);
}

// FUNCTION: DRIVER 0x00782150
void PlayerCoreStats::UpdateLocalZapSpawnCars(int32_t cars) {
    m_playerZapSpawnCars[m_localPlayerIds[0]] = cars;
    GetStatisticsManagerProxy()->WriteIntStat(3, cars, 1);
}

// ===========================================================================
// PlayerGamePlay (0x007822B0..0x00783020)
// ===========================================================================

// FUNCTION: DRIVER 0x007822B0
void PackedPosAndZapLevel::Pack(const Vec4f *pos, int32_t param2, uint32_t zapLevel) {
    int32_t z = static_cast<int32_t>(pos->z * 8.0f);
    int32_t v = (((z << 6) | (param2 & 0x3F)) * 2) | static_cast<int32_t>((zapLevel >> 2) & 1);
    int32_t hi = v * 256;
    uint32_t y = static_cast<uint32_t>(pos->y * 8.0f) & 0x1FFF;
    uint32_t x = static_cast<uint32_t>(pos->x * 8.0f);
    m_word0 = ((y | (x << 13)) << 2) | (zapLevel & 3);
    memcpy(m_bytes4, reinterpret_cast<const uint8_t *>(&hi) + 1, 3);
}

// FUNCTION: DRIVER 0x00782390
bool8_t PlayerGamePlay::IsPlayerGhostOrDetached(uint8_t playerId) const {
    return m_players[playerId].m_isGhostOrDetached;
}

// FUNCTION: DRIVER 0x007823B0
int32_t PlayerGamePlay::GetPlayerSNV(uint8_t playerId) const {
    return m_players[playerId].m_currentSnvId;
}

// FUNCTION: DRIVER 0x007823D0
ZapLevel PlayerGamePlay::GetPlayerZapLevel(uint8_t playerId) const {
    return m_players[playerId].m_zapLevel;
}

// FUNCTION: DRIVER 0x00782430
int32_t PlayerGamePlay::GetPlayerVehicleSyncState(uint8_t playerId) const {
    return m_players[playerId].m_vehicleSyncState;
}

// FUNCTION: DRIVER 0x00782450
char *PlayerGamePlay::GetPlayerName(uint8_t playerId) {
    return m_players[playerId].m_playerName;
}

// FUNCTION: DRIVER 0x007824E0
int32_t PlayerGamePlay::GetPlayerTeam(uint8_t playerId) const {
    return m_players[playerId].m_teamId;
}

// FUNCTION: DRIVER 0x00782500
bool8_t PlayerGamePlay::IsPlayerRequestingTeamSwitch(uint8_t playerId) const {
    return m_players[playerId].m_requestingTeamSwitch;
}

// FUNCTION: DRIVER 0x00782540 SIZE 0x40
uint8_t PlayerGamePlay::FindActiveDriverBySNV(int32_t snvId) const {
    for (uint8_t i = 0; i < 8; ++i) {
        if (m_playerActive[i] && snvId == m_players[i].m_currentSnvId && !m_players[i].m_isGhostOrDetached) {
            return i;
        }
    }
    return 0xFF;
}

// FUNCTION: DRIVER 0x00782680
void PlayerGamePlay::SetPlayerTeam(uint8_t playerId, int32_t teamId) {
    m_players[playerId].m_teamId = teamId;
}

// FUNCTION: DRIVER 0x007826A0
void PlayerGamePlay::SetPlayerRequestingTeamSwitch(uint8_t playerId, bool8_t requesting) {
    m_players[playerId].m_requestingTeamSwitch = requesting;
}

// FUNCTION: DRIVER 0x007826E0
void PlayerGamePlay::SetLocalPlayerTeam(int32_t teamId) {
    m_players[m_localPlayerIds[0]].m_teamId = teamId;
}

// FUNCTION: DRIVER 0x00782700
void PlayerGamePlay::SetLocalPlayerName(const char *name, int32_t localIndex) {
    strcpy_s(m_players[m_localPlayerIds[localIndex]].m_playerName, 0x20, name);
}

// FUNCTION: DRIVER 0x00782730
void PlayerGamePlay::SetPlayerName(uint8_t playerId, const char *name) {
    strcpy_s(m_players[playerId].m_playerName, 0x20, name);
}

// FUNCTION: DRIVER 0x00782760
void PlayerGamePlay::SetPlayerSecondaryPos(uint8_t playerId, Vec4f pos) {
    m_players[playerId].m_secondaryPos = pos;
}

// FUNCTION: DRIVER 0x00782790
void PlayerGamePlay::SetLocalZapOutLockState(int32_t state) {
    switch (m_pendingZapOutLockAction) {
    case 0:
        CallLuaFunction("UnlockLocalPlayerZapOut", "");
        break;
    case 2:
        if (state == 0) {
            CallLuaFunction("LockLocalPlayerZapOut", "");
        }
        break;
    }
    m_pendingZapOutLockAction = state;
}

// FUNCTION: DRIVER 0x00782800
void PlayerGamePlay::RetimestampSNVBuffer(const void *srcBuf, uint32_t srcBitCount, uint32_t timestampMs, NetBitStream *dstStream) {
    NetBitStream srcStream;
    srcStream.LoadBuffer(srcBuf, srcBitCount, timestampMs);
    uint16_t header = srcStream.ReadUInt16();
    srcStream.ReadInt32();
    srcStream.ReadInt32();
    srcStream.ReadUInt32();

    NetBitStream outStream;
    outStream.WriteUInt16(header);
    ScriptedBufferContainer_CopySerializedRecords(&srcStream, &outStream);

    uint8_t tmpBuf[128];
    memset(tmpBuf, 0, sizeof(tmpBuf));
    uint32_t outBits = outStream.CopyToBuffer(tmpBuf);
    dstStream->LoadBuffer(tmpBuf, outBits, timestampMs);
}

// FUNCTION: DRIVER 0x007828D0
bool PlayerGamePlay::IsSNVOccupiedByActivePlayer(int32_t snvId) const {
    return FindActiveDriverBySNV(snvId) != 0xFF;
}

// FUNCTION: DRIVER 0x007828F0
void PlayerGamePlay::UpdatePlayerWorldPos(uint8_t playerId, Vec4f pos) {
    m_players[playerId].m_prevWorldPos = m_players[playerId].m_worldPos;
    m_players[playerId].m_worldPos = pos;
}

// FUNCTION: DRIVER 0x00782940
void PlayerGamePlay::SetPlayerTeam_00782940(uint8_t playerId, int32_t teamId) {
    m_players[playerId].m_teamId = teamId;
}

// FUNCTION: DRIVER 0x00782BA0
PlayerGamePlay::PlayerGamePlay() {
    m_prevLocalSnvId = 0;
    m_prevLocalAttachParam = 0;
    m_pendingZapOutLockAction = 2;
    m_ownershipTransferRetryFlag = 0;
    m_pendingZapTakeoverFlag = 0;
    m_pendingZapReclaimSameOwner = 0;
    m_pendingZapIsPassenger = 0;
    m_zapTransferInProgress = 0;
    m_pendingZapPrevOwnerId = 0xFF;
    m_posBroadcastCountdown = 0;
    m_remotePlayerLeftDirty = 0;
    for (uint8_t i = 0; i < 8; ++i) {
        ResetPlayerSlot(i);
        m_lastSeq3c[i] = 0;
        m_lastSeq3d[i] = 0;
    }
    m_outgoingSeq3c = 0;
    m_outgoingSeq3d = 0;
}

// FUNCTION: DRIVER 0x00782C70
void PlayerGamePlay::SetPlayerZapLevel(uint8_t playerId, ZapLevel level) {
    ZapLevel prev = m_players[playerId].m_zapLevel;
    m_players[playerId].m_prevZapLevel = prev;
    m_players[playerId].m_zapLevel = level;
}

// FUNCTION: DRIVER 0x00782E10
void PlayerGamePlay::OnPlayerLeft(uint8_t playerId) {
    if (m_players[playerId].m_currentSnvId != 0 && !m_players[playerId].m_isGhostOrDetached) {
        uint8_t pid = playerId;
        PlayerVehicleRegistry *reg = GetEngine()->m_playerVehicleRegistry;
        reg->ClearVehicle(pid);
    }
    ResetPlayerSlot(playerId);
    if (playerId != m_localPlayerIds[0]) {
        m_lastSeq3c[playerId] = 0;
        m_lastSeq3d[playerId] = 0;
        m_remotePlayerLeftDirty = 1;
    } else {
        m_prevLocalSnvId = 0;
        m_prevLocalAttachParam = 0;
        m_outgoingSeq3c = 0;
        m_outgoingSeq3d = 0;
        for (uint8_t i = 0; i < 8; ++i) {
            m_lastSeq3c[i] = 0;
            m_lastSeq3d[i] = 0;
        }
    }
    ScoringEngineDirectory *eng = GetEngine();
    if (GetOnlineSessionBaseMgr(eng)->GetSessionState() != 0x30) {
        GetActiveVehiclesProxy(eng)->OnPlayerLeft(playerId);
    }
}

// FUNCTION: DRIVER 0x00783020
Vec4f PlayerGamePlay::GetPlayerPositionXZ(uint8_t playerId) {
    float now = static_cast<float>(GetEngine()->m_simClock120Hz->m_tickCount120Hz) * (1.0f / 120.0f);
    if (now == m_cachedPos2dTime[playerId]) {
        return m_cachedPos2d[playerId];
    }
    m_cachedPos2dTime[playerId] = now;
    Vec4f pos;
    pos = GetPlayerPosition3D(playerId);
    Vec4f res = MakeVec4fXZ(pos);
    m_cachedPos2d[playerId] = res;
    return res;
}

// FUNCTION: DRIVER 0x0068C5B0
void ActiveVehicles::OnRemoteLoadedStatus(uint8_t playerId, bool8_t loaded) {
    players[playerId].remote_loaded_ack = loaded;
}

// FUNCTION: DRIVER 0x0068C6D0
void ActiveVehicles::ResetPlayerSlots() {
    for (int i = 0; i < 8; ++i) {
        players[i].slot0_model_id = -1;
        players[i].slot0_colour = 0;
        players[i].slot1_model_id = -1;
        players[i].slot1_colour = 0;
        players[i].remote_loaded_ack = 0;
        players[i].local_spool_pending = 0;
    }
}

// FUNCTION: DRIVER 0x004933C0
bool PlayerVehicleRegistry::IsAnyPlayerVehicle(const GameVehicle *vehicle) const {
    for (uint8_t i = 0; i < 8; ++i) {
        if (vehicles[i] == vehicle) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x004932F0
dsf::ObjectHandle<GameVehicle> PlayerVehicleRegistry::GetVehicle(uint8_t playerId) const {
    return dsf::ObjectHandle<GameVehicle>(vehicles[playerId]);
}
