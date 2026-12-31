#include "vehicle/VehicleWatchSettings.h"
#include "vehicle/TrafficEventConfig.h"
#include "vehicle/FelonyEventsLists.h"
#include "vehicle/DeleteVehicleList.h"

// FUNCTION: DRIVER 0x007F02C0
TrafficEventPlayerTargeted::TrafficEventPlayerTargeted() {
    m_primaryVehicle = 0;
}

// FUNCTION: DRIVER 0x007F06E0
TrafficEventInterfaceBundle *TrafficEventInterfaceBundle::ScalarDeletingDtor(uint32_t flags) {
    this->TrafficEventInterfaceBundle::~TrafficEventInterfaceBundle();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007F0780
void TrafficFelony::UpdateCentroidFromEvader() {
    if (m_evaderVehicle != 0) {
        const Mat44f *worldMat = m_evaderVehicle->GetWorldMatrix();
        m_centroidPos = worldMat->row3;
    }
}

// FUNCTION: DRIVER 0x007F0940
uint32_t __cdecl TrafficFelony::PickRandomChaserModelUID() {
    return GetEngine()->m_felonyVehicleSpawnManager->PickRandomModelUID();
}

// TODO(match): DRIVER 0x007F1180 (currently fz=87.0% in spike)

// FUNCTION: DRIVER 0x007F1550
TrafficFelony::TrafficFelony() {
    m_evaderVehicle = 0;
}

namespace {
struct ExcludedModelArray {
    int32_t m_elems[5];
};

struct ExcludedModelList {
    ExcludedModelArray m_arr;
    int32_t            m_count;
};
} // namespace

// FUNCTION: DRIVER 0x007F15A0
bool __cdecl TrafficFelony::IsExcludedModelId(int32_t modelId) {
    ExcludedModelArray init = { { 299, 227, 228, 229, 221 } };
    ExcludedModelList excluded;
    excluded.m_arr = init;
    excluded.m_count = 5;

    int32_t *it = excluded.m_arr.m_elems;
    int32_t *end = excluded.m_arr.m_elems + excluded.m_count;
    for (; it != end; ++it) {
        if (*it == modelId) {
            break;
        }
    }
    return it != end;
}

// FUNCTION: DRIVER 0x007F1BC0
IntrusiveListIterator<int32_t> __cdecl IntrusiveList12_FindIf(
    IntrusiveListIterator<int32_t> first,
    IntrusiveListIterator<int32_t> last,
    bool (__cdecl *pred)(int32_t)) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x007F1C00
IntrusiveListIterator<int32_t> __cdecl IntrusiveList12_RemoveCopyIf(
    IntrusiveListIterator<int32_t> first,
    IntrusiveListIterator<int32_t> last,
    IntrusiveListIterator<int32_t> dest,
    bool (__cdecl *pred)(int32_t),
    UncheckedIteratorTag) {
    for (; first != last; ++first) {
        if (!pred(*first)) {
            *dest++ = *first;
        }
    }
    return dest;
}

// FUNCTION: DRIVER 0x007F1C50
void TrafficEventVehicleSource::CopyVehiclesToPoolList(FixedPoolContainer<GameVehicle *, 10> *dst) const {
    const PoolListNode<GameVehicle *> *it = m_vehicleListSentinel.next;
    while (dst->m_count != 10) {
        if (it == reinterpret_cast<const PoolListNode<GameVehicle *> *>(&m_vehicleListSentinel)) {
            return;
        }
        dst->PushBack(it->value);
    }
}

// FUNCTION: DRIVER 0x007F1D20
TrafficEventSpawner::~TrafficEventSpawner() {
}

// FUNCTION: DRIVER 0x007F1DA0 SIZE 0xA6
int32_t TrafficEventSpawner::SelectWeightedEventType() {
    float r = m_rng.NextFloat01();
    TrafficEventsManager *mgr = GetEngine()->m_trafficEventsManager;
    while (r > 0.0f && m_eventWeightsMap.m_count != 0) {
        FixedKeyedMap<int32_t, float, 6>::Node *end =
            reinterpret_cast<FixedKeyedMap<int32_t, float, 6>::Node *>(&m_eventWeightsMap.m_sentinel);
        for (FixedKeyedMap<int32_t, float, 6>::Node *it = m_eventWeightsMap.m_sentinel.next;
             it != end;
             it = it->next) {
            r -= it->value.value;
            if (r < 0.0f && mgr->IsEventTypeEnabled(it->value.key)) {
                return it->value.key;
            }
        }
    }
    return -1;
}

// FUNCTION: DRIVER 0x007F1E50
void TrafficEventSpawner::SpawnAndRegisterEvent(int32_t eventType, uint32_t spawnParam) {
    TrafficEventHandle handle = TrafficEvent_CreateByType(eventType, this);
    if (handle.m_ptr->StartEvent(spawnParam)) {
        RegisterActiveEvent(handle);
    } else {
        TrafficEvent *evt = handle.m_ptr;
        int32_t classId = ClassFactory_ClassOf(evt);
        if (classId != 0x5B) {
            evt->~TrafficEvent();
            ClassFactory_FreeObject(classId, evt);
        } else {
            delete evt;
        }
    }
}

// TODO(match): DRIVER 0x007F1ED0 (currently fz=91.7% in spike)

// TODO(match): DRIVER 0x007F2040 (currently fz=81.5% in spike)

// FUNCTION: DRIVER 0x007F20B0
TrafficEventLocationSpawner::~TrafficEventLocationSpawner() {
}

// FUNCTION: DRIVER 0x007F2450
void SelfRightVehicleList::RegisterAllDeletionListeners() {
    typedef PoolListNode<GameVehicle *> Node;
    Node *const *sentinelLink = &m_trackedVehicles.prev;
    for (Node *it = m_trackedVehicles.next; it != static_cast<const void *>(sentinelLink); it = it->next) {
        PointerArgHandle listener(this);
        it->value->RegisterDeletionListener(listener, 0);
    }
}

// FUNCTION: DRIVER 0x007F27C0
void SelfRightVehicleList::Reset() {
    m_enabled = 1;
    ClearLists();
}

// FUNCTION: DRIVER 0x007F2DD0
void SelfRightVehicleList::Update() {
    m_tickAccum += (1.0f / 120.0f);
    if (m_enabled && m_tickAccum >= (1.0f / 30.0f)) {
        m_tickAccum = 0.0f;
        Tick30Hz();
    }
}

// FUNCTION: DRIVER 0x007F2E00
SelfRightVehicleList *SelfRightVehicleList::ScalarDeletingDtor(uint32_t flags) {
    return DeleteVehicleList(this, flags);
}

// FUNCTION: DRIVER 0x007F32C0
void DamageFakerVehicleList::ClearThunk() {
    ClearInternal();
}

// FUNCTION: DRIVER 0x007F3A50
void DamageFakerVehicleList::Update() {
    m_tickAccum += (1.0f / 120.0f);
    if (m_tickAccum >= 2.0f) {
        m_tickAccum = 0.0f;
        Tick();
    }
}

// FUNCTION: DRIVER 0x007F3AF0
DamageFakerVehicleList *DamageFakerVehicleList::ScalarDeletingDtor(uint32_t flags) {
    return DeleteVehicleList(this, flags);
}

// FUNCTION: DRIVER 0x007F3B50
float RaceCheckpointList::GetRouteEndDistance(const RaceCheckpointEntry *entry) {
    return entry->m_routeSMax;
}

// FUNCTION: DRIVER 0x007F3B60
void RaceCheckpointList::DebugDrawCheckpoint(RaceCheckpointDebugDrawParams) {
}

// FUNCTION: DRIVER 0x007F3B70
int32_t RaceCheckpointList::GetCount() const {
    return m_checkpointCount;
}

// FUNCTION: DRIVER 0x007F3B80
RaceCheckpointEntry *RaceCheckpointList::GetEntry(int32_t index) {
    return &m_entries[index];
}

// FUNCTION: DRIVER 0x007F3CD0
void RaceCheckpointList::Clear() {
    m_checkpointCount = 0;
    m_routePtr = 0;
}

// FUNCTION: DRIVER 0x007F3CE0
RaceCheckpointList::RaceCheckpointList() {
    m_checkpointCount = 0;
    m_routePtr = 0;
}

// FUNCTION: DRIVER 0x007F3D00
RaceCheckpointList::~RaceCheckpointList() {
    m_checkpointCount = 0;
    m_routePtr = 0;
}

// ===========================================================================
// Consolidated from 000F07F1 (TU23_p2: Felony Spawn & Collision, 3 functions)
// ===========================================================================

static __forceinline Vec4Ex MakeVec4Ex(float x, float y, float z, float w) {
    Vec4Ex v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static __forceinline Vec4Ex AddVec4Ex(const Vec4Ex &a, const Vec4Ex &b) {
    Vec4Ex r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    r.w = b.w + a.w;
    return r;
}

// FUNCTION: DRIVER 0x008027A0 SIZE 0xB7
void FelonySpawnModelHashTable::CopyFrom(const FelonySpawnModelHashTable &src) {
    FelonySpawnModelNode *listHead = 0;
    FelonySpawnModelNode **dstBucket = m_buckets.m_items;
    for (FelonySpawnModelNode * const *srcBucket = src.m_buckets.m_items,
             * const *srcEnd = srcBucket + 67;
         srcBucket != srcEnd;
         ++srcBucket, ++dstBucket) {
        for (FelonySpawnModelNode *srcNode = *srcBucket; srcNode != 0; srcNode = srcNode->m_bucketNext) {
            FelonySpawnModelNode *node = m_poolFreeHead;
            if (m_poolFreeCount != 0) {
                FelonySpawnModelNode *nextFree = node->m_bucketNext;
                new (&node->m_pair) FelonySpawnModelPair(srcNode->m_pair);
                --m_poolFreeCount;
                m_poolFreeHead = nextFree;
            } else {
                new (&node->m_pair) FelonySpawnModelPair(srcNode->m_pair);
                ++m_poolFreeHead;
            }
            ++m_activeCount;
            node->m_bucketNext = *dstBucket;
            node->m_listNext = listHead;
            *dstBucket = node;
            listHead = node;
        }
    }
    m_listHead = listHead;
}

// FUNCTION: DRIVER 0x00804DB0
GroupTakedownParams FelonyGetaway::BuildGroupTakedownParams() const {
    GroupTakedownParams out;
    memcpy(&out, m_groupTakedownParams, sizeof(out));
    if (m_disableBustingFlag == 0) {
        if (m_groupTakedownBoostTicks != 0) {
            out.m_profile = 2;
            out.m_cooldown = 2.0f;
        } else {
            out.m_profile = 1;
        }
    } else {
        if (m_groupTakedownBoostTicks != 0) {
            out.m_profile = 6;
            out.m_cooldown = 2.0f;
        } else {
            out.m_profile = 5;
        }
    }
    return out;
}

// FUNCTION: DRIVER 0x0080AA70
Vec4Ex VehicleFrontBumperQuery::GetFrontBumperWorldPos() {
    GameVehicle *veh = m_vehicle;
    Mat44Ex mat;
    memcpy(&mat, veh->GetWorldMatrixWithMaxAge(1.0f / 30.0f), sizeof(mat));
    Vec4Ex pos = mat.row3;
    Vec4Ex localOffset = MakeVec4Ex(0.0f, 0.0f, m_vehicle->GetLength() * 0.5f, 0.0f);
    pos = AddVec4Ex(pos, mat.TransformVec4(localOffset));
    return pos;
}

#include <stddef.h>
namespace {
#define DSF_FELONY_EVENTS_LISTS_CPP_STATIC_ASSERT(cond, name) typedef char dsf_felony_events_lists_cpp_sa_##name[(cond) ? 1 : -1]
DSF_FELONY_EVENTS_LISTS_CPP_STATIC_ASSERT(sizeof(ExcludedModelList) == 0x18, ExcludedModelList_size);
DSF_FELONY_EVENTS_LISTS_CPP_STATIC_ASSERT(offsetof(ExcludedModelList, m_arr) == 0, ExcludedModelList_m_arr);
DSF_FELONY_EVENTS_LISTS_CPP_STATIC_ASSERT(offsetof(ExcludedModelList, m_count) == 0x14, ExcludedModelList_m_count);
#undef DSF_FELONY_EVENTS_LISTS_CPP_STATIC_ASSERT
} // namespace

// FUNCTION: DRIVER 0x0059C350 SIZE 0x4
float TrafficEventSpawnerBase::GetSpawnProbability() {
    return m_spawnProbability;
}

// FUNCTION: DRIVER 0x007EDFF0 SIZE 0x6
uint32_t TrafficEventSpawnerBase::GetEntryCount(TrafficEvent *) {
    return m_entries.count;
}

// FUNCTION: DRIVER 0x007EE000 SIZE 0xB
uint32_t TrafficEventSpawnerBase::GetEntry(int32_t i, TrafficEvent *) {
    return m_entries.values[i];
}

// FUNCTION: DRIVER 0x007EFEC0 SIZE 0x20
void TrafficEvent::SetOwnerSpawner(TrafficEventSpawnerBase *spawner) {
    m_ownerSpawner = spawner;
    m_farDespawnTimer = 0.0f;
    m_farDespawnTimeout = 0.0f;
}

// FUNCTION: DRIVER 0x00805DD0
bool FelonyGetawayManager::IsAGetawayActive() const {
    return m_activeGetawayCount != 0;
}

// FUNCTION: DRIVER 0x007ED0D0
int TrafficEventsManager::IsEventTypeOffCooldown(int32_t type) const {
    if (cooldowns[type].elapsed >= cooldowns[type].duration)
        return 1;
    return 0;
}

// FUNCTION: DRIVER 0x007EE280
uint32_t TrafficEventConfig::GetIndexedParamForEvent(int32_t index, const TrafficEventTypeSource *event) {
    int32_t type = event->Type();
    TrafficEventWeightIndex::Range range;
    TrafficEventParameterMap *params = &map;
    params->EqualRange(&range, &type);
    if (range.first != range.last)
        return static_cast<TrafficEventWeightNode *>(range.first)->params.indexed[index];
    return params->fallback.indexed[index];
}

// FUNCTION: DRIVER 0x007EE2E0
int32_t TrafficEventConfig::GetScalarParamForEvent(const TrafficEventTypeSource *event) {
    int32_t type = event->Type();
    TrafficEventWeightIndex::Range range;
    TrafficEventParameterMap *params = &map;
    params->EqualRange(&range, &type);
    if (range.first != range.last)
        return static_cast<TrafficEventWeightNode *>(range.first)->params.scalar;
    return params->fallback.scalar;
}

// FUNCTION: DRIVER 0x00802940 SIZE 7
int32_t FelonyGetaway::GetChasersShownOnHud() const {
    return m_chasersOnHudCount;
}

// FUNCTION: DRIVER 0x00802950 SIZE 7
FelonyGetawayChaser *FelonyGetaway::GetChasers() {
    return m_chasers;
}

// FUNCTION: DRIVER 0x00802960 SIZE 7
int32_t FelonyGetaway::GetChaserCount() const {
    return m_chaserCount;
}

// FUNCTION: DRIVER 0x008029B0 SIZE 12
uint32_t FelonyGetaway::HasRoomForChaser() const {
    return static_cast<uint32_t>(m_chaserCount) < 10u;
}

// FUNCTION: DRIVER 0x008065E0 SIZE 13
void PatrollingVehicleManager::EnableSpawning(bool8_t enabled) {
    m_spawningEnabled = enabled;
}

// FUNCTION: DRIVER 0x008065F0 SIZE 7
bool8_t PatrollingVehicleManager::IsSpawningEnabled() const {
    return m_spawningEnabled;
}

// FUNCTION: DRIVER 0x00806600 SIZE 13
void PatrollingVehicleManager::SetRequiredVehicleCount(int32_t count) {
    m_requiredVehicleCount = count;
}

// FUNCTION: DRIVER 0x007EB390 SIZE 0x7
bool8_t InterestingVehicleManager::IsEnabled() const {
    return is_enabled;
}

// FUNCTION: DRIVER 0x007EB3A0 SIZE 0x11
void InterestingVehicleManager::SetMinDistance(float distance) {
    minDistance = distance;
}

// FUNCTION: DRIVER 0x007EB3C0 SIZE 0x11
void InterestingVehicleManager::SetMaxDistance(float distance) {
    maxDistance = distance;
}

// FUNCTION: DRIVER 0x007EB3E0 SIZE 0x17
void InterestingVehicleManager::SetSlotCount(int32_t count) {
    if (static_cast<uint32_t>(count) >= 10) {
        count = 10;
    }
    slotCount = count;
}

// FUNCTION: DRIVER 0x007EB400 SIZE 0x7
int32_t InterestingVehicleManager::GetDesiredSlotCount() const {
    return slotCount;
}

// FUNCTION: DRIVER 0x00807AB0 SIZE 0x4
bool8_t SuspiciousVehicleManager::IsEnabled() const {
    return is_enabled;
}

// FUNCTION: DRIVER 0x00807AC0 SIZE 0xA
void SuspiciousVehicleManager::SetCopModelUid(uint32_t uid) {
    cop_model_uid = uid;
}

// FUNCTION: DRIVER 0x00807AD0 SIZE 0x4
uint32_t SuspiciousVehicleManager::GetCopModelUid() const {
    return cop_model_uid;
}

// FUNCTION: DRIVER 0x00807AE0 SIZE 0xE
void SuspiciousVehicleManager::SetDamageLimit(float limit) {
    damage_limit = limit;
}

// FUNCTION: DRIVER 0x00807AF0 SIZE 0xA
void SuspiciousVehicleManager::SetWatchedVehicle(GameVehicle *vehicle) {
    watched_vehicle = vehicle;
}

// FUNCTION: DRIVER 0x00802930 SIZE 0x4
AIDrivingParams *FelonyGetaway::GetSettings() {
    return &m_baseChaserDrivingParams;
}

// FUNCTION: DRIVER 0x008065D0 SIZE 0x4
bool8_t PatrollingVehicleManager::IsEnabled() const {
    return m_enabled;
}

// FUNCTION: DRIVER 0x00806DA0 SIZE 0xA
void PatrollingVehicleTracker::SetVehicleToWatch(VehicleHandle vehicle) {
    m_trackedFelonVehicle = vehicle.ptr;
}

// FUNCTION: DRIVER 0x00806DB0 SIZE 0xC
VehicleHandle PatrollingVehicleTracker::GetVehicleBeingWatched() const {
    return VehicleHandle(m_trackedFelonVehicle);
}

// FUNCTION: DRIVER 0x00807B00 SIZE 0xC
VehicleHandle SuspiciousVehicleManager::GetVehicleBeingWatched() const {
    return VehicleHandle(watched_vehicle);
}
