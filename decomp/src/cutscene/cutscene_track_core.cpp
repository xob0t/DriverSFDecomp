#include "cutscene/CutsceneTrackCore.h"

#pragma comment(linker, "/alternatename:??0CutsceneChannelBaseExtern@@QAE@XZ=??0CutsceneChannelBase@@QAE@XZ")
#pragma comment(linker, "/alternatename:??1CutsceneChannelBaseExtern@@UAE@XZ=??1CutsceneChannelBase@@UAE@XZ")

static __forceinline float ClampFloatRange(float v, float lo, float hi) {
    if (v > hi) {
        v = hi;
    } else if (v < lo) {
        return lo;
    }
    return v;
}

// FUNCTION: DRIVER 0x00820160
SubobjSecondaryPtr::SubobjSecondaryPtr(SubobjDerivedMI *const &src) {
    m_ptr = static_cast<SubobjSecondaryBase *>(src);
}

// FUNCTION: DRIVER 0x00820180
template <>
void CutsceneFixedPoolList<uint32_t, 64>::Remove(const uint32_t &val) {
    IntrusiveNode<uint32_t> *end = reinterpret_cast<IntrusiveNode<uint32_t> *>(&sentinel);
    IntrusiveNode<uint32_t> *it = sentinel.next;
    while (it != end) {
        if (it->value == val) {
            IntrusiveNode<uint32_t> *prev = it->prev;
            IntrusiveNode<uint32_t> *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = pool_free_head;
            ++free_count;
            --active_count;
            pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x008201D0
void CutsceneFixedPoolList<uint16_t, 4>::PushBack(const uint16_t &val) {
    CutsceneUpgradeNode *node = pool_free_head;
    if (free_count != 0) {
        CutsceneUpgradeNode *nextFree = static_cast<CutsceneUpgradeNode *>(node->prev);
        new (&node->value) uint16_t(val);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) uint16_t(val);
        ++pool_free_head;
    }
    ++active_count;
    CutsceneUpgradeLink *end = &sentinel;
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x0081EEA0
bool CutsceneScene::QueueCharacterUpgrade(uint16_t charId) {
    if (charId != 0xFFFFu && m_charUpgrades.active_count < m_maxCharUpgrades) {
        CutsceneUpgradeLink *end = &m_charUpgrades.sentinel;
        CutsceneUpgradeLink *it = m_charUpgrades.sentinel.next;
        if (it != end) {
            do {
                if (static_cast<CutsceneUpgradeNode *>(it)->value == charId) {
                    break;
                }
                it = it->next;
            } while (it != end);
            _ReadWriteBarrier();
            if (it != end) {
                return true;
            }
        }
        m_charUpgrades.PushBack(charId);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00820230
void VCallSlot5Target::CallSlot5() {
    VSlot14();
}

// FUNCTION: DRIVER 0x00820280
CutsceneScene *CutsceneScene::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneScene::~CutsceneScene();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x008202C0
void CutsceneCameraTrackBase::StepEvaluate(const CutsceneStepTime &stepTime, int32_t subTick) {
    if (ShouldStepWithSubticks()) {
        EvaluateAtTime(static_cast<float>(subTick) * (1.0f / 120.0f) + stepTime.m_prevFrameTime);
    } else if (!m_isEvaluated) {
        EvaluateAtTime(stepTime.m_frameTime + (1.0f / 120.0f));
    }
}

// FUNCTION: DRIVER 0x00820330
void CutsceneCameraTrackBase::SyncAtFrameTime(const CutsceneStepTime &stepTime) {
    if (!ShouldStepWithSubticks()) {
        EvaluateAtTime(stepTime.m_frameTime);
    }
}

// FUNCTION: DRIVER 0x00820360
CutsceneCameraTrackBase::CutsceneCameraTrackBase()
    : CutsceneTransformTrackBase() {
    m_fovRadians = 1.04719675f;
    m_isCutFrame = 0;
}

// FUNCTION: DRIVER 0x008203B0
bool8_t IcfBoolStub::ReturnFalse() {
    return 0;
}

// FUNCTION: DRIVER 0x008206A0
CutsceneChannelBase::CutsceneChannelBase() {
    m_descriptor = 0;
    m_keyframeStream = 0;
    m_lastEvalTime = 0.0f;
    m_unk10 = 0;
    m_currentValuePtr = 0;
}

// FUNCTION: DRIVER 0x008206C0
void CutsceneChannelBase::Init(const CutsceneChannelDesc *desc, CutsceneKeyframeStream *stream) {
    m_descriptor = desc;
    m_keyframeStream = stream;
    stream->SetComponentCount(desc->m_componentCount);
}

// FUNCTION: DRIVER 0x00820D40
CutsceneChannelBase::~CutsceneChannelBase() {
    ClassFactory_Delete(m_keyframeStream);
}

// FUNCTION: DRIVER 0x00820DE0
CutsceneChannelBase *CutsceneChannelBase::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneChannelBase::~CutsceneChannelBase();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00820E80
CutsceneChannelTypeA *CutsceneChannelTypeA::PoolAlloc(int32_t poolId) {
    void *mem = ObjectPool_Alloc(poolId);
    if (mem != 0) {
        return new (mem) CutsceneChannelTypeA();
    }
    return 0;
}

// FUNCTION: DRIVER 0x00820EE0
CutsceneChannelTypeB *CutsceneChannelTypeB::PoolAlloc(int32_t poolId) {
    void *mem = ObjectPool_Alloc(poolId);
    if (mem != 0) {
        return new (mem) CutsceneChannelTypeB();
    }
    return 0;
}

// FUNCTION: DRIVER 0x00820F80
CutsceneEventChannel::CutsceneEventChannel()
    : CutsceneChannelBaseExtern(),
      m_nextEventIndex(0) {
    _WriteBarrier();
    m_unk1C = 0;
    m_unk20 = 0;
    m_unk24 = 0;
    m_unk28 = -1;
    m_unk2C = -1;
}

// FUNCTION: DRIVER 0x008210C0
Quatf CutsceneQuatOps::Log(const Quatf &q) {
    float angle = acosf(ClampFloatRange(q.w, 0.0f, 1.0f));
    float s = sinf(angle);
    Quatf result;
    if (s > 0.0f) {
        float coeff = angle / s;
        result = Quatf(Vec3f(q.x, q.y, q.z) * coeff, 0.0f);
    } else {
        result = Quatf(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return result;
}

// FUNCTION: DRIVER 0x00821400
Quatf CutsceneQuatOps::Squad(const Quatf &q0, const Quatf &q1, const Quatf &s0, const Quatf &s1, float t) {
    Quatf a = Slerp(q0, q1, t);
    Quatf b = Slerp(s0, s1, t);
    return Slerp(a, b, (1.0f - t) * t * 2.0f);
}

// FUNCTION: DRIVER 0x00821B40
CutsceneChannelDerived *CutsceneChannelDerived::ScalarDeletingDtor(uint32_t flags) {
    this->CutsceneChannelBaseExtern::~CutsceneChannelBaseExtern();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00821BB0
CutsceneSceneSubobj83C::CutsceneSceneSubobj83C() {
    m_value = 0;
}

// FUNCTION: DRIVER 0x00821BF0 SIZE 0x6A
__declspec(noinline) void *CutsceneResourceMap::FindByName(const char *name) {
    uint32_t hash = Hash_ComputeCrc32DefaultSeed(name, static_cast<uint32_t>(strlen(name)));
    CutsceneResourceNode *node = FindNode(hash);
    if (node != 0) {
        return node->value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00821C60
void CutsceneResourceMap::InsertOrUpdate(const char *name, void *value) {
    uint32_t hash = Hash_ComputeCrc32DefaultSeed(name, static_cast<uint32_t>(strlen(name)));
    CutsceneResourceNode *node = FindNode(hash);
    if (node != 0) {
        node->value = value;
        return;
    }
    InsertHashPair(CutsceneResourcePair(hash, value));
}

// FUNCTION: DRIVER 0x00821D00
__declspec(noinline) CutsceneResourceInsertResult CutsceneResourceMap::InsertHashPair(const CutsceneResourcePair &pair) {
    uint32_t key = pair.key;
    uint32_t bucketIdx = key % 37u;
    CutsceneResourceNode **bucket = &m_buckets[bucketIdx];
    for (CutsceneResourceNode *it = *bucket; it != 0; it = it->nextInBucket) {
        if (it->key == key) {
            return CutsceneResourceInsertResult(it, 0);
        }
    }
    CutsceneResourceNode *node = m_pool.AllocNode(pair);
    if (*bucket != 0) {
        node->nextInAll = (*bucket)->nextInAll;
        node->nextInBucket = (*bucket)->nextInBucket;
        (*bucket)->nextInAll = node;
        (*bucket)->nextInBucket = node;
    } else {
        node->nextInAll = m_allHead;
        node->nextInBucket = 0;
        *bucket = node;
        m_allHead = node;
    }
    return CutsceneResourceInsertResult(node, 1);
}

// FUNCTION: DRIVER 0x00821DD0
void CutsceneTrackBase::Init(
    int32_t trackTypeId,
    CutsceneScene *ownerScene,
    uint32_t trackUid,
    const TrackPropertyTable *propertyTable,
    uint32_t *propertyValues
) {
    m_trackTypeId = trackTypeId;
    m_ownerScene = ownerScene;
    m_trackUid = trackUid;
    m_isEvaluated = 0;
    m_propertyTable = propertyTable;
    m_propertyValues = propertyValues;
}

// FUNCTION: DRIVER 0x00821E00
void CutsceneTrackBase::AddChannel(CutsceneChannelBase *channel) {
    if (m_channelCount < 24) {
        m_channels[m_channelCount] = channel;
        ++m_channelCount;
    }
}

// FUNCTION: DRIVER 0x00821E20
CutsceneTrackBase::CutsceneTrackBase()
    : m_trackTypeId(-1),
      m_ownerScene(0),
      m_trackUid(0),
      m_isActive(0),
      m_isEvaluated(0),
      m_handleOrParentId(-1),
      m_propertyTable(0),
      m_propertyValues(0),
      m_channelCount(0) {
}

// FUNCTION: DRIVER 0x00821E50
CutsceneChannelPtr CutsceneTrackBase::GetChannel(uint32_t index) {
    if (index < m_channelCount) {
        return CutsceneChannelPtr(m_channels[index]);
    }
    return CutsceneChannelPtr(0);
}

// FUNCTION: DRIVER 0x00821E80
const char *CutsceneTrackBase::ResolveStringId(uint32_t stringId) {
    return m_ownerScene->GetStringTable()->ResolveString(stringId);
}

// FUNCTION: DRIVER 0x00821EA0
void *CutsceneTrackBase::ResolveAnimResource(uint32_t stringId) {
    const char *name = m_ownerScene->GetStringTable()->ResolveString(stringId);
    if (name != 0) {
        return m_ownerScene->FindResourceByName(name);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00821EE0
bool CutsceneTransformTrackBase::IsParentReady() {
    if (GetParentTrackUid() != 0) {
        CutsceneScene *scene = m_ownerScene;
        CutsceneTrackPtr parent = scene->FindActiveTrackByUid(GetParentTrackUid());
        if (parent.m_ptr != 0 && parent->m_isEvaluated != 0) {
            return parent->m_handleOrParentId != -1;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x00822240
void CutsceneTrackBase::InvalidateChannels() {
    m_isEvaluated = 0;
    for (uint32_t i = 0; i < m_channelCount; ++i) {
        CutsceneChannelBase *ch = GetChannelAt(i);
        if (ch != 0) {
            ch->Reset();
        }
    }
}

// FUNCTION: DRIVER 0x00822270
void CutsceneTrackBase::SetProperty(uint32_t index, int32_t type, const uint32_t *value) {
    const TrackPropertyDesc *desc = GetPropertyDesc(index);
    if (type == desc->m_type && m_propertyValues != 0) {
        m_propertyValues[index] = *value;
        InvalidateChannels();
    }
}

// FUNCTION: DRIVER 0x008222B0
void CutsceneTrackBase::SetPropertiesBulk(uint32_t count, const uint32_t *values) {
    for (uint32_t i = 0; i < count; ++i) {
        CutsceneTrackBase::SetProperty(i, GetPropertyDesc(i)->m_type, &values[i]);
    }
}

// FUNCTION: DRIVER 0x00822340
void CutsceneTrackBase::Activate() {
    for (uint32_t i = 0; i < m_channelCount; ++i) {
        CutsceneChannelBase *ch = GetChannelAt(i);
        if (ch != 0) {
            ch->Activate();
        }
    }
    m_isActive = 1;
    InvalidateChannels();
}

// FUNCTION: DRIVER 0x008223A0 SIZE 0x7B
CutsceneTrackBase::~CutsceneTrackBase() {
    for (uint32_t i = 0; i < m_channelCount; ++i) {
        ClassFactory_Delete(m_channels[i]);
    }
    m_channelCount = 0;
}

// FUNCTION: DRIVER 0x008224A0
__declspec(noinline) void CutsceneKeyframeStream::SetComponentCount(uint32_t componentCount) {
    m_entryStride = componentCount * 4 + 8;
}

// FUNCTION: DRIVER 0x008224C0
void CutsceneKeyframeStream::SetData(uint32_t keyCount, void *keyData) {
    m_keyCount = keyCount;
    m_keyData = static_cast<uint8_t *>(keyData);
}

// FUNCTION: DRIVER 0x00822510
void __cdecl Mat44_NegateBasisXZ(Mat44fOps &mat) {
    Vec4fOps &x = mat.row[0];
    Vec4fOps &z = mat.row[2];
    x = Vec4fOps(-x.x, -x.y, -x.z, -x.w);
    z = Vec4fOps(-z.x, -z.y, -z.z, -z.w);
}

// FUNCTION: DRIVER 0x008225D0
void __cdecl Mat44_NegateBasisXZ_Dup(Mat44fOps &mat) {
    Vec4fOps &x = mat.row[0];
    Vec4fOps &z = mat.row[2];
    x = Vec4fOps(-x.x, -x.y, -x.z, -x.w);
    z = Vec4fOps(-z.x, -z.y, -z.z, -z.w);
}

// FUNCTION: DRIVER 0x00822690
float __cdecl Math_WrapAnglePi(float angle) {
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

// FUNCTION: DRIVER 0x008226F0
float __cdecl Math_WrapAnglePi_Dup(float fromAngle, float toAngle) {
    float angle = fmodf(toAngle - fromAngle, 6.2831854820251465f);
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle <= -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

// FUNCTION: DRIVER 0x00822850
float __cdecl Ease_CubicIn(float t) {
    return t * t * t;
}

// FUNCTION: DRIVER 0x00822860
float __cdecl Ease_CubicOut(float t) {
    float u = t - 1.0f;
    return u * u * u + 1.0f;
}

// FUNCTION: DRIVER 0x00822880
float __cdecl Ease_Smoothstep(float t) {
    return 3.0f * t * t - 2.0f * t * t * t;
}

// FUNCTION: DRIVER 0x0081E340
void CutsceneScene::SetStallFrames(int32_t frames) {
    m_stallFrames = frames;
}

// FUNCTION: DRIVER 0x0081E3D0
void CutsceneScene::SetMaxUpgradedCharacterSlots(uint32_t slots) {
    m_maxCharUpgrades = slots < 4 ? slots : 4;
}

// FUNCTION: DRIVER 0x0081E3F0
CutsceneTrackBase **CutsceneScene::GetTrackAtIndex(CutsceneTrackBase **out, uint32_t index) {
    if (index < m_trackCount)
        *out = m_tracks[index];
    else
        *out = 0;
    return out;
}

// FUNCTION: DRIVER 0x0081E700
void CutsceneScene::SetPendingInCarArmsCharacter(int32_t character) {
    if (!m_inCarArmsCharIds[0])
        m_inCarArmsCharIds[0] = character;
}

// FUNCTION: DRIVER 0x0081E540
CutsceneWorldTrackPtr CutsceneScene::FindWorldTrack() {
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 9) return static_cast<CutsceneWorldTrack *>(track);
    }
    return CutsceneWorldTrackPtr(0);
}

// FUNCTION: DRIVER 0x0081E640
CutsceneTrackPtr CutsceneScene::FindPrimaryCameraTrack() {
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 1) return track;
    }
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 0 && track->m_isEvaluated) return track;
    }
    return CutsceneTrackPtr(0);
}

static __forceinline int32_t CutsceneMaxInt32(int32_t a, int32_t b) {
    return (a > b) ? a : b;
}

// FUNCTION: DRIVER 0x0081E350
void CutsceneScene::DecrementStallFrames(int32_t delta) {
    m_stallFrames = CutsceneMaxInt32(m_stallFrames - delta, 0);
}

// FUNCTION: DRIVER 0x0081E580
CutsceneActiveCameraTrackPtr CutsceneScene::FindActiveCameraTrack() {
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 1) {
            return static_cast<CutsceneActiveCameraTrack *>(track);
        }
    }
    return CutsceneActiveCameraTrackPtr(0);
}

// FUNCTION: DRIVER 0x0081E5C0
CutsceneTimeScaleTrackPtr CutsceneScene::FindTimeScaleTrack() {
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 6) {
            return static_cast<CutsceneTimeScaleTrack *>(track);
        }
    }
    return CutsceneTimeScaleTrackPtr(0);
}

// FUNCTION: DRIVER 0x0081E600
CutsceneMovieTrackPtr CutsceneScene::FindMovieTrack() {
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        CutsceneTrackBase *track = m_tracks[i];
        if (track->m_trackTypeId == 5) {
            return static_cast<CutsceneMovieTrack *>(track);
        }
    }
    return CutsceneMovieTrackPtr(0);
}

// FUNCTION: DRIVER 0x0081EC80
void CutsceneScene::RequestVehicleLodModel(uint32_t modelId) {
    if (modelId <= 0x130u && m_requestedVehicleLods.m_count < 2u) {
        m_requestedVehicleLods.push_back(modelId);
    }
}

// FUNCTION: DRIVER 0x0081ECC0
void CutsceneScene::AddSpoolCentreTrackUid(int32_t trackUid) {
    if (trackUid != 0 && m_spoolCentreTrackUids.m_count < 2u) {
        m_spoolCentreTrackUids.push_back(trackUid);
    }
}

// FUNCTION: DRIVER 0x0081EF00
bool CutsceneScene::IsCharacterUpgraded(uint16_t charId) {
    CutsceneUpgradeLink *end = &m_activeCharUpgrades.sentinel;
    CutsceneUpgradeLink *it = m_activeCharUpgrades.sentinel.next;
    while (it != end) {
        if (static_cast<CutsceneUpgradeNode *>(it)->value == charId) {
            break;
        }
        it = it->next;
    }
    return it != end;
}
