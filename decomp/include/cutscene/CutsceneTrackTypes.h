#ifndef DSF_SPIKE_CUTSCENE_TRACK_TYPES_H
#define DSF_SPIKE_CUTSCENE_TRACK_TYPES_H

#include "common/ClassFactoryHandle.h"
#include "common/FastRand.h"
#include "common/dsf_base.h"
#include "common/LocalPlayerCountService.h"
#include "common/MoodManager.h"
#include "cutscene/CutscenePtrHandle.h"
#include "cutscene/CutsceneDirector.h"
#include "vehicle/DynamicVehicleActor.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <new>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

// ============================================================================
// Basic math types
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

struct Mat44fOps {
    Vec4fOps row[4];

    void SetIdentity();
    Mat44fOps operator*(const Mat44fOps &rhs) const;
};

// ============================================================================
// Smart handle & service wrappers
// ============================================================================

#include "common/ServiceSlotRef.h"

template <typename T>
struct CopyPtrHandle {
    T *m_ptr;

    CopyPtrHandle() {}
    CopyPtrHandle(T *p) : m_ptr(p) {}
    CopyPtrHandle(const CopyPtrHandle &o) : m_ptr(o.m_ptr) {}

    T *operator->() const { return m_ptr; }
};

template <typename T>
struct ZeroPtr {
    T *m_ptr;

    ZeroPtr() : m_ptr(0) {}
    ZeroPtr(T *p) : m_ptr(p) {}

    T *operator->() const { return m_ptr; }
};

struct ZeroU32 {
    uint32_t m_val;

    ZeroU32() : m_val(0) {}
};

// ============================================================================
// Forward declarations
// ============================================================================

class CutsceneKeyframeStream;
class CutsceneChannelBase;
struct CutsceneStepTime;
class CutsceneTrackBase;
class CutsceneTransformTrackBase;
class CutsceneScene;
class CutsceneCharacter;
class CharacterManager;
class AnimEntryLookup;
class AnimResourceBankB;
class AnimEntryA;
class AnimEntryB;
class OverlayRenderLayer;
class MoviePlayer;
class SpoolSystem;
class GameVehicle;

typedef PtrHandle<CutsceneKeyframeStream> CutsceneKeyframeStreamPtr;
typedef PtrHandle<CutsceneChannelBase>    CutsceneChannelPtr;
typedef PtrHandle<CutsceneTrackBase>      CutsceneTrackPtr;
typedef PtrHandle<CutsceneScene>          CutsceneScenePtr;
DSF_STATIC_ASSERT(sizeof(CutsceneScenePtr) == 4, CutsceneScenePtr_size);
typedef PtrHandle<AnimEntryA>             AnimEntryAPtr;
typedef PtrHandle<AnimEntryB>             AnimEntryBPtr;

// ============================================================================
// External runtime / engine helpers
// ============================================================================

extern void __cdecl GameAllocator_Free(void *ptr);
extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(int32_t classId);

template <typename T>
__forceinline PtrHandle<T> ClassFactory_Create(int32_t classId) {
    ClassFactoryHandle factoryHandle = ClassFactory_MakeObject(classId);
    void *raw = factoryHandle.m_ptr;
    PtrHandle<T> res(static_cast<T *>(raw));
    ClassFactory_GetClassInfo(classId);
    return res;
}

extern int32_t __cdecl Game_Snprintf(char *dst, size_t dstSize, const char *fmt, ...);
extern int32_t __cdecl Game_StrncpySafe(char *dst, size_t dstSize, const char *src, size_t maxCount);
struct Vec3fXYZ {
    float x;
    float y;
    float z;

    Vec3fXYZ() {}
    Vec3fXYZ(float vx, float vy, float vz) : x(vx), y(vy), z(vz) {}
};

extern void __cdecl EulerYXZ_ToMat44(const Vec3fXYZ &euler, Mat44fOps *outMat);

extern float g_CameraShakeFreqMin;
extern float g_CameraShakeFreqMax;

