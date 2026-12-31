#ifndef DSF_NETWORK_PACKETS_H
#define DSF_NETWORK_PACKETS_H

#include "common/dsf_base.h"

struct NetMsg_UInt32Payload {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t value;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt32Payload, vftable) == 0x00, NetMsg_UInt32Payload_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt32Payload, opcode) == 0x04, NetMsg_UInt32Payload_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt32Payload, value) == 0x08, NetMsg_UInt32Payload_value);

struct NetMsg_PlayerJoinInfo {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t payload[3];
    uint8_t slot;
    uint32_t extra[2];
    char playerName[32];

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, vftable) == 0x00, NetMsg_PlayerJoinInfo_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, opcode) == 0x04, NetMsg_PlayerJoinInfo_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, payload) == 0x08, NetMsg_PlayerJoinInfo_payload);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, slot) == 0x14, NetMsg_PlayerJoinInfo_slot);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, extra) == 0x18, NetMsg_PlayerJoinInfo_extra);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerJoinInfo, playerName) == 0x20, NetMsg_PlayerJoinInfo_playerName);

struct NetMsg_PlayerTeamSwitchRequest {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint8_t first;
    uint8_t second;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamSwitchRequest, vftable) == 0x00, NetMsg_PlayerTeamSwitchRequest_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamSwitchRequest, opcode) == 0x04, NetMsg_PlayerTeamSwitchRequest_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamSwitchRequest, first) == 0x08, NetMsg_PlayerTeamSwitchRequest_first);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamSwitchRequest, second) == 0x09, NetMsg_PlayerTeamSwitchRequest_second);

struct NetMsg_PlayerTeamAssign {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint8_t slot;
    uint32_t value;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamAssign, vftable) == 0x00, NetMsg_PlayerTeamAssign_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamAssign, opcode) == 0x04, NetMsg_PlayerTeamAssign_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamAssign, slot) == 0x08, NetMsg_PlayerTeamAssign_slot);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTeamAssign, value) == 0x0C, NetMsg_PlayerTeamAssign_value);

struct NetMsg_SNVInterestMask {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t objectId;
    bool enabled;
    uint8_t playerMask[2];

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVInterestMask, vftable) == 0x00, NetMsg_SNVInterestMask_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVInterestMask, opcode) == 0x04, NetMsg_SNVInterestMask_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVInterestMask, objectId) == 0x08, NetMsg_SNVInterestMask_objectId);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVInterestMask, enabled) == 0x0C, NetMsg_SNVInterestMask_enabled);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVInterestMask, playerMask) == 0x0D, NetMsg_SNVInterestMask_playerMask);

struct NetMsg_UInt16ObjectId {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t objectId;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt16ObjectId, vftable) == 0x00, NetMsg_UInt16ObjectId_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt16ObjectId, opcode) == 0x04, NetMsg_UInt16ObjectId_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_UInt16ObjectId, objectId) == 0x08, NetMsg_UInt16ObjectId_objectId);

struct NetMsg_ActiveVehicleState {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t payload[4];
    uint8_t state;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleState, vftable) == 0x00, NetMsg_ActiveVehicleState_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleState, opcode) == 0x04, NetMsg_ActiveVehicleState_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleState, payload) == 0x08, NetMsg_ActiveVehicleState_payload);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleState, state) == 0x18, NetMsg_ActiveVehicleState_state);

struct NetMsg_ActiveVehicleSpoolSlot {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t field23;
    uint32_t field9;
    uint8_t extra[2];

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleSpoolSlot, vftable) == 0x00, NetMsg_ActiveVehicleSpoolSlot_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleSpoolSlot, opcode) == 0x04, NetMsg_ActiveVehicleSpoolSlot_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleSpoolSlot, field23) == 0x08, NetMsg_ActiveVehicleSpoolSlot_field23);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleSpoolSlot, field9) == 0x0C, NetMsg_ActiveVehicleSpoolSlot_field9);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_ActiveVehicleSpoolSlot, extra) == 0x10, NetMsg_ActiveVehicleSpoolSlot_extra);

