#ifndef DSF_NETWORK_PARTY_BUS_MANAGER_H
#define DSF_NETWORK_PARTY_BUS_MANAGER_H

#include "common/LaggedFibRng.h"
#include "cutscene/CutscenePtrHandle.h"
#include <stddef.h>

struct LanSessionEntry {
    char     m_sessionName[32]; // +0x00..+0x1F
    uint32_t m_field20From9c;   // +0x20
    uint32_t m_field24From84;   // +0x24
    uint32_t m_field28From88;   // +0x28
    uint32_t m_sessionId;       // +0x2C
    bool8_t  m_isValid;         // +0x30
    uint8_t  m_pad_31[3];       // +0x31..+0x33
};

struct LanSessionNode {
    LanSessionNode *prev;  // +0x00
    LanSessionNode *next;  // +0x04
    LanSessionEntry value; // +0x08..+0x3B
};

struct LanSessionSentinel {
    LanSessionNode *prev; // +0x00
    LanSessionNode *next; // +0x04
};

struct FixedPoolList32_LanSession {
    LanSessionNode    *m_poolFreeHead; // +0x000
    uint32_t           m_freeCount;    // +0x004
    uint32_t           m_activeCount;  // +0x008
    LanSessionNode     m_nodes[32];    // +0x00C..+0x78B
    LanSessionSentinel m_sentinel;     // +0x78C..+0x793

    void PushBack(const LanSessionEntry *entry);
};

struct PartyBusPlaylistEntry {
    uint8_t m_pad_00[0x14];        // +0x00..+0x13
    int32_t m_maxPlayers;          // +0x14
    int32_t m_minPlayers;          // +0x18
    int32_t m_idealPlayers;        // +0x1C
    int32_t m_missionCount;        // +0x20
    bool8_t m_missionEnabled[20];  // +0x24..+0x37
};

typedef PtrHandle<LanSessionEntry> LanSessionEntryPtr;

// Partial view. The constructor at 0x008322A0 writes beyond the HUD flag.
class PartyBusManager {
public:
    void                     **m_vftable;                   // +0x0000
    FixedPoolList32_LanSession m_lanSessionsPool;           // +0x0004..+0x0797
    bool8_t                    m_optFaceOffEnabled;         // +0x0798
    bool8_t                    m_optAllowVoiceChat;         // +0x0799
    bool8_t                    m_optBalancedAbilities;      // +0x079A
    bool8_t                    m_optAllowSwap;              // +0x079B
    bool8_t                    m_optAllowSpawn;             // +0x079C
    bool8_t                    m_optAllowImpulse;           // +0x079D
    uint8_t                    m_pad_79E[2];                // +0x079E..+0x079F
    LaggedFibRng               m_rng;                       // +0x07A0..+0x07E7
    uint8_t                    m_pad_7E8[4];                // +0x07E8..+0x07EB
    uint32_t                   m_menuSelectionState;        // +0x07EC
    uint8_t                    m_pad_7F0[0x280];            // +0x07F0..+0x0A6F
    int32_t                    m_missionsOrder[20];         // +0x0A70
    int32_t                    m_missionOrderInverse[20];   // +0x0AC0
    uint8_t                    m_pad_B10[0xA0];
    char                       m_coopMissionNames[64][32];  // +0x0BB0..+0x13AF
    int32_t                    m_mpModeCount;               // +0x13B0
    int32_t                    m_coopMissionCount;          // +0x13B4
    int32_t                    m_matchModeType;             // +0x13B8
    int32_t                    m_selectedCoopMissionIdx;    // +0x13BC
    int32_t                    m_selectedModeId;            // +0x13C0
    int32_t                    m_selectedTutorialIdx;       // +0x13C4, -1 if no tutorial is selected
    uint32_t                   m_selectedPlaylistIdx;       // +0x13C8
    uint32_t                   m_maxPlayers;                // +0x13CC
    uint8_t                    m_pad_13D0[4];               // +0x13D0..+0x13D3
    int32_t                    m_partyPrivacyType;          // +0x13D4
    uint8_t                    m_pad_13D8[4];               // +0x13D8..+0x13DB
    PartyBusPlaylistEntry      m_playlists[8];              // +0x13DC..+0x159B
    int32_t                    m_playlistCount;             // +0x159C
    bool8_t                    m_customPlaylistMissions[20];// +0x15A0..+0x15B3
    bool8_t                    m_isFindingLanSessions;      // +0x15B4
    bool8_t                    m_flag15B5;                  // +0x15B5
    bool8_t                    m_isInPartyBus;              // +0x15B6
    bool8_t                    m_flag15B7;                  // +0x15B7
    bool8_t                    m_isInLobbyMenu;             // +0x15B8
    bool8_t                    m_flag15B9;                  // +0x15B9
    bool8_t                    m_playerListRefreshFlag;     // +0x15BA
    bool8_t                    m_flag15BB;                  // +0x15BB
    bool8_t                    m_isConnectingParam;         // +0x15BC
    bool8_t                    m_isConnectingScreenActive;  // +0x15BD
    bool8_t                    m_sessionOverlayActive;      // +0x15BE
    uint8_t                    m_pad_15BF[7];               // +0x15BF..+0x15C5
    bool8_t                    m_field15C6;                 // +0x15C6
    uint8_t                    m_pad_15C7;                  // +0x15C7

