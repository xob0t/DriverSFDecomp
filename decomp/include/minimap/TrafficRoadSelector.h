#ifndef DSF_SPIKE_TRAFFIC_ROAD_SELECTOR_H
#define DSF_SPIKE_TRAFFIC_ROAD_SELECTOR_H

#define _HAS_EXCEPTIONS 0
#include <stddef.h>
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <new>
#include <utility>
#include <algorithm>
#include <iterator>
#include "dsf_decomp.h"
#include "common/RoadSplineSpan.h"
#include "common/PoolListLink.h"
#include "minimap/KeyedMap16Entry.h"
#include "minimap/ZapLevel.h"

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

extern "C" {
    void __cdecl GameAllocator_Free(void *ptr);
    void __stdcall Array_CopyConstructRange(void *dst, const void *src, uint32_t elemSize, int32_t count, void *copyCtor);
    float __cdecl Math_FastSin(float angleRad);
}

// =========================================================================
// Forward declarations & basic types
// =========================================================================

class GameVehicle;
class RoadSegment;
class RoadLane;
struct TrafficSlot;
class TrafficVehicle;
class TrafficLaneTrack;
class TrafficRoad;
class TrafficSlotPool;
class TrafficVehiclePool;
class KeyedMap16;
class TrafficReservationMap;
class TrafficRoadSelector;
class CivilianTrafficManager;

// =========================================================================
// RoadSegment, RoadSplineSpan, CrossSection, TrafficRoadOverlay, Settings
// =========================================================================

struct RoadCrossSectionStrip {
    float   m_leftEdgeOffset;  // +0x00
    float   m_rightEdgeOffset; // +0x04
    int16_t m_surfaceType;     // +0x08
    int8_t  m_leftHeight4cm;   // +0x0A
    int8_t  m_rightHeight4cm;  // +0x0B
    uint8_t m_pad_0C[2];       // +0x0C
    uint8_t m_flags;           // +0x0E
    uint8_t m_pad_0F;          // +0x0F
};

struct RoadCrossSectionProfile {
    uint16_t m_stripStartIndex; // +0x00
    uint16_t m_stripCount;      // +0x02
    uint32_t m_pad_04;          // +0x04
};

DSF_STATIC_ASSERT(sizeof(RoadCrossSectionProfile) == 8, rcsp_size);

extern RoadCrossSectionProfile *g_RoadCrossSectionTable;

class RoadSegment {
public:
    float    m_totalLength;           // +0x00
    uint16_t m_adjLinkStart[2];       // +0x04
    uint16_t m_juncLinkStart[2];      // +0x08
    uint16_t m_laneStart[2];          // +0x0C
    uint16_t m_junctionIdx[2];        // +0x10
    uint16_t m_junctionGeomIdx[2];    // +0x14
    uint16_t m_firstSplineSectionIdx; // +0x18
    uint16_t m_firstSidewalkLaneIdx;  // +0x1A
    uint16_t m_nameOffset;            // +0x1C
    uint8_t  m_adjLinkCount[2];       // +0x1E
    uint8_t  m_juncLinkCount[2];      // +0x20
    uint8_t  m_fwdLaneCount;          // +0x22
    uint8_t  m_revLaneCount;          // +0x23
    uint8_t  m_pad_24[2];             // +0x24
    uint8_t  m_splineSectionCount;    // +0x26
    uint8_t  m_laneStripCount;        // +0x27
    uint8_t  m_pad_28;                // +0x28
    uint8_t  m_drivabilityDirMask;    // +0x29
    uint16_t m_flags;                 // +0x2A
    uint16_t m_firstRampIdx;          // +0x2C
    uint16_t m_pad_2E;                // +0x2E
    uint16_t m_firstOverlapLinkIdx;   // +0x30
    uint16_t m_overlapLinkCount;      // +0x32

    const RoadSplineSpan *GetSplineSection(uint32_t index) const;
};

DSF_STATIC_ASSERT(sizeof(RoadSegment) == 0x34, rseg_size);

struct TrafficSettingsTable {
    uint32_t     m_pad_00;       // +0x00
    RoadSegment *m_roadSegments; // +0x04
};

extern TrafficSettingsTable *g_TrafficSettingsTable;

