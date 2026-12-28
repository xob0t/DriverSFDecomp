#ifndef DSF_DECOMP_CUTSCENE_DIRECTOR_AUDIO_H
#define DSF_DECOMP_CUTSCENE_DIRECTOR_AUDIO_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <malloc.h>
#include <new>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// ============================================================================
// Basic math types
// ============================================================================

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

struct Vec3f {
    float x;
    float y;
    float z;
};

struct Quatf {
    float x;
    float y;
    float z;
    float w;

    Quatf() {}
    Quatf(float qx, float qy, float qz, float qw) : x(qx), y(qy), z(qz), w(qw) {}
};

struct Mat44fOps {
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;

    void SetIdentity();
};

// ============================================================================
// Forward declarations & smart handle wrappers
// ============================================================================

class CutsceneKeyframeStream;
class CutsceneChannelBase;
class CutsceneTrackBase;
class CutsceneWorldTrack;
class CutsceneScene;
class CutsceneDirector;
class GameVehicle;
class TowingLink;
class AIManager;
class SpoolSystem;
class CameraSceneManager;
class PlayerVehicleMgr;
class SoundAudioStateService;
class WwiseMotionManager;
class OneShotSoundManager;
class VehicleAudioManager;
class GameSoundManager;
class FlowStateBase;
class FlowStateManager;
struct SimClock120Hz;
struct TrackPropertyTable;

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }
};

template <typename T>
static __forceinline T ReadVolatile(const T &val) {
    return *const_cast<const volatile T *>(&val);
}

template <typename T>
struct PtrHandle {
    T *m_ptr;

    PtrHandle() {}
    PtrHandle(T *p) : m_ptr(p) {}

    T *operator->() const { return m_ptr; }
};

struct GameVehicleCopyHandle {
    GameVehicle *m_ptr;

    GameVehicleCopyHandle() {}
    GameVehicleCopyHandle(GameVehicle *p) : m_ptr(p) {}
    GameVehicleCopyHandle(const GameVehicleCopyHandle &o) : m_ptr(o.m_ptr) {}

    GameVehicle *operator->() const { return m_ptr; }
};

typedef PtrHandle<CutsceneChannelBase>    CutsceneChannelPtr;
typedef PtrHandle<CutsceneTrackBase>      CutsceneTrackPtr;
typedef PtrHandle<CutsceneScene>          CutsceneScenePtr;
typedef PtrHandle<CutsceneKeyframeStream> CutsceneKeyframeStreamPtr;
typedef PtrHandle<CutsceneWorldTrack>     CutsceneWorldTrackPtr;
typedef PtrHandle<GameVehicle>            GameVehiclePtr;
typedef PtrHandle<TowingLink>             TowingLinkPtr;

// ============================================================================
// External engine / runtime functions & globals
// ============================================================================

extern void *g_lua_State;
extern void __cdecl LuaCallback_ReleaseRef(void *luaState, int32_t ref);
extern void __cdecl LuaCallback_InvokeVoid(void *luaState, int32_t ref);
extern void __cdecl CallLuaFunction(const char *funcName, const char *sig, ...);

extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void * __cdecl ClassFactory_MakeObject(void **outPtr, int32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(int32_t classId);
extern void __cdecl GameAllocator_Free(void *ptr);

template <typename T>
__forceinline PtrHandle<T> ClassFactory_Create(int32_t classId) {
    void *raw;
    ClassFactory_MakeObject(&raw, classId);
    PtrHandle<T> res(static_cast<T *>(raw));
    ClassFactory_GetClassInfo(classId);
    return res;
}

template <typename T>
inline void ClassFactory_Delete(T *obj) {
    int32_t classId = ClassFactory_ClassOf(obj);
    if (classId != 0x5B) {
        obj->~T();
        ClassFactory_FreeObject(classId, obj);
    } else {
        delete obj;
    }
}

extern int32_t __cdecl FileLayer_Open(const char *path, int32_t mode);
extern uint32_t __cdecl FileLayer_GetSize(int32_t handle);
extern void __cdecl FileLayer_Read(int32_t handle, void *dst, uint32_t size);
extern bool8_t __cdecl FileLayer_IsBusy(int32_t handle);
extern void __cdecl FileLayer_Close(int32_t handle);

extern void __cdecl Sim_SetSpeed(float speed);
extern void __cdecl Euler_WrapAnglesPi(Vec3f *euler);
extern CutsceneScenePtr __cdecl CutsceneScene_DeserializeCtsn(const void *data, uint32_t size);

// ============================================================================
// Engine directory
// ============================================================================

struct SimClock120Hz {
    uint8_t m_pad_00[0x08];
    int32_t m_tickCount120Hz; // +0x08
};

class WwiseMotionManager {
public:
    void Enable();
};

class SoundAudioStateService {
public:
    void ResumeFromCutscene();
};

class AIManager {
public:
    uint8_t m_pad_00000[0x75100];
    bool8_t m_isPaused; // +0x75100
};

class SpoolSystem {
public:
    bool8_t IsEntityPresent(int32_t packageId, int32_t entityId);
    void UnrequestEntityWrapper(int32_t packageId, int16_t entityId, int32_t arg3, int32_t arg4);
    void RequestEntityChecked(int32_t packageId, int32_t entityId, int32_t arg3, int32_t arg4);
};

class CameraSceneManager {
public:
    void Suspend();
    void Resume();
};

class PlayerVehicleMgr {
public:
    GameVehiclePtr GetPlayerVehicle(int32_t playerIndex);
};

class OneShotSoundManager {
public:
    void Stop(uint32_t playingId);
    uint32_t PlayUIOrCountdownByEventId(uint32_t eventId, bool8_t checkIfPlaying);
};

class VehicleAudioManager {
public:
    void RemovePriorityOverride(GameVehicleCopyHandle vehicle, bool8_t clearAll);
};

class GameSoundManager {
public:
    void ClearCameraTypeOverride();
    void SetCameraOverrideMatrix(bool8_t active, const Mat44fOps *mat, int32_t arg3, int32_t arg4);
};

class FlowStateBase {
public:
    virtual ~FlowStateBase() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}
    virtual void VSlot18() {}
    virtual int32_t GetStateId() = 0; // +0x1C
    virtual bool8_t IsActive() = 0;   // +0x20
};

class FlowStateManager {
public:
    uint8_t        m_pad_00[0x04];
    FlowStateBase *m_currentState; // +0x04

    __forceinline int32_t IsInState(int32_t stateId) {
        FlowStateBase *state = m_currentState;
        if (state != 0 && state->IsActive() && state->GetStateId() == stateId) {
            return 1;
        }
        return 0;
    }
};

struct CutsceneEngineDirectory {
    uint8_t                       m_pad_000[0x64];
    WwiseMotionManager           *m_wwiseMotionManager;     // +0x064
    uint8_t                       m_pad_068[0x14];
    SimClock120Hz                *m_simClock120Hz;          // +0x07C
    uint8_t                       m_pad_080[0x68];
    FlowStateManager             *m_flowStateManager;       // +0x0E8
    uint8_t                       m_pad_0EC[0x4C];
    AIManager                    *m_aiManager;              // +0x138
    uint8_t                       m_pad_13C[0xC8];
    SpoolSystem * volatile        m_spoolSystem;            // +0x204
    uint8_t                       m_pad_208[0x54];
    GameSoundManager             *m_gameSoundManager;       // +0x25C
    uint8_t                       m_pad_260[0x04];
    VehicleAudioManager          *m_vehicleAudioManager;    // +0x264
    uint8_t                       m_pad_268[0x34];
    SoundAudioStateService       *m_soundAudioStateService; // +0x29C
    uint8_t                       m_pad_2A0[0xB0];
    CameraSceneManager           *m_cameraSceneManager;     // +0x350
    uint8_t                       m_pad_354[0x330];
    PlayerVehicleMgr * volatile   m_playerVehicleMgr;       // +0x684
    uint8_t                       m_pad_688[0xA0];
    OneShotSoundManager * volatile m_oneShotSoundManager;   // +0x728
};

DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_wwiseMotionManager) == 0x064, eng_wwise);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_simClock120Hz) == 0x07C, eng_simclk);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_flowStateManager) == 0x0E8, eng_flow);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_aiManager) == 0x138, eng_ai);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_spoolSystem) == 0x204, eng_spool);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_gameSoundManager) == 0x25C, eng_gsm);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_vehicleAudioManager) == 0x264, eng_vam);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_soundAudioStateService) == 0x29C, eng_sass);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_cameraSceneManager) == 0x350, eng_csm);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_playerVehicleMgr) == 0x684, eng_pvm);
DSF_STATIC_ASSERT(offsetof(CutsceneEngineDirectory, m_oneShotSoundManager) == 0x728, eng_ossm);

