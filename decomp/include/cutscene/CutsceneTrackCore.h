#ifndef DSF_SPIKE_CUTSCENE_TRACK_CORE_H
#define DSF_SPIKE_CUTSCENE_TRACK_CORE_H

#include "common/HashCrc32.h"
#include "dsf_decomp.h"
#include "cutscene/CutscenePtrHandle.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <new>
#include <intrin.h>

// ============================================================================
// External engine / runtime helpers
// ============================================================================

extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void * __cdecl ObjectPool_Alloc(int32_t poolId);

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

// ============================================================================
// Math helpers
// ============================================================================

#include "common/Vec3f.h"

struct Vec4fOps {
    float x;
    float y;
    float z;
    float w;

    Vec4fOps() {}
    Vec4fOps(float vx, float vy, float vz, float vw)
        : x(vx), y(vy), z(vz), w(vw) {}
};

inline Vec4fOps operator-(const Vec4fOps &v) {
    return Vec4fOps(-v.x, -v.y, -v.z, -v.w);
}

struct Mat44fOps {
    Vec4fOps row[4];

    void SetIdentity();
};

struct Quatf {
    float x;
    float y;
    float z;
    float w;

    Quatf() {}
    Quatf(float qx, float qy, float qz, float qw)
        : x(qx), y(qy), z(qz), w(qw) {}
    Quatf(const Vec3f &v, float qw)
        : x(v.x), y(v.y), z(v.z), w(qw) {}
};

class CutsceneQuatOps {
public:
    Quatf Exp(const Quatf &q);
    Quatf Log(const Quatf &q);
    Quatf Slerp(const Quatf &q0, const Quatf &q1, float t);
    Quatf Squad(const Quatf &q0, const Quatf &q1, const Quatf &s0, const Quatf &s1, float t);
};

// ============================================================================
// Fixed-capacity intrusive pool list (matches dsf_decomp.h layout)
// ============================================================================

template <typename T, int Capacity>
struct CutsceneFixedPoolList {
    IntrusiveNode<T>         *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    void Remove(const T &val);
    void PushBack(const T &val);
};

// Four-node character upgrade list: the sentinel is a link, never a node.
struct CutsceneUpgradeLink {
    CutsceneUpgradeLink *prev;
    CutsceneUpgradeLink *next;
};
struct CutsceneUpgradeNode : CutsceneUpgradeLink {
    uint16_t value;
};
template <>
struct CutsceneFixedPoolList<uint16_t, 4> {
    CutsceneUpgradeNode *pool_free_head;
    uint32_t free_count;
    uint32_t active_count;
    CutsceneUpgradeNode nodes[4];
    CutsceneUpgradeLink sentinel;
    void Remove(const uint16_t &val);
    void PushBack(const uint16_t &val);
};
typedef char CutsceneUpgradeLink_size[(sizeof(CutsceneUpgradeLink) == 8) ? 1 : -1];
typedef char CutsceneUpgradeNode_size[(sizeof(CutsceneUpgradeNode) == 12) ? 1 : -1];
typedef CutsceneFixedPoolList<uint16_t, 4> CutsceneUpgradeList;

// ============================================================================
// CutsceneResourceMap (32-node pair pool + 37-bucket open hash table)
// ============================================================================

struct CutsceneResourcePair {
    uint32_t key;
    void    *value;

    CutsceneResourcePair() {}
    CutsceneResourcePair(uint32_t k, void *v) : key(k), value(v) {}
};

struct CutsceneResourceNode {
    CutsceneResourceNode *nextInBucket;
    CutsceneResourceNode *nextInAll;
    uint32_t              key;
    void                 *value;
};

struct CutsceneResourcePool32 {
    CutsceneResourceNode *free_head;
    uint32_t              free_count;
    uint32_t              active_count;
    CutsceneResourceNode  nodes[32];

    CutsceneResourceNode *AllocNode(const CutsceneResourcePair &pair);
};

struct CutsceneResourceInsertResult {
    CutsceneResourceNode *node;
    bool8_t               inserted;
    uint8_t               pad[3];

