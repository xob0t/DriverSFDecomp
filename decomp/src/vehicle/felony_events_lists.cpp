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
float __stdcall RaceCheckpointEntry::GetRouteEndDistance(const RaceCheckpointEntry *entry) {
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
