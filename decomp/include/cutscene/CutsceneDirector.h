#ifndef DSF_DECOMP_CUTSCENE_DIRECTOR_H
#define DSF_DECOMP_CUTSCENE_DIRECTOR_H

#include "common/dsf_integer_types.h"
#include "cutscene/CutscenePtrHandle.h"
#include <stddef.h>

#define DSF_CD_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

class CutsceneScene;
class GameVehicle;
struct GameVehicleCopyHandle;

typedef PtrHandle<CutsceneScene> CutsceneScenePtr;

#include "common/KeyedMapPair.h"

// The insert routines take typed list positions, including the two-link end
// sentinel. Only a non-end position has a key and a payload.
struct CutsceneMapLink;
template <typename K, typename V>
struct KeyedMapNode {
    CutsceneMapLink *prev;
    CutsceneMapLink *next;
};

// Both insert APIs need a live position object, including at the sentinel.
// The scene position adds no state to the shared two-link prefix.
template <>
struct KeyedMapNode<int32_t, CutsceneScenePtr> : KeyedMapNode<int32_t, int32_t> {};

struct CutsceneMapLink : KeyedMapNode<int32_t, CutsceneScenePtr> {};

// The sentinel is just a link. Only downcast after excluding it.
struct CutsceneMapEntry : CutsceneMapLink {
    int32_t key;
    union {
        int32_t callbackRef;
        CutsceneScene *scenePtr;
    };
};

typedef KeyedMapNode<int32_t, int32_t> CutsceneCallbackLinks;
typedef KeyedMapNode<int32_t, CutsceneScenePtr> CutsceneSceneLinks;
DSF_CD_STATIC_ASSERT(offsetof(CutsceneCallbackLinks, next) == 4, dir_callback_next);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneSceneLinks, next) == 4, dir_scene_next);
DSF_CD_STATIC_ASSERT(sizeof(CutsceneMapLink) == 8, dir_map_link);
DSF_CD_STATIC_ASSERT(sizeof(CutsceneMapEntry) == 16, dir_map_entry);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_CD_STATIC_ASSERT(offsetof(CutsceneMapEntry, key) == 8, dir_map_key);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneMapEntry, callbackRef) == 12, dir_map_ref);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneMapEntry, scenePtr) == 12, dir_map_ptr);
#endif

struct KeyedMapScenePairPod {
    int32_t        key;
    CutsceneScene *value;
};

template <typename K, typename V>
struct KeyedMapRange {
    // On a miss the insertion pair reuses the completed lookup's return slot.
    union {
        struct {
            CutsceneMapLink *first;
            CutsceneMapLink *second;
        } bounds;
        KeyedMapScenePairPod pair;
    };

    KeyedMapRange() {}
    KeyedMapRange(CutsceneMapLink *f, CutsceneMapLink *s) {
        bounds.first = f;
        bounds.second = s;
    }
};

template <typename K, typename V>
struct KeyedMapIter {
    CutsceneMapEntry *node;

    KeyedMapIter() {}
    KeyedMapIter(CutsceneMapEntry *n) : node(n) {}
};

template <typename K, typename V, int Capacity>
struct KeyedMap16 {
    CutsceneMapLink *pool_free_head;
    uint32_t         free_count;
    uint32_t         active_count;
    CutsceneMapEntry nodes[Capacity];
    CutsceneMapLink  sentinel;

    KeyedMapRange<K, V> EqualRange(const K &key);
    KeyedMapIter<K, V> Insert(KeyedMapNode<K, V> *pos, const KeyedMapPair<K, V> &pair);

    __forceinline CutsceneMapLink *End() { return &sentinel; }

    __forceinline CutsceneMapLink *Find(const K &key) {
        KeyedMapRange<K, V> range = EqualRange(key);
        if (range.bounds.first != range.bounds.second) {
            return range.bounds.first;
        }
        return End();
    }

    __forceinline V &operator[](const K &key) {
        KeyedMapRange<K, V> range = EqualRange(key);
        if (range.bounds.first != range.bounds.second) {
            return static_cast<CutsceneMapEntry *>(range.bounds.first)->callbackRef;
        }
        return Insert(range.bounds.first, KeyedMapPair<K, V>(key, V())).node->callbackRef;
    }

    __forceinline V &InsertOrGetByVal(K key, const V &defaultVal) {
        K k = key;
        KeyedMapRange<K, V> range = EqualRange(k);
        if (range.bounds.first != range.bounds.second) {
            return static_cast<CutsceneMapEntry *>(range.bounds.first)->callbackRef;
        }
        return Insert(range.bounds.first, KeyedMapPair<K, V>(key, defaultVal)).node->callbackRef;
    }