// ============================================================================
// Engine directory & slots
// ============================================================================

class AnimEntryLookup {
public:
    AnimEntryAPtr LookupEntryA(uint32_t id);
};

class AnimResourceBankB {
public:
    AnimEntryBPtr LookupEntryB(uint32_t id, AnimEntryA *entryA);
};

#include "cockpit/CharacterManager.h"

#include "common/IActiveLifeBehaviour.h"

class IOverlayRenderable : public IActiveLifeBehaviour {
public:
    virtual void OverlayVSlot04() = 0;
    virtual void OverlayVSlot08() = 0;
    virtual void OverlayVSlot0C() = 0;
    virtual void OverlayVSlot10() = 0;
};

struct OverlayPtrArg;

class OverlayRenderLayer {
public:
    void AddOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(OverlayPtrArg overlay);
};

class __declspec(align(8)) MoviePlayer {
public:
    void **m_vftable; // +0x00
    void StopAndClose();
    bool OpenFile(const char *path);
    void SetVideoEnabled(bool8_t enabled);
};

struct MoodInstanceName {
    char     m_buf[28]; // +0x00
    uint32_t m_len;     // +0x1C

    MoodInstanceName() : m_len(0) {}
};

DSF_STATIC_ASSERT(sizeof(MoodInstanceName) == 0x20, mood_name_size);

class SpoolSystem {
public:
    bool IsEntityPresent(int32_t packageId, uint16_t entityId) const;
    bool IsLoaded(int32_t packageId, uint16_t entityId);
};

class Engine {
public:
    uint8_t                       m_pad_000[0x48];
    AnimResourceBankB * volatile  m_animResourceBankB; // +0x048
    AnimEntryLookup * volatile    m_animEntryLookup;   // +0x04C
    uint8_t                       m_pad_050[0x1B4];
    SpoolSystem                  *m_spoolSystem;       // +0x204
    uint8_t                       m_pad_208[0xA0];
    CharacterManager             *m_characterManager;  // +0x2A8
    uint8_t                       m_pad_2AC[0x84];
    OverlayRenderLayer           *m_overlayRenderLayer;// +0x330
    uint8_t                       m_pad_334[0x94];
    MoodManager                  *m_moodManager;       // +0x3C8
    uint8_t                       m_pad_3CC[0x378];
    uint32_t                      m_localPlayerCount;  // +0x744, service address
    MoviePlayer                  *m_moviePlayer;       // +0x748
    uint8_t                       m_pad_74C[8];
    CutsceneDirector             *m_cutsceneDirector;   // +0x754
};

DSF_STATIC_ASSERT(offsetof(Engine, m_animResourceBankB) == 0x048, eng_animB);
DSF_STATIC_ASSERT(offsetof(Engine, m_animEntryLookup) == 0x04C, eng_animLookup);
DSF_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, eng_spool);
DSF_STATIC_ASSERT(offsetof(Engine, m_characterManager) == 0x2A8, eng_char);
DSF_STATIC_ASSERT(offsetof(Engine, m_overlayRenderLayer) == 0x330, eng_ovl);
DSF_STATIC_ASSERT(offsetof(Engine, m_moodManager) == 0x3C8, eng_mood);
DSF_STATIC_ASSERT(offsetof(Engine, m_localPlayerCount) == 0x744, eng_lpc);
DSF_STATIC_ASSERT(offsetof(Engine, m_moviePlayer) == 0x748, eng_movie);

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();
#include "common/EngineServiceSlot.h"

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

inline ServiceSlotRef<LocalPlayerCountService> GetLocalPlayerCountService() {
    ServiceSlotRef<LocalPlayerCountService> ref;
    ref.ptr = LocalPlayerCountService::FromSlot(GetEngine()->m_localPlayerCount);
    return ref;
}

inline ServiceSlotRef<MoodManager> GetMoodManager() {
    ServiceSlotRef<MoodManager> ref;
    ref.ptr = GetEngine()->m_moodManager;
    return ref;
}

