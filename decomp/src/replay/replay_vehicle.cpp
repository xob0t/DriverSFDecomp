#include "replay/ReplayVehicle.h"

// VC9 encodes struct Engine in the vehicle singleton symbols. Keep these
// declarations local so the shared replay headers can use class Engine.
class IPlatformHost {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual bool IsLoggingEnabled() = 0;
};

struct Engine {
    uint8_t        m_pad_00[0x1C];
    IPlatformHost *m_platformHost; // +0x1C
};

#define DSF_REPLAY_VEHICLE_CPP_STATIC_ASSERT(cond, name) typedef char dsf_replay_vehicle_cpp_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_VEHICLE_CPP_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
#undef DSF_REPLAY_VEHICLE_CPP_STATIC_ASSERT

extern Engine *g_EngineSingleton;
extern Engine *__cdecl Engine_GetSingleton();

// FUNCTION: DRIVER 0x007459B0
ReplayVehicleManager *ReplaySystemSpike::GetVehicleManager() {
    return &m_vehicleManager;
}

// FUNCTION: DRIVER 0x00749550
ReplayVehicleSample::ReplayVehicleSample() {
    m_replayVehicleId = 0xFFFFFFFFu;
    m_timestamp = 0.0f;
    m_engineRpm = 0;
    m_steeringQ15 = 0;
    m_throttle = 0;
    m_brake = 0;
    m_lightMask = 0;
    m_gearAndFlags = 0;
}

// FUNCTION: DRIVER 0x00749580
Mat44f *__cdecl ReplayTransform_ComposeMatrix(Mat44f *outMat, const Vec4f *packedRot, const Vec4f *pos) {
    Mat34f rot34;
    Mat4_ComposeFromMat34AndPos(outMat, Mat34_UnpackTwoAxisCompressed(&rot34, packedRot), pos);
    return outMat;
}

// FUNCTION: DRIVER 0x007495B0
void ReplayPackedTransform::ToMatrix(Mat44f *outMat) const {
    Vec4f rot = MakeVec4(m_rot.x, m_rot.y, m_rot.z, m_rot.w);
    Vec4f pos = MakeVec4(m_pos.x, m_pos.y, m_pos.z, 0.0f);
    Mat34f rot34;
    Mat44f tmp;
    Mat4_ComposeFromMat34AndPos(&tmp, Mat34_UnpackTwoAxisCompressed(&rot34, &rot), &pos);
    *outMat = tmp;
}

// FUNCTION: DRIVER 0x007496A0
void ReplayPackedTransform::PackFromQuatPos(const Mat34f *rot, const Vec4f *pos) {
    Vec4f q = Mat3x3_ToQuaternion(*rot);
    m_rot = PackVec4(q);
    m_pos.SetScalars(pos->x, pos->y, pos->z);
}

// FUNCTION: DRIVER 0x00749750
void ReplayPackedTransform::PackFromMatrix(const Mat44f *mat) {
    Vec4f q = Mat4_ExtractQuaternion(*mat);
    m_rot = PackVec4(q);
    m_pos.SetScalars(mat->row3.x, mat->row3.y, mat->row3.z);
}

// FUNCTION: DRIVER 0x00749800
void ReplayVehicleManager::CopyEffectsList(ReplayVehicleEffectsBuffer *outBuf) const {
    const ReplayVehicleEffectLink *end = &m_effectsList.m_sentinel;
    const ReplayVehicleEffectLink *it = m_effectsList.m_sentinel.next;
    int32_t count = 0;
    while (it != end) {
        outBuf->m_entries[count] = static_cast<const EffectNode *>(it)->value;
        ++count;
        it = it->next;
    }
    outBuf->m_count = count;
}

// FUNCTION: DRIVER 0x00749850
void ReplayVehicleManager::MarkVehicleTeleported(uint32_t replayVehicleId) {
    ActiveMap::Iterator it = m_activeVehicles.find_inline(replayVehicleId);
    if (it != m_activeVehicles.end()) {
        it.m_node->m_entry.second.m_teleported = 1;
    }
}

// FUNCTION: DRIVER 0x00749890
uint32_t ReplayVehicleManager::FindReplayIdByUid(uint32_t uid) const {
    IdMap::Iterator it = m_uidToRvid.find_inline(uid);
    if (it != m_uidToRvid.end()) {
        return it.m_node->m_entry.second;
    }
    return 0xFFFFFFFFu;
}

