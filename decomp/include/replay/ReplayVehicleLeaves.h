#ifndef DSF_REPLAYVEHICLELEAVES_H
#define DSF_REPLAYVEHICLELEAVES_H

#include "dsf_decomp.h"
#include "replay/ReplayPackedTypes.h"
#include "common/ScalarFloatInVec.h"
#include "common/Vec3f.h"
#include "common/Mat34f.h"
#include "vehicle/GameVehicleHandle.h"
#include <stddef.h>
#include <string.h>

inline Vec4f MakeVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

class GameVehicle {
public:
    uint8_t  m_pad_000[0x5B0];
    uint32_t m_uid; // +0x5B0
};

struct DynamicVehicleMat44 : public Mat44f {
    void SetIdentity();
};

struct DynamicVehicleState {
    Vec4f    m_position;  // +0x00..+0x0F
    Mat34f   m_basis;     // +0x10..+0x3F
    Vec4f    m_linearVel; // +0x40..+0x4F
    Vec4f    m_angularVel;// +0x50..+0x5F
    float    m_scalar60;  // +0x60
    float    m_scalar64;  // +0x64
    float    m_scalar68;  // +0x68
    float    m_scalar6C;  // +0x6C
    uint32_t m_flags70;   // +0x70
    float    m_scalar74;  // +0x74
    float    m_scalar78;  // +0x78
    bool8_t  m_flag7C;    // +0x7C
    bool8_t  m_flag7D;    // +0x7D
    bool8_t  m_flag7E;    // +0x7E
    uint8_t  m_pad_7F;    // +0x7F
    uint32_t m_field80;   // +0x80

    DynamicVehicleState();
};

struct ReplayVehicleSampleLeaf {
    ReplayPackedTransform m_transform;       // +0x00
    uint32_t              m_replayVehicleId; // +0x1C
    float                 m_timestamp;       // +0x20
    int16_t               m_engineRpm;       // +0x24
    int16_t               m_steeringQ15;     // +0x26
    uint8_t               m_throttle;        // +0x28
    uint8_t               m_brake;           // +0x29
    uint8_t               m_lightMask;       // +0x2A
    uint8_t               m_gearAndFlags;    // +0x2B

    // Defined in same TU as 0x00749550 (decomp/src/replay/replay_vehicle.cpp)
    // so VC9 inlines it into ReplayVehicleManager::InsertMappings (0x0074A600).
    inline ReplayVehicleSampleLeaf() {
        m_replayVehicleId = 0xFFFFFFFFu;
        m_timestamp = 0.0f;
        m_engineRpm = 0;
        m_steeringQ15 = 0;
        m_throttle = 0;
        m_brake = 0;
        m_lightMask = 0;
        m_gearAndFlags = 0;
    }
};

// Note: __declspec(align(4)) preserves identical sizeof(0x60)/offsetof/COFF mangling
// while preventing VC9 from promoting stack-local `rec` in InsertMappings to 8-byte alignment.
struct __declspec(align(4)) ReplayVehicleRecord {
    ReplayVehicleSampleLeaf m_prevSample;  // +0x00
    ReplayVehicleSampleLeaf m_currSample;  // +0x2C
    GameVehicle        *m_gameVehicle; // +0x58
    bool8_t             m_teleported;  // +0x5C
    uint8_t             m_pad_5D[3];   // +0x5D
};

// Note: PC 1.04 0x0074A940 writes a single byte at +0x20 (`mov byte ptr [esp+0x40], dl`),
// refining ReplayVehicleEffects.h `uint32_t m_unk20` -> `bool8_t m_flag20; uint8_t m_pad_21[3]`.
struct ReplayVehicleEffect {
    uint32_t   m_replayVehicleId; // +0x00
    PackedVec4 m_vec4;            // +0x04
    uint32_t   m_effectId;        // +0x14
    uint32_t   m_unk18;           // +0x18
    float      m_param;           // +0x1C
    bool8_t    m_flag20;          // +0x20
    uint8_t    m_pad_21[3];       // +0x21..+0x23
};

struct ReplayVehicleEffectNode;

template <>
struct IntrusiveNode<ReplayVehicleEffect> {
    union {
        IntrusiveNode           *prev;
        ReplayVehicleEffectNode *nextFree;
    };
    IntrusiveNode *next;
};

typedef IntrusiveNode<ReplayVehicleEffect> ReplayVehicleEffectLink;

struct ReplayVehicleEffectNode : ReplayVehicleEffectLink {
    ReplayVehicleEffect value;
};

struct ReplayEffectsPoolList {
    typedef ReplayVehicleEffectNode Node;
    typedef ReplayVehicleEffectLink Link;

    Node     *m_poolFreeHead;
    uint32_t  m_poolFreeCount;
    uint32_t  m_activeCount;
    Node      m_nodesStorage[64];
    Link      m_sentinel;

    Link *PushBack(const ReplayVehicleEffect &val);
};

template <typename K, typename V>
struct FixedHashPair {
    K first;
    V second;

    FixedHashPair(const K &k, const V &v) : first(k), second(v) {}
};

template <typename K, typename V>
struct FixedHashNode {
    FixedHashNode<K, V> *m_bucketNext;
    FixedHashNode<K, V> *m_iterNext;
    FixedHashPair<K, V>  m_entry;
};

template <typename K, typename V, int Capacity, int NumBuckets>
struct FixedHashMap {
    typedef FixedHashNode<K, V> Node;
    typedef FixedHashPair<K, V> ValuePair;

    struct Iterator {
        Node *m_node;
    };

    struct Index {
        Node *m_buckets[NumBuckets];
        Node *m_iterHead;
    };