extern CutsceneEngineDirectory *g_EngineSingleton;
extern CutsceneEngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline CutsceneEngineDirectory *GetEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

inline ServiceSlotRef<GameSoundManager> GetGameSoundManager() {
    ServiceSlotRef<GameSoundManager> ref;
    ref.ptr = GetEngine()->m_gameSoundManager;
    return ref;
}

// ============================================================================
// ZapLevel
// ============================================================================

class ZapLevel {
public:
    static const ZapLevel Zero;
    static const ZapLevel One;
    static const ZapLevel Two;
    static const ZapLevel Three;
    static const ZapLevel Four;
    static const ZapLevel Five;
    static const ZapLevel Six;
    static const ZapLevel Seven;
    static const ZapLevel Eight;

    int32_t m_value;

    ZapLevel() {}
    ZapLevel(const ZapLevel &rhs) : m_value(rhs.m_value) {}
    explicit ZapLevel(int32_t v) : m_value(v) {}

    ZapLevel &AssignValidated(const ZapLevel &rhs);

    __forceinline ZapLevel &operator=(const ZapLevel &rhs) {
        if (this != &rhs) {
            if ((rhs.m_value >= 0 && rhs.m_value <= Five.m_value) ||
                rhs.m_value == Six.m_value ||
                rhs.m_value == Seven.m_value ||
                rhs.m_value == Eight.m_value) {
                m_value = rhs.m_value;
            }
        }
        return *this;
    }
};

extern ZapLevel __cdecl Cutscene_ComputeAutoZapLevel(float *outHeight);

// ============================================================================
// GameVehicle & TowingLink
// ============================================================================

class TowingLink {
public:
    GameVehicle *m_tractor; // +0x00
    GameVehicle *m_trailer; // +0x04
};

class GameVehicle {
public:
    uint8_t  m_pad_000[0x554];
    uint32_t m_controlMode;   // +0x554
    uint8_t  m_pad_558[0x60];
    int32_t  m_state5B8;      // +0x5B8

    bool8_t IsActive();
    void SetControlMode(uint32_t mode);
    void SetHideFlagBit1(bool8_t hidden);
    bool SetCutscenePhysicsLock();
    bool ClearCutscenePhysicsLock();
    bool IsTowing() const;
    bool IsBeingTowed() const;
    TowingLinkPtr GetTowingLink();
    void DetachTrailer(bool8_t arg);
};

DSF_STATIC_ASSERT(offsetof(GameVehicle, m_controlMode) == 0x554, gv_ctrl);
DSF_STATIC_ASSERT(offsetof(GameVehicle, m_state5B8) == 0x5B8, gv_5b8);

// ============================================================================
// Fixed-capacity intrusive pool list & KeyedMap16_64
// ============================================================================

struct AudioSoundPair {
    uint32_t m_key;
    uint32_t m_soundId;

    AudioSoundPair() {}
    AudioSoundPair(uint32_t k, uint32_t s) : m_key(k), m_soundId(s) {}
};

struct AudioSoundIter {
    IntrusiveNode<AudioSoundPair> *node;

    AudioSoundIter() {}
    AudioSoundIter(IntrusiveNode<AudioSoundPair> *n) : node(n) {}
    bool operator!=(const AudioSoundIter &o) const { return node != o.node; }
};

template <typename T, int Capacity>
struct FixedPoolListEx {
    IntrusiveNode<T>         *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    __forceinline void InitEmpty() {
        free_count = 0;
        active_count = 0;
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        IntrusiveNode<T> *base = &nodes[0];
        sentinel.next = end;
        sentinel.prev = end;
        pool_free_head = base;
    }

    __forceinline void ResetEmpty() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }

    __forceinline IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
    }

    __forceinline IntrusiveNode<T> *EraseNode(IntrusiveNode<T> *node) {
        IntrusiveNode<T> *prev = node->prev;
        IntrusiveNode<T> *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = pool_free_head;
        ++free_count;
        --active_count;
        pool_free_head = node;
        return next;
    }

    __forceinline IntrusiveNode<T> *FindByKey(IntrusiveNode<T> *end, uint32_t key) {
        IntrusiveNode<T> *it = sentinel.next;
        while (it != end && it->value.m_key != key) {
            it = it->next;
        }
        return it;
    }

    void PushBack(const T &val);
};

template <typename K, typename V>
struct KeyedMapPair {
    K key;
    V value;

