#include "network/NetworkPackets.h"
#include "network/NetworkPlayerDirectory.h"
#include "network/NetworkSmallLeaves.h"
#include <string.h>

// FUNCTION: DRIVER 0x004CB050
void PartySessionService::ResetReadyList() {
    m_readyPool.Clear();
    m_readyListActive = 0;
}

// FUNCTION: DRIVER 0x00839490
bool8_t ProfileTaskManager::HasPendingTasks() {
    for (uint32_t i = 0; i < 5; ++i) {
        if (m_taskSlots[i].m_activeTask != 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x004EEEB0
ScriptedBufferContainer::ScriptedBufferContainer() {
    memset(m_bufferPoolIndices, -1, sizeof(m_bufferPoolIndices));
}

// FUNCTION: DRIVER 0x004EE960
void ScriptedBuffer::StartReading() {
    m_mode = 2;
}

// FUNCTION: DRIVER 0x004AA870
int32_t OnlineAccountService::GetLoginState() {
    return m_loginState;
}

// FUNCTION: DRIVER 0x004EE830
int32_t ScriptedBuffer::GetPeerAckRevision(int32_t station) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_peers[i].station == station)
            return static_cast<int32_t>(m_peers[i].revision);
    }
    return -1;
}

// FUNCTION: DRIVER 0x004EE860
void ScriptedBuffer::MarkPeerAcked(int32_t station) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_peers[i].station == station) {
            m_peers[i].revision = m_revision;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x004EE890
void ScriptedBuffer::RegisterPeer(int32_t station) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_peers[i].station == -1) {
            m_peers[i].revision = 0;
            m_peers[i].station = station;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x004EE8D0
void ScriptedBuffer::UnregisterPeer(int32_t station) {
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_peers[i].station == station) {
            m_peers[i].revision = 0xFFFFFFFFu;
            m_peers[i].station = -1;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x004EE920
uint32_t ScriptedBuffer::GetByteLength() {
    return m_stream.GetByteSize();
}

// FUNCTION: DRIVER 0x004EE950
void ScriptedBuffer::StopWriting() {
    m_mode = 0;
    m_stream.RewindRead();
}

// FUNCTION: DRIVER 0x00787400
uint32_t NetworkPlayerDirectory::GetPlayerField00(uint8_t id) const {
    return players[id].field_00;
}

// FUNCTION: DRIVER 0x00787500
void NetworkPlayerDirectory::SetPlayerField00(uint8_t id, uint32_t value) {
    players[id].field_00 = value;
    players[id].has_field_00 = 1;
}

// FUNCTION: DRIVER 0x00787410
bool8_t NetworkPlayerDirectory::HasPlayerField00(uint8_t id) const {
    return players[id].has_field_00;
}

// FUNCTION: DRIVER 0x00787420
uint32_t NetworkPlayerDirectory::GetPlayerPrincipalOrPeerId(uint8_t id) const {
    return players[id].principal_or_peer_id;
}

// FUNCTION: DRIVER 0x00787520
void NetworkPlayerDirectory::SetPlayerPrincipalOrPeerId(uint8_t id, uint32_t value) {
    players[id].principal_or_peer_id = value;
}

// FUNCTION: DRIVER 0x00787430
uint32_t NetworkPlayerDirectory::GetPlayerGroupOrSessionKey(uint8_t id) const {
    return players[id].group_or_session_key;
}

// FUNCTION: DRIVER 0x00787540
void NetworkPlayerDirectory::SetPlayerGroupOrSessionKey(uint8_t id, uint32_t value) {
    players[id].group_or_session_key = value;
}

// FUNCTION: DRIVER 0x00787440
uint32_t NetworkPlayerDirectory::GetPlayerStationId(uint8_t id) const {
    return players[id].station_id;
}

// FUNCTION: DRIVER 0x00787560
void NetworkPlayerDirectory::SetPlayerStationId(uint8_t id, uint32_t value) {
    players[id].station_id = value;
}

// FUNCTION: DRIVER 0x00787450
bool8_t NetworkPlayerDirectory::GetPlayerFlag14(uint8_t id) const {
    return players[id].flag_14;
}

// FUNCTION: DRIVER 0x00787580
void NetworkPlayerDirectory::SetPlayerFlag14(uint8_t id, bool8_t value) {
    players[id].flag_14 = value;
}

// FUNCTION: DRIVER 0x00787460
uint32_t NetworkPlayerDirectory::GetPlayerField10(uint8_t id) const {
    return players[id].field_10;
}

// FUNCTION: DRIVER 0x007875A0
void NetworkPlayerDirectory::SetPlayerField10(uint8_t id, uint32_t value) {
    players[id].field_10 = value;
}

// FUNCTION: DRIVER 0x007875C0
void NetworkPlayerDirectory::ReplacePlayerGroupOrSessionKey(const uint32_t *oldKey, const uint32_t *newKey) {
    for (int i = 0; i < 8; ++i) {
        if (players[i].group_or_session_key == *oldKey) players[i].group_or_session_key = *newKey;
    }
}

// FUNCTION: DRIVER 0x004DECE0
uint32_t NetMsg_UInt32Payload::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&value, src + 1, sizeof(value));
    return 5;
}