struct TrafficRoadOverlay {
    bool8_t  m_isInitialized;      // +0x00
    uint8_t  m_pad_01[3];          // +0x01
    void    *m_directionNodes[2];  // +0x04
    mutable uint32_t m_overlayState[2];    // +0x0C
    float    m_directionParams[2]; // +0x14
};

extern const TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntryConst(const RoadSegment *seg);

// =========================================================================
// GameVehicle
// =========================================================================

class GameVehicle {
public:
    uint8_t m_pad_000[0x5D8];
    uint8_t m_hideReasonMask; // +0x5D8

    void SetHideFlagBit1(bool8_t hidden);
    void RequestSimMode(uint32_t mode, int32_t priority);
    void ClearTrailerSyncFlags(uint8_t mask);
};

// =========================================================================
// Pair types, Iterators & Predicates
// =========================================================================

struct RoadDirPair {
    RoadSegment *first;
    uint32_t     second;

    RoadDirPair() {}
    RoadDirPair(RoadSegment *s, uint32_t d) : first(s), second(d) {}

    void swap(RoadDirPair &rhs) {
        if (this != &rhs) {
            std::swap(first, rhs.first);
            std::swap(second, rhs.second);
        }
    }
};

inline bool operator==(const RoadDirPair &a, const RoadDirPair &b) {
    return a.first == b.first && a.second == b.second;
}

struct Pair8Assign {
    RoadSegment *first;
    uint32_t     second;

    Pair8Assign &operator=(const Pair8Assign &rhs) {
        first = rhs.first;
        second = rhs.second;
        return *this;
    }
};

typedef bool (__cdecl *Pair8AssignPred)(const Pair8Assign &, const Pair8Assign &);

