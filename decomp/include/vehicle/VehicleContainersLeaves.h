#ifndef DSF_VEHICLECONTAINERSLEAVES_H
#define DSF_VEHICLECONTAINERSLEAVES_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/OBB.h"
#include <new>
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;

// Handle with non-trivial reset destructor matching 0x008CC0E0 (mov dword ptr [ecx], 0; ret)
struct HeapVehicleHandle {
    GameVehicle *m_ptr;

    HeapVehicleHandle() : m_ptr(0) {}
    HeapVehicleHandle(const HeapVehicleHandle &o) : m_ptr(o.m_ptr) {}
    HeapVehicleHandle &operator=(const HeapVehicleHandle &o) {
        m_ptr = o.m_ptr;
        return *this;
    }
    ~HeapVehicleHandle();
};

struct VehiclePriorityPair {
    HeapVehicleHandle m_vehicle; // +0x00
    uint32_t          m_key;     // +0x04

    bool operator<(const VehiclePriorityPair &rhs) const {
        return m_key < rhs.m_key;
    }
};

struct VehiclePriorityPairIter {
    VehiclePriorityPair *m_ptr;
    VehiclePriorityPair &operator*() const { return *m_ptr; }
    VehiclePriorityPairIter operator+(int32_t n) const {
        VehiclePriorityPairIter r;
        r.m_ptr = m_ptr + n;
        return r;
    }
};

void __cdecl PairArray8_PushHeap(
    VehiclePriorityPairIter first,
    int32_t holeIdx,
    int32_t topIdx,
    VehiclePriorityPair val);

// 16-byte hash map node / pair template (Cap=48/Buckets=53 or Cap=16/Buckets=17)
template <typename V>
struct VehicleHashPair {
    uint32_t first;
    V        second;

    VehicleHashPair() {}
    VehicleHashPair(uint32_t k, const V &v) : first(k), second(v) {}
};

template <typename V>
struct VehicleHashNode {
    VehicleHashNode<V> *m_bucketNext; // +0x00
    VehicleHashNode<V> *m_iterNext;   // +0x04
    VehicleHashPair<V>  m_entry;      // +0x08
};

template <typename V, int Capacity, int NumBuckets>
struct VehicleFixedHashMap {
    typedef VehicleHashNode<V> Node;
    typedef VehicleHashPair<V> ValuePair;

    struct Iterator {
        Node *m_node;
        Iterator() {}
        Iterator(Node *n) : m_node(n) {}
    };

    struct InsertResult {
        Iterator first;
        bool     second;
        InsertResult(Iterator it, bool inserted) : first(it), second(inserted) {}
    };

    struct Index {
        Node *m_buckets[NumBuckets];
        Node *m_iterHead;
    };

    Node     *m_poolFreeHead;
    uint32_t  m_poolFreeCount;
    uint32_t  m_activeCount;
    Node      m_nodes[Capacity];
    Index     m_index;
    uint32_t  m_reserved;

    __declspec(noinline) Node *AllocNode(const ValuePair &val) {
        Node *node = m_poolFreeHead;
        ValuePair *dst = &node->m_entry;
        if (m_poolFreeCount != 0) {
            Node *nextFree = node->m_bucketNext;
            if (dst != 0) {
                *dst = val;
            }
            --m_poolFreeCount;
            ++m_activeCount;
            m_poolFreeHead = nextFree;
            return node;
        }
        if (dst != 0) {
            *dst = val;
        }
        ++m_poolFreeHead;
        ++m_activeCount;
        return node;
    }

    Iterator Erase(Iterator it);
    Iterator Find(const uint32_t &key) const;
    V *FindOrInsert(const uint32_t &key);
    InsertResult Insert(const ValuePair &kv);
};

typedef VehicleFixedHashMap<GameVehicle *, 48, 53> VehicleHashMap53;
typedef VehicleFixedHashMap<uint32_t, 16, 17>         VehicleHashMap17;

// 12-byte node fixed pool list (PushBack instantiations at 0x008CA3D0, 0x008CA660, 0x008CA770, 0x008CA970)
template <typename T, int Capacity>
struct VehicleFixedPoolList12 {
    IntrusiveNode<T>         *m_freeHead;
    uint32_t                  m_freeCount;
    uint32_t                  m_activeCount;
    IntrusiveNode<T>          m_nodes[Capacity];
    IntrusiveListSentinel<T>  m_sentinel;

    IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(&m_sentinel);
    }

    const IntrusiveNode<T> *End() const {
        return reinterpret_cast<const IntrusiveNode<T> *>(&m_sentinel);
    }

    void PushBack(const T &val);
    void PopFront();
    void CopyFrom(const VehicleFixedPoolList12 &source);
    void RemoveValue(const T &val);

    __forceinline void AppendValue(const T &val) {
        IntrusiveNode<T> *node = m_freeHead;
        T *dst = &node->value;
        if (m_freeCount) {
            IntrusiveNode<T> *nextFree = node->prev;
            if (dst) *dst = val;
            --m_freeCount;
            m_freeHead = nextFree;
        } else {
            if (dst) *dst = val;
            ++m_freeHead;
        }
        ++m_activeCount;
        IntrusiveNode<T> *end = End();
        node->prev = end->prev;
        node->next = end;
        end->prev->next = node;
        end->prev = node;
    }
};

// 16-byte node sorted KeyedMap (EqualRange instantiations at 0x008CA880, 0x008CA8D0, 0x008CA920)
struct VehicleKeyedMapEntry {
    uint32_t m_key;
    void    *m_value;
};

struct VehicleKeyedMapNode {
    VehicleKeyedMapNode *m_prev;
    VehicleKeyedMapNode *m_next;
    VehicleKeyedMapEntry m_entry;
};

struct VehicleKeyedMapSentinel {
    VehicleKeyedMapNode *m_prev;
    VehicleKeyedMapNode *m_next;
};

struct VehicleKeyedMapRange {
    VehicleKeyedMapNode *first;
    VehicleKeyedMapNode *second;
};

template <int Capacity>
struct VehicleKeyedMap16 {
    VehicleKeyedMapNode     *m_freeHead;
    uint32_t                 m_freeCount;
    uint32_t                 m_activeCount;
    VehicleKeyedMapNode      m_nodes[Capacity];
    VehicleKeyedMapSentinel  m_sentinel;
    uint32_t                 m_reserved;

    const VehicleKeyedMapNode *End() const {
        return reinterpret_cast<const VehicleKeyedMapNode *>(&m_sentinel);
    }

    VehicleKeyedMapRange EqualRange(const uint32_t &key) const;
};

// Layout-compatible view of VehicleRenderVisualState (GameVehicleKinematics.h, sizeof == 0x400)
struct TowedRenderBounds {
    Mat44f   m_renderWorldMatrix; // +0x000 (center = row3 at +0x030..+0x03F)
    uint8_t  m_pad_040[0x394];    // +0x040..+0x3D3
    float    m_length;            // +0x3D4
    uint8_t  m_pad_3D8[0x28];     // +0x3D8..+0x3FF

    void BuildBoundingCube(OBB *outBox) const;
};

// Ambient traffic set-diff adapters (0x008CAEC0, 0x008CAF30)
// Emits native COMDAT vtables matching 0x00E3A658 and 0x00E3A664 with zero external vtable symbols.
struct AmbientAdapterVehicleArray {
    uint32_t m_entries[16]; // +0x00
    uint32_t m_count;       // +0x40

    AmbientAdapterVehicleArray() : m_count(0) {}
};

class AmbientTrafficSetAdapterBase {
public:
    virtual ~AmbientTrafficSetAdapterBase() {}
    virtual void OnEnter(GameVehicle *veh) { (void)veh; }
    virtual void OnExit(GameVehicle *veh) { (void)veh; }

    AmbientAdapterVehicleArray m_array; // +0x04
};

class AmbientAlertEffectAdapter : public AmbientTrafficSetAdapterBase {
public:
    AmbientAlertEffectAdapter(const VehicleKeyedMap16<16> *alertEffectMap);
    virtual ~AmbientAlertEffectAdapter() {}
    virtual void OnEnter(GameVehicle *veh) { (void)veh; }
    virtual void OnExit(GameVehicle *veh) { (void)veh; }
};

class AmbientPoolEffectAdapter : public AmbientTrafficSetAdapterBase {
public:
    AmbientPoolEffectAdapter(const VehicleFixedPoolList12<GameVehicle *, 16> *ambientPoolList);
    virtual ~AmbientPoolEffectAdapter() {}
    virtual void OnEnter(GameVehicle *veh) { (void)veh; }
    virtual void OnExit(GameVehicle *veh) { (void)veh; }
};