    CutsceneResourceInsertResult() {}
    CutsceneResourceInsertResult(CutsceneResourceNode *n, bool8_t ins)
        : node(n), inserted(ins) {}
};

class CutsceneResourceMap {
public:
    CutsceneResourcePool32 m_pool;        // +0x000..+0x20B
    CutsceneResourceNode  *m_buckets[37]; // +0x20C..+0x29F
    CutsceneResourceNode  *m_allHead;     // +0x2A0..+0x2A3

    __forceinline CutsceneResourceNode *FindNode(uint32_t hash) const {
        CutsceneResourceNode *it = m_buckets[hash % 37u];
        while (it != 0) {
            if (it->key == hash) {
                break;
            }
            it = it->nextInBucket;
        }
        return it;
    }

    void *FindByName(const char *name);
    void InsertOrUpdate(const char *name, void *value);
    CutsceneResourceInsertResult InsertHashPair(const CutsceneResourcePair &pair);
};

// ============================================================================
// Cutscene string table interface
// ============================================================================

class ICutsceneStringTable {
public:
    virtual ~ICutsceneStringTable() {}
    virtual const char *ResolveString(uint32_t stringId) = 0;
};

// ============================================================================
// CutsceneScene & subobject at +0x83C
// ============================================================================

#include "common/IActiveLifeBehaviour.h"

class CutsceneSceneSubobj83C {
public:
    uint32_t m_value; // +0x04

    CutsceneSceneSubobj83C();
    virtual ~CutsceneSceneSubobj83C() {}
};

class CutsceneTrackBase;
class CutsceneWorldTrack;
class CutsceneActiveCameraTrack;
class CutsceneTimeScaleTrack;
class CutsceneMovieTrack;
typedef PtrHandle<CutsceneWorldTrack> CutsceneWorldTrackPtr;
typedef PtrHandle<CutsceneActiveCameraTrack> CutsceneActiveCameraTrackPtr;
typedef PtrHandle<CutsceneTimeScaleTrack> CutsceneTimeScaleTrackPtr;
typedef PtrHandle<CutsceneMovieTrack> CutsceneMovieTrackPtr;

template <typename T, int Capacity>
struct CutsceneFixedVector {
    T        m_data[Capacity];
    uint32_t m_count;

    T *begin() { return m_data; }
    T *end() { return m_data + m_count; }
    void push_back(const T &val) {
        T *dst = m_data + m_count;
        new (dst) T(val);
        ++m_count;
    }
};
class CutsceneKeyframeStream;

typedef PtrHandle<CutsceneTrackBase> CutsceneTrackPtr;
typedef PtrHandle<CutsceneKeyframeStream> CutsceneKeyframeStreamPtr;

class CutsceneScene : public IActiveLifeBehaviour {
public:
    CutsceneTrackBase    *m_tracks[256];       // +0x004..+0x403
    uint32_t              m_trackCount;        // +0x404
    CutsceneTrackBase    *m_sortedTracks[256]; // +0x408..+0x807
    uint32_t              m_sortedTrackCount;  // +0x808
    uint8_t               m_pad80C[0x24];
    int32_t               m_stallFrames;       // +0x830
    uint8_t               m_pad834[0x08];
    CutsceneSceneSubobj83C m_subobj83C;        // +0x83C..+0x843
    int32_t               m_cutsceneId;        // +0x844
    bool8_t               m_timeCutFlag;       // +0x848
    bool8_t               m_forceTrafficOff;   // +0x849
    uint8_t               m_pad84A[2];         // +0x84A..+0x84B
    CutsceneResourceMap   m_resourceMap;       // +0x84C..+0xAEF
    uint8_t               m_padAF0[0x08];
    CutsceneFixedVector<uint32_t, 2> m_requestedVehicleLods; // +0xAF8..+0xB03
    int32_t               m_inCarArmsCharIds[2]; // +0xB04
    uint32_t              m_maxCharUpgrades;    // +0xB0C
    CutsceneFixedPoolList<uint16_t, 4> m_charUpgrades; // +0xB10..+0xB53
    CutsceneFixedPoolList<uint16_t, 4> m_activeCharUpgrades; // +0xB54..+0xB97
    int32_t               m_zapLevelOverrideMode; // +0xB98
    CutsceneFixedVector<int32_t, 2> m_spoolCentreTrackUids; // +0xB9C..+0xBA7
    uint8_t               m_padBA8[0x358];     // +0xBA8..+0xEFF