struct Pair8AssignIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef Pair8Assign value_type;
    typedef ptrdiff_t difference_type;
    typedef Pair8Assign *pointer;
    typedef Pair8Assign &reference;

    Pair8Assign *m_ptr;

    Pair8Assign &operator*() const { return *m_ptr; }
    Pair8Assign *operator->() const { return m_ptr; }
    Pair8Assign &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    Pair8AssignIter &operator++() { ++m_ptr; return *this; }
    Pair8AssignIter &operator--() { --m_ptr; return *this; }
    Pair8AssignIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    Pair8AssignIter operator+(ptrdiff_t n) const {
        Pair8AssignIter tmp = *this;
        return (tmp += n);
    }
    Pair8AssignIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    Pair8AssignIter operator-(ptrdiff_t n) const {
        Pair8AssignIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const Pair8AssignIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const Pair8AssignIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const Pair8AssignIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const Pair8AssignIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

namespace std {
    template <>
    inline void swap<RoadDirPair>(RoadDirPair &a, RoadDirPair &b) {
        a.swap(b);
    }
}

struct RoadDirPairIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef RoadDirPair value_type;
    typedef ptrdiff_t difference_type;
    typedef RoadDirPair *pointer;
    typedef RoadDirPair &reference;

    RoadDirPair *m_ptr;

    RoadDirPair &operator*() const { return *m_ptr; }
    RoadDirPair *operator->() const { return m_ptr; }
    RoadDirPair &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    RoadDirPairIter &operator++() { ++m_ptr; return *this; }
    RoadDirPairIter &operator--() { --m_ptr; return *this; }
    RoadDirPairIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    RoadDirPairIter operator+(ptrdiff_t n) const {
        RoadDirPairIter tmp = *this;
        return (tmp += n);
    }
    RoadDirPairIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    RoadDirPairIter operator-(ptrdiff_t n) const {
        RoadDirPairIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const RoadDirPairIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const RoadDirPairIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const RoadDirPairIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const RoadDirPairIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

inline RoadDirPairIter operator++(RoadDirPairIter &it, int) {
    RoadDirPairIter old = {it.m_ptr++};
    return old;
}

typedef bool (__cdecl *RoadDirPairPred)(const RoadDirPair &, const RoadDirPair &);

typedef std::pair<int32_t, int32_t> GridCellStdPair;

struct GridCellStdPairIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef GridCellStdPair value_type;
    typedef ptrdiff_t difference_type;
    typedef GridCellStdPair *pointer;
    typedef GridCellStdPair &reference;

    GridCellStdPair *m_ptr;

    GridCellStdPair &operator*() const { return *m_ptr; }
    GridCellStdPair *operator->() const { return m_ptr; }
    GridCellStdPair &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    GridCellStdPairIter &operator++() { ++m_ptr; return *this; }
    GridCellStdPairIter &operator--() { --m_ptr; return *this; }
    GridCellStdPairIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    GridCellStdPairIter operator+(ptrdiff_t n) const {
        GridCellStdPairIter tmp = *this;
        return (tmp += n);
    }
    GridCellStdPairIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    GridCellStdPairIter operator-(ptrdiff_t n) const {
        GridCellStdPairIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const GridCellStdPairIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const GridCellStdPairIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const GridCellStdPairIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const GridCellStdPairIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct GridCellStdDistSqPred {
    int32_t cx;
    int32_t cy;

    int32_t DistSq(const GridCellStdPair &p) const {
        int32_t dx = p.first - cx;
        int32_t dy = p.second - cy;
        return dy * dy + dx * dx;
    }

    bool operator()(const GridCellStdPair &a, const GridCellStdPair &b) const {
        return DistSq(a) < DistSq(b);
    }
};

struct GridCellPair {
    int32_t x;
    int32_t y;

    GridCellPair &operator=(const GridCellPair &rhs) {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct GridCellPairIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef GridCellPair value_type;
    typedef ptrdiff_t difference_type;
    typedef GridCellPair *pointer;
    typedef GridCellPair &reference;

    GridCellPair *m_ptr;

    GridCellPair &operator*() const { return *m_ptr; }
    GridCellPair *operator->() const { return m_ptr; }
    GridCellPair &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    GridCellPairIter &operator++() { ++m_ptr; return *this; }
    GridCellPairIter &operator--() { --m_ptr; return *this; }
    GridCellPairIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    GridCellPairIter operator+(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp += n);
    }
    GridCellPairIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    GridCellPairIter operator-(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const GridCellPairIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const GridCellPairIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const GridCellPairIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const GridCellPairIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct GridCellDistSqPred {
    int32_t cx;
    int32_t cy;

    int32_t DistSq(const GridCellPair &p) const {
        int32_t dx = p.x - cx;
        int32_t dy = p.y - cy;
        return dy * dy + dx * dx;
    }

    bool operator()(const GridCellPair &a, const GridCellPair &b) const {
        return DistSq(a) < DistSq(b);
    }
};

// =========================================================================
// FixedPoolIntrusiveList (MI layout matching null-check in base init)
// =========================================================================

template <typename T, int Capacity>
struct TrafficPoolStorage {
    dsf::PoolListNode<T> *m_poolFreeHead;
    uint32_t              m_freeCount;
    uint32_t              m_activeCount;
    dsf::PoolListNode<T>  m_nodes[Capacity];

    TrafficPoolStorage()
        : m_poolFreeHead(m_nodes), m_freeCount(0), m_activeCount(0) {}
};

template <typename T, int Capacity>
class FixedPoolIntrusiveList
    : public TrafficPoolStorage<T, Capacity>
    , public dsf::PoolListLink<T>
{
public:
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    FixedPoolIntrusiveList() {
        Link *end = this;
        this->next = end;
        this->prev = end;
    }

    FixedPoolIntrusiveList(const FixedPoolIntrusiveList &other);
};

typedef FixedPoolIntrusiveList<TrafficSlot *, 100> TrafficSlotList100;
typedef FixedPoolIntrusiveList<TrafficVehicle *, 50> TrafficVehicleList50;
DSF_STATIC_ASSERT(sizeof(TrafficSlotList100::Node) == 12, traffic_slot_node);
DSF_STATIC_ASSERT(sizeof(TrafficVehicleList50::Node) == 12, traffic_vehicle_node);
DSF_STATIC_ASSERT(sizeof(TrafficSlotList100) == 0x4C4, traffic_slot_list);
DSF_STATIC_ASSERT(sizeof(TrafficVehicleList50) == 0x26C, traffic_vehicle_list);

// =========================================================================
// KeyedMap16
// =========================================================================

struct KeyedMap16Iter {
    KeyedMap16Node *node;
    KeyedMap16Iter() {}
    KeyedMap16Iter(KeyedMap16Node *n) : node(n) {}
};

class KeyedMap16 {
public:
    void           *m_poolFreeHead;  // +0x000
    uint32_t        m_freeCount;     // +0x004
    uint32_t        m_activeCount;   // +0x008
    KeyedMap16Node  m_nodes[16];     // +0x00C .. +0x10C
    KeyedMap16Node *m_sentinelPrev;  // +0x10C
    KeyedMap16Node *m_sentinelNext;  // +0x110
    uint32_t        m_pad_114;       // +0x114

    KeyedMap16Range *EqualRange(KeyedMap16Range *out, const int32_t &key);
    KeyedMap16Iter Insert(KeyedMap16Node *pos, const KeyedMap16Entry &entry);
    KeyedMap16Val &OperatorIndex(const int32_t &key);
};

// =========================================================================
// BlockedLanePool144 & PinnedRoadHashMap32
// =========================================================================

struct BlockedLaneEntry {
    RoadSegment *m_roadSegment; // +0x00
    uint32_t     m_direction;   // +0x04
    uint8_t      m_laneIndex;   // +0x08
    uint8_t      m_pad_09[3];   // +0x09

    bool operator==(const BlockedLaneEntry &rhs) const {
        return m_roadSegment == rhs.m_roadSegment &&
               m_direction == rhs.m_direction &&
               m_laneIndex == rhs.m_laneIndex;
    }
};

DSF_STATIC_ASSERT(sizeof(BlockedLaneEntry) == 0x0C, ble_size);

struct BlockedLaneIter {
    IntrusiveNode<BlockedLaneEntry> *m_node;

    BlockedLaneEntry &operator*() const { return m_node->value; }
    BlockedLaneIter &operator++() { m_node = m_node->next; return *this; }
    bool operator==(const BlockedLaneIter &rhs) const { return m_node == rhs.m_node; }
    bool operator!=(const BlockedLaneIter &rhs) const { return m_node != rhs.m_node; }
};

static __forceinline BlockedLaneIter MakeBlockedLaneIter(IntrusiveNode<BlockedLaneEntry> *n) {
    BlockedLaneIter it;
    it.m_node = n;
    return it;
}

struct BlockedLanePool144 {
    void                             *m_poolFreeHead; // +0x000
    uint32_t                          m_freeCount;    // +0x004
    uint32_t                          m_activeCount;  // +0x008
    IntrusiveNode<BlockedLaneEntry>   m_nodes[144];   // +0x00C .. +0xB4C
    IntrusiveListSentinel<BlockedLaneEntry> m_sentinel; // +0xB4C

    BlockedLanePool144()
        : m_poolFreeHead(m_nodes), m_freeCount(0), m_activeCount(0)
    {
        IntrusiveNode<BlockedLaneEntry> *end = End();
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    IntrusiveNode<BlockedLaneEntry> *End() {
        return reinterpret_cast<IntrusiveNode<BlockedLaneEntry> *>(&m_sentinel);
    }

    IntrusiveNode<BlockedLaneEntry> *AllocNode(const BlockedLaneEntry &entry);

    __forceinline void PushBack(const BlockedLaneEntry &entry) {
        IntrusiveNode<BlockedLaneEntry> *node = AllocNode(entry);
        IntrusiveNode<BlockedLaneEntry> *end = End();
        node->prev = m_sentinel.prev;
        node->next = end;
        m_sentinel.prev->next = node;
        m_sentinel.prev = node;
    }
};

DSF_STATIC_ASSERT(sizeof(BlockedLanePool144) == 0xB54, blp_size);

struct PinnedRoadPair {
    uint32_t m_key;
    uint32_t m_value;
};

struct PinnedRoadNode {
    PinnedRoadNode *m_bucketNext; // +0x00
    PinnedRoadNode *m_listNext;   // +0x04
    uint32_t        m_key;        // +0x08
    uint32_t        m_value;      // +0x0C
};

DSF_STATIC_ASSERT(sizeof(PinnedRoadNode) == 0x10, prn_size);

class PinnedRoadMap {
public:
    struct Index {
        PinnedRoadNode *m_buckets[37]; // +0x00 .. +0x93
        PinnedRoadNode *m_listHead;    // +0x94
    };

    void           *m_poolFreeHead; // +0x000
    uint32_t        m_freeCount;    // +0x004
    uint32_t        m_activeCount;  // +0x008
    PinnedRoadNode  m_nodes[32];    // +0x00C .. +0x20C
    Index           m_index;        // +0x20C .. +0x2A3
    uint32_t        m_pad_2A4;      // +0x2A4

    PinnedRoadMap()
        : m_poolFreeHead(m_nodes), m_freeCount(0), m_activeCount(0)
    {
        memset(&m_index, 0, sizeof(m_index));
    }

    __forceinline bool IsFull() const {
        return m_poolFreeHead == &m_nodes[32];
    }

    __forceinline PinnedRoadNode *FindInline(const uint32_t &key) {
        uint32_t bucket = key % 37u;
        PinnedRoadNode *cur = m_index.m_buckets[bucket];
        while (cur != 0) {
            if (cur->m_key == key) {
                break;
            }
            cur = cur->m_bucketNext;
        }
        return cur;
    }

    PinnedRoadNode *AllocPairNode16(const PinnedRoadPair *pair);
    __declspec(noinline) uint32_t *FindOrInsert(const uint32_t *key);
};

DSF_STATIC_ASSERT(sizeof(PinnedRoadMap::Index) == 0x98, prm_index_size);
DSF_STATIC_ASSERT(offsetof(PinnedRoadMap::Index, m_buckets) == 0x00, prm_b);
DSF_STATIC_ASSERT(offsetof(PinnedRoadMap::Index, m_listHead) == 0x94, prm_lh);
DSF_STATIC_ASSERT(sizeof(PinnedRoadMap) == 0x2A8, prm_size);
DSF_STATIC_ASSERT(offsetof(PinnedRoadMap, m_index) == 0x20C, prm_index);
DSF_STATIC_ASSERT(offsetof(PinnedRoadMap, m_pad_2A4) == 0x2A4, prm_pad);

// =========================================================================
// TrafficRoadSelector
// =========================================================================

struct HardcodeRoadList {
    RoadSegment *m_roads[256]; // +0x000
    uint32_t     m_count;      // +0x400
};

struct WantedRoadArray {
    RoadDirPair m_data[512]; // +0x0000 .. +0x1000
    uint32_t    m_count;     // +0x1000

    WantedRoadArray() : m_count(0) {}

    __forceinline void PushBack(const RoadDirPair &pair) {
        RoadDirPair *dst = &m_data[m_count];
        if (dst != 0) {
            new (dst) RoadDirPair(pair);
        }
        m_count += 1;
    }
};

class TrafficRoadSelector {
public:
    WantedRoadArray    m_wantedRoads;             // +0x0000 .. +0x1004
    BlockedLanePool144 m_blockedLanes;            // +0x1004 .. +0x1B58
    PinnedRoadMap      m_pinnedRoads;             // +0x1B58 .. +0x1E00
    int32_t            m_refreshTimerFrames;      // +0x1E00
    ZapLevel           m_zapLevel;                // +0x1E04
    bool8_t            m_zapLevelChanged;         // +0x1E08
    bool8_t            m_simulationAreaHardcoded; // +0x1E09
    uint8_t            m_pad_1E0A[2];             // +0x1E0A

    TrafficRoadSelector();

    void Init();
    void DeharcodeSimulationArea();
    void NotifyOfZapLevelChange(ZapLevel level);
    void HardcodeSimulationArea(const HardcodeRoadList *roads);
    bool AddBlockedLane(const BlockedLaneEntry &entry);
    bool RemoveBlockedLane(const BlockedLaneEntry &entry);
    bool IsLaneBlocked(const BlockedLaneEntry &entry);
    bool PinRoad(const RoadDirPair *pair);
    bool Update(bool8_t force, void *context);

    void BuildWantedRoadSet(void *context);
};

DSF_STATIC_ASSERT(sizeof(TrafficRoadSelector) == 0x1E0C, trs_size);
DSF_STATIC_ASSERT(offsetof(TrafficRoadSelector, m_blockedLanes) == 0x1004, trs_bl);
DSF_STATIC_ASSERT(offsetof(TrafficRoadSelector, m_pinnedRoads) == 0x1B58, trs_pr);
DSF_STATIC_ASSERT(offsetof(TrafficRoadSelector, m_refreshTimerFrames) == 0x1E00, trs_rt);
DSF_STATIC_ASSERT(offsetof(TrafficRoadSelector, m_zapLevel) == 0x1E04, trs_zl);
DSF_STATIC_ASSERT(offsetof(TrafficRoadSelector, m_simulationAreaHardcoded) == 0x1E09, trs_hc);

// =========================================================================
// TrafficSlot, TrafficSlotHandle, TrafficLaneTrack, TrafficRoad
// =========================================================================

struct TrafficSlot {
    int32_t         m_slotType;       // +0x00
    int32_t         m_vehicleId;      // +0x04
    float           m_sPos;           // +0x08
    float           m_baseSPos;       // +0x0C
    float           m_speed;          // +0x10
    TrafficVehicle *m_trafficVehicle; // +0x14
    uint32_t        m_reservationId;  // +0x18
};

struct TrafficSlotHandle {
    TrafficSlot      *m_slot;       // +0x00
    TrafficLaneTrack *m_laneTrack;  // +0x04
    bool8_t           m_isReserved; // +0x08
    uint8_t           m_pad_09[3];  // +0x09
    float             m_timestamp;  // +0x0C

    TrafficSlotHandle() : m_slot(0), m_laneTrack(0), m_isReserved(0), m_timestamp(-1.0f) {}
};

DSF_STATIC_ASSERT(sizeof(TrafficSlotHandle) == 0x10, tsh_size);

struct TrafficSpawnCandidateList {
    void    *m_cur;         // +0x000
    uint8_t  m_pad_004[0x308];
    uint32_t m_endSentinel; // +0x30C

    bool IsFull() const {
        return m_cur == &m_endSentinel;
    }
};

struct TrafficLanePopulateDesc {
    uint8_t m_pad_000[0x660];
};

struct TrafficRoadPopulateDesc {
    uint8_t                 m_pad_00[8];
    TrafficLanePopulateDesc m_lanes[5];
};

struct TrafficSlotSearchFilter {
    uint32_t m_pad_00;
    bool8_t  m_laneEnabled[5]; // +0x04
};

class TrafficLaneTrack {
public:
    uint8_t m_pad_000[0x14C];
    float   m_totalLength;      // +0x14C
    float   m_invTotalLength;   // +0x150
    float   m_halfLength;       // +0x154
    uint8_t m_pad_158[0x5FC];   // +0x158 .. +0x754
    float   m_baseFlowSpeed;    // +0x754
    uint8_t m_pad_758[0xA4];    // +0x758 .. +0x7FC

    TrafficLaneTrack();
    TrafficLaneTrack(const TrafficLaneTrack &other);

    void PopulateSlots(const TrafficLanePopulateDesc *desc, void *slotPool);
    void InitFlowWaveToTime(float simTime, bool8_t stopped, float stopTime);
    void SpawnInitialVehicles(void *p1, void *p2, void *p3);
    void UpdateLane(
        float p1, bool8_t p2, float p3, int32_t p4, void *p5, int32_t p6,
        void *p7, void *p8, float p9, void *p10,
        float maxLaneSpeed, float oppMaxSpeed, bool8_t isOneWayOrDivided,
        void *p12, void *p13, void *p14);
    void Teardown(TrafficSlotPool *slotPool, TrafficVehiclePool *vehPool, KeyedMap16 *cbMap, TrafficReservationMap *resMap);
    TrafficSlotHandle FindNearestSlot(float sPos, const TrafficSlotSearchFilter *filter, void *extra, float *outDist);
    TrafficSlotHandle FindSlotByLaneAndVehicleId(int32_t laneTrackId, int32_t vehicleIdx);
    TrafficSlotHandle FindSlotByTrafficVehicle(TrafficVehicle *veh);
    void CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3);
    float WrapDistance(float d) const;
    float SignedWrapDelta(float a, float b) const;
};

DSF_STATIC_ASSERT(sizeof(TrafficLaneTrack) == 0x7FC, tlt_size);
DSF_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_totalLength) == 0x14C, tlt_tl);
DSF_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_halfLength) == 0x154, tlt_hl);
DSF_STATIC_ASSERT(offsetof(TrafficLaneTrack, m_baseFlowSpeed) == 0x754, tlt_bfs);

class TrafficRoad {
public:
    TrafficLaneTrack m_lanes[5];                 // +0x0000 .. +0x27EC
    RoadSegment     *m_roadSegment;              // +0x27EC
    uint32_t         m_direction;                // +0x27F0
    bool8_t          m_isOneWayOrDivided;        // +0x27F4
    uint8_t          m_laneCount;                // +0x27F5
    uint8_t          m_pad_27F6[2];              // +0x27F6
    float            m_roadLength;               // +0x27F8
    float            m_maxLaneSpeed;             // +0x27FC
    float            m_oppositeDirectionMaxSpeed;// +0x2800

    TrafficRoad();

    void PopulateLaneSlots(const TrafficRoadPopulateDesc *desc, void *slotPool);
    void InitFlowWave(float simTime, bool8_t stopped, float stopTime);
    void SpawnInitialVehicles(void *p1, void *p2, void *p3);
    void UpdateLanes(
        float p1, bool8_t p2, float p3, int32_t p4, void *p5, int32_t p6,
        void *p7, void *p8, float p9, void *p10,
        void *p12, void *p13, void *p14);
    void TeardownLanes(TrafficSlotPool *slotPool, TrafficVehiclePool *vehPool, KeyedMap16 *cbMap, TrafficReservationMap *resMap);
    TrafficSlotHandle FindNearestSlot(float sPos, const TrafficSlotSearchFilter *filter, float *outDist);
    TrafficSlotHandle FindSlotByLaneAndVehicleId(int32_t laneTrackId, int32_t vehicleIdx);
    TrafficSlotHandle FindSlotByTrafficVehicle(TrafficVehicle *veh);
    void CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3);
};

