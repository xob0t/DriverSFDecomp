#ifndef DSF_SPIKE_CUTSCENE_TRACK_CORE_H
#define DSF_SPIKE_CUTSCENE_TRACK_CORE_H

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

extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void * __cdecl ObjectPool_Alloc(int32_t poolId);
extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t length);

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

struct Vec3f {
    float x;
    float y;
    float z;

    Vec3f() {}
    Vec3f(float vx, float vy, float vz) {
        z = vz;
        y = vy;
        x = vx;
    }

    Vec3f operator*(float s) const {
        Vec3f r;
        r.x = x * s;
        r.y = y * s;
        r.z = z * s;
        return r;
    }
};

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

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class CutsceneSceneSubobj83C {
public:
    uint32_t m_value; // +0x04

    CutsceneSceneSubobj83C();
    virtual ~CutsceneSceneSubobj83C() {}
};

class CutsceneTrackBase;

typedef PtrHandle<CutsceneTrackBase> CutsceneTrackPtr;

class CutsceneScene : public IActiveLifeBehaviour {
public:
    CutsceneTrackBase    *m_tracks[256];       // +0x004..+0x403
    uint32_t              m_trackCount;        // +0x404
    CutsceneTrackBase    *m_sortedTracks[256]; // +0x408..+0x807
    uint32_t              m_sortedTrackCount;  // +0x808
    uint8_t               m_pad80C[0x30];      // +0x80C..+0x83B
    CutsceneSceneSubobj83C m_subobj83C;        // +0x83C..+0x843
    int32_t               m_cutsceneId;        // +0x844
    bool8_t               m_timeCutFlag;       // +0x848
    bool8_t               m_forceTrafficOff;   // +0x849
    uint8_t               m_pad84A[2];         // +0x84A..+0x84B
    CutsceneResourceMap   m_resourceMap;       // +0x84C..+0xAEF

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
    virtual void VSlot2C() {}
    virtual ICutsceneStringTable *GetStringTable() = 0; // +0x30

    void ClearTracks();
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
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void Activate() {}  // +0x0C
    virtual void Reset() {}     // +0x10

    void Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream);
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
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void Activate() {}
    virtual void Reset() {}
    virtual void PureSlot() = 0;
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

    CutsceneEventChannel();
    virtual void PureSlot() {}
};

class CutsceneChannelDerived : public CutsceneChannelBaseExtern {
public:
    virtual void PureSlot() {}
    CutsceneChannelDerived *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// CutsceneTrackBase, CutsceneTransformTrackBase, CutsceneCameraTrackBase
// ============================================================================

struct TrackPropertyDesc {
    const char *m_name; // +0x00
    int32_t     m_type; // +0x04
};

struct TrackPropertyTable {
    uint32_t                 m_count;   // +0x00
    const TrackPropertyDesc *m_entries; // +0x04
};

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
    virtual bool VSlot04() { return false; }
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void VSlot14() {}
    virtual void VSlot18() {}
    virtual void VSlot1C() {}
    virtual void VSlot20() {}
    virtual void VSlot24() {}
    virtual void VSlot28() {}
    virtual void VSlot2C() {}
    virtual void VSlot30() {}
    virtual uint32_t GetParentTrackUid() { return 0; }            // +0x34
    virtual void VSlot38() {}                                     // +0x38
    virtual bool ShouldStepWithSubticks() const { return false; } // +0x3C
    virtual void VSlot40() {}                                     // +0x40
    virtual void VSlot44() {}                                     // +0x44
    virtual void VSlot48() {}                                     // +0x48
    virtual void EvaluateAtTime(float time) {}                    // +0x4C

    void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick);
    void SyncAtFrameTime(const CutsceneStepTime &stepTime);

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
    bool IsParentReady();
    void InvalidateChannels();
    void SetProperty(uint32_t index, int32_t type, const uint32_t *value);
    void SetPropertiesBulk(uint32_t count, const uint32_t *values);
    void Activate();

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
    virtual void VSlot04() {}
    virtual Mat44fOps GetWorldMatrix() const = 0;
};

class CutsceneTransformTrackBase : public CutsceneTrackBase, public ICutsceneTransformProvider {
public:
    Mat44fOps m_worldMatrix; // +0x88..+0xC7

    CutsceneTransformTrackBase();
    virtual Mat44fOps GetWorldMatrix() const { return m_worldMatrix; }
};

class CutsceneCameraTrackBase : public CutsceneTransformTrackBase {
public:
    float   m_fovRadians; // +0xC8
    bool8_t m_isCutFrame; // +0xCC
    uint8_t m_padCD[3];

    CutsceneCameraTrackBase();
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
bool8_t __cdecl ICF_ReturnFalse();

#endif // DSF_SPIKE_CUTSCENE_TRACK_CORE_H
