#ifndef DSF_NETWORK_PARTY_BUS_MANAGER_H
#define DSF_NETWORK_PARTY_BUS_MANAGER_H

#include "common/LaggedFibRng.h"
#include <stddef.h>

// Partial view. The constructor at 0x008322A0 writes beyond the HUD flag.
class PartyBusManager {
public:
    uint8_t      m_pad_000[0x7A0];
    LaggedFibRng m_rng;                 // +0x7A0
    uint8_t      m_pad_7E8[0xBDC];
    int32_t      m_selectedTutorialIdx; // +0x13C4, -1 if no tutorial is selected
    uint32_t     m_selectedPlaylistIdx; // +0x13C8
    uint8_t      m_pad_13CC[0x8];
    int32_t      m_partyPrivacyType;    // +0x13D4
    uint8_t      m_unknown_13D8[0x15C6 - 0x13D8];
    bool8_t      m_field15C6;           // +0x15C6

    uint32_t GetUnlockedPlaylistCount();
    void SelectRandomUnlockedPlaylist();
    void OnDisconnectQuit();
    void BeginConnection(bool param);
    void EndConnection(bool param);
    void EnableOverlay();
    void DisableOverlay();
    void OnConfigLoaded();
};

#define PARTY_BUS_STATIC_ASSERT(cond, name) typedef char assert_##name[(cond) ? 1 : -1]
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_rng) == 0x7A0, party_rng);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_selectedTutorialIdx) == 0x13C4, party_tutorial);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_selectedPlaylistIdx) == 0x13C8, party_playlist);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_partyPrivacyType) == 0x13D4, party_privacy);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_unknown_13D8) == 0x13D8, party_after_privacy);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_field15C6) == 0x15C6, party_hud_flag);
PARTY_BUS_STATIC_ASSERT(sizeof(PartyBusManager) == 0x15C8, party_view_size);
PARTY_BUS_STATIC_ASSERT(sizeof(((PartyBusManager *)0)->m_field15C6) == 1, party_hud_width);
#undef PARTY_BUS_STATIC_ASSERT

#endif