    KeyedMapPair() {}
    KeyedMapPair(const K &k, const V &v) : key(k), value(v) {}
};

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
DSF_STATIC_ASSERT(offsetof(CutsceneCallbackLinks, next) == 4, dir_callback_next);
DSF_STATIC_ASSERT(offsetof(CutsceneSceneLinks, next) == 4, dir_scene_next);
DSF_STATIC_ASSERT(sizeof(CutsceneMapLink) == 8, dir_map_link);
DSF_STATIC_ASSERT(sizeof(CutsceneMapEntry) == 16, dir_map_entry);
DSF_STATIC_ASSERT(offsetof(CutsceneMapEntry, key) == 8, dir_map_key);
DSF_STATIC_ASSERT(offsetof(CutsceneMapEntry, callbackRef) == 12, dir_map_ref);
DSF_STATIC_ASSERT(offsetof(CutsceneMapEntry, scenePtr) == 12, dir_map_ptr);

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

DSF_STATIC_ASSERT(sizeof(CutsceneScenePtr) == sizeof(CutsceneScene *), km64_handle);
DSF_STATIC_ASSERT(offsetof(CutsceneScenePtr, m_ptr) == 0, km64_ptr);
DSF_STATIC_ASSERT(sizeof(KeyedMapSceneKeySlot) == 4, km64_key_slot);
DSF_STATIC_ASSERT(sizeof(KeyedMapScenePairPod) == 8, km64_pair);
DSF_STATIC_ASSERT(offsetof(KeyedMap16_64_Int, nodes) == 0x0C, km64_nodes);
DSF_STATIC_ASSERT(sizeof(KeyedMap16_64_Int) == 0x414, km64_size);
DSF_STATIC_ASSERT(offsetof(KeyedMap16_64_Int, sentinel) == 0x40C, km64_sent);
DSF_STATIC_ASSERT(sizeof(KeyedMap16_64_Scene) == 0x414, km64_scene);
DSF_STATIC_ASSERT(sizeof(KeyedMapRange<int32_t, int32_t>) == 8, km64_range);

// ============================================================================
// CutsceneKeyframeStream, CutsceneChannel, CutsceneSpanScanner
// ============================================================================

struct CutsceneChannelDesc {
    const char *m_name;           // +0x00
    uint32_t    m_kind;           // +0x04
    uint32_t    m_unk08;          // +0x08
    uint32_t    m_componentCount; // +0x0C
    uint32_t    m_unk10;          // +0x10
};

DSF_STATIC_ASSERT(sizeof(CutsceneChannelDesc) == 0x14, chdesc_size);

struct CutsceneKeyframeEntry {
    float    m_time;      // +0x00
    uint32_t m_flags;     // +0x04
    uint32_t m_values[1]; // +0x08
};

class CutsceneKeyframeStream {
public:
    uint32_t m_entryStride; // +0x04
    uint32_t m_keyCount;    // +0x08
    uint8_t *m_keyData;     // +0x0C

    virtual ~CutsceneKeyframeStream() {}

    __forceinline CutsceneKeyframeEntry *GetEntry(uint32_t index) const {
        return reinterpret_cast<CutsceneKeyframeEntry *>(m_keyData + index * m_entryStride);
    }

    __forceinline uint32_t *GetKeyPayload(uint32_t index) const {
        return reinterpret_cast<uint32_t *>(m_keyData + index * m_entryStride + 8);
    }

    __forceinline float GetKeyTime(uint32_t index) const {
        float time;
        memcpy(&time, m_keyData + index * m_entryStride, sizeof(time));
        return time;
    }
};

class CutsceneChannelBase {
public:
    const CutsceneChannelDesc *m_descriptor;      // +0x04
    CutsceneKeyframeStream    *m_keyframeStream;  // +0x08
    float                      m_lastEvalTime;    // +0x0C
    uint32_t                   m_unk10;           // +0x10
    void                      *m_currentValuePtr; // +0x14

    virtual ~CutsceneChannelBase() {}
    virtual void Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream) = 0; // +0x04
};

class CutsceneEventChannel : public CutsceneChannelBase {
public:
    uint32_t m_nextEventIndex; // +0x18
};

class CutsceneSpanScanner {
public:
    CutsceneKeyframeStream *m_stream;          // +0x00
    uint32_t                m_componentIndex;  // +0x04
    uint32_t                m_targetValue;     // +0x08
    float                   m_defaultEndTime;  // +0x0C
    uint32_t                m_currentKeyIndex; // +0x10
    bool8_t                 m_inMatchingSpan;  // +0x14
    uint8_t                 m_pad15[3];        // +0x15..+0x17
    float                   m_spanEndTime;     // +0x18
    float                   m_spanStartTime;   // +0x1C

