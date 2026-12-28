#ifndef DSF_SPIKE_ROUTE_ARROWS_TRACKING_H
#define DSF_SPIKE_ROUTE_ARROWS_TRACKING_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "common/LocalPlayerCountService.h"
#include <algorithm>
#include <new>
#include <string.h>

extern "C" {
    __declspec(dllimport) int __stdcall QueryPerformanceCounter(uint64_t *lpPerformanceCount);
}

// ============================================================================
// External C helpers & engine globals
// ============================================================================
extern int32_t __cdecl Str_CopySafe(char *dst, size_t dstSize, const char *src);
extern int32_t __cdecl Game_Snprintf(char *buf, size_t bufSize, const char *fmt, ...);
extern const char * __cdecl debugOptions_versionString();

class GameVehicle;
class RaceInstance;
class RaceManager;
class MinimapMarkerManager;
class OnlineLocale;

struct EngineDirectory {
    uint8_t                         m_pad_000[0x5D4];
    OnlineLocale                   *m_onlineLocale;          // +0x5D4
    uint8_t                         m_pad_5D8[0xD0];
    RaceManager * volatile          m_raceManager;           // +0x6A8
    uint8_t                         m_pad_6AC[0x98];
    uint32_t                        m_localPlayerCount;      // +0x744, service address
    uint8_t                         m_pad_748[0x1C];
    MinimapMarkerManager * volatile m_minimapMarkerManager;  // +0x764
    uint8_t                         m_pad_768[0x100];
};

typedef char assert_player_count_slot[offsetof(EngineDirectory, m_localPlayerCount) == 0x744 ? 1 : -1];

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

// ============================================================================
// External classes used by RouteArrowsManager & GameplayTracking
// ============================================================================
class GameVehicle {
public:
    int32_t GetRaceId() const;
    const Mat44f *GetWorldMatrix();
};

class RaceInstance {
public:
    bool HasRacer(GameVehicle *vehicle) const;
};

struct GameVehicleHandle {
    GameVehicle *m_ptr;
    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : m_ptr(p) {}
};

struct RaceHandle {
    RaceInstance *m_ptr;
    RaceHandle() {}
};

class RaceManager {
public:
    RaceHandle FindRaceById(const int32_t &raceId) const;
};

class MinimapMarkerManager {
public:
    void DeleteWorldMarker(int32_t markerId, bool8_t immediate);
    void SetWorldMarkerVisible(int32_t markerId, bool8_t visible);
};

class OnlineLocale {
public:
    const char *GetCurrentCultureCode();
};

// ============================================================================
// RouteArrowsManager types
// ============================================================================
struct RaceRouteSegment {
    void     *m_roadSegment;       // +0x00
    uint16_t *m_junctionLinkEntry; // +0x04
    void     *m_prevRoadSegment;   // +0x08
    float     m_length;            // +0x0C
    float     m_startDistance;     // +0x10
    int32_t   m_segmentIndex;      // +0x14
    uint32_t  m_flags;             // +0x18
};

struct RouteProjectionHint {
    int32_t m_unk00; // +0x00
    int32_t m_unk04; // +0x04
    int32_t m_unk08; // +0x08
    int32_t m_unk0C; // +0x0C
    int32_t m_unk10; // +0x10

    RouteProjectionHint() {
        m_unk04 = 0;
        m_unk0C = 0;
        m_unk00 = 0;
        m_unk08 = 0;
        m_unk10 = -1;
    }
};

class RaceRoute {
public:
    RaceRouteSegment m_segments[256]; // +0x0000
    int32_t          m_segmentCount;  // +0x1C00
    float            m_totalLength;   // +0x1C04
    bool8_t          m_isLoop;        // +0x1C08
    uint8_t          m_pad_1C09[3];

    RaceRoute();
    ~RaceRoute();
    void Clear();
    bool IsEmpty() const;
    float ProjectPointGlobalOriented(
        const Vec4f *worldPos,
        const Vec4f *forwardDir,
        float *outDistSq,
        RouteProjectionHint *inoutHint);
};