// ============================================================================
// AnimClipHandle & AnimHash
// ============================================================================

#include "common/AnimClipHandle.h"

class AnimNameHash {
public:
    uint32_t m_hash; // +0x00

    AnimNameHash(const char *name);
    ~AnimNameHash();

    AnimNameHash &operator=(const AnimNameHash &rhs) {
        if (this != &rhs) {
            m_hash = rhs.m_hash;
        }
        return *this;
    }

    bool operator==(const AnimNameHash &rhs) const {
        return m_hash == rhs.m_hash;
    }
};

DSF_STATIC_ASSERT(sizeof(AnimNameHash) == 4, anim_hash_sz);

// ============================================================================
// CutsceneChannel, CutsceneKeyframeStream, CutsceneSpanScanner, CutsceneScene
// ============================================================================

struct CutsceneChannelDesc {
    const char *m_name;           // +0x00
    uint32_t    m_kind;           // +0x04
    uint32_t    m_unk08;          // +0x08
    uint32_t    m_componentCount; // +0x0C
    uint32_t    m_unk10;          // +0x10
};

DSF_STATIC_ASSERT(sizeof(CutsceneChannelDesc) == 0x14, chdesc_sz);

#include "cutscene/TrackPropertyTable.h"

#include "cutscene/CutsceneKeyframeStream.h"

class CutsceneChannelBase {
public:
    const CutsceneChannelDesc *m_descriptor;      // +0x04
    CutsceneKeyframeStream    *m_keyframeStream;  // +0x08
    float                      m_lastEvalTime;    // +0x0C
    uint32_t                   m_unk10;           // +0x10
    void                      *m_currentValuePtr; // +0x14

    virtual ~CutsceneChannelBase() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void VSlot0C() {}
    virtual void VSlot10() {}
    virtual void Evaluate(float time) = 0; // +0x14
};

extern CutsceneChannelPtr __cdecl CutsceneChannel_CreateFromDescriptor(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream);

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

DSF_STATIC_ASSERT(sizeof(CutsceneSpanScanner) == 0x20, scanner_sz);

class CutsceneScene {
public:
    uint8_t m_pad_004[0x830];
    bool8_t m_isStartedOrPreloading; // +0x834
    uint8_t m_pad_835[0x0F];
    int32_t m_cutsceneId;            // +0x844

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

    CutsceneTrackPtr FindTrackByUid(uint32_t uid);
    CutsceneTrackPtr FindActiveTrackByUid(uint32_t uid);
    bool QueueCharacterUpgrade(uint16_t charId);
};

DSF_STATIC_ASSERT(offsetof(CutsceneScene, m_isStartedOrPreloading) == 0x834, scene_preload);
DSF_STATIC_ASSERT(offsetof(CutsceneScene, m_cutsceneId) == 0x844, scene_id);

// ============================================================================
// CutsceneTrackBase, CutsceneTransformTrackBase, CutsceneCameraTrackBase
// ============================================================================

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
    void *EvaluateChannelValuePtr(uint32_t channelIndex, float time);

    CutsceneTrackBase *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(sizeof(CutsceneTrackBase) == 0x84, track_base_sz);

// Destruction restores the one-slot purecall table at 0x00EA5C30.
// The transform accessors belong to the derived interface at track +0x84.
class CutsceneInterfaceBase {
public:
    virtual ~CutsceneInterfaceBase() = 0;
};

inline CutsceneInterfaceBase::~CutsceneInterfaceBase() {}

class ICutsceneTransformProvider : public CutsceneInterfaceBase {
public:
    virtual Vec4fOps GetPosition() const = 0;     // +0x04
    virtual Mat44fOps GetWorldMatrix() const = 0; // +0x08
};

class CutsceneTransformTrackBase : public CutsceneTrackBase, public ICutsceneTransformProvider {
public:
    Mat44fOps m_worldMatrix; // +0x88..+0xC7