DSF_STATIC_ASSERT(sizeof(TrafficRoad) == 0x2804, tr_size);
DSF_STATIC_ASSERT(offsetof(TrafficRoad, m_roadSegment) == 0x27EC, tr_seg);
DSF_STATIC_ASSERT(offsetof(TrafficRoad, m_laneCount) == 0x27F5, tr_lc);

struct TrafficRoadIter {
    IntrusiveNode<TrafficRoad> *m_node;
    TrafficRoadIter() {}
    TrafficRoadIter(IntrusiveNode<TrafficRoad> *n) : m_node(n) {}
};

struct TrafficRoadPool {
    void                             *m_poolFreeHead;
    uint32_t                          m_freeCount;
    uint32_t                          m_activeCount;
    IntrusiveNode<TrafficRoad>        m_nodes[512];
    IntrusiveListSentinel<TrafficRoad> m_sentinel;

    TrafficRoadIter InsertBefore(TrafficRoadIter pos, const TrafficRoad &val);
};

// =========================================================================
// CivilianTrafficManager (for ScalarDeletingDtor 0x00771530)
// =========================================================================

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class TrafficSlotPool {
public:
    uint8_t m_pad_00[0x69794];
    ~TrafficSlotPool();
};

#include "minimap/TrafficVehiclePool.h"

