#ifndef DSF_NETWORK_PLAYER_DIRECTORY_H
#define DSF_NETWORK_PLAYER_DIRECTORY_H

#include "common/dsf_base.h"

struct NetworkControllerSlot {
    uint32_t field_00;                          // +0x00
    uint32_t principal_or_peer_id;              // +0x04
    uint32_t group_or_session_key;              // +0x08
    uint32_t station_id;                        // +0x0C
    uint32_t field_10;                          // +0x10
    bool8_t flag_14;                            // +0x14
    bool8_t has_field_00;                       // +0x15
    uint8_t opaque_16[0x2];                     // +0x16
};

DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, field_00) == 0x00, NetworkControllerSlot_field_00);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, principal_or_peer_id) == 0x04, NetworkControllerSlot_principal_or_peer_id);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, group_or_session_key) == 0x08, NetworkControllerSlot_group_or_session_key);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, station_id) == 0x0C, NetworkControllerSlot_station_id);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, field_10) == 0x10, NetworkControllerSlot_field_10);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, flag_14) == 0x14, NetworkControllerSlot_flag_14);
DSF_LAYOUT_ASSERT(offsetof(NetworkControllerSlot, has_field_00) == 0x15, NetworkControllerSlot_has_field_00);
DSF_LAYOUT_ASSERT(sizeof(NetworkControllerSlot) == 0x18, NetworkControllerSlot_size);

// Engine +0x738 stores the player directory. The replication controller is at +0x588.
struct NetworkPlayerDirectory {
    uint8_t opaque_00[6];                       // +0x00
    bool8_t player_active[8];                   // +0x06
    uint8_t opaque_0E[0xA];                     // +0x0E
    NetworkControllerSlot players[8];           // +0x18
    void *replay_mp_client;                     // +0xD8

    uint32_t GetPlayerField00(uint8_t id) const;
    void SetPlayerField00(uint8_t id, uint32_t value);
    bool8_t HasPlayerField00(uint8_t id) const;
    uint32_t GetPlayerPrincipalOrPeerId(uint8_t id) const;
    void SetPlayerPrincipalOrPeerId(uint8_t id, uint32_t value);
    uint32_t GetPlayerGroupOrSessionKey(uint8_t id) const;
    void SetPlayerGroupOrSessionKey(uint8_t id, uint32_t value);
    uint32_t GetPlayerStationId(uint8_t id) const;
    void SetPlayerStationId(uint8_t id, uint32_t value);
    bool8_t GetPlayerFlag14(uint8_t id) const;
    void SetPlayerFlag14(uint8_t id, bool8_t value);
    uint32_t GetPlayerField10(uint8_t id) const;
    void SetPlayerField10(uint8_t id, uint32_t value);
    uint8_t FindPlayerByStationId(uint32_t value) const;
    uint8_t FindPlayerByPrincipalOrPeerId(uint32_t value) const;
    void ReplacePlayerGroupOrSessionKey(const uint32_t *oldKey, const uint32_t *newKey);
};

DSF_LAYOUT_ASSERT(offsetof(NetworkPlayerDirectory, player_active) == 0x06, NetworkPlayerDirectory_player_active);
DSF_LAYOUT_ASSERT(offsetof(NetworkPlayerDirectory, players) == 0x18, NetworkPlayerDirectory_players);
DSF_LAYOUT_ASSERT(offsetof(NetworkPlayerDirectory, replay_mp_client) == 0xD8, NetworkPlayerDirectory_replay_mp_client);
DSF_LAYOUT_ASSERT(sizeof(NetworkPlayerDirectory) == 0xDC, NetworkPlayerDirectory_size);

#endif