// FUNCTION: DRIVER 0x004DEF00
uint32_t NetMsg_PlayerJoinInfo::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&payload[0], src + 1, sizeof(payload[0]));
    memcpy(&payload[1], src + 5, sizeof(payload[1]));
    memcpy(&payload[2], src + 9, sizeof(payload[2]));
    slot = src[13];
    memcpy(&extra[0], src + 14, sizeof(extra[0]));
    memcpy(&extra[1], src + 18, sizeof(extra[1]));
    memcpy(playerName, src + 22, sizeof(playerName));
    return 54;
}

// FUNCTION: DRIVER 0x004DEF50
uint32_t NetMsg_PlayerTeamSwitchRequest::Deserialize(const uint8_t *src) {
    opcode = src[0];
    first = src[1];
    second = src[2];
    return 3;
}

// FUNCTION: DRIVER 0x004DEF70
uint32_t NetMsg_PlayerTeamAssign::Deserialize(const uint8_t *src) {
    opcode = src[0];
    slot = src[1];
    memcpy(&value, src + 2, sizeof(value));
    return 6;
}

// FUNCTION: DRIVER 0x004E3D00
uint32_t NetMsg_SNVInterestMask::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint16_t packed;
    memcpy(&packed, src + 1, sizeof(packed));
    objectId = packed >> 1;
    enabled = (packed & 1) == 1;
    playerMask[0] = src[3];
    playerMask[1] = src[4];
    return 5;
}

// FUNCTION: DRIVER 0x004E3F20
uint32_t NetMsg_UInt16ObjectId::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint16_t id;
    memcpy(&id, src + 1, sizeof(id));
    objectId = id;
    return 3;
}

// FUNCTION: DRIVER 0x004E4020
uint32_t NetMsg_ActiveVehicleState::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&payload[0], src + 1, sizeof(payload[0]));
    memcpy(&payload[1], src + 5, sizeof(payload[1]));
    memcpy(&payload[2], src + 9, sizeof(payload[2]));
    memcpy(&payload[3], src + 13, sizeof(payload[3]));
    state = src[17];
    return 18;
}

// FUNCTION: DRIVER 0x004E40E0
uint32_t NetMsg_ActiveVehicleSpoolSlot::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint32_t packed;
    memcpy(&packed, src + 1, sizeof(packed));
    field23 = packed >> 9;
    field9 = packed & 0x1FF;
    extra[0] = src[5];
    extra[1] = src[6];
    return 7;
}

// FUNCTION: DRIVER 0x004E4160
uint32_t NetMsg_VehicleSwapModel::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&first, src + 1, sizeof(first));
    uint32_t packed;
    memcpy(&packed, src + 5, sizeof(packed));
    snvId = packed >> 22;
    modelId = (packed >> 13) & 0x1FF;
    memcpy(&last, src + 9, sizeof(last));
    return 13;
}

// FUNCTION: DRIVER 0x004E4200
uint32_t PartyBusPlaylistPacket::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&payload[0], src + 1, sizeof(payload[0]));
    memcpy(&payload[1], src + 5, sizeof(payload[1]));
    memcpy(&payload[2], src + 9, sizeof(payload[2]));
    memcpy(&payload[3], src + 13, sizeof(payload[3]));
    memcpy(&payload[4], src + 17, sizeof(payload[4]));
    extra[0] = src[21];
    extra[1] = src[22];
    return 23;
}