    const char *GetPartyBusString(const char *key);
    int GetSelectedCoopDifficulty();
    void SetSelectedCoopDifficulty(int difficulty);
    void SetSelectedLocation(int location);
    int GetSelectedDuration();
    void SetSelectedDuration(int duration);
    void GetSplitScreenMissionResults(int mission, int *a, int *b, int *c);
    bool8_t GetOptFaceOffEnabled() const;
    void LaunchSplitScreenMenu();
    uint32_t GetUnlockedPlaylistCount();
    void SelectRandomUnlockedPlaylist();
    void OnDisconnectQuit();
    void BeginConnection(bool param);
    void EndConnection(bool param);
    void EnableOverlay();
    void DisableOverlay();
    void OnConfigLoaded();

    void SetCustomPlaylistMissions(const uint8_t *missionFlags, uint32_t count);
    int32_t CountCustomPlaylistMissions() const;
    void ApplySyncedPlaylistPacket(const uint32_t *missionFlags20b, uint8_t playlistIdx, uint8_t optionsBitmask);
    void ResetSessionUiFlags();
    void SetPartyBusActive(bool8_t value);
    bool8_t IsPartyBusActive() const;
    void SetInPartyBus(bool8_t value);
    bool8_t IsInPartyBus() const;
    void SetFlag15B7(bool8_t value);
    bool8_t GetFlag15B7() const;
    void SetFlag15B9(bool8_t value);
    void SetPlayerListRefreshFlag(bool8_t value);
    bool8_t GetPlayerListRefreshFlag() const;
    void SetManageProfileAvailability(bool8_t value);
    bool8_t GetManageProfileAvailability() const;
    void SetConnectingParam(bool8_t value);
    bool8_t GetConnectingParam() const;
    const char *GetCoopMissionKey(int32_t coopIdx) const;
    int32_t GetPlaylistMaxPlayers(int32_t playlistIdx) const;
    int32_t GetPlaylistMinPlayers(int32_t playlistIdx) const;
    int32_t GetPlaylistIdealPlayers(int32_t playlistIdx) const;
    void CopyPlaylistMissionMask(int32_t playlistIdx, uint8_t *outMask, uint32_t customCount) const;
    LanSessionEntryPtr GetLANSessionByIndex(int32_t index) const;
    int32_t GetMissionIdByDisplayOrder(int32_t index) const;
    int32_t GetDisplayOrderByMissionId(int32_t id) const;
    void SetMenuSelectionState(uint32_t state, uint32_t unusedArg);
};

void __cdecl PartyBusManager_BroadcastEvent0C();
void __cdecl PartyBusManager_BroadcastEvent04();