    CutsceneSpanScanner();
    bool AdvanceToNextTransition();
    void Init(CutsceneKeyframeStream *stream, uint32_t compIdx, uint32_t targetVal, float defaultEndTime);
};

DSF_STATIC_ASSERT(sizeof(CutsceneSpanScanner) == 0x20, scanner_size);

// ============================================================================
// CutsceneClock, CutsceneScene, CutsceneTrackBase, CutsceneMovieTrack
// ============================================================================

class CutsceneWorldTrack {
public:
    bool8_t StepTimeCut(int32_t simStepTicks, int32_t *startSimClockTicks);
};

class CutsceneScene {
public:
    uint8_t m_pad_004[0x840];
    int32_t m_cutsceneId;      // +0x844
    bool8_t m_timeCutFlag;     // +0x848
    bool8_t m_forceTrafficOff; // +0x849

    virtual ~CutsceneScene() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}
    virtual void VSlot18() {}
    virtual void VSlot1C() {}
    virtual void VSlot20() {}
    virtual void VSlot24() {}
    virtual void VSlot28() {}
    virtual CutsceneKeyframeStreamPtr AllocKeyframeStream() = 0; // +0x2C

    CutsceneWorldTrackPtr FindWorldTrack();
    void SyncTrafficOnTimeCut(CutsceneWorldTrack *worldTrack);
};

DSF_STATIC_ASSERT(offsetof(CutsceneScene, m_cutsceneId) == 0x844, scene_id);
DSF_STATIC_ASSERT(offsetof(CutsceneScene, m_timeCutFlag) == 0x848, scene_tc);

class CutsceneClock {
public:
    bool8_t m_isRunning;            // +0x00
    uint8_t m_pad_01[3];            // +0x01..+0x03
    int32_t m_currentFrameTicks;    // +0x04
    int32_t m_targetFrameTicks;     // +0x08
    int32_t m_simStepTicks;         // +0x0C
    int32_t m_targetSimTicks;       // +0x10
    float   m_simTicksAccum;        // +0x14
    int32_t m_startSimClockTicks;   // +0x18
    int32_t m_pauseFramesRemaining; // +0x1C

    CutsceneClock();
    bool StepSimTick(CutsceneScene *scene);
    void Start();
};

DSF_STATIC_ASSERT(sizeof(CutsceneClock) == 0x20, clk_size);

class CutsceneTrackBase {
public:
    int32_t              m_trackTypeId;      // +0x04
    CutsceneScene       *m_ownerScene;       // +0x08
    uint32_t             m_trackUid;         // +0x0C
    bool8_t              m_isActive;         // +0x10
    bool8_t              m_isEvaluated;      // +0x11
    uint8_t              m_pad12[2];         // +0x12..+0x13
    int32_t              m_handleOrParentId; // +0x14
    const void          *m_propertyTable;    // +0x18
    uint32_t            *m_propertyValues;   // +0x1C
    uint32_t             m_channelCount;     // +0x20
    CutsceneChannelBase *m_channels[24];     // +0x24..+0x83

    CutsceneTrackBase();
    virtual ~CutsceneTrackBase();

    void Init(int32_t trackTypeId, CutsceneScene *ownerScene, uint32_t trackUid, const TrackPropertyTable *propTable, uint32_t *propVals);
    void AddChannel(CutsceneChannelBase *channel);
    CutsceneChannelPtr GetChannel(uint32_t index);
};

DSF_STATIC_ASSERT(sizeof(CutsceneTrackBase) == 0x84, track_size);

class CutsceneMovieTrack {
public:
    uint8_t             m_pad_000[0x4E1];
    bool8_t             m_isPlayingFlag;      // +0x4E1
    bool8_t             m_catchupPending;     // +0x4E2
    uint8_t             m_pad_4E3;            // +0x4E3
    CutsceneSpanScanner m_catchupSpanScanner; // +0x4E4

    bool IsCatchupReady();
};

DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_isPlayingFlag) == 0x4E1, movie_play);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_catchupSpanScanner) == 0x4E4, movie_scan);

// ============================================================================
// CutsceneAudioTrack
// ============================================================================