    virtual void RemoveEventListener(void *listener) {}               // +0x04
    virtual void CreateTrack(void *outHandle, int32_t typeId, uint32_t uid) {} // +0x08
    virtual void DestroyTrackByUid(uint32_t uid) {}                   // +0x0C
    virtual void ClearAllTracks() {}                                  // +0x10
    virtual void Start() {}                                           // +0x14
    virtual void Stop() {}                                            // +0x18
    virtual bool IsReady() { return false; }                          // +0x1C
    virtual void UpdateStreamingAndCharacters() {}                    // +0x20
    virtual void StepSimTick() {}                                     // +0x24
    virtual void PostPhysicsUpdate() {}                               // +0x28
    virtual CutsceneKeyframeStreamPtr AllocKeyframeStream() { CutsceneKeyframeStreamPtr p; p.m_ptr = 0; return p; } // +0x2C
    virtual ICutsceneStringTable *GetStringTable() { return 0; }      // +0x30

    void SetStallFrames(int32_t frames);
    void DecrementStallFrames(int32_t delta);
    CutsceneActiveCameraTrackPtr FindActiveCameraTrack();
    CutsceneTimeScaleTrackPtr FindTimeScaleTrack();
    CutsceneMovieTrackPtr FindMovieTrack();
    void RequestVehicleLodModel(uint32_t modelId);
    void AddSpoolCentreTrackUid(int32_t trackUid);
    bool IsCharacterUpgraded(uint16_t charId);
    void SetMaxUpgradedCharacterSlots(uint32_t slots);
    CutsceneTrackBase **GetTrackAtIndex(CutsceneTrackBase **out, uint32_t index);
    void SetPendingInCarArmsCharacter(int32_t character);
    bool QueueCharacterUpgrade(uint16_t charId);
    void ClearTracks();
    CutsceneWorldTrackPtr FindWorldTrack();
    CutsceneTrackPtr FindPrimaryCameraTrack();
    CutsceneTrackPtr FindActiveTrackByUid(uint32_t uid);
    void *FindResourceByName(const char *name) {
        return m_resourceMap.FindByName(name);
    }

    virtual ~CutsceneScene() {
        ClearTracks();
    }

    CutsceneScene *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// CutsceneKeyframeStream & CutsceneChannel hierarchy
// ============================================================================

struct CutsceneChannelDesc {
    const char *m_name;           // +0x00
    uint32_t    m_kind;           // +0x04
    uint32_t    m_unk08;          // +0x08
    uint32_t    m_componentCount; // +0x0C
    uint32_t    m_unk10;          // +0x10
};

class CutsceneKeyframeStream {
public:
    uint32_t m_entryStride; // +0x04
    uint32_t m_keyCount;    // +0x08
    uint8_t *m_keyData;     // +0x0C

    virtual ~CutsceneKeyframeStream() {}

    void SetComponentCount(uint32_t componentCount);
    void SetData(uint32_t keyCount, void *keyData);

    float GetKeyTime(uint32_t index) const {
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

    CutsceneChannelBase();
    virtual ~CutsceneChannelBase();
    virtual void Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream);
    virtual void VSlot08() {}
    virtual void Activate() {}  // +0x0C
    virtual void Reset() {}     // +0x10
    uint32_t BinarySearchKeyframe(float time);

    CutsceneChannelBase *ScalarDeletingDtor(uint32_t flags);
};

// External base view for cross-TU non-IPA ctor/dtor calls (matches original TU boundary)
class CutsceneChannelBaseExtern {
public:
    const CutsceneChannelDesc *m_descriptor;      // +0x04
    CutsceneKeyframeStream    *m_keyframeStream;  // +0x08
    float                      m_lastEvalTime;    // +0x0C
    uint32_t                   m_unk10;           // +0x10
    void                      *m_currentValuePtr; // +0x14