#define PARTY_BUS_STATIC_ASSERT(cond, name) typedef char assert_##name[(cond) ? 1 : -1]
PARTY_BUS_STATIC_ASSERT(sizeof(LanSessionEntry) == 0x34, lan_entry_size);
PARTY_BUS_STATIC_ASSERT(offsetof(LanSessionEntry, m_sessionId) == 0x2C, lan_entry_sid);
PARTY_BUS_STATIC_ASSERT(offsetof(LanSessionEntry, m_isValid) == 0x30, lan_entry_valid);
PARTY_BUS_STATIC_ASSERT(sizeof(LanSessionNode) == 0x3C, lan_node_size);
PARTY_BUS_STATIC_ASSERT(offsetof(LanSessionNode, value) == 0x08, lan_node_val);
PARTY_BUS_STATIC_ASSERT(sizeof(LanSessionSentinel) == 8, lan_sent_size);
PARTY_BUS_STATIC_ASSERT(sizeof(FixedPoolList32_LanSession) == 0x794, lan_pool_size);
PARTY_BUS_STATIC_ASSERT(offsetof(FixedPoolList32_LanSession, m_sentinel) == 0x78C, lan_pool_sent);
PARTY_BUS_STATIC_ASSERT(sizeof(PartyBusPlaylistEntry) == 0x38, pb_playlist_size);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusPlaylistEntry, m_maxPlayers) == 0x14, pb_playlist_max);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusPlaylistEntry, m_minPlayers) == 0x18, pb_playlist_min);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusPlaylistEntry, m_idealPlayers) == 0x1C, pb_playlist_ideal);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusPlaylistEntry, m_missionEnabled) == 0x24, pb_playlist_mask);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_lanSessionsPool) == 0x004, party_pool);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_optFaceOffEnabled) == 0x798, party_opts);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_rng) == 0x7A0, party_rng);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_coopMissionNames) == 0xBB0, party_coop);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_coopMissionCount) == 0x13B4, party_coop_cnt);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_selectedTutorialIdx) == 0x13C4, party_tutorial);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_selectedPlaylistIdx) == 0x13C8, party_playlist);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_partyPrivacyType) == 0x13D4, party_privacy);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_playlists) == 0x13DC, party_playlists);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_customPlaylistMissions) == 0x15A0, party_custom);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_flag15B5) == 0x15B5, party_flag15b5);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_field15C6) == 0x15C6, party_hud_flag);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_missionsOrder) == 0xA70, party_order);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_missionOrderInverse) == 0xAC0, party_inverse);
PARTY_BUS_STATIC_ASSERT(sizeof(PartyBusManager) == 0x15C8, party_view_size);
PARTY_BUS_STATIC_ASSERT(sizeof(((PartyBusManager *)0)->m_field15C6) == 1, party_hud_width);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_isInPartyBus) == 0x15B6, party_m_isInPartyBus);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_flag15B7) == 0x15B7, party_m_flag15B7);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_flag15B9) == 0x15B9, party_m_flag15B9);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_playerListRefreshFlag) == 0x15BA, party_m_playerListRefreshFlag);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_flag15BB) == 0x15BB, party_m_flag15BB);
PARTY_BUS_STATIC_ASSERT(offsetof(PartyBusManager, m_isConnectingParam) == 0x15BC, party_m_isConnectingParam);
#undef PARTY_BUS_STATIC_ASSERT

struct SaveDevicePromptConfig {
    const char *m_title;
    const char *m_bodyPrimary;
    const char *m_bodySecondary;
    const char *m_altBtn;
    uint32_t    m_extra;

    SaveDevicePromptConfig(
        const char *title,
        const char *bodyPrimary,
        const char *bodySecondary,
        const char *altBtn,
        uint32_t extra);
};

class CompetitiveImageSpooler {
public:
    uint32_t MapSubCategoryToId_4A(int32_t index);
    uint32_t MapSubCategoryToId_6(int32_t index);
    uint32_t MapSubCategoryToId_4B(int32_t index);
};

struct OnlineVehicleSmallSlot {
    void   *m_primarySlot;
    void   *m_secondarySlot;
    uint8_t m_pad08[0x0C];
};
typedef char assert_ovss_size[sizeof(OnlineVehicleSmallSlot) == 0x14 ? 1 : -1];

class OnlineVehicleSmallImageSpooler {
public:
    OnlineVehicleSmallSlot m_slots[8];

    void ClearSecondarySlot(int32_t slotIndex);
};
typedef char assert_ovsis_slots[offsetof(OnlineVehicleSmallImageSpooler, m_slots) == 0x00 ? 1 : -1];

#include "common/ColorRGBA.h"
bool __cdecl ColorRGBA_NotEqual(const ColorRGBA &lhs, const ColorRGBA &rhs);

#endif
