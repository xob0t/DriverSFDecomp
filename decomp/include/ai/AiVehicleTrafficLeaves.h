#ifndef DSF_AIVEHICLETRAFFICLEAVES_H
#define DSF_AIVEHICLETRAFFICLEAVES_H

#include "lua/LuaMat44f.h"
#include "dsf_decomp.h"
#include "zap/ZapVehiclePool.h"
#include "minimap/TrafficTypes.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#ifndef DSF_LAYOUT_ASSERT
    typedef char dsf_000f07cd_ai_sa_##name[(cond) ? 1 : -1]
#endif

// =========================================================================
// FixedPoolList<GameVehicle *, 32>::Remove (0x0064E130)
// =========================================================================

template <>
void FixedPoolList<GameVehicle *, 32>::Remove(GameVehicle *const &val);

typedef FixedPoolList<GameVehicle *, 32> FixedPoolListVeh32;
DSF_LAYOUT_ASSERT(sizeof(FixedPoolListVeh32) == 0x194, fixed_pool_32_size);
DSF_LAYOUT_ASSERT(offsetof(FixedPoolListVeh32, sentinel) == 0x18C, fixed_pool_32_sent);

// =========================================================================
// AIVehicleController::SetIndicators (0x0040FDC0)
// =========================================================================

#include "vehicle/GameVehicleExt.h"

struct AIVehicleNavState {
    uint8_t  m_pad_000[0x114];
    uint32_t m_navFlags; // +0x114
    uint8_t  m_pad_118[0xC8];

    void SetFlag(uint32_t mask, bool8_t enable);
};

class AIVehicleController {
public:
    uint8_t           m_pad_0000[0xD7C];
    AIVehicleNavState m_navState;    // +0xD7C
    uint8_t           m_pad_0F5C[0x3C];
    GameVehicle      *m_gameVehicle; // +0xF98

    void SetIndicators(bool left, bool right);
};

DSF_LAYOUT_ASSERT(sizeof(AIVehicleNavState) == 0x1E0, ai_nav_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_navState) == 0xD7C, ai_ctrl_nav);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_gameVehicle) == 0xF98, ai_ctrl_veh);

// =========================================================================
// TrafficLaneTrack::UnlinkVehicleFromActiveList (0x0077D840)
// =========================================================================

class TrafficVehicle {
public:
    TrafficSlot *m_slot; // +0x00
};

struct TrafficActiveLink {
    TrafficActiveLink *m_prev; // +0x00
    TrafficActiveLink *m_next; // +0x04
};

struct TrafficActiveNode : public TrafficActiveLink {
    TrafficVehicle *m_value; // +0x08
};

struct TrafficActiveIterator {
    TrafficActiveLink *m_link;

    explicit TrafficActiveIterator(TrafficActiveLink *link) : m_link(link) {}
};

struct TrafficActiveVehicleList50 {
    TrafficActiveNode *m_poolFreeHead;
    uint32_t m_freeCount;
    uint32_t m_activeCount;
    TrafficActiveNode m_nodes[50];
    TrafficActiveLink m_sentinel;

    TrafficActiveIterator Begin() const;
};

struct TrafficSlotIterator {
    IntrusiveNode<IntrusiveNode<TrafficSlot> *> *m_node;

    TrafficSlotIterator() : m_node(0) {}
    explicit TrafficSlotIterator(IntrusiveNode<IntrusiveNode<TrafficSlot> *> *node) : m_node(node) {}
    IntrusiveNode<TrafficSlot> *&operator*() const;
};

// Road-embedded runtime lanes have stride 0x7FC. The pooled spline
// tracks used for distance evaluation have a separate 0x16C stride.
class TrafficLaneTrack {
public:
    uint8_t m_pad_000[0x4C4];
    TrafficSlotIterator m_tailSlot;
    TrafficActiveVehicleList50 m_activeVehicles;
    uint8_t m_pad_734[0xC0];
    int32_t m_firstVehicleId;
    int32_t m_activeVehicleIdCount;