    CutsceneTransformTrackBase();
    virtual ~CutsceneTransformTrackBase() {}
    virtual bool IsTransformTrack() { return true; }
    virtual bool IsParentReady();
    virtual void VSlot30() {}
    virtual Vec4fOps GetPosition() const { return m_worldMatrix.row[3]; }
    virtual Mat44fOps GetWorldMatrix() const { return m_worldMatrix; }
};

DSF_STATIC_ASSERT(sizeof(CutsceneTransformTrackBase) == 0xC8, xform_base_sz);

class CutsceneCameraTrackBase : public CutsceneTransformTrackBase {
public:
    float   m_fovRadians; // +0xC8
    bool8_t m_isCutFrame; // +0xCC
    uint8_t m_padCD[3];

    CutsceneCameraTrackBase();
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick);
    virtual void SyncAtFrameTime(const CutsceneStepTime &stepTime);
};

DSF_STATIC_ASSERT(sizeof(CutsceneCameraTrackBase) == 0xD0, cam_base_sz);

// ============================================================================
// CutsceneActiveCameraTrack & CutsceneCameraTrack
// ============================================================================

extern const CutsceneChannelDesc g_CutsceneActiveCameraTrack_ChannelDesc;

struct CameraShakeLayer {
    float   m_phase[3];  // +0x00..+0x0B
    float   m_amplitude; // +0x0C
    bool8_t m_enabled;   // +0x10
    uint8_t m_pad11[3];  // +0x11..+0x13

    __forceinline void Reset() {
        m_phase[2] = 0.0f;
        m_phase[1] = 0.0f;
        m_phase[0] = 0.0f;
        m_amplitude = 0.0f;
        m_enabled = 0;
    }
};

DSF_STATIC_ASSERT(sizeof(CameraShakeLayer) == 0x14, shake_layer_sz);

extern const TrackPropertyTable  g_CutsceneCameraTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneCameraTrack_ChannelDescs[11];

class CutsceneCameraTrack : public CutsceneCameraTrackBase {
public:
    uint32_t                            m_properties[4];        // +0xD0..+0xDF
    ZeroPtr<CutsceneTransformTrackBase> m_targetTrack;          // +0xE0
    bool8_t                             m_shadowNearOverride;   // +0xE4
    uint8_t                             m_padE5[3];             // +0xE5..+0xE7
    float                               m_clipNearZ;            // +0xE8
    float                               m_clipFarZ;             // +0xEC
    CameraShakeLayer                    m_shakeLayers[3];       // +0xF0..+0x12B
    Vec3f                               m_shakeTransScale;      // +0x12C..+0x137
    Vec3f                               m_shakeRotScale;        // +0x138..+0x143
    float                               m_shakeMasterInfluence; // +0x144
    bool8_t                             m_shakeGlobalSpace;     // +0x148
    uint8_t                             m_pad149[3];

    CutsceneCameraTrack();
    virtual uint32_t GetPropertyD4() const;
    virtual int32_t IsPropertyD8Set() const;
    virtual int32_t IsPropertyDCClear() const;
    virtual bool8_t GetShadowNearOverride() const;
    virtual float GetClipNearZ() const;
    virtual float GetClipFarZ() const;
    void ResetShake();
    virtual void Activate();
    virtual void PreStepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual bool IsParentReady();
    virtual void VSlot30() {}
    void StepShakeLayer(CameraShakeLayer *layer, CutsceneChannelPtr channel, int32_t valueOffset);
};

DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_properties) == 0xD0, cam_prop);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_targetTrack) == 0xE0, cam_tgt);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shadowNearOverride) == 0xE4, cam_shadow_near);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_clipNearZ) == 0xE8, cam_near);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_clipFarZ) == 0xEC, cam_far);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shakeLayers) == 0xF0, cam_shake);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shakeTransScale) == 0x12C, cam_ts);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shakeRotScale) == 0x138, cam_rs);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shakeMasterInfluence) == 0x144, cam_mi);
DSF_STATIC_ASSERT(offsetof(CutsceneCameraTrack, m_shakeGlobalSpace) == 0x148, cam_gs);