// FUNCTION: DRIVER 0x007498E0
void ReplayVehicleManager::GetCurrentSample(uint32_t replayVehicleId, ReplayVehicleSample *outSample) const {
    ActiveMap::Iterator it = m_activeVehicles.find_inline(replayVehicleId);
    if (it != m_activeVehicles.end()) {
        *outSample = it.m_node->m_entry.second.m_currSample;
        return;
    }
    ReplayVehicleSample empty;
    *outSample = empty;
}

// FUNCTION: DRIVER 0x007499D0
void ReplayVehicleManager::CollectActiveIds(FixedVector<uint32_t, 768> *outIds) const {
    for (const ActiveMap::Node *it = m_activeVehicles.m_index.m_iterHead; it != 0; it = it->m_iterNext) {
        uint32_t *slot = &outIds->data()[outIds->m_count];
        if (slot != 0) {
            *slot = it->m_entry.first;
        }
        ++outIds->m_count;
    }
}

// FUNCTION: DRIVER 0x00749A10
uint32_t ReplayVehicleManager::AllocNextId() {
    while (m_activeVehicles.find_inline(m_nextVehicleId) != m_activeVehicles.end()) {
        ++m_nextVehicleId;
        if (m_nextVehicleId == 0xFFFFFFFFu) {
            m_nextVehicleId = 0;
        }
    }
    uint32_t id = m_nextVehicleId;
    ++m_nextVehicleId;
    if (m_nextVehicleId == 0xFFFFFFFFu) {
        m_nextVehicleId = 0;
    }
    return id;
}

// FUNCTION: DRIVER 0x0074B5D0
__declspec(noinline) EffectListIterator ReplayVehicleManager::FindEffectByKey(const ReplayVehicleEffectKey &key) {
    ReplayVehicleEffectLink *end = m_effectsList.end_node();
    ReplayVehicleEffectLink *it = m_effectsList.m_sentinel.next;
    while (it != end) {
        const ReplayVehicleEffect &effect = static_cast<EffectNode *>(it)->value;
        if (effect.m_replayVehicleId == key.m_replayVehicleId && effect.m_effectId == key.m_effectId) {
            break;
        }
        it = it->next;
    }
    return MakeEffectIter(it);
}

// FUNCTION: DRIVER 0x0074A2F0
void ReplayVehicleManager::RemoveEffectEntry(uint32_t replayVehicleId, uint32_t effectId) {
    EffectListIterator it = FindEffectByKey(ReplayVehicleEffectKey(replayVehicleId, effectId));
    if (it.m_node != m_effectsList.end_node()) {
        m_effectsList.erase(it);
    }
}

// FUNCTION: DRIVER 0x0074A350
void ReplayVehicleManager::UpdateEffectVec4(uint32_t replayVehicleId, uint32_t effectId, const Vec4f *val) {
    EffectListIterator it = FindEffectByKey(ReplayVehicleEffectKey(replayVehicleId, effectId));
    if (it.m_node != m_effectsList.end_node()) {
        EffectNode *n = static_cast<EffectNode *>(it.m_node);
        const Vec4f *v = val;
        PackedVec4 tmp;
        tmp.x = v->x;
        tmp.y = v->y;
        tmp.z = v->z;
        float w = v->w;
        uint32_t b0 = tmp.bits[0];
        uint32_t b1 = tmp.bits[1];
        uint32_t b2 = tmp.bits[2];
        n->value.m_vec4.bits[0] = b0;
        n->value.m_vec4.bits[1] = b1;
        tmp.w = w;
        n->value.m_vec4.bits[2] = b2;
        n->value.m_vec4.bits[3] = tmp.bits[3];
    }
}

// FUNCTION: DRIVER 0x0074A3E0
void ReplayVehicleManager::UpdateEffectParam(uint32_t replayVehicleId, uint32_t effectId, float param) {
    EffectListIterator it = FindEffectByKey(ReplayVehicleEffectKey(replayVehicleId, effectId));
    if (it.m_node != m_effectsList.end_node()) {
        static_cast<EffectNode *>(it.m_node)->value.m_param = param;
    }
}

// TODO(match): DRIVER 0x0074A430 (currently fz=98.5% in spike)