    CutsceneChannelBaseExtern();
    virtual ~CutsceneChannelBaseExtern();
    virtual void Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream) {}
    virtual void VSlot08() {}
    virtual void Activate() {}
    virtual void Reset() {}
    virtual void EvaluateAtTime(float time) = 0;
};

class CutsceneChannelInterpolated : public CutsceneChannelBase {
public:
    uint32_t m_interpState[12]; // +0x18..+0x47
    uint32_t m_lastKeyIndex;    // +0x48

    __forceinline CutsceneChannelInterpolated() {
        m_interpState[0] = 0;
        m_interpState[1] = 0;
        m_interpState[2] = 0;
        m_interpState[3] = 0;
        m_interpState[4] = 0;
        m_interpState[5] = 0;
        m_interpState[6] = 0;
        m_interpState[7] = 0;
        m_interpState[8] = 0;
        m_interpState[9] = 0;
        m_interpState[10] = 0;
        m_interpState[11] = 0;
        m_lastKeyIndex = 0;
    }

    void FindKeyframeLinearCached(float time);
};

class CutsceneChannelTypeA : public CutsceneChannelInterpolated {
public:
    __forceinline CutsceneChannelTypeA() {}
    static CutsceneChannelTypeA *PoolAlloc(int32_t poolId);
};

class CutsceneChannelTypeB : public CutsceneChannelInterpolated {
public:
    __forceinline CutsceneChannelTypeB() {}
    static CutsceneChannelTypeB *PoolAlloc(int32_t poolId);
};

class CutsceneEventChannel : public CutsceneChannelBaseExtern {
public:
    uint32_t m_nextEventIndex; // +0x18
    uint32_t m_unk1C;          // +0x1C
    uint32_t m_unk20;          // +0x20
    uint32_t m_unk24;          // +0x24
    int32_t  m_unk28;          // +0x28
    int32_t  m_unk2C;          // +0x2C
    uint8_t  m_pad30[0x20];    // +0x30..+0x4F (PC 1.04 0x00DA6801: pool 0x34 size 0x50)

    CutsceneEventChannel();
    virtual void Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream) {}
    virtual void Activate() {}
    virtual void Reset() {}
    virtual void EvaluateAtTime(float time) {}
};

class CutsceneChannelDerived : public CutsceneChannelBaseExtern {
public:
    virtual void EvaluateAtTime(float time) {}
    CutsceneChannelDerived *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// CutsceneTrackBase, CutsceneTransformTrackBase, CutsceneCameraTrackBase
// ============================================================================

#include "cutscene/TrackPropertyTable.h"

struct CutsceneStepTime {
    float m_unk00;         // +0x00
    float m_frameTime;     // +0x04
    float m_prevFrameTime; // +0x08
};

typedef PtrHandle<CutsceneChannelBase> CutsceneChannelPtr;

class CutsceneTrackBase {
public:
    int32_t                   m_trackTypeId;      // +0x04
    CutsceneScene            *m_ownerScene;       // +0x08
    uint32_t                  m_trackUid;         // +0x0C
    bool8_t                   m_isActive;         // +0x10
    bool8_t                   m_isEvaluated;      // +0x11
    uint8_t                   m_pad12[2];         // +0x12..+0x13
    int32_t                   m_handleOrParentId; // +0x14
    const TrackPropertyTable *m_propertyTable;    // +0x18
    uint32_t                 *m_propertyValues;   // +0x1C
    uint32_t                  m_channelCount;     // +0x20
    CutsceneChannelBase      *m_channels[24];     // +0x24..+0x83

    CutsceneTrackBase();
    virtual ~CutsceneTrackBase();
    virtual bool IsTransformTrack() { return false; }
    virtual void Activate();
    virtual void Deactivate() {}
    virtual void VSlot10() {}
    virtual void PreStepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void Update(const CutsceneStepTime &stepTime) {}
    virtual void SyncAtFrameTime(const CutsceneStepTime &stepTime) {}
    virtual void SetProperty(uint32_t index, int32_t type, const uint32_t *value);
    virtual void SetPropertiesBulk(uint32_t count, const uint32_t *values);
    virtual bool IsParentReady() { return true; }
    virtual void VSlot30() {}

