#ifndef DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H
#define DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H

#include "common/dsf_base.h"
#include "network/NetBitStream.h"

inline void *__cdecl operator new(unsigned int, void *where) {
    return where;
}

extern "C" int __cdecl strcpy_s(char *dst, unsigned int sizeInBytes, const char *src);
extern "C" void *__cdecl memset(void *dst, int val, unsigned int count);
extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned int count);
#pragma intrinsic(memcpy)

// ---------------------------------------------------------------------------
// Intrusive FixedPoolList (next at +0x00, prev at +0x04, value at +0x08)
// ---------------------------------------------------------------------------
template <typename T>
struct PoolListNode {
    PoolListNode<T> *next;  // +0x00
    PoolListNode<T> *prev;  // +0x04
    T                value; // +0x08
};

template <typename T>
struct PoolListSentinel {
    PoolListNode<T> *next; // +0x00
    PoolListNode<T> *prev; // +0x04
};

template <typename T>
struct PoolListIter {
    PoolListNode<T> *node;

    PoolListIter() {}
    PoolListIter(PoolListNode<T> *n) : node(n) {}

    PoolListIter<T> CopyNodePtr() const;
    PoolListIter<T> &Next();
    PoolListIter<T> &Prev();
};

template <typename T>
bool __cdecl PoolListIter_NotEqual(PoolListIter<T> a, PoolListIter<T> b);

template <typename T>
bool __cdecl PoolListIter_Equal(PoolListIter<T> a, PoolListIter<T> b);

template <typename T, int Capacity>
struct FixedPoolListTU19 {
    PoolListNode<T>     *pool_free_head; // +0x00
    uint32_t             free_count;     // +0x04
    uint32_t             active_count;   // +0x08
    PoolListNode<T>      nodes[Capacity];// +0x0C
    PoolListSentinel<T>  sentinel;       // +0x0C + Capacity * 12

    PoolListIter<T> RBegin() const;
    PoolListIter<T> End();
    void Clear();
    void PushBack(const T &val);
};

// ---------------------------------------------------------------------------
// ZapLevel (from ZapState.h)
// ---------------------------------------------------------------------------
#include "zap/ZapLevelConstants.h"

struct ZapLevel {
    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if ((rhs.m_value >= 0 && rhs.m_value <= g_ZapLevel_Five) ||
                rhs.m_value == g_ZapLevel_Six ||
                rhs.m_value == g_ZapLevel_Seven ||
                rhs.m_value == g_ZapLevel_Eight) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }
};

// ---------------------------------------------------------------------------
// External Engine Services
// ---------------------------------------------------------------------------
#include "common/SimClock120Hz.h"

struct ActiveVehiclePlayerEntry {
    int32_t slot0_model_id;
    uint8_t slot0_colour;
    uint8_t pad05[3];
    int32_t slot1_model_id;
    uint8_t slot1_colour;
    uint8_t pad0D[3];
    bool8_t local_spool_pending;
    bool8_t remote_loaded_ack;
    uint8_t pad12[2];
};

DSF_LAYOUT_ASSERT(sizeof(ActiveVehiclePlayerEntry) == 0x14, active_vehicle_entry_size);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, slot0_model_id) == 0, active_vehicle_model0);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, slot0_colour) == 4, active_vehicle_colour0);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, slot1_model_id) == 8, active_vehicle_model1);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, slot1_colour) == 0xC, active_vehicle_colour1);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, local_spool_pending) == 0x10, active_vehicle_pending);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehiclePlayerEntry, remote_loaded_ack) == 0x11, active_vehicle_loaded);

class ActiveVehicles {
public:
    ActiveVehiclePlayerEntry players[8];
    int32_t active_slot_index;
    bool8_t local_all_spooled;
    bool8_t all_peers_loaded;
    bool8_t system_disabled;
    uint8_t padA7;
    int32_t unlocked_slots;