// ============================================================================
// CutsceneCharacterDesc, Character tables & CutsceneCharacterTrack
// ============================================================================

struct CutsceneCharacterDesc {
    uint32_t     m_unk00;       // +0x00
    uint32_t     m_unk04;       // +0x04
    uint32_t     m_animBankAId; // +0x08
    AnimNameHash m_animHash;    // +0x0C
};

DSF_STATIC_ASSERT(sizeof(CutsceneCharacterDesc) == 0x10, char_desc_sz);

extern const char *g_CutsceneCharacterNames[0x15B];
extern CutsceneCharacterDesc g_CutsceneCharacterDescTable[0x15B];
extern const char *g_CutsceneAnimTriggerNames[];

extern const TrackPropertyTable  g_CutsceneCharacterTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneCharacterTrack_ChannelDescs[8];

class CutsceneCharacterTrack : public CutsceneTransformTrackBase {
public:
    ZeroU32                m_propC8;           // +0xC8
    uint32_t               m_propCC;           // +0xCC
    uint32_t               m_activeCharNameId; // +0xD0
    CutsceneCharacterDesc *m_charDesc;         // +0xD4
    CutsceneCharacter     *m_spawnedCharacter; // +0xD8
    AnimClipHandle         m_animClipHandle;   // +0xDC

    CutsceneCharacterTrack();
    virtual ~CutsceneCharacterTrack();

    void DespawnCharacter();
    uint32_t CheckAssetsLoaded();
    virtual void Activate() {}
    virtual void Deactivate();
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void Update(const CutsceneStepTime &stepTime) {}
    virtual void SetProperty(uint32_t index, int32_t type, const uint32_t *value) {}
    virtual void VSlot30() {}

    CutsceneCharacterTrack *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(CutsceneCharacterTrack, m_propC8) == 0xC8, chr_prop);
DSF_STATIC_ASSERT(offsetof(CutsceneCharacterTrack, m_activeCharNameId) == 0xD0, chr_id);
DSF_STATIC_ASSERT(offsetof(CutsceneCharacterTrack, m_charDesc) == 0xD4, chr_desc);
DSF_STATIC_ASSERT(offsetof(CutsceneCharacterTrack, m_spawnedCharacter) == 0xD8, chr_spawn);
DSF_STATIC_ASSERT(offsetof(CutsceneCharacterTrack, m_animClipHandle) == 0xDC, chr_clip);

// ============================================================================
// CutsceneTriggerTrack
// ============================================================================

extern const TrackPropertyTable  g_CutsceneTriggerTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneTriggerTrack_ChannelDesc;

class CutsceneTriggerTrack : public CutsceneTrackBase {
public:
    uint32_t m_properties[1]; // +0x84
};

// ============================================================================
// CutsceneMovieTrack
// ============================================================================

extern const CutsceneChannelDesc g_CutsceneMovieTrack_ChannelDescs[6];

class CutsceneMovieTrack : public IOverlayRenderable, public CutsceneTrackBase {
public:
    CutsceneSpanScanner m_movieSpanScanner;           // +0x088..+0x0A7
    char                m_currentMovieFilename[1024]; // +0x0A8..+0x4A7
    float               m_srcRect0;                   // +0x4A8
    float               m_srcRect1;                   // +0x4AC
    float               m_srcRect2;                   // +0x4B0
    float               m_srcRect3;                   // +0x4B4
    float               m_dstRect0;                   // +0x4B8
    float               m_dstRect1;                   // +0x4BC
    float               m_dstRect2;                   // +0x4C0
    float               m_dstRect3;                   // +0x4C4
    bool8_t             m_unk4C8;                     // +0x4C8
    uint8_t             m_pad4C9[3];                  // +0x4C9..+0x4CB
    float               m_startOffsetSec;             // +0x4CC
    uint32_t            m_unk4D0;                     // +0x4D0
    uint32_t            m_syncStallFlag;              // +0x4D4
    uint32_t            m_unk4D8;                     // +0x4D8
    float               m_catchupDeltaSec;            // +0x4DC
    bool8_t             m_unk4E0;                     // +0x4E0
    bool8_t             m_isPlayingFlag;              // +0x4E1
    bool8_t             m_catchupPending;             // +0x4E2
    uint8_t             m_pad4E3;                     // +0x4E3
    CutsceneSpanScanner m_catchupSpanScanner;         // +0x4E4..+0x503