DSF_LAYOUT_ASSERT(sizeof(OBB) == 0x40, OBB_size);
DSF_LAYOUT_ASSERT(sizeof(HeapVehicleHandle) == 4, HeapVehicleHandle_size);
DSF_LAYOUT_ASSERT(sizeof(VehiclePriorityPair) == 8, VehiclePriorityPair_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPair, m_key) == 4, VehiclePriorityPair_key);
DSF_LAYOUT_ASSERT(sizeof(VehicleHashMap53) == 0x3E8, VehicleHashMap53_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleHashMap53, m_index) == 0x30C, VehicleHashMap53_buckets);
DSF_LAYOUT_ASSERT(sizeof(VehicleHashMap17) == 0x158, VehicleHashMap17_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleHashMap17, m_index) == 0x10C, VehicleHashMap17_buckets);
typedef VehicleFixedPoolList12<GameVehicle *, 40>  VehiclePoolList40;
typedef VehicleFixedPoolList12<GameVehicle *, 175> VehiclePoolList175;
typedef VehicleFixedPoolList12<GameVehicle *, 700> VehiclePoolList700;
typedef VehicleFixedPoolList12<float, 40>          FloatPoolList40;
typedef VehicleFixedPoolList12<int32_t, 45> ProviderPool45;
DSF_LAYOUT_ASSERT(offsetof(ProviderPool45, m_sentinel) == 0x228, provider_pool_sentinel);
typedef VehicleFixedPoolList12<GameVehicle *, 48>  VehiclePoolList48;
typedef VehicleFixedPoolList12<float, 48>          FloatPoolList48;
typedef VehicleFixedPoolList12<void *, 100>        PointerPoolList100;
typedef VehicleFixedPoolList12<float, 100>         FloatPoolList100;
typedef VehicleFixedPoolList12<uint16_t, 32>       PooledU16List32;

DSF_LAYOUT_ASSERT(offsetof(VehiclePoolList48, m_sentinel) == 0x24C, PoolList48_sentinel);
DSF_LAYOUT_ASSERT(offsetof(FloatPoolList48, m_sentinel) == 0x24C, PoolList48f_sentinel);
DSF_LAYOUT_ASSERT(offsetof(PointerPoolList100, m_sentinel) == 0x4BC, PoolList100_sentinel);
DSF_LAYOUT_ASSERT(offsetof(FloatPoolList100, m_sentinel) == 0x4BC, PoolList100f_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PooledU16List32) == 0x194, PooledU16List32_size);
DSF_LAYOUT_ASSERT(offsetof(PooledU16List32, m_sentinel) == 0x18C, PooledU16List32_sentinel);

DSF_LAYOUT_ASSERT(offsetof(VehiclePoolList40, m_sentinel) == 0x1EC, PoolList40_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehiclePoolList175, m_sentinel) == 0x840, PoolList175_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehiclePoolList700, m_sentinel) == 0x20DC, PoolList700_sentinel);
DSF_LAYOUT_ASSERT(offsetof(FloatPoolList40, m_sentinel) == 0x1EC, PoolList40f_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleKeyedMap16<16>, m_sentinel) == 0x10C, KeyedMap16_16_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleKeyedMap16<32>, m_sentinel) == 0x20C, KeyedMap16_32_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleKeyedMap16<48>, m_sentinel) == 0x30C, KeyedMap16_48_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TowedRenderBounds) == 0x400, TowedRenderBounds_size);
DSF_LAYOUT_ASSERT(offsetof(TowedRenderBounds, m_length) == 0x3D4, TowedRenderBounds_length);
DSF_LAYOUT_ASSERT(sizeof(AmbientAdapterVehicleArray) == 0x44, AmbientAdapterVehicleArray_size);
DSF_LAYOUT_ASSERT(offsetof(AmbientAdapterVehicleArray, m_count) == 0x40, AmbientAdapterVehicleArray_count);
DSF_LAYOUT_ASSERT(sizeof(AmbientAlertEffectAdapter) == 0x48, AmbientAlertEffectAdapter_size);
DSF_LAYOUT_ASSERT(sizeof(AmbientPoolEffectAdapter) == 0x48, AmbientPoolEffectAdapter_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(AmbientAlertEffectAdapter, m_array) == 0x04, AmbientAlertEffectAdapter_array);
DSF_LAYOUT_ASSERT(offsetof(AmbientPoolEffectAdapter, m_array) == 0x04, AmbientPoolEffectAdapter_array);
#endif

typedef VehicleFixedPoolList12<void *, 64> PointerPoolList64;
typedef VehicleFixedPoolList12<void *, 5> PointerPoolList5;

DSF_LAYOUT_ASSERT(offsetof(PointerPoolList64, m_sentinel) == 0x30C, pool64_sentinel);
DSF_LAYOUT_ASSERT(offsetof(PointerPoolList5, m_sentinel) == 0x48, pool5_sentinel);

#endif // DSF_VEHICLECONTAINERSLEAVES_H
