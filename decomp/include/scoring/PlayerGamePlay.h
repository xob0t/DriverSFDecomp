#ifndef DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H
#define DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H

#include "dsf_decomp.h"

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
class ZapLevel {
public:
    static const ZapLevel Zero;
    static const ZapLevel One;
    static const ZapLevel Two;
    static const ZapLevel Three;
    static const ZapLevel Four;
    static const ZapLevel Five;
    static const ZapLevel Six;
    static const ZapLevel Seven;
    static const ZapLevel Eight;

    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if ((rhs.m_value >= 0 && rhs.m_value <= Five.m_value) ||
                rhs.m_value == Six.m_value ||
                rhs.m_value == Seven.m_value ||
                rhs.m_value == Eight.m_value) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }
};

// ---------------------------------------------------------------------------
// External Engine Services
// ---------------------------------------------------------------------------
struct SimClock120Hz {
    uint32_t m_frameTickAccumulatorReset; // +0x00
    float    m_interpAlpha;               // +0x04
    int32_t  m_tickCount120Hz;            // +0x08
};

class ActiveVehicles {
public:
    void OnPlayerLeft(uint8_t playerId);
};

class OnlineIconSpooler {
public:
    void OnPlayerLeft(uint8_t playerId);
    void SetPlayerIcon(uint8_t playerId, int32_t iconId);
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

class NetworkController {
public:
    void DBGSendMSG(NetMsgBase *msg, int32_t flags, uint8_t targetPlayerId);
};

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

class PlayerVehicleRegistry {
public:
    void ClearVehicle(uint8_t playerId);
};

template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
    T *operator->() { return ptr; }
};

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

extern char g_EmptyString[];
extern void __cdecl CallLuaFunction(const char *funcName, const char *arg);

// ---------------------------------------------------------------------------
// NetBitStream (0x94 bytes)
// ---------------------------------------------------------------------------
class NetBitStream {
public:
    uint32_t  m_writeBitOffset; // +0x00
    uint32_t  m_readBitOffset;  // +0x04
    uint32_t  m_timestampMs;    // +0x08
    uint32_t  m_bitCount;       // +0x0C
    uint32_t *m_cursorPtr;      // +0x10
    uint8_t   m_data[128];      // +0x14..+0x93

    NetBitStream();
    void     LoadBuffer(const void *buf, uint32_t bitCount, uint32_t timestampMs);
    uint16_t ReadUInt16();
    int32_t  ReadInt32();
    uint32_t ReadUInt32();
    void     WriteUInt16(uint16_t val);
    uint32_t CopyToBuffer(void *outBuf);
};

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

typedef char assert_NetBitStream_size[sizeof(NetBitStream) == 0x94 ? 1 : -1];
typedef char assert_OnlinePlayerManagerBase_size[sizeof(OnlinePlayerManagerBase) == 0x18 ? 1 : -1];
typedef char assert_PlayerCoreStats_size[sizeof(PlayerCoreStats) == 0x80 ? 1 : -1];
typedef char assert_OnlinePlayerSlot_size[sizeof(OnlinePlayerSlot) == 0x78 ? 1 : -1];
typedef char assert_PlayerGamePlay_size[sizeof(PlayerGamePlay) == 0x57C ? 1 : -1];

#endif // DSF_SPIKE_TU19_PLAYER_GAMEPLAY_H