    CutsceneMovieTrack();
    virtual ~CutsceneMovieTrack();

    void StopMovie();
    virtual void Activate() {}
    virtual void Deactivate();
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void VSlot30() {}
    virtual void OverlayVSlot04() {}
    virtual void OverlayVSlot08() {}
    virtual void OverlayVSlot0C() {}
    virtual void OverlayVSlot10() {}
    void OpenMovie(const char *filename, float timeSec, bool8_t videoEnabled);

    CutsceneMovieTrack *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_movieSpanScanner) == 0x088, mov_scan);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_currentMovieFilename) == 0x0A8, mov_name);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_srcRect0) == 0x4A8, mov_src);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_dstRect0) == 0x4B8, mov_dst);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_startOffsetSec) == 0x4CC, mov_start);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_syncStallFlag) == 0x4D4, mov_stall);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_catchupDeltaSec) == 0x4DC, mov_delta);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_isPlayingFlag) == 0x4E1, mov_play);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_catchupPending) == 0x4E2, mov_pend);
DSF_STATIC_ASSERT(offsetof(CutsceneMovieTrack, m_catchupSpanScanner) == 0x4E4, mov_cscan);

// ============================================================================
// CutsceneMoodTrack
// ============================================================================

extern const TrackPropertyTable  g_CutsceneMoodTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneMoodTrack_ChannelDesc;

class CutsceneMoodTrack : public CutsceneTrackBase {
public:
    uint32_t         m_moodNameId;       // +0x84
    MoodInstanceName m_moodInstanceName; // +0x88..+0xA7
    bool8_t          m_moodApplied;      // +0xA8
    uint8_t          m_padA9[3];

    CutsceneMoodTrack();
    virtual ~CutsceneMoodTrack();

    void DeactivateMood();
    void ActivateMood();
    virtual void Activate();
    virtual void Deactivate();
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void SetProperty(uint32_t index, int32_t type, const uint32_t *value) {}

    CutsceneMoodTrack *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(CutsceneMoodTrack, m_moodNameId) == 0x84, mood_id);
DSF_STATIC_ASSERT(offsetof(CutsceneMoodTrack, m_moodInstanceName) == 0x88, mood_name);
DSF_STATIC_ASSERT(offsetof(CutsceneMoodTrack, m_moodApplied) == 0xA8, mood_app);

// ============================================================================
// CutsceneVehicleTrack & CutsceneVehicleOccupantTrack
// ============================================================================

#include "vehicle/VehicleHandle.h"
#include "vehicle/VehicleDynamicsHandle.h"

class GameVehicle {
public:
    MutableVehicleDynamicsHandle GetVehicleDynamics();
    uint8_t              m_pad_000[0x53C];
    DynamicVehicleActor *m_dynamicActor; // +0x53C
};

DSF_STATIC_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_dyn);

class CutsceneVehicleTrack : public CutsceneTransformTrackBase {
public:
    int32_t      m_modelId;
    uint8_t      m_pad_0CC[0x0C];
    int32_t      m_passengerModels[4];  // +0xD8..+0xE7
    uint8_t      m_pad_0E8[4];
    int32_t      m_isPlayer;
    uint8_t      m_pad_0F0[4];
    int32_t      m_matchOnly;
    uint8_t      m_pad_0F8[0x0C];
    int32_t      m_spooledModelId;       // +0x104
    bool8_t      m_spoolPending;         // +0x108
    bool8_t      m_vehicleSpawned;        // +0x109
    uint8_t      m_pad_10A[0x0A];       // +0x10A..+0x113
    GameVehicle *m_gameVehicle;         // +0x114
    void        *m_pathController;      // +0x118
    GameVehicle *m_externalVehicle;     // +0x11C