    __forceinline void EraseNode(CutsceneMapLink *node) {
        CutsceneMapLink *prev = node->prev;
        CutsceneMapLink *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = pool_free_head;
        ++free_count;
        --active_count;
        pool_free_head = node;
    }
};

typedef KeyedMap16<int32_t, int32_t, 64> KeyedMap16_64_Int;

template <>
__declspec(noinline) KeyedMapRange<int32_t, int32_t>
KeyedMap16<int32_t, int32_t, 64>::EqualRange(const int32_t &key);

struct KeyedMapSceneIterPod {
    CutsceneMapEntry *node;
};

// Both maps use the same signed-key search. Only expose lookup on the
// scene map, since callback insertion and erasure use the integer payload.
struct KeyedMap16SceneExtern : private KeyedMap16_64_Int {
    using KeyedMap16_64_Int::EqualRange;
    using KeyedMap16_64_Int::Find;
    using KeyedMap16_64_Int::End;

    KeyedMapSceneIterPod *InsertOut(KeyedMapSceneIterPod *out, KeyedMapNode<int32_t, CutsceneScenePtr> *pos, const KeyedMapScenePairPod &pair);
};

typedef KeyedMap16SceneExtern KeyedMap16_64_Scene;

union KeyedMapSceneKeySlot {
    int32_t              id;
    KeyedMapSceneIterPod iter;
};

DSF_CD_STATIC_ASSERT(sizeof(CutsceneScenePtr) == sizeof(CutsceneScene *), km64_handle);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneScenePtr, m_ptr) == 0, km64_ptr);
DSF_CD_STATIC_ASSERT(sizeof(KeyedMapSceneKeySlot) == 4, km64_key_slot);
DSF_CD_STATIC_ASSERT(sizeof(KeyedMapScenePairPod) == 8, km64_pair);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_CD_STATIC_ASSERT(offsetof(KeyedMap16_64_Int, nodes) == 0x0C, km64_nodes);
DSF_CD_STATIC_ASSERT(offsetof(KeyedMap16_64_Int, sentinel) == 0x40C, km64_sent);
#endif
DSF_CD_STATIC_ASSERT(sizeof(KeyedMap16_64_Int) == 0x414, km64_size);
DSF_CD_STATIC_ASSERT(sizeof(KeyedMap16_64_Scene) == 0x414, km64_scene);
DSF_CD_STATIC_ASSERT(sizeof(KeyedMapRange<int32_t, int32_t>) == 8, km64_range);

struct CutsceneHiddenVehicle {
    GameVehicle *m_vehicle;          // +0x00
    uint32_t     m_savedControlMode; // +0x04
};

#include "vehicle/VehicleDeformSnapshot.h"

struct CutsceneSavedVehicleSnapshotSub20 {
    uint32_t m_unk00; // +0x20
    uint32_t m_unk04; // +0x24
    uint32_t m_unk08; // +0x28
    uint32_t m_unk0C; // +0x2C

    __forceinline CutsceneSavedVehicleSnapshotSub20()
        : m_unk00(0), m_unk04(0), m_unk08(0), m_unk0C(0) {}
};

struct CutsceneSavedVehicleSnapshot {
    int32_t                           m_modelId;              // +0x00
    uint32_t                          m_colourHashLo;         // +0x04
    uint32_t                          m_colourHashHi;         // +0x08
    uint8_t                           m_panelVariant;         // +0x0C
    uint8_t                           m_propVariant;          // +0x0D
    uint16_t                          m_occupantModels[4];    // +0x0E..+0x15
    bool8_t                           m_panelDetached[8];     // +0x16..+0x1D
    uint8_t                           m_pad_1E[2];            // +0x1E..+0x1F
    CutsceneSavedVehicleSnapshotSub20 m_sub20;                // +0x20..+0x2F
    uint32_t                          m_unk30;                // +0x30
    uint32_t                          m_unk34;                // +0x34
    uint8_t                           m_pad_38[0x14];         // +0x38..+0x4B
    VehicleDeformSnapshot             m_deformSnapshot;       // +0x4C..+0xB4
    uint8_t                           m_pad_B5[3];            // +0xB5..+0xB7
    bool8_t                           m_hasSavedRenderDamage; // +0xB8
    uint8_t                           m_pad_B9[3];            // +0xB9..+0xBB

    CutsceneSavedVehicleSnapshot();
};

DSF_CD_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_panelVariant) == 0x0C, snap_pv);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_occupantModels) == 0x0E, snap_occ);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_sub20) == 0x20, snap_sub20);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_deformSnapshot) == 0x4C, snap_def);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_hasSavedRenderDamage) == 0xB8, snap_has);

