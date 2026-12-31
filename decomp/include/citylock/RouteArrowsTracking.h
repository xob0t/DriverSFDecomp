#ifndef DSF_SPIKE_ROUTE_ARROWS_TRACKING_H
#define DSF_SPIKE_ROUTE_ARROWS_TRACKING_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "common/SafeString.h"
#include "citylock/RouteArrowsManager.h"
#include "citylock/GameplayTracking.h"
#include "common/LocalPlayerCountService.h"
#include "common/PerformanceCounter.h"
#include <algorithm>
#include <new>
#include <string.h>

#include <stddef.h>

// ============================================================================
// External C helpers & engine globals
// ============================================================================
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
    uint8_t                         m_pad_768[0x98];
};

typedef char assert_engine_dir_size[sizeof(EngineDirectory) == 0x800 ? 1 : -1];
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
    void *m_vftable; // +0x00
    int32_t GetRaceId() const;
    const Mat44f *GetWorldMatrix();
};

#include "common/RaceInstance.h"

#include "vehicle/GameVehicleHandle.h"

#include "common/RaceHandle.h"

class RaceManager {
public:
    ~RaceManager();
    RaceHandle FindRaceById(const int32_t &raceId) const;
    RaceHandle FindRaceById(const uint32_t &raceId) const;
    void RemoveRace(const uint32_t &raceId);
};

class MinimapMarkerManager {
public:
    void DeleteWorldMarker(uint32_t markerId, bool immediate);
    void SetWorldMarkerVisible(int32_t markerId, bool8_t visible);
};

class OnlineLocale {
public:
    const char *GetCurrentCultureCode();
};

// ============================================================================
// Route arrow array iterators and helpers
// ============================================================================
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

struct ColourBGRA {
    uint8_t b;
    uint8_t g;
    uint8_t r;
    uint8_t a;

    ColourBGRA() {}
    ColourBGRA(uint8_t b_, uint8_t g_, uint8_t r_, uint8_t a_)
        : b(b_), g(g_), r(r_), a(a_) {}
};

// ============================================================================
// Fixed-pool list for the mission vehicle set
// ============================================================================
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

// ============================================================================
// GameplayTracking event data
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

#define DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(cond, name) typedef char dsf_route_arrows_tracking_sa_##name[(cond) ? 1 : -1]
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(EngineDirectory, m_onlineLocale) == 0x5D4, EngineDirectory_m_onlineLocale);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(EngineDirectory, m_raceManager) == 0x6A8, EngineDirectory_m_raceManager);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(EngineDirectory, m_localPlayerCount) == 0x744, EngineDirectory_m_localPlayerCount);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(EngineDirectory, m_minimapMarkerManager) == 0x764, EngineDirectory_m_minimapMarkerManager);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(sizeof(GameplayTrackingEventData) == 0x90, GameplayTrackingEventData_size);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_pos) == 0, GameplayTrackingEventData_m_pos);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_terrainTimeSpent) == 0x10, GameplayTrackingEventData_m_terrainTimeSpent);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_matchId) == 0x24, GameplayTrackingEventData_m_matchId);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_mpMode) == 0x68, GameplayTrackingEventData_m_mpMode);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_lvlName) == 0x6C, GameplayTrackingEventData_m_lvlName);
DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT(offsetof(GameplayTrackingEventData, m_inShift) == 0x8C, GameplayTrackingEventData_m_inShift);
#undef DSF_ROUTE_ARROWS_TRACKING_STATIC_ASSERT

__declspec(noinline) void __cdecl RouteArrowArray_OrderThree(RouteArrowIter first, RouteArrowIter middle, RouteArrowIter last, RouteArrowCmpFn pred);
void __cdecl RouteArrowArray_GuessMedian(RouteArrowIter first, RouteArrowIter middle, RouteArrowIter last, RouteArrowCmpFn pred);

#endif // DSF_SPIKE_ROUTE_ARROWS_TRACKING_H