    __declspec(noinline) bool ShouldUsePlayerVehicle();
    int32_t EffectiveVehicleModel();
    void LockPowertrain();
    void UnlockPowertrain();
    void DespawnVehicle();
    void SpawnVehicle(float time);
    void SetTargetVehicle(VehicleHandle vehicle);
    void SyncSpoolHook();
    virtual void SetProperty(uint32_t index, int32_t type, const uint32_t *value);
    virtual void SetPropertiesBulk(uint32_t count, const uint32_t *values);
    virtual void Activate();

    uint16_t GetPassengerModelId(int32_t seatIndex) const;
};

DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_passengerModels) == 0xD8, vt_pass);

DSF_STATIC_ASSERT(offsetof(Engine, m_cutsceneDirector) == 0x754, engine_director);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_modelId) == 0xC8, vt_model);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_isPlayer) == 0xEC, vt_player);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_matchOnly) == 0xF4, vt_match_only);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_externalVehicle) == 0x11C, vt_ext);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_vehicleSpawned) == 0x109, vt_spawned);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleTrack, m_gameVehicle) == 0x114, vt_gv);

extern const TrackPropertyTable  g_CutsceneVehicleOccupantTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneVehicleOccupantTrack_ChannelDesc;

class CutsceneVehicleOccupantTrack : public CutsceneTrackBase {
public:
    uint32_t       m_vehicleTrackUid; // +0x84
    uint32_t       m_seatIndex;       // +0x88
    AnimClipHandle m_clipHandles[2];  // +0x8C..+0x93
    int32_t        m_activeClipSlot;  // +0x94

    CutsceneVehicleOccupantTrack();
    virtual ~CutsceneVehicleOccupantTrack() {}
    virtual void Update(const CutsceneStepTime &stepTime) {}
    virtual bool IsParentReady() { return true; }

    OccupantAnimController *GetOccupantAnimController();
    CutsceneVehicleOccupantTrack *ScalarDeletingDtor(uint32_t flags);
};

DSF_STATIC_ASSERT(offsetof(CutsceneVehicleOccupantTrack, m_vehicleTrackUid) == 0x84, vot_uid);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleOccupantTrack, m_seatIndex) == 0x88, vot_seat);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleOccupantTrack, m_clipHandles) == 0x8C, vot_clips);
DSF_STATIC_ASSERT(offsetof(CutsceneVehicleOccupantTrack, m_activeClipSlot) == 0x94, vot_slot);

// ============================================================================
// CutsceneCharacterPreloadTrack
// ============================================================================

extern const TrackPropertyTable  g_CutsceneCharacterPreloadTrack_PropTable;
extern const CutsceneChannelDesc g_CutsceneCharacterPreloadTrack_ChannelDesc;

class CutsceneCharacterPreloadTrack : public CutsceneTrackBase {
public:
    virtual bool HasValidPreloadCondition() { return false; } // +0x34
    uint32_t m_properties[1]; // +0x84

    bool IsPreloaded();
};

// ============================================================================
// CutsceneEffectTrack
// ============================================================================

struct CutsceneEffectEvent {
    uint8_t  m_pad_00[0x08];
    uint32_t m_parentTrackUid; // +0x08
    Vec3f    m_pos;            // +0x0C..+0x17
    Vec3f    m_euler;          // +0x18..+0x23
};

DSF_STATIC_ASSERT(offsetof(CutsceneEffectEvent, m_parentTrackUid) == 0x08, eff_uid);
DSF_STATIC_ASSERT(offsetof(CutsceneEffectEvent, m_pos) == 0x0C, eff_pos);
DSF_STATIC_ASSERT(offsetof(CutsceneEffectEvent, m_euler) == 0x18, eff_euler);

extern const CutsceneChannelDesc g_CutsceneEffectTrack_ChannelDesc;