// FUNCTION: DRIVER 0x004E46E0
uint32_t NetMsg_TrafficPromotionRequest::Unpack(const uint8_t *src) {
    opcode = src[0];
    memcpy(&payload[0], src + 1, sizeof(payload[0]));
    memcpy(&payload[1], src + 5, sizeof(payload[1]));
    memcpy(&payload[2], src + 9, sizeof(payload[2]));
    memcpy(&payload[3], src + 13, sizeof(payload[3]));
    memcpy(&payload[4], src + 17, sizeof(payload[4]));
    return 21;
}

// FUNCTION: DRIVER 0x004E4810
uint32_t NetPacket::UnpackOpcodeThreeDwords(const uint8_t *src) {
    opcode = src[0];
    memcpy(&payload[0], src + 1, sizeof(payload[0]));
    memcpy(&payload[1], src + 5, sizeof(payload[1]));
    memcpy(&payload[2], src + 9, sizeof(payload[2]));
    return 13;
}

// FUNCTION: DRIVER 0x004E4880
uint32_t NetMsg_VehicleHistory::Unpack(const uint8_t *src) {
    opcode = src[0];
    memcpy(&first, src + 1, sizeof(first));
    memcpy(history, src + 5, sizeof(history));
    return 19;
}

// FUNCTION: DRIVER 0x00787470 SIZE 0x2F
uint8_t NetworkPlayerDirectory::FindPlayerByStationId(uint32_t value) const {
    for (uint8_t id = 0; id < 8; ++id) {
        if (player_active[id] && players[id].station_id == value)
            return id;
    }
    return 0xFF;
}

// FUNCTION: DRIVER 0x007874A0 SIZE 0x2F
uint8_t NetworkPlayerDirectory::FindPlayerByPrincipalOrPeerId(uint32_t value) const {
    for (uint8_t id = 0; id < 8; ++id) {
        if (player_active[id] && players[id].principal_or_peer_id == value)
            return id;
    }
    return 0xFF;
}

// FUNCTION: DRIVER 0x004E3E30
uint32_t NetMsg_SNVReplicationCreate::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint16_t id;
    memcpy(&id, src + 1, sizeof(id));
    snvId = id;
    field0C = src[3];
    memcpy(&ownerStationId, src + 4, sizeof(ownerStationId));
    return 8;
}

// FUNCTION: DRIVER 0x004E3E90
uint32_t NetMsg_SNVMigrationCommand::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint16_t id;
    memcpy(&id, src + 1, sizeof(id));
    snvId = id;
    field0C = src[3];
    memcpy(&field10, src + 4, sizeof(field10));
    field14 = src[8];
    return 9;
}

// FUNCTION: DRIVER 0x004E43E0
uint32_t NetMsg_PlayerZapOutOrReject::Deserialize(const uint8_t *src) {
    opcode = src[0];
    field08 = src[1];
    memcpy(&field0C, src + 2, sizeof(field0C));
    memcpy(&field10, src + 6, sizeof(field10));
    return 10;
}

// FUNCTION: DRIVER 0x004E4440
uint32_t NetMsg_PlayerTransferAccept::Deserialize(const uint8_t *src) {
    opcode = src[0];
    memcpy(&field08, src + 1, sizeof(field08));
    field0C = src[5];
    memcpy(&field10, src + 6, sizeof(field10));
    memcpy(&field14, src + 10, sizeof(field14));
    return 14;
}

// FUNCTION: DRIVER 0x004E4740
uint32_t NetMsg_StatisticsEvent::Unpack(const uint8_t *src) {
    opcode = src[0];
    memcpy(&first, src + 1, sizeof(first));
    memcpy(&second, src + 5, sizeof(second));
    tail = src[9];
    return 10;
}

// FUNCTION: DRIVER 0x004E4690
uint32_t NetMsg_PlayerPosZapUpdate::Unpack(const uint8_t *src) {
    opcode = src[0];
    memcpy(payload, src + 1, sizeof(payload));
    return 8;
}

// FUNCTION: DRIVER 0x004B7B80
void PeerConnectionWatchdog::MarkAllForRemoval() {
    PeerWatchdogEntry *peer = active_list_sentinel[1];
    while (static_cast<void *>(peer) != active_list_sentinel) {
        peer->is_probing = 0;
        peer->pending_removal = 1;
        peer = peer->next;
    }
}