// FUNCTION: DRIVER 0x0074A4F0 SIZE 0x2F
void ReplayVehicleManager::InterpolateAll(float playbackTime) {
    for (ActiveMap::Node *it = m_activeVehicles.m_index.m_iterHead; it != 0; it = it->m_iterNext) {
        ReplayVehicleRecord_InterpolateAndApply(&it->m_entry.second, playbackTime);
    }
}

// FUNCTION: DRIVER 0x0074A520
void ReplayVehicleManager::IngestSamples(const ReplayVehicleSample *samples, uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        ActiveMap::Iterator it = m_activeVehicles.find_inline(samples[i].m_replayVehicleId);
        if (it == m_activeVehicles.end()) {
            if (m_pendingSamples.m_activeCount == 768u) {
                PendingMap::Iterator head(m_pendingSamples.begin().m_node);
                m_pendingSamples.EraseNode(head);
            }
            m_pendingSamples.Insert(PendingMap::ValuePair(samples[i].m_replayVehicleId, samples[i]));
        } else {
            if (samples[i].m_timestamp > it.m_node->m_entry.second.m_currSample.m_timestamp) {
                it.m_node->m_entry.second.m_prevSample = it.m_node->m_entry.second.m_currSample;
            }
            it.m_node->m_entry.second.m_currSample = samples[i];
        }
    }
}

// FUNCTION: DRIVER 0x0074A720
ReplayVehicleManager::ReplayVehicleManager() {
    m_nextVehicleId = 0;
    m_uidToRvid.Init();
    m_rvidToUid.Init();
    m_activeVehicles.Init();
    m_effectsList.Init();
    m_pendingSamples.Init();
    m_destroyedSamples.m_count = 0;
}

// TODO(match): DRIVER 0x0074A800 (currently fz=93.5% in spike)

// FUNCTION: DRIVER 0x0074A9F0
void ReplayVehicleManager::RemoveEffectsForVehicle(uint32_t replayVehicleId) {
    ReplayVehicleEffectIterator first = { m_effectsList.begin().m_node };
    ReplayVehicleEffectIterator last = { m_effectsList.end().m_node };
    MatchReplayVehicleId pred = { replayVehicleId };
    ReplayVehicleEffectIterator tail = ReplayVehicleEffectsList_RemoveByVehicle(first, last, pred);
    m_effectsList.EraseRange(MakeEffectIter(tail.m_node), m_effectsList.end());
}

// FUNCTION: DRIVER 0x0074AC80
void ReplayVehicleManager::ShutdownCheck() {
    if (m_activeVehicles.m_activeCount != 0 || m_destroyedSamples.m_count != 0) {
        ClearAll();
        if (g_EngineSingleton == 0) {
            g_EngineSingleton = Engine_GetSingleton();
        }
        if (g_EngineSingleton->m_platformHost->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "VehicleManager: Not all vehicles were unregistered/destroyed.");
        }
    }
}

// FUNCTION: DRIVER 0x0074B030
template <>
ReplayVehicleManager::IdMap::Iterator
ReplayVehicleManager::IdMap::FindNode(const uint32_t &key) const {
    uint32_t k = key;
    Node *node = m_index.m_buckets[k % 769u];
    while (node != 0 && node->m_entry.first != k) {
        node = node->m_bucketNext;
    }
    return MakeIter(node);
}

// FUNCTION: DRIVER 0x0074B1C0
ReplayVehicleEffectIterator __cdecl ReplayVehicleEffects_CompactCopy(
    ReplayVehicleEffectIterator first,
    ReplayVehicleEffectIterator last,
    ReplayVehicleEffectIterator dst,
    MatchReplayVehicleId pred,
    UncheckedIteratorTag)
{
    for (; first != last; ++first) {
        if (!pred(*first)) {
            *dst++ = *first;
        }
    }
    return dst;
}

// FUNCTION: DRIVER 0x0073F0E0
EffectListIterator FixedPoolEffectsList::EraseRange(EffectListIterator first, EffectListIterator last) {
    ReplayVehicleEffectLink *end = last.m_node;
    ReplayVehicleEffectLink *prev = first.m_node->prev;
    prev->next = end;
    end->prev = prev;
    ReplayVehicleEffectLink *it = first.m_node;
    while (it != end) {
        Node *node = static_cast<Node *>(it);
        it = it->next;
        node->prev = m_poolFreeHead;
        ++m_poolFreeCount;
        --m_activeCount;
        m_poolFreeHead = node;
    }
    EffectListIterator res;
    res.m_node = end;
    return res;
}