extern const CutsceneChannelDesc g_CutsceneAudioTrack_ChannelDescs[5];

typedef FixedPoolListEx<AudioSoundPair, 100> AudioSoundList;

class CutsceneAudioTrack : public CutsceneTrackBase {
public:
    uint32_t       m_audioOverrideState[4]; // +0x84..+0x93
    AudioSoundList m_activeSoundList;       // +0x94..+0x6E7

    CutsceneAudioTrack();
    virtual ~CutsceneAudioTrack();

    void StopSoundsByKey(uint32_t key);
    void StopAllSounds();
    void FlushRemainingOneShotEvents();
    void ResetAudioOverrides();
    void Deactivate();
    CutsceneAudioTrack *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(CutsceneAudioTrack, m_audioOverrideState) == 0x84, audio_ov);
DSF_STATIC_ASSERT(offsetof(CutsceneAudioTrack, m_activeSoundList) == 0x94, audio_list);
DSF_STATIC_ASSERT(offsetof(CutsceneAudioTrack, m_activeSoundList) + offsetof(AudioSoundList, sentinel) == 0x6E0, audio_sent);

// ============================================================================
// CutsceneSavedVehicleSnapshot & CutsceneDirector
// ============================================================================

struct VehicleDeformSnapshot {
    uint8_t m_data[0x6C]; // +0x00..+0x6B

    VehicleDeformSnapshot();
};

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
    VehicleDeformSnapshot             m_deformSnapshot;       // +0x4C..+0xB7
    bool8_t                           m_hasSavedRenderDamage; // +0xB8
    uint8_t                           m_pad_B9[3];            // +0xB9..+0xBB

    CutsceneSavedVehicleSnapshot();
};

DSF_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_panelVariant) == 0x0C, snap_pv);
DSF_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_occupantModels) == 0x0E, snap_occ);
DSF_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_sub20) == 0x20, snap_sub20);
DSF_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_deformSnapshot) == 0x4C, snap_def);
DSF_STATIC_ASSERT(offsetof(CutsceneSavedVehicleSnapshot, m_hasSavedRenderDamage) == 0xB8, snap_has);

struct CutsceneHiddenVehicle {
    GameVehicle *m_vehicle;          // +0x00
    uint32_t     m_savedControlMode; // +0x04
};

class CutsceneDirector {
public:
    CutsceneScene         *m_activeScene;               // +0x000
    uint32_t               m_state;                     // +0x004
    int32_t                m_onCompleteLuaCbRef;        // +0x008
    int32_t                m_onHoldEndLuaCbRef;         // +0x00C
    int32_t                m_onDisposeLuaCbRef;         // +0x010
    uint8_t                m_pad_014[0x1D0];            // +0x014..+0x1E3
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
    bool CanStartInCurrentFlowState();
};

DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_onCompleteLuaCbRef) == 0x008, dir_cb1);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_hiddenVehicleCount) == 0x1E4, dir_hvc);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_preloadCallbackMap) == 0x2EC, dir_pcm);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_loadedCutsceneMap) == 0x704, dir_lcm);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_preloadedBinBuffer) == 0xB1C, dir_bin);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_requestedCutsceneId) == 0xB2C, dir_req);
DSF_STATIC_ASSERT(offsetof(CutsceneDirector, m_isPausedForCameraScene) == 0xB46, dir_pau);

// ============================================================================
// Free functions
// ============================================================================

uint32_t __cdecl CutsceneInterp_GetCurveType(uint32_t interpMode);
uint32_t __cdecl CutsceneInterp_GetEasingType(uint32_t interpMode);
void __cdecl Mat44_ToEulerYXZ(const Mat44f *mat, Vec3f *outEuler);
void __cdecl Mat44_ToEulerYXZ_Dup(const Mat44f *mat, Vec3f *outEuler);
void __cdecl EulerYXZ_ToQuat(const Vec3f *euler, Quatf *outQuat);
void __cdecl Color_UnpackARGB8888ToVec4(Vec4f *outColor, uint32_t argb);
CutsceneChannelPtr __cdecl CutsceneChannel_CreateFromDescriptor(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream);
ZapLevel __cdecl Cutscene_ResolveEffectiveZapLevel(int32_t overrideMode, float *outHeight);
CutsceneTrackPtr __cdecl CutsceneAudioTrack_Create(uint32_t trackUid, CutsceneScenePtr scene);

#endif // DSF_DECOMP_CUTSCENE_DIRECTOR_AUDIO_H