    void OnRemoteLoadedStatus(uint8_t playerId, bool8_t loaded);
    void ResetPlayerSlots();
    void OnPlayerLeft(uint8_t playerId);
};

DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, players) == 0, active_vehicles_players);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, active_slot_index) == 0xA0, active_vehicles_slot);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, local_all_spooled) == 0xA4, active_vehicles_spooled);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, all_peers_loaded) == 0xA5, active_vehicles_peers);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, system_disabled) == 0xA6, active_vehicles_disabled);
DSF_LAYOUT_ASSERT(offsetof(ActiveVehicles, unlocked_slots) == 0xA8, active_vehicles_unlocked);
DSF_LAYOUT_ASSERT(sizeof(ActiveVehicles) == 0xAC, active_vehicles_size);

struct TextureSlotRef;

class OnlineIconSpooler {
public:
    void OnPlayerLeft(uint8_t playerId);
    void SetPlayerIcon(uint8_t playerId, int32_t iconId);
    uint32_t FindIconIdForPlayer(uint8_t playerIdx);
    void BindIconToTextureSlot(TextureSlotRef slot, uint32_t iconId);
};

class NetMsgBase {
public:
    virtual ~NetMsgBase() {}
    uint8_t m_msgType; // +0x04
};

class NetMsg_CoreStatsSnapshot : public NetMsgBase {
public:
    int32_t m_totalXP;      // +0x08
    int32_t m_icon;         // +0x0C
    int32_t m_zapSpawnCars; // +0x10

    virtual void DummyVMethod();
};

class NetObjectMgrBase;
class NetReplicatedObject;
template <typename T> struct ObjPtrHandle;

#include "network/NetzNetworkController.h"

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x38];
    int32_t m_sessionState; // +0x38

    inline int32_t GetSessionState() const {
        return m_sessionState;
    }
};

class StatisticsManager {
public:
    void ReadStat(int32_t statId);
    void DispatchRead(int32_t a, int32_t b, int32_t c);
    void WriteIntStat(int32_t statId, int32_t value, int32_t flag);
};

class GameVehicle;

class PlayerVehicleRegistry {
public:
    GameVehicle *vehicles[8];
    void *replay_multiplayer_client;

    bool IsAnyPlayerVehicle(const GameVehicle *vehicle) const;
    void ClearVehicle(uint8_t playerId);
    dsf::ObjectHandle<GameVehicle> GetVehicle(uint8_t playerId) const;
};

DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleRegistry, vehicles) == 0x0, PlayerVehicleRegistry_vehicles);
DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleRegistry, replay_multiplayer_client) == 0x20, PlayerVehicleRegistry_replay_multiplayer_client);

#include "common/ServiceProxy.h"

struct ScoringEngineDirectory {
    uint8_t                          m_pad_000[0x7C];
    SimClock120Hz                   *m_simClock120Hz;          // +0x7C
    uint8_t                          m_pad_080[0xD0];
    ActiveVehicles * volatile        m_activeVehiclesManager;  // +0x150
    uint8_t                          m_pad_154[0x23C];
    OnlineIconSpooler               *m_onlineIconSpooler;      // +0x390
    uint8_t                          m_pad_394[0x1F4];
    NetworkController * volatile     m_netzNetworkController;  // +0x588
    uint8_t                          m_pad_58C[0xA4];
    OnlineSessionBaseManager        *m_onlineSessionBaseMgr;   // +0x630
    uint8_t                          m_pad_634[0x04];
    StatisticsManager * volatile     m_statisticsManager;      // +0x638
    uint8_t                          m_pad_63C[0x24];
    PlayerVehicleRegistry * volatile m_playerVehicleRegistry;  // +0x660
};

extern ScoringEngineDirectory *g_Engine;
extern ScoringEngineDirectory *__cdecl Engine_GetSingleton();

static __forceinline ScoringEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

static inline ServiceProxy<StatisticsManager> GetStatisticsManagerProxy() {
    return ServiceProxy<StatisticsManager>(GetEngine()->m_statisticsManager);
}