    void Init(
        int32_t trackTypeId,
        CutsceneScene *ownerScene,
        uint32_t trackUid,
        const TrackPropertyTable *propertyTable,
        uint32_t *propertyValues
    );
    void AddChannel(CutsceneChannelBase *channel);
    CutsceneChannelPtr GetChannel(uint32_t index);
    const char *ResolveStringId(uint32_t stringId);
    void *ResolveAnimResource(uint32_t stringId);
    void InvalidateChannels();

    __forceinline CutsceneChannelBase *GetChannelAt(uint32_t index) const {
        if (index < m_channelCount) {
            return m_channels[index];
        }
        return 0;
    }

    __forceinline const TrackPropertyDesc *GetPropertyDesc(uint32_t index) const {
        const TrackPropertyDesc *desc = 0;
        if (m_propertyTable != 0 && index < m_propertyTable->m_count) {
            desc = &m_propertyTable->m_entries[index];
        }
        return desc;
    }
};

class ICutsceneTransformProvider {
public:
    virtual ~ICutsceneTransformProvider() {}
    virtual Vec4fOps GetPosition() const { return Vec4fOps(0.0f, 0.0f, 0.0f, 0.0f); }
    virtual Mat44fOps GetWorldMatrix() const = 0;
};

class CutsceneTransformTrackBase : public CutsceneTrackBase, public ICutsceneTransformProvider {
public:
    Mat44fOps m_worldMatrix; // +0x88..+0xC7

    CutsceneTransformTrackBase();
    virtual bool IsTransformTrack() { return true; }
    virtual bool IsParentReady();
    virtual uint32_t GetParentTrackUid() { return 0; }            // +0x34
    virtual void VSlot38() {}                                     // +0x38
    virtual Vec4fOps GetPosition() const { return m_worldMatrix.row[3]; }
    virtual Mat44fOps GetWorldMatrix() const { return m_worldMatrix; }
};

class CutsceneCameraTrackBase : public CutsceneTransformTrackBase {
public:
    float   m_fovRadians; // +0xC8
    bool8_t m_isCutFrame; // +0xCC
    uint8_t m_padCD[3];

    CutsceneCameraTrackBase();
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick);
    virtual void SyncAtFrameTime(const CutsceneStepTime &stepTime);
    virtual bool ShouldStepWithSubticks() const { return false; } // +0x3C
    virtual void VSlot40() {}                                     // +0x40
    virtual void VSlot44() {}                                     // +0x44
    virtual void VSlot48() {}                                     // +0x48
    virtual void EvaluateAtTime(float time) {}                    // +0x4C
};

// ============================================================================
// Pointer upcast & virtual thunk helpers
// ============================================================================

class SubobjPrimaryBase {
public:
    virtual ~SubobjPrimaryBase() {}
};

class SubobjSecondaryBase {
public:
    virtual ~SubobjSecondaryBase() {}
};

class SubobjDerivedMI : public SubobjPrimaryBase, public SubobjSecondaryBase {
};

struct SubobjSecondaryPtr {
    SubobjSecondaryBase *m_ptr;

    SubobjSecondaryPtr(SubobjDerivedMI *const &src);
};

class VCallSlot5Target {
public:
    virtual void VSlot00() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}

    void CallSlot5();
};

// ============================================================================
// Free math & easing functions
// ============================================================================

void __cdecl Mat44_NegateBasisXZ(Mat44fOps &mat);
void __cdecl Mat44_NegateBasisXZ_Dup(Mat44fOps &mat);
float __cdecl Math_WrapAnglePi(float angle);
float __cdecl Math_WrapAnglePi_Dup(float fromAngle, float toAngle);
float __cdecl Ease_CubicIn(float t);
float __cdecl Ease_CubicOut(float t);
float __cdecl Ease_Smoothstep(float t);
struct IcfBoolStub {
    bool8_t ReturnFalse();
};

