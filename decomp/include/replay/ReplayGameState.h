#ifndef DSF_DECOMP_REPLAY_GAME_STATE_H
#define DSF_DECOMP_REPLAY_GAME_STATE_H

#include "dsf_decomp.h"
#include "replay/ReplayVehicle.h"
#include "replay/ReplaySystem.h"
#include <stddef.h>
#include <string.h>

// ============================================================================
// Group A: ReplayVehicleManager containers (0x0074B070..0x0074B520)
// ============================================================================

typedef ReplayFixedHashMap<uint32_t, uint32_t, 768, 769>            ReplayVehicleIdMap;
typedef ReplayFixedHashMap<uint32_t, ReplayVehicleRecord, 768, 769> ReplayVehicleActiveMap;
typedef ReplayFixedHashMap<uint32_t, ReplayVehicleSample, 768, 769> ReplayVehiclePendingMap;

template <typename T>
__forceinline void ReplayVectorCopyShift(T *dst, T *last, T *first) {
    while (first != last) {
        *dst = *first;
        ++dst;
        ++first;
    }
}

template <typename T, int Capacity>
struct ReplayFixedVector {
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_count;

    struct Iterator {
        T *m_ptr;
        Iterator(T *p) : m_ptr(p) {}
    };

    T *end() { return reinterpret_cast<T *>(m_storage) + m_count; }
    Iterator Erase(Iterator pos);
};

typedef ReplayFixedVector<ReplayVehicleSample, 768> ReplayDestroyedSamplesVec;

// ============================================================================
// Group B: Format strings, snapshot head, getters (0x0074BE80..0x0074BF30)
// ============================================================================

const char *__cdecl ReplayFmt_GetCityPropSnapshotFormat();
const char *__cdecl ReplayFmt_GetBlastCloudSnapshotFormat();
const char *__cdecl ReplayFmt_GetMultiplayerSlotFormat();

#include "vehicle/VehicleDeformSnapshot.h"

struct ReplayVehicleSnapshotHeader {
    uint32_t m_words[4];

    ReplayVehicleSnapshotHeader() {
        memset(m_words, 0, sizeof(m_words));
    }
};

struct ReplayVehicleSnapshotDeformHead {
    ReplayVehicleSnapshotHeader m_header;   // +0x00..+0x0F
    uint32_t              m_word4;          // +0x10
    uint32_t              m_word5;          // +0x14
    uint8_t               m_pad_18[0x14];
    VehicleDeformSnapshot m_deform;         // +0x2C..+0x94
    uint8_t               m_pad_95[3];

    ReplayVehicleSnapshotDeformHead();
};

// Slot 0x8B points to ReplaySystem. Film Director state follows at +0x4EA10.
class ReplaySystemTail {
public:
    ReplaySystem m_system;                // +0x00000
    int32_t      m_filmDirectorCurState;  // +0x4EA10
    int32_t      m_filmDirectorNextState; // +0x4EA14

    uint8_t *GetMultiplayerState();
    ReplayTrafficSpoolerTracker *GetTrafficSpoolerTracker();
    ReplayStream *GetActiveStream();
    void TruncateSeekPointsFromTime(float t);
    void WriteAllClientKeyframes();
};

#include "cockpit/CharacterManager.h"

struct SkyDomeId {
    uint32_t m_id;
};

class SkyManager {
public:
    uint8_t   m_pad_00[0x34];
    SkyDomeId m_currentSkyDomeId; // +0x34

    SkyDomeId GetCurrentSkyDomeId() const;
};

// ============================================================================
// Group C: ReplayGameStateClient, ReplayPropMap, ByteSwap (0x0074BF40..0x0074F8F0)
// ============================================================================

struct EngineSlotRegistry {
    Engine *m_engine; // Startup snapshot of the engine pointer at +0.
    void **GetSlotPtr(int32_t slotIdx);
};

extern EngineSlotRegistry g_EngineSlotRegistry;

struct ReplaySystemRef {
    ReplaySystemTail *m_ptr;

    __forceinline ReplaySystemRef() {
        void **slot = g_EngineSlotRegistry.GetSlotPtr(0x8B);
        m_ptr = reinterpret_cast<ReplaySystemTail *>(*slot);
    }
    __forceinline ReplaySystemTail *operator->() const { return m_ptr; }
};

struct ReplaySystemPodRef {
    ReplaySystemTail *m_ptr;

    __forceinline void Init() {
        void **slot = g_EngineSlotRegistry.GetSlotPtr(0x8B);
        m_ptr = reinterpret_cast<ReplaySystemTail *>(*slot);
    }
    __forceinline ReplaySystemTail *operator->() const { return m_ptr; }
};

struct ReplayCtorUnusedScope8 {
    uint32_t m_reserved0;
    uint32_t m_reserved1;
};

#include "replay/ReplayEventEnvelope.h"

struct ReplayGameStateEvent : public ReplayEventEnvelope {
    uint32_t m_eventType; // +0x10 (first payload word following 16-byte envelope)
};

// Non-inlined placement operator new (Core_ReturnSecondArg @ 0x004082A0)
void *__cdecl operator new(size_t size, void *ptr);

struct PropHandleValue {
    uint32_t m_word0;
    uint32_t m_word1;
};

struct PropIdToHandleEntry {
    uint32_t        m_id;
    PropHandleValue m_handle;

    PropIdToHandleEntry &CopyFrom(const PropIdToHandleEntry &rhs);
};

struct PropHandleToIdEntry {
    uint32_t m_handle;
    uint32_t m_id;

    PropHandleToIdEntry &CopyFrom(const PropHandleToIdEntry &rhs);
};