    TrafficActiveVehicleList50 *GetVehicleList();
    int32_t GetFirstVehicleId() const;
    int32_t GetActiveVehicleIdCount() const;
    TrafficSlotIterator GetTailSlotIter() const;
    bool UnlinkVehicleFromActiveList(TrafficSlot *slot);
};

DSF_LAYOUT_ASSERT(sizeof(TrafficActiveIterator) == 4, traffic_active_iterator_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficSlotIterator) == 4, traffic_slot_iterator_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficLaneTrack, m_tailSlot) == 0x4C4, traffic_tail_slot);
DSF_LAYOUT_ASSERT(offsetof(TrafficLaneTrack, m_firstVehicleId) == 0x7F4, traffic_first_vehicle);
DSF_LAYOUT_ASSERT(offsetof(TrafficLaneTrack, m_activeVehicleIdCount) == 0x7F8, traffic_vehicle_count);
DSF_LAYOUT_ASSERT(sizeof(TrafficActiveNode) == 0x0C, traffic_node_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficActiveVehicleList50, m_sentinel) == 0x264, traffic_sent_off);
DSF_LAYOUT_ASSERT(offsetof(TrafficLaneTrack, m_activeVehicles) == 0x4C8, traffic_list_off);
DSF_LAYOUT_ASSERT(sizeof(TrafficLaneTrack) == 0x7FC, traffic_track_size);

// =========================================================================
// FixedKeyedMap<int32_t, float, 6>::operator[] (0x0067DA60)
// Matches decomp/include/vehicle/PlayerAnalysisFelony.h exactly.
// =========================================================================

template <typename K, typename V>
struct KeyedMapPair {
    K key;
    V value;

    KeyedMapPair() {}
    KeyedMapPair(const K &k, const V &v) : key(k), value(v) {}
};

template <typename T>
struct KeyedMapLink {
    KeyedMapLink<T> *prev;
    KeyedMapLink<T> *next;
};

template <typename T>
struct PoolListNode : public KeyedMapLink<T> {
    T value;
};

template <typename T, int Capacity>
struct PoolNodeStorage {
    void     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    uint8_t   storage[Capacity * sizeof(PoolListNode<T>)];
};

template <typename T>
struct PoolListSentinelBase {
    KeyedMapLink<T> sentinel;
};

template <typename K, typename V>
struct KeyedMapIterator {
    typedef KeyedMapPair<K, V> Pair;
    typedef KeyedMapLink<Pair> Link;
    typedef PoolListNode<Pair> Node;

    Link *node;

    KeyedMapIterator() : node(0) {}
    explicit KeyedMapIterator(Link *n) : node(n) {}

    Pair &operator*() const {
        return static_cast<Node *>(node)->value;
    }
};

template <typename K, typename V, int Capacity>
class FixedKeyedMap : public PoolNodeStorage< KeyedMapPair<K, V>, Capacity >,
                      public PoolListSentinelBase< KeyedMapPair<K, V> > {
public:
    typedef KeyedMapPair<K, V>     Pair;
    typedef KeyedMapLink<Pair>     Link;
    typedef PoolListNode<Pair>     Node;
    typedef KeyedMapIterator<K, V> Iterator;

    uint32_t m_pad;

    Iterator InsertNode(Iterator pos, const Pair &val);
    __declspec(noinline) V &operator[](const K &key);
};

template <>
float &FixedKeyedMap<int32_t, float, 6>::operator[](const int32_t &key);

typedef PoolListNode< KeyedMapPair<int32_t, float> > FixedKeyedMapNodeI32F32;
typedef PoolNodeStorage< KeyedMapPair<int32_t, float>, 6 > FixedKeyedMapStorageI32F32_6;
DSF_LAYOUT_ASSERT(sizeof(FixedKeyedMapNodeI32F32) == 0x10, km_node_size);
DSF_LAYOUT_ASSERT(sizeof(FixedKeyedMapStorageI32F32_6) == 0x6C, km_storage_size);

// =========================================================================
// LuaMat44f::SetTransposedScalars (0x00519AB0)
// =========================================================================


DSF_LAYOUT_ASSERT(sizeof(LuaMat44f) == 0x40, lua_mat44_size);

#endif // DSF_AIVEHICLETRAFFICLEAVES_H