class __declspec(novtable) CivilianTrafficManager : public IActiveLifeBehaviour {
public:
    uint8_t            m_pad_000004[0x503644];
    TrafficSlotPool    m_slotPool;    // +0x503648
    TrafficVehiclePool m_vehiclePool; // +0x56CDDC

    virtual ~CivilianTrafficManager() {}
    void *ScalarDeletingDtor(uint8_t flags);
};

DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_slotPool) == 0x503648, ctm_sp);
DSF_STATIC_ASSERT(offsetof(CivilianTrafficManager, m_vehiclePool) == 0x56CDDC, ctm_vp);

// =========================================================================
// TrafficVehicle & helpers
// =========================================================================

struct LateralSwayHarmonics {
    float m_values[4];

    LateralSwayHarmonics() {
        m_values[0] = 0.0f;
        m_values[1] = 0.0f;
        m_values[2] = 0.0f;
        m_values[3] = 0.0f;
    }
};

struct TrafficVehicleObstacleTracker {
    uint32_t m_f00; // +0x00
    uint32_t m_f04; // +0x04
    uint32_t m_f08; // +0x08
    uint32_t m_f0C; // +0x0C
    uint32_t m_f10; // +0x10 (initialized to 2)
    uint32_t m_f14; // +0x14
    uint32_t m_f18; // +0x18
    uint32_t m_f1C; // +0x1C
    uint32_t m_f20; // +0x20