    void    *m_poolFreeHead;
    uint32_t m_poolFreeCount;
    uint32_t m_activeCount;
    uint8_t  m_nodesStorage[Capacity * sizeof(Node)];
    Index    m_index;
    uint32_t m_reserved;

    static Iterator MakeIter(Node *n) {
        Iterator it;
        it.m_node = n;
        return it;
    }

    Iterator find_inline(const K &key) const {
        K k = key;
        Node *node = m_index.m_buckets[k % static_cast<uint32_t>(NumBuckets)];
        while (node != 0) {
            if (node->m_entry.first == k) {
                break;
            }
            node = node->m_bucketNext;
        }
        return MakeIter(node);
    }
};

template <typename K, typename V, int Capacity, int NumBuckets>
struct ReplayFixedHashMap : FixedHashMap<K, V, Capacity, NumBuckets> {
    typedef FixedHashNode<K, V> Node;
    typedef FixedHashPair<K, V> ValuePair;

    struct Iterator {
        Node *m_node;
        Iterator() {}
        Iterator(Node *n) : m_node(n) {}
        bool operator!=(const Iterator &rhs) const { return m_node != rhs.m_node; }
        bool operator==(const Iterator &rhs) const { return m_node == rhs.m_node; }
    };

    // Note: __declspec(align(8)) preserves identical sizeof(8)/offsetof/COFF mangling
    // while matching VC9's `and esp, -8` frame layout in InsertMappings (0x0074A600).
    struct __declspec(align(8)) InsertResult {
        Iterator first;
        bool     second;

        InsertResult(Iterator it, bool s) : first(it), second(s) {}
    };

    __declspec(noinline) Node *AllocNode(const ValuePair &val);
    Iterator EraseNode(Iterator it);
    InsertResult Insert(const ValuePair &val);
};

typedef ReplayFixedHashMap<uint32_t, uint32_t, 768, 769>            ReplayVehicleIdMap;
typedef ReplayFixedHashMap<uint32_t, ReplayVehicleRecord, 768, 769> ReplayVehicleActiveMap;
typedef ReplayFixedHashMap<uint32_t, ReplayVehicleSampleLeaf, 768, 769> ReplayVehiclePendingMap;

template <typename T, int Capacity>
struct FixedVector {
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_count;
};

class ReplayVehicleManager {
public:
    typedef ReplayVehicleIdMap                    IdMap;
    typedef ReplayVehicleActiveMap                ActiveMap;
    typedef ReplayVehiclePendingMap               PendingMap;
    typedef FixedVector<ReplayVehicleSampleLeaf, 768> DestroyedList;

    uint32_t              m_nextVehicleId;    // +0x0000
    IdMap                 m_uidToRvid;        // +0x0004
    IdMap                 m_rvidToUid;        // +0x3C1C
    ActiveMap             m_activeVehicles;   // +0x7834
    ReplayEffectsPoolList m_effectsList;      // +0x1C84C
    PendingMap            m_pendingSamples;   // +0x1D360
    DestroyedList         m_destroyedSamples; // +0x28778

    void RemoveEffectEntry(uint32_t replayVehicleId, uint32_t effectId);

    GameVehicleHandle FindVehicleById(uint32_t replayVehicleId) const;
    ActiveMap::Iterator InsertMappings(uint32_t replayVehicleId, GameVehicle *veh);
    void AddOrReplaceEffect(
        uint32_t replayVehicleId,
        uint32_t effectId,
        float param,
        const Vec4f *vec4Val,
        uint32_t paramA,
        bool8_t flag);
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_uid) == 0x5B0, GameVehicle_uid);
DSF_LAYOUT_ASSERT(sizeof(DynamicVehicleState) == 0x84, DynamicVehicleState_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_basis) == 0x10, DynamicVehicleState_basis);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_linearVel) == 0x40, DynamicVehicleState_linearVel);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_angularVel) == 0x50, DynamicVehicleState_angularVel);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_flags70) == 0x70, DynamicVehicleState_flags70);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_flag7C) == 0x7C, DynamicVehicleState_flag7C);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleState, m_field80) == 0x80, DynamicVehicleState_field80);
DSF_LAYOUT_ASSERT(sizeof(ReplayPackedTransform) == 0x1C, ReplayPackedTransform_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayPackedTransform, m_pos) == 0x10, ReplayPackedTransform_pos);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleSampleLeaf) == 0x2C, ReplayVehicleSampleLeaf_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleRecord) == 0x60, ReplayVehicleRecord_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleEffect) == 0x24, ReplayVehicleEffect_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayVehicleEffect, m_flag20) == 0x20, ReplayVehicleEffect_flag20);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleIdMap) == 0x3C18, ReplayVehicleIdMap_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleActiveMap) == 0x15018, ReplayVehicleActiveMap_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayEffectsPoolList) == 0x0B14, ReplayEffectsPoolList_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayVehicleManager) == 0x30B7C, ReplayVehicleManager_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayVehicleManager, m_uidToRvid) == 0x0004, Rvm_uidToRvid);
DSF_LAYOUT_ASSERT(offsetof(ReplayVehicleManager, m_rvidToUid) == 0x3C1C, Rvm_rvidToUid);
DSF_LAYOUT_ASSERT(offsetof(ReplayVehicleManager, m_activeVehicles) == 0x7834, Rvm_activeVehicles);
DSF_LAYOUT_ASSERT(offsetof(ReplayVehicleManager, m_effectsList) == 0x1C84C, Rvm_effectsList);

#endif // DSF_REPLAYVEHICLELEAVES_H
