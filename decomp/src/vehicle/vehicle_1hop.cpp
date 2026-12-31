#include "vehicle/Vehicle1Hop.h"

// FUNCTION: DRIVER 0x008ED620
VehicleSpatialRoadProxy::~VehicleSpatialRoadProxy() {
}

// FUNCTION: DRIVER 0x008ED6B0
RoadLocationTracker::RoadLocationTracker()
    : m_distanceAlongRoad(0.0f)
    , m_lateralOffset(0.0f)
    , m_roadPoint()
    , m_roadBasisMatrix() {
    volatile AIVec4 z;
    z.x = 0.0f;
    *static_cast<volatile uint32_t *>(&m_lastQueryWorldPos.u[0]) = z.u[0];
    z.y = 0.0f;
    *static_cast<volatile uint32_t *>(&m_lastQueryWorldPos.u[1]) = z.u[1];
    z.z = 0.0f;
    *static_cast<volatile uint32_t *>(&m_lastQueryWorldPos.u[2]) = z.u[2];
    z.w = 0.0f;
    *static_cast<volatile uint32_t *>(&m_lastQueryWorldPos.u[3]) = z.u[3];
    m_currentRoadSegment = 0;
    m_roadSegmentIndex = 0;
    m_roadDirection = 2;
    m_headingDirection = 2;
    m_junctionEndFlag = 2;
    m_isWithTrafficDirection = 1;
    m_maxSameDirSpeedLimit = 0.0f;
    m_maxOppositeDirSpeedLimit = 0.0f;
    m_roadZoneId = 0;
}

// FUNCTION: DRIVER 0x008018B0
uint32_t FelonyVehicleSpawnManager::PickRandomModelUID() {
    float r = m_rng.NextFloat01();
    float accum = 0.0f;
    FelonySpawnModelEntry *it = m_entries.Begin();
    FelonySpawnModelEntry *end = m_entries.End();
    uint32_t result = 1;
    while (it != end) {
        accum += it->m_weight * (1.0f / m_totalWeight);
        if (accum >= r) {
            result = it->m_modelUid;
            break;
        }
        ++it;
    }
    return result;
}

// FUNCTION: DRIVER 0x008CEA10
OccupantActorRef GameVehicle::GetOccupantActor(uint32_t seatIndex) {
    if (m_dynamicActor != 0) {
        return OccupantActorRef(m_dynamicActor->GetOccupantActor(seatIndex));
    }
    return OccupantActorRef();
}

// FUNCTION: DRIVER 0x008CE010
bool GameVehicle::IsPanelClosePendingForDemotion() const {
    if (m_dynamicActor != 0) {
        PhysicsVehicleHandle h = m_dynamicActor->GetPhysicsVehicle();
        return h.ptr->m_panelClosePending;
    }
    return false;
}

// FUNCTION: DRIVER 0x008C6600
void GameVehicleManager::AddPulseOverlayVehicle(VehicleHandle veh) {
    if (m_pulseOverlayVehicles.active_count < 16) {
        m_pulseOverlayVehicles.PushBack(veh.ptr);
    }
}

// ============================================================================
// Patrol, parking and collision helpers
// ============================================================================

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
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = a.w + b.w;
    return r;
}

// FUNCTION: DRIVER 0x00807A10
PatrollerEntryIter PatrollerEntryArray::EraseEntry(PatrollerEntryIter pos) {
    PatrollerEntry *dst = pos.m_ptr;
    PatrollerEntry *src = dst + 1;
    PatrollerEntry *end = m_items + m_count;
    while (src != end) {
        *dst = *src;
        ++src;
        ++dst;
    }
    --m_count;
    return pos;
}

// FUNCTION: DRIVER 0x00809CA0
ParkedVehicleCandidateIter __cdecl ParkedVehicleCandidate_CopyBackward(
    ParkedVehicleCandidateIter first,
    ParkedVehicleCandidateIter last,
    ParkedVehicleCandidateIter destEnd) {
    while (first.m_ptr != last.m_ptr) {
        --last.m_ptr;
        --destEnd.m_ptr;
        *destEnd.m_ptr = *last.m_ptr;
    }
    return destEnd;
}