    TrafficVehicleObstacleTracker() {
        m_f00 = 0;
        m_f04 = 0;
        m_f08 = 0;
        m_f0C = 0;
        _WriteBarrier();
        m_f10 = 2;
        _WriteBarrier();
        m_f14 = 0;
        m_f18 = 0;
        m_f1C = 0;
        m_f20 = 0;
    }
};

DSF_STATIC_ASSERT(sizeof(TrafficVehicleObstacleTracker) == 0x24, tvot_size);

struct TrafficLongitudinalSample {
    float m_t;
    float m_s;
    float m_v;
};

struct TrafficTrajectorySample {
    uint8_t m_pad[0x1C];
};

DSF_STATIC_ASSERT(sizeof(TrafficTrajectorySample) == 0x1C, tts_size);

struct TrafficTrajectorySamples {
    TrafficTrajectorySample m_samples[15];     // +0x000
    uint32_t                m_trajectoryCount; // +0x1A4

    TrafficTrajectorySamples() : m_trajectoryCount(0) {}
};

DSF_STATIC_ASSERT(sizeof(TrafficTrajectorySamples) == 0x1A8, tts_buffer_size);
DSF_STATIC_ASSERT(offsetof(TrafficTrajectorySamples, m_samples) == 0, tts_samples);
DSF_STATIC_ASSERT(offsetof(TrafficTrajectorySamples, m_trajectoryCount) == 0x1A4, tts_count);