// FUNCTION: DRIVER 0x004D00C0
const char *SocialMediaUI::GetNetworkTitleStringId() {
    switch (selected_network) {
    case 3: return "ID:243673";
    case 4: return "ID:243672";
    default: return "NONE";
    }
}

// FUNCTION: DRIVER 0x004D00F0
const char *SocialMediaUI::GetNetworkWordStringId() {
    switch (selected_network) {
    case 3: return "ID:235456";
    case 4: return "ID:235457";
    default: return "NONE";
    }
}

// FUNCTION: DRIVER 0x004D0120
void SocialMediaUI::InvokeAndClearCallback(int32_t result) {
    if (completion_callback) completion_callback(result);
    completion_callback = 0;
}

// FUNCTION: DRIVER 0x004F37A0
int32_t VoiceCaptureDevice::StartCaptureUnchecked() {
    capture_buffer8->vftable->GetCurrentPosition(capture_buffer8, 0, &last_capture_cursor);
    read_cursor_offset = last_capture_cursor;
    capture_buffer8->vftable->Start(capture_buffer8, 1);
    return 0;
}

// FUNCTION: DRIVER 0x004F3780
void VoiceCaptureDevice::StopCapture() {
    if (capture_buffer8) capture_buffer8->vftable->Stop(capture_buffer8);
}

// FUNCTION: DRIVER 0x004E3EE0
uint32_t NetMsg_SNVOwnershipChange::Deserialize(const uint8_t *src) {
    opcode = src[0];
    uint16_t id;
    memcpy(&id, src + 1, sizeof(id));
    snvId = id;
    field0C = src[3];
    return 4;
}

// FUNCTION: DRIVER 0x004E41A0
uint32_t NetMsg_BytePayload::Deserialize(const uint8_t *src) {
    opcode = src[0];
    value = src[1];
    return 2;
}

// FUNCTION: DRIVER 0x0047FEB0
uint32_t NetSync::UnpackByteAndTwoDwords(const uint8_t *src) {
    opcode = src[0];
    memcpy(&first, src + 1, sizeof(first));
    memcpy(&second, src + 5, sizeof(second));
    return 9;
}

// FUNCTION: DRIVER 0x004CD9C0
void PartyReadyPool::Reset() {
    Clear();
}

// FUNCTION: DRIVER 0x004A9080
uint32_t NetMsg_SingleByte::Deserialize(const uint8_t *src) {
    opcode = src[0];
    return 1;
}

// FUNCTION: DRIVER 0x004B67E0
void OnlineFriendsService::SetFriendsCallback(void *callback) {
    m_friendsListCallback = callback;
}

// FUNCTION: DRIVER 0x004B7850
HermesPairUint32::HermesPairUint32(uint32_t value)
    : m_first(value)
    , m_second(value)
{
}

// FUNCTION: DRIVER 0x004CA980
PartySessionDescriptor *PartySessionService::GetSessionDescriptor() {
    return &m_hermesSessionBase->m_sessionDescriptor;
}

// FUNCTION: DRIVER 0x004CA990
uint32_t PartySessionService::GetSessionId() {
    return m_hermesSessionBase->m_sessionDescriptor.m_sessionId;
}

// FUNCTION: DRIVER 0x004CAB10
void PartySessionService::ClearMemberDirtyFlags() {
    m_memberDirtyFlag4D0 = 0;
    m_memberDirtyFlag519 = 0;
}

// FUNCTION: DRIVER 0x004CAE60
bool PartySessionService::HasPendingInvitations() const {
    return m_invitations.m_count > 0;
}

// FUNCTION: DRIVER 0x004CFFE0
void SocialMediaUI::SetSelectedNetwork(int32_t networkId) {
    selected_network = networkId;
}

// FUNCTION: DRIVER 0x004DA870
bool Quazal::SystemComponent::IsAKindOf(const char *typeName) const {
    return typeName == "SystemComponent";
}

// FUNCTION: DRIVER 0x004F6C80
VoiceIpv4Address VoiceSockAddr::GetIpv4Address() const {
    return VoiceIpv4Address(m_sinAddr);
}