struct PropIdToHandleNode {
    PropIdToHandleNode *m_bucketNext;
    PropIdToHandleNode *m_iterNext;
    PropIdToHandleEntry m_entry;
};

struct PropHandleToIdNode {
    PropHandleToIdNode *m_bucketNext;
    PropHandleToIdNode *m_iterNext;
    PropHandleToIdEntry m_entry;
};

struct ReplayPropMapIter {
    PropHandleToIdNode *m_node;

    PropHandleToIdEntry &operator*();
};

bool __cdecl ReplayPropMapIter_NotEqual(ReplayPropMapIter lhs, ReplayPropMapIter rhs);

struct ReplayPropIdToHandlePool {
    void    *m_poolFreeHead;
    uint32_t m_poolFreeCount;
    uint32_t m_activeCount;

    PropIdToHandleNode *AllocNode(const PropIdToHandleEntry &val);
};

struct ReplayPropHandleToIdPool {
    void    *m_poolFreeHead;
    uint32_t m_poolFreeCount;
    uint32_t m_activeCount;

    ReplayPropMapIter End() const;
    PropHandleToIdNode *AllocNode(const PropHandleToIdEntry &val);
};

// ByteSwap format providers and runtime swapper
extern void __cdecl ByteSwap_StructByFormat(void *data, uint32_t count, const char *fmt, uint32_t repeat);
extern const char *__cdecl ReplayFmt_GetGameStateFooterFormat();
extern const char *__cdecl ReplayFmt_GetVehicleSnapshotHeadFormat();
extern const char *__cdecl ReplayFmt_GetVehicleSampleFormat();
extern const char *__cdecl ReplayFmt_GetVehicleDeformationGridFormat();
extern const char *__cdecl ReplayFmt_GetVehicleGunTargetFormat();
extern const char *__cdecl ReplayFmt_GetVehicleEffectFormat();
extern const char *__cdecl ReplayFmt_GetSoundReplaceFormat();
extern const char *__cdecl ReplayFmt_GetRuntimePropSnapshotFormat();
extern const char *__cdecl ReplayMoodLayer_GetEndianSwapDescriptor();
extern const char *__cdecl ReplayFmt_GetMoodTailFormat();

// Layout assertions
typedef char assert_registry_engine_off[offsetof(EngineSlotRegistry, m_engine) == 0 ? 1 : -1];
typedef char assert_registry_sz[sizeof(EngineSlotRegistry) == 4 ? 1 : -1];
typedef char assert_replay_system_off[offsetof(ReplaySystemTail, m_system) == 0 ? 1 : -1];
typedef char assert_replay_director_off[offsetof(ReplaySystemTail, m_filmDirectorCurState) == 0x4EA10 ? 1 : -1];
typedef char assert_idmap_sz[sizeof(ReplayVehicleIdMap) == 0x3C18 ? 1 : -1];
typedef char assert_actmap_sz[sizeof(ReplayVehicleActiveMap) == 0x15018 ? 1 : -1];
typedef char assert_pendmap_sz[sizeof(ReplayVehiclePendingMap) == 0xB418 ? 1 : -1];
typedef char assert_destvec_sz[sizeof(ReplayDestroyedSamplesVec) == 0x8404 ? 1 : -1];
typedef char assert_effpool_sz[sizeof(ReplayEffectsPoolList) == 0x0B14 ? 1 : -1];
typedef char assert_prop_id_node_sz[sizeof(PropIdToHandleNode) == 0x14 ? 1 : -1];
typedef char assert_prop_h_node_sz[sizeof(PropHandleToIdNode) == 0x10 ? 1 : -1];
typedef char assert_gsclient_sz[sizeof(ReplayGameStateClient) == 0x28 ? 1 : -1];

#define DSF_REPLAY_GAME_STATE_STATIC_ASSERT(cond, name) typedef char dsf_replay_game_state_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(CharacterManagerSubobj, m_pedsEnabled) == 0x22421, ped_enabled);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(CharacterManagerSubobj, m_pedStateFlag22422) == 0x22422, ped_frozen);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(sizeof(ReplayVehicleSnapshotHeader) == 0x10, replay_vehicle_header_size);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplayVehicleSnapshotDeformHead, m_word4) == 0x10, ReplayVehicleSnapshotDeformHead_m_word4);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplayVehicleSnapshotDeformHead, m_word5) == 0x14, ReplayVehicleSnapshotDeformHead_m_word5);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplayVehicleSnapshotDeformHead, m_deform) == 0x2C, ReplayVehicleSnapshotDeformHead_m_deform);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplaySystemTail, m_system) == 0, ReplaySystemTail_m_system);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplaySystemTail, m_filmDirectorCurState) == 0x4EA10, ReplaySystemTail_m_filmDirectorCurState);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplaySystemTail, m_filmDirectorNextState) == 0x4EA14, ReplaySystemTail_m_filmDirectorNextState);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(CharacterManagerSubobj, m_pedDensityMultiplier) == 0x22340, CharacterManagerSubobj_m_pedDensityMultiplier);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(CharacterManagerSubobj, m_pedFlag22420) == 0x22420, CharacterManagerSubobj_m_pedFlag22420);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(SkyManager, m_currentSkyDomeId) == 0x34, SkyManager_m_currentSkyDomeId);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(sizeof(ReplayGameStateEvent) == 0x14, ReplayGameStateEvent_size);
DSF_REPLAY_GAME_STATE_STATIC_ASSERT(offsetof(ReplayGameStateEvent, m_eventType) == 0x10, ReplayGameStateEvent_m_eventType);
#undef DSF_REPLAY_GAME_STATE_STATIC_ASSERT

#endif // DSF_DECOMP_REPLAY_GAME_STATE_H