class CutsceneEffectTrack : public CutsceneTrackBase {
public:
    CutsceneEffectTrack();
    virtual ~CutsceneEffectTrack() {}
    virtual void Activate() {}
    virtual void Deactivate() {}
    virtual void StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {}
    virtual void Update(const CutsceneStepTime &stepTime) {}
    virtual void VSlot30() {}

    CutsceneTrackBase *BuildEventMatrix(Mat44fOps *outMat, const CutsceneEffectEvent *evt);
    CutsceneEffectTrack *ScalarDeletingDtor(uint32_t flags);
};

// ============================================================================
// CutsceneParticleTrack
// ============================================================================

extern const TrackPropertyTable  g_CutsceneParticleTrack_PropDesc;
extern const CutsceneChannelDesc g_CutsceneParticleTrack_ChannelDescs[7];

class CutsceneParticleTrack : public CutsceneTransformTrackBase {
public:
    int32_t  m_effectTableIndex; // +0xC8
    uint32_t m_fieldCC;          // +0xCC

    uint32_t GetFieldCC();
};

DSF_STATIC_ASSERT(offsetof(CutsceneParticleTrack, m_effectTableIndex) == 0xC8, pt_idx);
DSF_STATIC_ASSERT(offsetof(CutsceneParticleTrack, m_fieldCC) == 0xCC, pt_cc);


// ============================================================================
// CutscenePropTrack & CutsceneCoronaTrack (0x0082CB90, 0x00830EA0)
// ============================================================================

class CutscenePropTrack : public CutsceneTransformTrackBase {
public:
    void    *m_propProxyVftable; // +0xC8
    int32_t  m_modelIndex;       // +0xCC
    float    m_startVelocity[3]; // +0xD0..+0xDB

    uint32_t m_propertyDC;
    uint32_t m_propertyE0;

    Vec4fOps GetStartVelocity() const;
    uint32_t GetPropertyDC() const;
    int32_t HasPropertyE0() const;
};

DSF_STATIC_ASSERT(offsetof(CutscenePropTrack, m_propProxyVftable) == 0xC8, prop_proxy);
DSF_STATIC_ASSERT(offsetof(CutscenePropTrack, m_modelIndex) == 0xCC, prop_model);
DSF_STATIC_ASSERT(offsetof(CutscenePropTrack, m_startVelocity) == 0xD0, prop_vel);
DSF_STATIC_ASSERT(offsetof(CutscenePropTrack, m_propertyDC) == 0xDC, prop_dc);
DSF_STATIC_ASSERT(offsetof(CutscenePropTrack, m_propertyE0) == 0xE0, prop_e0);

class CutsceneCoronaTrack : public CutsceneTrackBase {
public:
    int32_t m_coronaHandle; // +0x84

    virtual void Activate();
};

DSF_STATIC_ASSERT(offsetof(CutsceneCoronaTrack, m_coronaHandle) == 0x84, corona_handle);
DSF_STATIC_ASSERT(sizeof(CutsceneCoronaTrack) == 0x88, corona_size);

#define DSF_CUTSCENE_TRACK_TYPES_STATIC_ASSERT(cond, name) typedef char dsf_cutscene_track_types_sa_##name[(cond) ? 1 : -1]
DSF_CUTSCENE_TRACK_TYPES_STATIC_ASSERT(sizeof(CutsceneChannelBase) == 0x18, CutsceneChannelBase_size);
DSF_CUTSCENE_TRACK_TYPES_STATIC_ASSERT(sizeof(CutsceneTriggerTrack) == 0x88, CutsceneTriggerTrack_size);
DSF_CUTSCENE_TRACK_TYPES_STATIC_ASSERT(sizeof(CutsceneCharacterPreloadTrack) == 0x88, CutsceneCharacterPreloadTrack_size);
#undef DSF_CUTSCENE_TRACK_TYPES_STATIC_ASSERT

#endif // DSF_SPIKE_CUTSCENE_TRACK_TYPES_H