class TrafficVehicle {
public:
    TrafficSlot                  *m_slot;                  // +0x000
    int32_t                       m_laneTrackId;           // +0x004
    int32_t                       m_vehicleIndex;          // +0x008
    GameVehicle                  *m_gameVehicle;           // +0x00C
    uint32_t                      m_modelUid;              // +0x010
    float                         m_halfLength;            // +0x014
    float                         m_rearCombinedLength;    // +0x018
    float                         m_width;                 // +0x01C
    float                         m_followGap;             // +0x020
    uint32_t                      m_pad_024;               // +0x024
    uint32_t                      m_pad_028;               // +0x028
    LateralSwayHarmonics          m_lateralSwayHarmonics;  // +0x02C
    float                         m_lastPlanTime;          // +0x03C
    bool8_t                       m_isFirstPlan;           // +0x040
    uint8_t                       m_pad_041[3];            // +0x041
    int32_t                       m_indicatorOverride;     // +0x044
    TrafficLongitudinalSample     m_longitudinalSamples[15]; // +0x048 .. +0x0FC
    uint32_t                      m_longitudinalCount;     // +0x0FC
    TrafficTrajectorySamples      m_trajectorySamples;     // +0x100 .. +0x2A8
    TrafficVehicleObstacleTracker m_obstacleA;             // +0x2A8 .. +0x2CC
    TrafficVehicleObstacleTracker m_obstacleB;             // +0x2CC .. +0x2F0
    bool8_t                       m_managePhysicsPriority; // +0x2F0
    bool8_t                       m_hasAvoidanceAlert;     // +0x2F1
    uint8_t                       m_pad_2F2[6];            // +0x2F2 .. +0x2F8