struct RouteArrowEntry {
    uint32_t m_words[9]; // 0x24 bytes
};

struct RouteArrowIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef RouteArrowEntry value_type;
    typedef ptrdiff_t difference_type;
    typedef RouteArrowEntry *pointer;
    typedef RouteArrowEntry &reference;

    RouteArrowEntry *m_ptr;

    RouteArrowEntry &operator*() const { return *m_ptr; }
    RouteArrowEntry &operator[](ptrdiff_t n) const { return m_ptr[n]; }
    RouteArrowIter &operator++() { ++m_ptr; return *this; }
    RouteArrowIter &operator--() { --m_ptr; return *this; }
    RouteArrowIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    RouteArrowIter operator+(ptrdiff_t n) const {
        RouteArrowIter tmp = *this;
        return (tmp += n);
    }
    RouteArrowIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    RouteArrowIter operator-(ptrdiff_t n) const {
        RouteArrowIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const RouteArrowIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }
    bool operator==(const RouteArrowIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const RouteArrowIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const RouteArrowIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

typedef bool (__cdecl *RouteArrowCmpFn)(const RouteArrowEntry &, const RouteArrowEntry &);

extern RouteArrowIter __cdecl RouteArrowArray_CopyBackward(
    RouteArrowIter first, RouteArrowIter last, RouteArrowIter dest,
    std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
extern void __cdecl RouteArrowArray_PushHeap(
    RouteArrowIter first, ptrdiff_t hole, ptrdiff_t top, RouteArrowEntry val, RouteArrowCmpFn pred);
extern void __cdecl RouteArrowArray_AdjustHeap_Ext(
    RouteArrowIter first, ptrdiff_t hole, ptrdiff_t bottom, RouteArrowEntry val, RouteArrowCmpFn pred);

struct RouteArrowMarkerSlot {
    int32_t m_markerHandle; // +0x00
    bool8_t m_visible;      // +0x04
    uint8_t m_pad_05[3];

    RouteArrowMarkerSlot() : m_markerHandle(-1), m_visible(0) {}
    int32_t ReadHandleVolatile() const {
        return *static_cast<const volatile int32_t *>(&m_markerHandle);
    }
};

struct ColourBGRA {
    uint8_t b;
    uint8_t g;
    uint8_t r;
    uint8_t a;

    ColourBGRA() {}
    ColourBGRA(uint8_t b_, uint8_t g_, uint8_t r_, uint8_t a_)
        : b(b_), g(g_), r(r_), a(a_) {}
};

struct RouteArrowsPlayerSlot {
    RaceRoute            m_route;                // +0x0000 (0x1C0C)
    GameVehicle         *m_targetVehicle;        // +0x1C0C
    int32_t              m_targetTrackerId;      // +0x1C10
    RouteArrowEntry      m_arrows[50];           // +0x1C14 (0x708)
    int32_t              m_arrowCount;           // +0x231C
    RouteArrowMarkerSlot m_markerSlots[10];      // +0x2320 (0x50)
    ColourBGRA           m_activeArrowColour;    // +0x2370
    ColourBGRA           m_inactiveArrowColour;  // +0x2374
    float                m_distanceInFront;      // +0x2378
    float                m_distanceBehind;       // +0x237C
    bool8_t              m_isHidden;             // +0x2380
    bool8_t              m_simpleDrawMode;       // +0x2381
    uint8_t              m_pad_2382[2];
    float                m_currentRouteDistance; // +0x2384
    RouteProjectionHint  m_projectionHint;       // +0x2388 (0x14)
    uint8_t              m_updateThrottleTicks;  // +0x239C
    uint8_t              m_pad_239D[3];

    RouteArrowsPlayerSlot();
};

class RouteArrowsManager {
public:
    RouteArrowsPlayerSlot m_slots[2]; // +0x0000 (0x4740)

    RouteArrowsManager();
    ~RouteArrowsManager();

    void SetTargetCheckpointTrackerId(int32_t playerIdx, int32_t trackerId);
    void SetTargetVehicle(int32_t playerIdx, GameVehicleHandle vehicle);
    void HideArrows(int32_t playerIdx);
    void ClearArrows(int32_t playerIdx);
    void SetHidden(int32_t playerIdx, bool8_t hidden);
    void Update();

    void UpdateForVehicle(int32_t playerIdx, GameVehicle *vehicle);
    void UpdateForCheckpointTracker(int32_t playerIdx, int32_t trackerId);
};

// ============================================================================
// Fixed-pool list & keyed map containers (shared Reflections template layout)
// ============================================================================
template <typename T>
struct PoolListNode {
    PoolListNode<T> *prev;
    PoolListNode<T> *next;
    T                value;
};

template <typename T>
struct PoolListSentinelBase {
    PoolListNode<T> *prev;
    PoolListNode<T> *next;
};

template <typename T, int Capacity>
struct FixedPoolList20 {
    typedef PoolListNode<T> Node;
    void                   *m_freeHead;
    uint32_t                m_freeCount;
    uint32_t                m_count;
    Node                    m_nodes[Capacity];
    PoolListSentinelBase<T> m_sentinel;

    FixedPoolList20() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }
};

template <typename K, typename V>
struct KeyedMapPair {
    K key;
    V value;

    KeyedMapPair() {}
    KeyedMapPair(const K &k, const V &v) : key(k), value(v) {}
};

template <typename T>
struct KeyedMapIterator {
    PoolListNode<T> *m_node;

    KeyedMapIterator() {}
    KeyedMapIterator(PoolListNode<T> *node) : m_node(node) {}
};

template <typename T>
struct KeyedMapIterPair {
    KeyedMapIterator<T> first;
    KeyedMapIterator<T> second;
};

template <typename K, typename V, int Capacity>
class FixedKeyedMap {
public:
    typedef KeyedMapPair<K, V> Pair;
    typedef PoolListNode<Pair> Node;
    typedef KeyedMapIterator<Pair> Iterator;
    typedef KeyedMapIterPair<Pair> IterPair;

    void                      *m_freeHead;
    uint32_t                   m_freeCount;
    uint32_t                   m_count;
    Node                       m_nodes[Capacity];
    PoolListSentinelBase<Pair> m_sentinel;
    uint32_t                   m_pad;

    FixedKeyedMap() {
        m_freeHead = m_nodes;
        m_freeCount = 0;
        m_count = 0;
        Node *end = reinterpret_cast<Node *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    IterPair EqualRange(const K &key);
    Iterator Insert(Iterator pos, const Pair &val);

    V &operator[](const K &key) {
        IterPair range = EqualRange(key);
        if (range.first.m_node != range.second.m_node) {
            return range.first.m_node->value.value;
        }
        return Insert(range.first, Pair(key, V())).m_node->value.value;
    }
};

// ============================================================================
// GameplayTracking types
// ============================================================================
struct Vec4fVal {
    float x;
    float y;
    float z;
    float w;

    Vec4fVal() {}
    Vec4fVal(float x_, float y_, float z_, float w_)
        : x(x_), y(y_), z(z_), w(w_) {}
};

struct GameplayTrackingEventData {
    Vec4fVal    m_pos;                     // +0x00 (x, y, z, w=1.0f)
    float       m_terrainTimeSpent;        // +0x10
    float       m_zapTimeSpent;            // +0x14
    float       m_vehicleSwitchTimeSpent;  // +0x18
    float       m_speed;                   // +0x1C
    uint32_t    m_unk20;                   // +0x20
    char        m_matchId[64];             // +0x24
    uint32_t    m_unk64;                   // +0x64
    const char *m_mpMode;                  // +0x68
    const char *m_lvlName;                 // +0x6C
    const char *m_missionName;             // +0x70
    const char *m_playerId;                // +0x74
    const char *m_terrain;                 // +0x78
    const char *m_zapType;                 // +0x7C
    const char *m_seriousPlayerCollisions; // +0x80
    int32_t     m_vehicleClass;            // +0x84
    int32_t     m_mapId;                   // +0x88
    bool8_t     m_inShift;                 // +0x8C
    uint8_t     m_pad_8D[3];

    GameplayTrackingEventData();
};

class IActiveLifeBehaviour {
public:
    virtual void OnObjectDeleted(void *obj) = 0;
    ~IActiveLifeBehaviour() {}
};

class GameplayDrivingTracker : public IActiveLifeBehaviour {
public:
    uint8_t m_data[0x1D80]; // +0x0004..+0x1D83 (total 0x1D84)

    GameplayDrivingTracker();
    virtual void OnObjectDeleted(void *obj);
    void Reset();
    void SetActiveVehicleModel(int32_t modelId);
    void FlushTerrainSegment();
    void UnregisterCollidedVehicleListener();
    void OnCollision(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStarted(int32_t abilityIndex);
};

class GameplayZapTracker {
public:
    uint8_t m_data[0x10C]; // +0x0000..+0x010B (size TBD, verify offset of position_tracker)

    void Reset();
    void OnSwapVehicle();
    void OnSpawnVehicle();
    void IncrementImpulseCount();
    void IncrementZapAttackHitCount();
    void IncrementZapAttackMissCount();
    void IncrementActiveSlotSwitchCount();
    void IncrementZapAttackLockOnMissCount();
};

class GameplayPositionTracker {
public:
    uint8_t m_data[0x24C]; // placeholder until verified

    ~GameplayPositionTracker();
    void Reset();
};

class GameplayMissionTracker : public IActiveLifeBehaviour {
public:
    uint8_t m_data[0x174]; // +0x0004..+0x0177 (total 0x178)

    virtual void OnObjectDeleted(void *obj);
    void Reset();
    const char *GetCurrentMissionName() const;
    void ClearMissionVehicles();
    void StartMission(const char *missionName, const void *vehicleListSrc);
    void OnMissionComplete();
    void OnMissionFail();
    void OnSessionExit();
};

class GameplaySubTrackers {
public:
    GameplayDrivingTracker  m_drivingTracker;  // +0x0000 (0x1D84)
    GameplayZapTracker      m_zapTracker;      // +0x1D84 (0x010C)
    GameplayPositionTracker m_positionTracker; // +0x1E90 (0x024C)
    GameplayMissionTracker  m_missionTracker;  // +0x20DC (0x0178)

    GameplaySubTrackers();
    GameplayDrivingTracker *GetDrivingTracker();
    GameplayZapTracker *GetZapTracker();
    GameplayMissionTracker *GetMissionTracker();
    void OnDrivingCollisionThunk(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStartedThunk(int32_t abilityIndex);
    void UnregisterDrivingVehicleListenerThunk();
};

class GameplayTracking {
public:
    GameplaySubTrackers                    m_subTrackers;          // +0x0000 (0x2254)
    FixedKeyedMap<int32_t, const char *, 11> m_eventNameMap;       // +0x2254 (0x00C8)
    bool8_t                                m_isEnabled;            // +0x231C
    bool8_t                                m_isOnlineMatchActive;  // +0x231D
    uint8_t                                m_tickDivider120Hz;     // +0x231E
    uint8_t                                m_pad_231F;
    uint64_t                               m_sessionSeedQpc;       // +0x2320

    GameplayTracking();
    ~GameplayTracking();

    void InitEventNameMap();
    const char *LookupEventName(int32_t eventId);
    void OnMissionComplete();
    void OnMissionFail();
    void Tick120Hz();
    void Update15Hz(int32_t flag);
    void OnVehicleCollision(int32_t collisionType, const void *collisionInfo);
    void OnAbilityStarted(int32_t abilityIndex);
    void OnCarSwap();
    void OnImpulse();
    void OnZapAttackHit();
    void OnVehicleSpawn();
    void OnZapAttackMiss();
    void OnActiveVehicleSlotChanged();
    void OnZapAttackLockOnMiss();
    void SeedTimestamp();
    void OnMatchEnd();
    void OnSessionExit();
    void OnMatchStart(const char *mpMode);
    void DispatchEvent(int32_t eventId, const GameplayTrackingEventData *data);
    void ResetSubTrackers();
};

#endif // DSF_SPIKE_ROUTE_ARROWS_TRACKING_H
