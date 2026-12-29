#ifndef DSF_DECOMP_REPLAY_VEHICLE_H
#define DSF_DECOMP_REPLAY_VEHICLE_H

#include "dsf_decomp.h"
#include "replay/ReplayVehicleEffects.h"
#include <stddef.h>
#include <string.h>

struct FloatInVec {
    float v;
    FloatInVec(float f) : v(f) {}
    operator float() const { return v; }
};

struct Vec3f {
    float x;
    float y;
    float z;

    inline void Set(FloatInVec vx, FloatInVec vy, FloatInVec vz) {
        x = vx;
        y = vy;
        z = vz;
    }
};

inline Vec3f MakeVec3(float x, float y, float z) {
    Vec3f v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

inline Vec4f MakeVec4(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

inline PackedVec4 PackVec4(const Vec4f &v) {
    PackedVec4 p;
    p.x = v.x;
    p.y = v.y;
    p.z = v.z;
    p.w = v.w;
    return p;
}

struct Mat34f {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
};

class GameVehicle;

struct ReplayPackedTransform {
    PackedVec4 m_rot;
    Vec3f      m_pos;

    void ToMatrix(Mat44f *outMat) const;
    void PackFromQuatPos(const Mat34f *rot, const Vec4f *pos);
    void PackFromMatrix(const Mat44f *mat);
};

struct ReplayVehicleSample {
    ReplayPackedTransform m_transform;       // +0x00
    uint32_t              m_replayVehicleId; // +0x1C
    float                 m_timestamp;       // +0x20
    int16_t               m_engineRpm;       // +0x24
    int16_t               m_steeringQ15;     // +0x26
    uint8_t               m_throttle;        // +0x28
    uint8_t               m_brake;           // +0x29
    uint8_t               m_lightMask;       // +0x2A
    uint8_t               m_gearAndFlags;    // +0x2B

    ReplayVehicleSample();
};

struct ReplayVehicleRecord {
    ReplayVehicleSample m_prevSample;  // +0x00
    ReplayVehicleSample m_currSample;  // +0x2C
    GameVehicle        *m_gameVehicle; // +0x58
    bool8_t             m_teleported;  // +0x5C
    uint8_t             m_pad_5D[3];   // +0x5D
};

struct ReplayVehicleEffectKey {
    uint32_t m_replayVehicleId;
    uint32_t m_effectId;

    ReplayVehicleEffectKey(uint32_t vid, uint32_t eid)
        : m_replayVehicleId(vid), m_effectId(eid) {}
};

struct ReplayVehicleEffectsBuffer {
    int32_t             m_count;
    ReplayVehicleEffect m_entries[64];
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
        bool operator!=(const Iterator &rhs) const { return m_node != rhs.m_node; }
        bool operator==(const Iterator &rhs) const { return m_node == rhs.m_node; }
    };

    struct InsertResult {
        Node   *first;
        bool8_t second;
        uint8_t pad[3];
    };

    struct Index {
        Node *m_buckets[NumBuckets];
        Node *m_iterHead;
    };

    typedef char assert_index_head[offsetof(Index, m_iterHead) == NumBuckets * sizeof(Node *) ? 1 : -1];
    typedef char assert_index_size[sizeof(Index) == (NumBuckets + 1) * sizeof(Node *) ? 1 : -1];

    void    *m_poolFreeHead;
    uint32_t m_poolFreeCount;
    uint32_t m_activeCount;
    uint8_t  m_nodesStorage[Capacity * sizeof(Node)];
    Index    m_index;
    uint32_t m_reserved;

    void Init() {
        m_poolFreeHead = m_nodesStorage;
        m_poolFreeCount = 0;
        m_activeCount = 0;
        memset(&m_index, 0, sizeof(m_index));
    }

    static Iterator MakeIter(Node *n) {
        Iterator it;
        it.m_node = n;
        return it;
    }

    Iterator begin() const { return MakeIter(m_index.m_iterHead); }
    Iterator end() const { return MakeIter(0); }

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

    Iterator FindNode(const K &key) const;
    Iterator EraseNode(Iterator it);
    InsertResult Insert(const ValuePair &pair);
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

    struct InsertResult {
        Iterator first;
        bool     second;

        InsertResult(Iterator it, bool s) : first(it), second(s) {}
    };

    __declspec(noinline) Node *AllocNode(const ValuePair &val);
    Iterator EraseNode(Iterator it);
    InsertResult Insert(const ValuePair &val);
};

template <typename T, int Capacity>
struct FixedVector {
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_count;

    T *data() { return reinterpret_cast<T *>(m_storage); }
    const T *data() const { return reinterpret_cast<const T *>(m_storage); }
    T *begin() { return data(); }
    T *end() { return data() + m_count; }

    struct Iterator {
        T *m_ptr;
    };
};

// 4-byte POD iterator: returned in EAX by __cdecl, returned via hidden sret by __thiscall!
struct EffectListIterator {
    ReplayVehicleEffectLink *m_node;
    bool operator!=(const EffectListIterator &rhs) const { return m_node != rhs.m_node; }
    EffectListIterator &operator++() { m_node = m_node->next; return *this; }
    ReplayVehicleEffect &operator*() const { return static_cast<ReplayVehicleEffectNode *>(m_node)->value; }
};

inline EffectListIterator MakeEffectIter(ReplayVehicleEffectLink *n) {
    EffectListIterator it;
    it.m_node = n;
    return it;
}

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

struct FixedPoolEffectsList : ReplayEffectsPoolList {
    void Init() {
        m_poolFreeHead = m_nodesStorage;
        m_poolFreeCount = 0;
        m_activeCount = 0;
        m_sentinel.next = &m_sentinel;
        m_sentinel.prev = &m_sentinel;
    }

    EffectListIterator begin() { return MakeEffectIter(m_sentinel.next); }
    EffectListIterator end() { return MakeEffectIter(&m_sentinel); }
    Link *end_node() { return &m_sentinel; }

    EffectListIterator EraseRange(EffectListIterator first, EffectListIterator last);

    EffectListIterator erase(EffectListIterator it) {
        Node *node = static_cast<Node *>(it.m_node);
        Link *prev = node->prev;
        Link *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->nextFree = m_poolFreeHead;
        ++m_poolFreeCount;
        --m_activeCount;
        m_poolFreeHead = node;
        return MakeEffectIter(next);
    }
};

extern void __cdecl ReplayLog_WriteError(const char *fileCtx, const char *fmt, ...);

extern Mat34f *__cdecl Mat34_UnpackTwoAxisCompressed(Mat34f *outMat34, const Vec4f *packedRot);
extern Mat44f *__cdecl Mat4_ComposeFromMat34AndPos(Mat44f *outMat, const Mat34f *mat34, const Vec4f *pos);
extern Vec4f   __cdecl Mat3x3_ToQuaternion(const Mat34f &mat34);
extern Vec4f   __cdecl Mat4_ExtractQuaternion(const Mat44f &mat);

extern void __cdecl ReplayVehicleRecord_CaptureSample(ReplayVehicleRecord *rec, float timestamp);
extern void __cdecl ReplayVehicleRecord_InterpolateAndApply(ReplayVehicleRecord *rec, float playbackTime);

extern Mat44f *__cdecl ReplayTransform_ComposeMatrix(Mat44f *outMat, const Vec4f *packedRot, const Vec4f *pos);

class ReplayVehicleManager {
public:
    typedef FixedHashMap<uint32_t, uint32_t, 768, 769>            IdMap;
    typedef FixedHashMap<uint32_t, ReplayVehicleRecord, 768, 769> ActiveMap;
    typedef ReplayFixedHashMap<uint32_t, ReplayVehicleSample, 768, 769> PendingMap;
    typedef FixedVector<ReplayVehicleSample, 768>                 DestroyedList;
    typedef ReplayVehicleEffectNode                               EffectNode;

    uint32_t             m_nextVehicleId;    // +0x0000
    IdMap                m_uidToRvid;        // +0x0004
    IdMap                m_rvidToUid;        // +0x3C1C
    ActiveMap            m_activeVehicles;   // +0x7834
    FixedPoolEffectsList m_effectsList;      // +0x1C84C
    PendingMap           m_pendingSamples;   // +0x1D360
    DestroyedList        m_destroyedSamples; // +0x28778

    ReplayVehicleManager();
    void CopyEffectsList(ReplayVehicleEffectsBuffer *outBuf) const;
    void MarkVehicleTeleported(uint32_t replayVehicleId);
    uint32_t FindReplayIdByUid(uint32_t uid) const;
    void GetCurrentSample(uint32_t replayVehicleId, ReplayVehicleSample *outSample) const;
    void CollectActiveIds(FixedVector<uint32_t, 768> *outIds) const;
    uint32_t AllocNextId();
    void RemoveEffectEntry(uint32_t replayVehicleId, uint32_t effectId);
    void UpdateEffectVec4(uint32_t replayVehicleId, uint32_t effectId, const Vec4f *val);
    void UpdateEffectParam(uint32_t replayVehicleId, uint32_t effectId, float param);
    uint32_t CollectAllSamples(float timestamp, ReplayVehicleSample *outSamples);
    void InterpolateAll(float playbackTime);
    void IngestSamples(const ReplayVehicleSample *samples, uint32_t count);
    uint32_t RegisterLiveVehicle(GameVehicle *veh, float timestamp);
    void RemoveEffectsForVehicle(uint32_t replayVehicleId);
    void ShutdownCheck();

    __declspec(noinline) EffectListIterator FindEffectByKey(const ReplayVehicleEffectKey &key);
    ActiveMap::Iterator InsertMappings(uint32_t replayVehicleId, GameVehicle *veh);
    void ClearAll();
};

class ReplaySystemSpike {
public:
    uint8_t              m_pad_00[0x12D68];
    ReplayVehicleManager m_vehicleManager; // +0x12D68

    ReplayVehicleManager *GetVehicleManager();
};

// Compile-time layout assertions (C++98 compatible)
typedef char assert_sample_size[sizeof(ReplayVehicleSample) == 0x2C ? 1 : -1];
typedef char assert_record_size[sizeof(ReplayVehicleRecord) == 0x60 ? 1 : -1];
typedef char assert_effect_size[sizeof(ReplayVehicleEffect) == 0x24 ? 1 : -1];
typedef char assert_idmap_size[sizeof(ReplayVehicleManager::IdMap) == 0x3C18 ? 1 : -1];
typedef ReplayVehicleManager::ActiveMap::Node ReplayActiveNode;
typedef ReplayVehicleManager::ActiveMap::ValuePair ReplayActiveEntry;
typedef char assert_active_entry_offset[offsetof(ReplayActiveNode, m_entry) == 8 ? 1 : -1];
typedef char assert_active_value_offset[offsetof(ReplayActiveEntry, second) == 4 ? 1 : -1];
typedef char assert_active_entry_size[sizeof(ReplayActiveEntry) == 0x64 ? 1 : -1];
typedef char assert_actmap_size[sizeof(ReplayVehicleManager::ActiveMap) == 0x15018 ? 1 : -1];
#define REPLAY_EFFECT_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
REPLAY_EFFECT_STATIC_ASSERT(sizeof(ReplayVehicleEffectLink) == 8, assert_effect_link_size);
REPLAY_EFFECT_STATIC_ASSERT(sizeof(ReplayEffectsPoolList) == 0xB14, assert_effect_pool_size);
REPLAY_EFFECT_STATIC_ASSERT(sizeof(ReplayVehicleEffectNode) == 0x2C, assert_effect_node_size);
REPLAY_EFFECT_STATIC_ASSERT(sizeof(FixedPoolEffectsList) == 0x0B14, assert_efflist_size);
#undef REPLAY_EFFECT_STATIC_ASSERT
typedef char assert_pendmap_size[sizeof(ReplayVehicleManager::PendingMap) == 0xB418 ? 1 : -1];
typedef char assert_destlist_size[sizeof(ReplayVehicleManager::DestroyedList) == 0x8404 ? 1 : -1];
typedef char assert_mgr_size[sizeof(ReplayVehicleManager) == 0x30B7C ? 1 : -1];

#define DSF_REPLAY_VEHICLE_STATIC_ASSERT(cond, name) typedef char dsf_replay_vehicle_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_VEHICLE_STATIC_ASSERT(sizeof(Mat34f) == 0x30, Mat34f_size);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(Mat34f, row0) == 0, Mat34f_row0);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(Mat34f, row1) == 0x10, Mat34f_row1);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(Mat34f, row2) == 0x20, Mat34f_row2);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(sizeof(ReplayPackedTransform) == 0x1C, ReplayPackedTransform_size);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayPackedTransform, m_rot) == 0, ReplayPackedTransform_m_rot);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayPackedTransform, m_pos) == 0x10, ReplayPackedTransform_m_pos);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(sizeof(ReplayVehicleSample) == 0x2C, ReplayVehicleSample_size);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleSample, m_replayVehicleId) == 0x1C, ReplayVehicleSample_m_replayVehicleId);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleSample, m_timestamp) == 0x20, ReplayVehicleSample_m_timestamp);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleSample, m_gearAndFlags) == 0x2B, ReplayVehicleSample_m_gearAndFlags);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(sizeof(ReplayVehicleRecord) == 0x60, ReplayVehicleRecord_size);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleRecord, m_prevSample) == 0, ReplayVehicleRecord_m_prevSample);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleRecord, m_currSample) == 0x2C, ReplayVehicleRecord_m_currSample);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleRecord, m_gameVehicle) == 0x58, ReplayVehicleRecord_m_gameVehicle);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleRecord, m_teleported) == 0x5C, ReplayVehicleRecord_m_teleported);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(sizeof(ReplayVehicleManager) == 0x30B7C, ReplayVehicleManager_size);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleManager, m_activeVehicles) == 0x7834, ReplayVehicleManager_m_activeVehicles);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleManager, m_effectsList) == 0x1C84C, ReplayVehicleManager_m_effectsList);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleManager, m_pendingSamples) == 0x1D360, ReplayVehicleManager_m_pendingSamples);
DSF_REPLAY_VEHICLE_STATIC_ASSERT(offsetof(ReplayVehicleManager, m_destroyedSamples) == 0x28778, ReplayVehicleManager_m_destroyedSamples);
#undef DSF_REPLAY_VEHICLE_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_VEHICLE_H