struct NetMsg_VehicleSwapModel {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t first;
    uint32_t last;
    uint32_t snvId;
    uint32_t modelId;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, vftable) == 0x00, NetMsg_VehicleSwapModel_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, opcode) == 0x04, NetMsg_VehicleSwapModel_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, first) == 0x08, NetMsg_VehicleSwapModel_first);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, last) == 0x0C, NetMsg_VehicleSwapModel_last);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, snvId) == 0x10, NetMsg_VehicleSwapModel_snvId);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleSwapModel, modelId) == 0x14, NetMsg_VehicleSwapModel_modelId);

struct PartyBusPlaylistPacket {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t payload[5];
    uint8_t extra[2];

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(PartyBusPlaylistPacket, vftable) == 0x00, PartyBusPlaylistPacket_vftable);
DSF_LAYOUT_ASSERT(offsetof(PartyBusPlaylistPacket, opcode) == 0x04, PartyBusPlaylistPacket_opcode);
DSF_LAYOUT_ASSERT(offsetof(PartyBusPlaylistPacket, payload) == 0x08, PartyBusPlaylistPacket_payload);
DSF_LAYOUT_ASSERT(offsetof(PartyBusPlaylistPacket, extra) == 0x1C, PartyBusPlaylistPacket_extra);

struct NetMsg_TrafficPromotionRequest {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t payload[5];

    uint32_t Unpack(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_TrafficPromotionRequest, vftable) == 0x00, NetMsg_TrafficPromotionRequest_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_TrafficPromotionRequest, opcode) == 0x04, NetMsg_TrafficPromotionRequest_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_TrafficPromotionRequest, payload) == 0x08, NetMsg_TrafficPromotionRequest_payload);

struct NetPacket {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t payload[3];

    uint32_t UnpackOpcodeThreeDwords(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetPacket, vftable) == 0x00, NetPacket_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetPacket, opcode) == 0x04, NetPacket_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetPacket, payload) == 0x08, NetPacket_payload);

struct NetMsg_VehicleHistory {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t first;
    uint8_t history[14];

    uint32_t Unpack(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleHistory, vftable) == 0x00, NetMsg_VehicleHistory_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleHistory, opcode) == 0x04, NetMsg_VehicleHistory_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleHistory, first) == 0x08, NetMsg_VehicleHistory_first);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_VehicleHistory, history) == 0x0C, NetMsg_VehicleHistory_history);

struct NetMsg_SNVReplicationCreate {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t snvId;
    uint8_t field0C;
    uint8_t pad0D[3];
    uint32_t ownerStationId;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVReplicationCreate, opcode) == 0x4, NetMsg_SNVReplicationCreate_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVReplicationCreate, snvId) == 0x8, NetMsg_SNVReplicationCreate_snvId);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVReplicationCreate, field0C) == 0xC, NetMsg_SNVReplicationCreate_field0C);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVReplicationCreate, ownerStationId) == 0x10, NetMsg_SNVReplicationCreate_ownerStationId);

struct NetMsg_SNVMigrationCommand {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t snvId;
    uint8_t field0C;
    uint8_t pad0D[3];
    uint32_t field10;
    uint8_t field14;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVMigrationCommand, opcode) == 0x4, NetMsg_SNVMigrationCommand_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVMigrationCommand, snvId) == 0x8, NetMsg_SNVMigrationCommand_snvId);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVMigrationCommand, field0C) == 0xC, NetMsg_SNVMigrationCommand_field0C);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVMigrationCommand, field10) == 0x10, NetMsg_SNVMigrationCommand_field10);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVMigrationCommand, field14) == 0x14, NetMsg_SNVMigrationCommand_field14);