DSF_CD_STATIC_ASSERT(sizeof(CutsceneSavedVehicleSnapshotSub20) == 0x10, saved_sub20_size);
DSF_CD_STATIC_ASSERT(sizeof(CutsceneSavedVehicleSnapshot) == 0xBC, saved_vehicle_snapshot_size);

class CutsceneDirector {
public:
    CutsceneScene         *m_activeScene;               // +0x000
    uint32_t               m_state;                     // +0x004
    int32_t                m_onCompleteLuaCbRef;        // +0x008
    int32_t                m_onHoldEndLuaCbRef;         // +0x00C
    int32_t                m_onDisposeLuaCbRef;         // +0x010
    uint8_t                m_pad_014[0x64];
    CutsceneSavedVehicleSnapshot m_savedPlayerVehicleSnapshot;
    uint8_t                m_pad_134[0xB0];
    uint32_t               m_hiddenVehicleCount;        // +0x1E4
    CutsceneHiddenVehicle  m_hiddenVehicles[32];        // +0x1E8..+0x2E7
    bool8_t                m_savedSelfRightEnabled;     // +0x2E8
    uint8_t                m_pad_2E9[3];                // +0x2E9..+0x2EB
    KeyedMap16_64_Int      m_preloadCallbackMap;        // +0x2EC..+0x6FF
    uint8_t                m_pad_700[4];                // +0x700..+0x703
    KeyedMap16_64_Scene    m_loadedCutsceneMap;         // +0x704..+0xB17
    uint8_t                m_pad_B18[4];                // +0xB18..+0xB1B
    void                  *m_preloadedBinBuffer;        // +0xB1C
    uint32_t               m_preloadedBinSize;          // +0xB20
    uint32_t              *m_preloadedOffsetTable;      // +0xB24
    uint32_t               m_preloadedCutsceneCount;    // +0xB28
    int32_t                m_requestedCutsceneId;       // +0xB2C
    int32_t                m_readyCallbackCutsceneId;   // +0xB30
    int32_t                m_hintedNextCutsceneId;      // +0xB34
    float                  m_playbackTimeCur;           // +0xB38
    float                  m_playbackTimeStep;          // +0xB3C
    float                  m_playbackTimeSim;           // +0xB40
    bool8_t                m_holdOnEndFlag;             // +0xB44
    bool8_t                m_keepSecondaryFrameVehFlag; // +0xB45
    bool8_t                m_isPausedForCameraScene;    // +0xB46
    uint8_t                m_pad_B47;                   // +0xB47

    ~CutsceneDirector();
    void UnloadScene(CutsceneScene *scene);

    bool IsPreloadedIndexValid(int32_t cutsceneId) const;
    void LoadPreloadedBin();
    void FreePreloadedBin();
    void SetOnCompleteCallback(int32_t luaRef);
    void SetOnHoldEndCallback(int32_t luaRef);
    void SetOnDisposeCallback(int32_t luaRef);
    bool HideAndSaveVehicle(GameVehicleCopyHandle veh);
    void RemovePreloadCallback(int32_t cutsceneId);
    void DispatchReadyCallback();
    void ResumeAudioAndMotion();
    void RegisterPreloadCallback(int32_t cutsceneId, int32_t luaRef);
    void RegisterLoadedScene(CutsceneScenePtr scene);
    CutsceneScenePtr FindLoadedScene(int32_t cutsceneId);
    CutsceneScenePtr RegisterPreloaded(int32_t cutsceneId);
    void DetachTowedPlayerVehicle();
    void RestoreHiddenVehicles();
    void SetPaused(bool8_t paused);
    bool Dispose();
    void ClearHintedNext();
    bool RequestCutscene(int32_t cutsceneId);
    bool HintNext(int32_t cutsceneId);
    static bool CanStartInCurrentFlowState();
};

DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_savedPlayerVehicleSnapshot) == 0x78, dir_player_vehicle);
DSF_CD_STATIC_ASSERT(sizeof(CutsceneDirector) == 0xB48, dir_size);
DSF_CD_STATIC_ASSERT(__alignof(CutsceneDirector) == 4, dir_align);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_activeScene) == 0, dir_active);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_onCompleteLuaCbRef) == 0x008, dir_cb1);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_hiddenVehicleCount) == 0x1E4, dir_hvc);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_preloadCallbackMap) == 0x2EC, dir_pcm);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_loadedCutsceneMap) == 0x704, dir_lcm);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_preloadedBinBuffer) == 0xB1C, dir_bin);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_requestedCutsceneId) == 0xB2C, dir_req);
DSF_CD_STATIC_ASSERT(offsetof(CutsceneDirector, m_isPausedForCameraScene) == 0xB46, dir_pau);
#endif

#undef DSF_CD_STATIC_ASSERT

#endif // DSF_DECOMP_CUTSCENE_DIRECTOR_H