#define DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(cond, name) typedef char dsf_cutscene_track_core_sa_##name[(cond) ? 1 : -1]
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneResourceInsertResult) == 0x8, CutsceneResourceInsertResult_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneResourceInsertResult, node) == 0, CutsceneResourceInsertResult_node);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneResourceInsertResult, inserted) == 0x4, CutsceneResourceInsertResult_inserted);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneResourceMap) == 0x2A4, CutsceneResourceMap_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneResourceMap, m_pool) == 0, CutsceneResourceMap_m_pool);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneResourceMap, m_buckets) == 0x20C, CutsceneResourceMap_m_buckets);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneResourceMap, m_allHead) == 0x2A0, CutsceneResourceMap_m_allHead);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneChannelDesc, m_componentCount) == 0xC, CutsceneChannelDesc_m_componentCount);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneChannelBase) == 0x18, CutsceneChannelBase_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneChannelBaseExtern) == 0x18, CutsceneChannelBaseExtern_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneStepTime, m_frameTime) == 0x4, CutsceneStepTime_m_frameTime);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneStepTime, m_prevFrameTime) == 0x8, CutsceneStepTime_m_prevFrameTime);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneTrackBase) == 0x84, CutsceneTrackBase_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneTransformTrackBase) == 0xC8, CutsceneTransformTrackBase_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneChannelInterpolated) == 0x4C, CutsceneChannelInterpolated_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneCameraTrackBase) == 0xD0, CutsceneCameraTrackBase_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneUpgradeList) == 0x44, CutsceneUpgradeList_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneUpgradeList, sentinel) == 0x3C, CutsceneUpgradeList_sentinel);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneScene) == 0xF00, CutsceneScene_size);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneScene, m_stallFrames) == 0x830, CutsceneScene_stallFrames);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneScene, m_inCarArmsCharIds) == 0xB04, CutsceneScene_inCarArms);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneScene, m_maxCharUpgrades) == 0xB0C, CutsceneScene_maxCharUpgrades);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(offsetof(CutsceneScene, m_charUpgrades) == 0xB10, CutsceneScene_charUpgrades);
DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT(sizeof(CutsceneEventChannel) == 0x50, CutsceneEventChannel_size);
#undef DSF_CUTSCENE_TRACK_CORE_STATIC_ASSERT

class CutsceneWorldTrack : public CutsceneTrackBase {
public:
    bool8_t StepTimeCut(int32_t simStepTicks, int32_t *startSimClockTicks);
};

DSF_LAYOUT_ASSERT(offsetof(CutsceneScene, m_tracks) == 0x4, CutsceneScene_m_tracks);
DSF_LAYOUT_ASSERT(offsetof(CutsceneScene, m_trackCount) == 0x404, CutsceneScene_m_trackCount);
DSF_LAYOUT_ASSERT(offsetof(CutsceneTrackBase, m_trackTypeId) == 0x4, CutsceneTrackBase_m_trackTypeId);
DSF_LAYOUT_ASSERT(offsetof(CutsceneTrackBase, m_isEvaluated) == 0x11, CutsceneTrackBase_m_isEvaluated);

class CutsceneActiveCameraTrack : public CutsceneTrackBase {};
class CutsceneTimeScaleTrack : public CutsceneTrackBase {};
class ICutsceneOverlayRenderable {
public:
    virtual ~ICutsceneOverlayRenderable() {}
};
class CutsceneMovieTrack : public ICutsceneOverlayRenderable, public CutsceneTrackBase {};

DSF_LAYOUT_ASSERT(offsetof(CutsceneScene, m_requestedVehicleLods) == 0xAF8, CutsceneScene_reqLods);
DSF_LAYOUT_ASSERT(offsetof(CutsceneScene, m_activeCharUpgrades) == 0xB54, CutsceneScene_activeCharUpgrades);
DSF_LAYOUT_ASSERT(offsetof(CutsceneScene, m_spoolCentreTrackUids) == 0xB9C, CutsceneScene_spoolCentreTrackUids);

#endif // DSF_SPIKE_CUTSCENE_TRACK_CORE_H