static inline ServiceProxy<NetworkController> GetNetworkControllerProxy() {
    return ServiceProxy<NetworkController>(GetEngine()->m_netzNetworkController);
}

static inline ServiceProxy<OnlineIconSpooler> GetOnlineIconSpoolerProxy() {
    ScoringEngineDirectory *eng = GetEngine();
    return ServiceProxy<OnlineIconSpooler>(*reinterpret_cast<OnlineIconSpooler * volatile *>(&eng->m_onlineIconSpooler));
}

static inline ServiceProxy<ActiveVehicles> GetActiveVehiclesProxy(ScoringEngineDirectory *eng) {
    return ServiceProxy<ActiveVehicles>(eng->m_activeVehiclesManager);
}

static inline OnlineSessionBaseManager *GetOnlineSessionBaseMgr(ScoringEngineDirectory *eng) {
    return *reinterpret_cast<OnlineSessionBaseManager * volatile *>(&eng->m_onlineSessionBaseMgr);
}

static __forceinline Vec4f MakeVec4fXZ(const Vec4f &pos) {
    Vec4f result;
    memcpy(&result.x, &pos.x, sizeof(result.x));
    memset(&result.y, 0, sizeof(result.y));
    memcpy(&result.z, &pos.z, sizeof(result.z));
    memcpy(&result.w, &pos.w, sizeof(result.w));
    return result;
}

extern void __cdecl CallLuaFunction(const char *funcName, const char *arg);

extern void __cdecl ScriptedBufferContainer_CopySerializedRecords(NetBitStream *src, NetBitStream *dst);

// ---------------------------------------------------------------------------
// OnlinePlayerManagerBase (0x18 bytes)
// ---------------------------------------------------------------------------
class OnlinePlayerManagerBase {
public:
    uint8_t m_localPlayerIds[2]; // +0x04
    bool8_t m_playerActive[8];   // +0x06
    uint8_t m_pad_0E[2];         // +0x0E
    int32_t m_activePlayerCount; // +0x10
    int32_t m_localPlayerCount;  // +0x14

    OnlinePlayerManagerBase();
    // The join/leave wrappers at 0x004EBFA0 and 0x004EBFE0 dispatch at +0x00 and +0x04.
    virtual void OnPlayerJoined(uint8_t playerId, uint32_t stationId); // +0x00
    virtual void OnPlayerLeft(uint8_t playerId);                       // +0x04
    virtual void Update();                                             // +0x08
};

// ---------------------------------------------------------------------------
// PlayerCoreStats (0x80 bytes)
// ---------------------------------------------------------------------------
class PlayerCoreStats : public OnlinePlayerManagerBase {
public:
    int32_t m_playerIcons[8];        // +0x18
    int32_t m_playerZapSpawnCars[8]; // +0x38
    int32_t m_playerTotalXP[8];      // +0x58
    int32_t m_localStat4;            // +0x78
    bool8_t m_localStatsReceived;    // +0x7C
    uint8_t m_pad_7D[3];             // +0x7D

    PlayerCoreStats();
    virtual void OnPlayerJoined(uint8_t playerId, uint32_t stationId);
    virtual void OnPlayerLeft(uint8_t playerId);
    virtual void Update();

    void    ResetPlayerSlot(uint8_t playerId);
    void    SetStatByType(uint8_t playerId, int32_t statType, int32_t value);
    int32_t GetPlayerIcon(uint8_t playerId) const;
    int32_t GetPlayerZapSpawnCars(uint8_t playerId) const;
    int32_t GetPlayerTotalXP(uint8_t playerId) const;
    void    RequestLocalStats();
    void    SendLocalStatsToPlayer(uint8_t targetPlayerId);
    void    UpdateLocalIcon(int32_t iconId);
    void    UpdateLocalZapSpawnCars(int32_t cars);
};