    TrafficVehicle();
    void SetSlotPtr(TrafficSlot *slot);
    void EvaluateLateralSway(float phaseTime, float speed, float *outOffset, float *outRate);
    void SetHiddenState(bool8_t hidden);
};

DSF_STATIC_ASSERT(sizeof(TrafficVehicle) == 0x2F8, tv_size);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_lateralSwayHarmonics) == 0x2C, tv_lsh);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_longitudinalCount) == 0xFC, tv_lc);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_trajectorySamples) == 0x100, tv_ts);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_trajectorySamples) +
                  offsetof(TrafficTrajectorySamples, m_trajectoryCount) == 0x2A4, tv_tc);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_obstacleA) == 0x2A8, tv_oa);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_obstacleB) == 0x2CC, tv_ob);
DSF_STATIC_ASSERT(offsetof(TrafficVehicle, m_managePhysicsPriority) == 0x2F0, tv_mpp);

extern float g_LateralSwayMinSpeed; // DAT_00f2a6dc
extern float g_LateralSwayMaxSpeed; // DAT_00f2a6d8

struct TrafficByteHelper {
    bool8_t m_flag;
    TrafficByteHelper();
};

// Free functions
int32_t __cdecl TrafficRoadKey_Encode(const RoadDirPair *pair);
RoadDirPair __cdecl TrafficRoadKey_Decode(uint32_t key);
bool8_t __stdcall TrafficRoad_IsOneWayOrDivided(const RoadSegment *seg);
int32_t __cdecl TrafficVehicle_ComputeSeed(int32_t a, int32_t b);

#endif // DSF_SPIKE_TRAFFIC_ROAD_SELECTOR_H