struct NetMsg_PlayerZapOutOrReject {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint8_t field08;
    uint8_t pad09[3];
    uint32_t field0C;
    uint32_t field10;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerZapOutOrReject, opcode) == 0x4, NetMsg_PlayerZapOutOrReject_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerZapOutOrReject, field08) == 0x8, NetMsg_PlayerZapOutOrReject_field08);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerZapOutOrReject, field0C) == 0xC, NetMsg_PlayerZapOutOrReject_field0C);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerZapOutOrReject, field10) == 0x10, NetMsg_PlayerZapOutOrReject_field10);

struct NetMsg_PlayerTransferAccept {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t field08;
    uint8_t field0C;
    uint8_t pad0D[3];
    uint32_t field10;
    uint32_t field14;

    uint32_t Deserialize(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTransferAccept, opcode) == 0x4, NetMsg_PlayerTransferAccept_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTransferAccept, field08) == 0x8, NetMsg_PlayerTransferAccept_field08);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTransferAccept, field0C) == 0xC, NetMsg_PlayerTransferAccept_field0C);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTransferAccept, field10) == 0x10, NetMsg_PlayerTransferAccept_field10);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerTransferAccept, field14) == 0x14, NetMsg_PlayerTransferAccept_field14);

struct NetMsg_StatisticsEvent {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t first;
    uint32_t second;
    uint8_t tail;

    uint32_t Unpack(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_StatisticsEvent, opcode) == 0x4, NetMsg_StatisticsEvent_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_StatisticsEvent, first) == 0x8, NetMsg_StatisticsEvent_first);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_StatisticsEvent, second) == 0xC, NetMsg_StatisticsEvent_second);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_StatisticsEvent, tail) == 0x10, NetMsg_StatisticsEvent_tail);

struct NetMsg_PlayerPosZapUpdate {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint8_t payload[7];

    uint32_t Unpack(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerPosZapUpdate, opcode) == 0x4, NetMsg_PlayerPosZapUpdate_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_PlayerPosZapUpdate, payload) == 0x8, NetMsg_PlayerPosZapUpdate_payload);

struct PeerWatchdogEntry {
    PeerWatchdogEntry *prev;
    PeerWatchdogEntry *next;
    uint8_t pad08[0x2C];
    bool8_t is_probing;
    bool8_t pending_removal;
};

struct PeerConnectionWatchdog {
    uint8_t pad00[0x194];
    PeerWatchdogEntry *active_list_sentinel[2];

    void MarkAllForRemoval();
};

struct SocialMediaUI {
    uint8_t pad00[0xDC];
    int32_t selected_network;
    int32_t prompt_context;
    void (*completion_callback)(int);

    const char *GetNetworkTitleStringId();
    const char *GetNetworkWordStringId();
    void InvokeAndClearCallback(int32_t result);
    void SetSelectedNetwork(int32_t networkId);
};

struct IDirectSoundCaptureBuffer8;
struct VoiceCaptureBufferVtable {
    void *slots00[4];
    int32_t (__stdcall *GetCurrentPosition)(IDirectSoundCaptureBuffer8 *, uint32_t *, uint32_t *);
    void *slots14[4];
    int32_t (__stdcall *Start)(IDirectSoundCaptureBuffer8 *, uint32_t);
    int32_t (__stdcall *Stop)(IDirectSoundCaptureBuffer8 *);
};

struct IDirectSoundCaptureBuffer8 {
    VoiceCaptureBufferVtable *vftable;
};

struct VoiceCaptureDevice {
    uint8_t pad00[0x28];
    IDirectSoundCaptureBuffer8 *capture_buffer8;
    uint32_t read_cursor_offset;
    uint32_t last_capture_cursor;