// ---------------------------------------------------------------------------
// PackedPosAndZapLevel (7 bytes)
// ---------------------------------------------------------------------------
struct PackedPosAndZapLevel {
    uint32_t m_word0;    // +0x00
    uint8_t  m_bytes4[3];// +0x04..+0x06

    void Pack(const Vec4f *pos, int32_t param2, uint32_t zapLevel);
};

// ---------------------------------------------------------------------------
// OnlinePlayerSlot (0x78 bytes)
// ---------------------------------------------------------------------------
struct OnlinePlayerSlot {
    int32_t  m_vehicleSyncState;       // +0x00
    ZapLevel m_zapLevel;               // +0x04
    ZapLevel m_prevZapLevel;           // +0x08
    uint32_t m_targetState;            // +0x0C
    int32_t  m_targetSnvId;            // +0x10
    int32_t  m_currentSnvId;           // +0x14
    uint32_t m_vehicleAttachParam;     // +0x18
    uint32_t m_lastZapTransitionSimMs; // +0x1C
    int32_t  m_teamId;                 // +0x20
    Vec4f    m_worldPos;               // +0x24
    Vec4f    m_prevWorldPos;           // +0x34
    Vec4f    m_secondaryPos;           // +0x44
    char     m_playerName[32];         // +0x54
    bool8_t  m_isGhostOrDetached;      // +0x74
    bool8_t  m_requestingTeamSwitch;   // +0x75
    bool8_t  m_gameplayReadyFlag;      // +0x76
    bool8_t  m_handshakeAckFlag;       // +0x77

    OnlinePlayerSlot();
};

// ---------------------------------------------------------------------------
// PlayerGamePlay (0x57C bytes)
// ---------------------------------------------------------------------------
class PlayerGamePlay : public OnlinePlayerManagerBase {
public:
    OnlinePlayerSlot m_players[8];                 // +0x18..+0x3D7
    int32_t          m_prevLocalSnvId;             // +0x3D8
    uint32_t         m_prevLocalAttachParam;       // +0x3DC
    int32_t          m_pendingZapOutLockAction;    // +0x3E0
    bool8_t          m_ownershipTransferRetryFlag; // +0x3E4
    bool8_t          m_pendingZapTakeoverFlag;     // +0x3E5
    bool8_t          m_pendingZapReclaimSameOwner; // +0x3E6
    bool8_t          m_pendingZapIsPassenger;      // +0x3E7
    bool8_t          m_zapTransferInProgress;      // +0x3E8
    uint8_t          m_pendingZapPrevOwnerId;      // +0x3E9
    uint8_t          m_pad_3EA[2];                 // +0x3EA
    int32_t          m_lastSeq3c[8];               // +0x3EC
    uint32_t         m_outgoingSeq3c;              // +0x40C
    int32_t          m_lastSeq3d[8];               // +0x410
    uint32_t         m_outgoingSeq3d;              // +0x430
    int32_t          m_posBroadcastCountdown;      // +0x434
    float            m_cachedPos3dTime[8];         // +0x438
    Vec4f            m_cachedPos3d[8];             // +0x458
    float            m_cachedPos2dTime[8];         // +0x4D8
    Vec4f            m_cachedPos2d[8];             // +0x4F8
    bool8_t          m_remotePlayerLeftDirty;      // +0x578
    uint8_t          m_pad_579[3];                 // +0x579

    PlayerGamePlay();
    virtual void OnPlayerJoined(uint8_t playerId, uint32_t stationId);
    virtual void OnPlayerLeft(uint8_t playerId);
    virtual void Update();

    void     ResetPlayerSlot(uint8_t playerId);
    Vec4f    GetPlayerPosition3D(uint8_t playerId);