// FUNCTION: DRIVER 0x00809CE0
void ParkedVehicleVec4Array::Resize(uint32_t newCount) {
    uint32_t oldCount = m_count;
    if (newCount != oldCount) {
        ParkedVehicleZeroVec4 *dst = m_data + oldCount;
        if (newCount > oldCount) {
            for (uint32_t i = 0; i != newCount - m_count; ++i) {
                new (dst++) ParkedVehicleZeroVec4();
            }
        }
        m_count = newCount;
    }
}

// FUNCTION: DRIVER 0x00809F30 SIZE 0x55
ParkedVehicleModelBackInserter __cdecl ParkedVehicleModelArray_AppendRange(
    ConstModelIdIter first,
    ConstModelIdIter last,
    ParkedVehicleModelBackInserter dest) {
    for (; first.m_ptr != last.m_ptr; ++first.m_ptr) {
        dest.m_container->PushBack(*first.m_ptr);
    }
    return dest;
}

// FUNCTION: DRIVER 0x0080A760
VehicleHandle __cdecl CollisionBlame_ResolveFasterVehicle(
    const VehicleCollisionEvent *evt,
    VehicleImpactBlock blockA,
    VehicleImpactBlock blockB) {
    if (fabs(blockA.m_impactSpeed) > fabs(blockB.m_impactSpeed)) {
        return VehicleHandle(evt->m_primaryVehicle->m_ownerGameVehicle);
    }
    return VehicleHandle(evt->m_otherVehicle->m_ownerGameVehicle);
}

// FUNCTION: DRIVER 0x0080A7A0
VehicleHandle __cdecl CollisionBlame_ResolveHeadOnOrFaster(
    const VehicleCollisionEvent *evt,
    VehicleImpactBlock blockA,
    VehicleImpactBlock blockB) {
    if (!(blockB.m_impactSpeed * blockA.m_impactSpeed > 0.0f) &&
        fabs(blockA.m_impactSpeed) > fabs(blockB.m_impactSpeed)) {
        return VehicleHandle(evt->m_primaryVehicle->m_ownerGameVehicle);
    }
    return VehicleHandle(evt->m_otherVehicle->m_ownerGameVehicle);
}

// FUNCTION: DRIVER 0x0080AB80
Vec4Ex VehicleBumperQuery::GetRearBumperWorldPos() {
    GameVehicle *veh = m_vehicle;
    if (veh->GetChildVehicle().ptr != 0) {
        veh = veh->GetChildVehicle().ptr;
    }
    Mat44Ex mat;
    memcpy(&mat, veh->GetWorldMatrixWithMaxAge(1.0f / 30.0f), sizeof(mat));
    Vec4Ex pos = mat.row3;
    Vec4Ex localOffset = MakeVec4Ex(0.0f, 0.0f, veh->GetLength() * -0.5f, 0.0f);
    pos = AddVec4Ex(mat.TransformVec4(localOffset), pos);
    return pos;
}

// FUNCTION: DRIVER 0x00809C20
void __cdecl ParkedVehicleCandidate_PushHeap(ParkedVehicleCandidateIter first, int hole, int top,
                                            ParkedVehicleCandidate val, ParkedCandidatePred pred) {
    for (int parent = (hole - 1) / 2; top < hole && pred(first.m_ptr[parent], val); parent = (hole - 1) / 2) {
        first.m_ptr[hole] = first.m_ptr[parent];
        hole = parent;
    }
    first.m_ptr[hole] = val;
}

// FUNCTION: DRIVER 0x0086FB10
AIVec4 VehicleSpec::GetVec4_3B2C() const {
    return vector3B2C;
}

// FUNCTION: DRIVER 0x0086FB40
AIVec4 VehicleSpec::GetVec4_3B58() const {
    return vector3B58;
}

// FUNCTION: DRIVER 0x00801870 SIZE 0x39
void FelonyVehicleSpawnManager::SetExclusionZone(Vec4f center, float radius) {
    m_exclusionCenter = center;
    m_exclusionRadius = radius;
}

// FUNCTION: DRIVER 0x008019A0 SIZE 0x16
void FelonyVehicleSpawnManager::ClearModelTypes() {
    m_entries.m_count = 0;
    m_totalWeight = 0.0f;
}