    int32_t StartCaptureUnchecked();
    void StopCapture();
};
DSF_LAYOUT_ASSERT(offsetof(PeerWatchdogEntry, is_probing) == 0x34, PeerWatchdogEntry_is_probing);
DSF_LAYOUT_ASSERT(offsetof(PeerWatchdogEntry, pending_removal) == 0x35, PeerWatchdogEntry_pending_removal);
DSF_LAYOUT_ASSERT(offsetof(PeerConnectionWatchdog, active_list_sentinel) == 0x194, PeerConnectionWatchdog_active_list_sentinel);
DSF_LAYOUT_ASSERT(offsetof(SocialMediaUI, selected_network) == 0xDC, SocialMediaUI_network);
DSF_LAYOUT_ASSERT(offsetof(SocialMediaUI, completion_callback) == 0xE4, SocialMediaUI_callback);
DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureBufferVtable, GetCurrentPosition) == 0x10, VoiceCaptureBufferVtable_GetCurrentPosition);
DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureBufferVtable, Start) == 0x24, VoiceCaptureBufferVtable_Start);
DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureDevice, capture_buffer8) == 0x28, VoiceCaptureDevice_buffer);
DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureDevice, read_cursor_offset) == 0x2C, VoiceCaptureDevice_readCursor);
DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureDevice, last_capture_cursor) == 0x30, VoiceCaptureDevice_lastCursor);

DSF_LAYOUT_ASSERT(offsetof(PeerWatchdogEntry, next) == 0x4, PeerWatchdogEntry_next);
DSF_LAYOUT_ASSERT(offsetof(SocialMediaUI, prompt_context) == 0xE0, SocialMediaUI_prompt_context);
DSF_LAYOUT_ASSERT(offsetof(IDirectSoundCaptureBuffer8, vftable) == 0x0, IDirectSoundCaptureBuffer8_vftable);

DSF_LAYOUT_ASSERT(offsetof(VoiceCaptureBufferVtable, Stop) == 0x28, VoiceCaptureBufferVtable_Stop);

struct NetMsg_SNVOwnershipChange {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t snvId;
    uint8_t field0C;

    uint32_t Deserialize(const uint8_t *src);
};

struct NetMsg_BytePayload {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint8_t value;

    uint32_t Deserialize(const uint8_t *src);
};

struct NetSync {
    void *vftable;
    uint8_t opcode;
    uint8_t pad05[3];
    uint32_t first;
    uint32_t second;

    uint32_t UnpackByteAndTwoDwords(const uint8_t *src);
};

DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVOwnershipChange, opcode) == 0x4, NetMsg_SNVOwnershipChange_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVOwnershipChange, snvId) == 0x8, NetMsg_SNVOwnershipChange_snvId);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SNVOwnershipChange, field0C) == 0xC, NetMsg_SNVOwnershipChange_field0C);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_BytePayload, opcode) == 0x4, NetMsg_BytePayload_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_BytePayload, value) == 0x8, NetMsg_BytePayload_value);
DSF_LAYOUT_ASSERT(offsetof(NetSync, opcode) == 0x4, NetSync_opcode);
DSF_LAYOUT_ASSERT(offsetof(NetSync, first) == 0x8, NetSync_first);
DSF_LAYOUT_ASSERT(offsetof(NetSync, second) == 0xC, NetSync_second);

struct NetMsg_SingleByte {
    void    *vftable;
    uint8_t  opcode;

    uint32_t Deserialize(const uint8_t *src);
};
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SingleByte, vftable) == 0x00, NetMsg_SingleByte_vftable);
DSF_LAYOUT_ASSERT(offsetof(NetMsg_SingleByte, opcode) == 0x04, NetMsg_SingleByte_opcode);

struct VoiceIpv4Address {
    uint32_t m_addr;
    __forceinline VoiceIpv4Address(uint32_t addr) : m_addr(addr) {}
};

struct VoiceSockAddr {
    uint16_t m_sinFamily;
    uint16_t m_sinPort;
    uint32_t m_sinAddr;

    VoiceIpv4Address GetIpv4Address() const;
};
DSF_LAYOUT_ASSERT(offsetof(VoiceSockAddr, m_sinAddr) == 0x04, VoiceSockAddr_sinAddr);

#endif
