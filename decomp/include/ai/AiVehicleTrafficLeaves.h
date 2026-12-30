#ifndef DSF_AIVEHICLETRAFFICLEAVES_H
#define DSF_AIVEHICLETRAFFICLEAVES_H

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

class GameVehicle {
public:
    void SetLights(int32_t targetScope, uint32_t mask, bool enable);
};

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

struct TrafficVehicle {
    TrafficSlot *m_slot; // +0x00
};

struct TrafficActiveLink {
    TrafficActiveLink *m_prev; // +0x00
    TrafficActiveLink *m_next; // +0x04
};

struct TrafficActiveNode : public TrafficActiveLink {
    TrafficVehicle *m_value; // +0x08
};

struct TrafficActiveVehicleList50 {
    TrafficActiveNode *m_poolFreeHead; // +0x000
    uint32_t           m_freeCount;    // +0x004
    uint32_t           m_activeCount;  // +0x008
    TrafficActiveNode  m_nodes[50];    // +0x00C (50 * 12 = 0x258)
    TrafficActiveLink  m_sentinel;     // +0x264
};

class TrafficLaneTrack {
public:
    uint8_t                    m_pad_000[0x4C8];
    TrafficActiveVehicleList50 m_activeVehicles; // +0x4C8 (sentinel @ +0x72C)
    uint8_t                    m_pad_734[0xC8];

    bool UnlinkVehicleFromActiveList(TrafficSlot *slot);
};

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

class LuaMat44f {
public:
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;

    void SetTransposedScalars(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33);
};

DSF_LAYOUT_ASSERT(sizeof(LuaMat44f) == 0x40, lua_mat44_size);

#endif // DSF_AIVEHICLETRAFFICLEAVES_H