    bool8_t  IsPlayerGhostOrDetached(uint8_t playerId) const;
    int32_t  GetPlayerSNV(uint8_t playerId) const;
    ZapLevel GetPlayerZapLevel(uint8_t playerId) const;
    int32_t  GetPlayerVehicleSyncState(uint8_t playerId) const;
    char    *GetPlayerName(uint8_t playerId);
    int32_t  GetPlayerTeam(uint8_t playerId) const;
    bool8_t  IsPlayerRequestingTeamSwitch(uint8_t playerId) const;
    uint8_t  FindActiveDriverBySNV(int32_t snvId) const;
    void     SetPlayerTeam(uint8_t playerId, int32_t teamId);
    void     SetPlayerRequestingTeamSwitch(uint8_t playerId, bool8_t requesting);
    void     SetLocalPlayerTeam(int32_t teamId);
    void     SetLocalPlayerName(const char *name, int32_t localIndex);
    void     SetPlayerName(uint8_t playerId, const char *name);
    void     SetPlayerSecondaryPos(uint8_t playerId, Vec4f pos);
    void     SetLocalZapOutLockState(int32_t state);
    void     RetimestampSNVBuffer(const void *srcBuf, uint32_t srcBitCount, uint32_t timestampMs, NetBitStream *dstStream);
    bool     IsSNVOccupiedByActivePlayer(int32_t snvId) const;
    void     UpdatePlayerWorldPos(uint8_t playerId, Vec4f pos);
    void     SetPlayerTeam_00782940(uint8_t playerId, int32_t teamId);
    void     SetPlayerZapLevel(uint8_t playerId, ZapLevel level);
    Vec4f    GetPlayerPositionXZ(uint8_t playerId);
};

typedef char assert_OnlinePlayerManagerBase_size[sizeof(OnlinePlayerManagerBase) == 0x18 ? 1 : -1];
typedef char assert_PlayerCoreStats_size[sizeof(PlayerCoreStats) == 0x80 ? 1 : -1];
typedef char assert_OnlinePlayerSlot_size[sizeof(OnlinePlayerSlot) == 0x78 ? 1 : -1];
typedef char assert_PlayerGamePlay_size[sizeof(PlayerGamePlay) == 0x57C ? 1 : -1];

#include <stddef.h>
#define DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(cond, name) typedef char dsf_player_gameplay_sa_##name[(cond) ? 1 : -1]
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(sizeof(OnlinePlayerManagerBase) == 0x18, OnlinePlayerManagerBase_size);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(sizeof(OnlinePlayerSlot) == 0x78, OnlinePlayerSlot_size);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(OnlinePlayerSlot, m_vehicleSyncState) == 0, OnlinePlayerSlot_m_vehicleSyncState);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(OnlinePlayerSlot, m_handshakeAckFlag) == 0x77, OnlinePlayerSlot_m_handshakeAckFlag);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(sizeof(NetMsg_CoreStatsSnapshot) == 0x14, NetMsg_CoreStatsSnapshot_size);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_sessionState) == 0x38, OnlineSessionBaseManager_m_sessionState);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_simClock120Hz) == 0x7C, ScoringEngineDirectory_m_simClock120Hz);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_activeVehiclesManager) == 0x150, ScoringEngineDirectory_m_activeVehiclesManager);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_onlineIconSpooler) == 0x390, ScoringEngineDirectory_m_onlineIconSpooler);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_netzNetworkController) == 0x588, ScoringEngineDirectory_m_netzNetworkController);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_onlineSessionBaseMgr) == 0x630, ScoringEngineDirectory_m_onlineSessionBaseMgr);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_statisticsManager) == 0x638, ScoringEngineDirectory_m_statisticsManager);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(offsetof(ScoringEngineDirectory, m_playerVehicleRegistry) == 0x660, ScoringEngineDirectory_m_playerVehicleRegistry);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(sizeof(PlayerCoreStats) == 0x80, PlayerCoreStats_size);
DSF_PLAYER_GAMEPLAY_STATIC_ASSERT(sizeof(PlayerGamePlay) == 0x57C, PlayerGamePlay_size);
#undef DSF_PLAYER_GAMEPLAY_STATIC_ASSERT

#endif // DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H
