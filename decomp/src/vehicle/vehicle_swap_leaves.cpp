#include "vehicle/VehicleSwapLeaves.h"

// FUNCTION: DRIVER 0x008D9DE0
bool VehicleSwapMgr::GetSwapBoundsSpecAndChassisMatrix(
    GameVehicle *sourceVehicle,
    CVehicleSpecification **outSpec,
    Mat44f *outChassisMatrix)
{
    dsf::PoolListLink<VehicleSwapEntry> *it = m_swapPool.m_sentinel.next;
    dsf::PoolListLink<VehicleSwapEntry> *end = &m_swapPool.m_sentinel;
    while (it != end) {
        dsf::PoolListNode<VehicleSwapEntry> *node =
            static_cast<dsf::PoolListNode<VehicleSwapEntry> *>(it);
        if (node->value.m_sourceVehicle == sourceVehicle) {
            *outSpec = node->value.m_largerBoundsVehicle->m_vehicleSpec;
            *outChassisMatrix = *node->value.m_largerBoundsVehicle->GetWorldMatrix();
            float h = (*outSpec)->m_spawnHeightOffset;
            Vec4 offset = static_cast<const Vec4 &>(outChassisMatrix->row1) * h;
            Vec4 pos(
                outChassisMatrix->row3.x + offset.x,
                outChassisMatrix->row3.y + offset.y,
                outChassisMatrix->row3.z + offset.z,
                outChassisMatrix->row3.w + offset.w
            );
            outChassisMatrix->row3 = pos;
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x008D9F30
bool VehicleSwapMgr::IsSwappingVehicle(uint32_t queryKey, GameVehicle **outSourceGv) {
    dsf::PoolListLink<VehicleSwapEntry> *it = m_swapPool.m_sentinel.next;
    dsf::PoolListLink<VehicleSwapEntry> *end = &m_swapPool.m_sentinel;
    while (it != end) {
        dsf::PoolListNode<VehicleSwapEntry> *node =
            static_cast<dsf::PoolListNode<VehicleSwapEntry> *>(it);
        if (node->value.m_proxyVehicleOrKey == queryKey) {
            *outSourceGv = node->value.m_sourceVehicle;
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x008DACA0
template <>
void SwapPoolList<VehicleSwapEntry, 10>::PushBack(const VehicleSwapEntry &val) {
    dsf::PoolListNode<VehicleSwapEntry> *node = m_freeHead;
    if (m_freeCount != 0) {
        dsf::PoolListNode<VehicleSwapEntry> *nextFree = node->nextFree;
        new (&node->value) VehicleSwapEntry(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) VehicleSwapEntry(val);
        ++m_freeHead;
    }
    ++m_activeCount;
    dsf::PoolListLink<VehicleSwapEntry> *end = &m_sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x008DAD00
template <>
void SwapPoolList<VehicleFlickerEntry, 8>::PushBack(const VehicleFlickerEntry &val) {
    dsf::PoolListNode<VehicleFlickerEntry> *node = m_freeHead;
    if (m_freeCount != 0) {
        dsf::PoolListNode<VehicleFlickerEntry> *nextFree = node->nextFree;
        new (&node->value) VehicleFlickerEntry(val);
        --m_freeCount;
        m_freeHead = nextFree;
    } else {
        new (&node->value) VehicleFlickerEntry(val);
        ++m_freeHead;
    }
    ++m_activeCount;
    dsf::PoolListLink<VehicleFlickerEntry> *end = &m_sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// --- Consolidated from build/spike/000F07EE/resume30/vehicle_trail_leaves.cpp (5 safe VAs) ---
#include "vehicle/VehicleTrailLeaves.h"

// FUNCTION: DRIVER 0x0089FA40
void VehicleTrail::Deactivate() {
    m_initialized = 0;
    m_ownerHandle = 0;
    m_samplingMode = 0;
}

// FUNCTION: DRIVER 0x0089FA60
void VehicleTrail::SetAppearance(float trailLength, const Vec4f *rgbaColor, int32_t mode) {
    m_rgbaColor = *rgbaColor;
    m_samplingMode = mode;
    m_trailLength = trailLength;
}

static __forceinline void FillTrailRing(Mat44f *ring, Mat44f mat) {
    for (int i = 0; i < 32; ++i) {
        ring[i] = mat;
    }
}

// FUNCTION: DRIVER 0x0089FAB0
void VehicleTrail::ResetRingToMatrix(Mat44f mat) {
    FillTrailRing(m_ringMatrices, mat);
}

// FUNCTION: DRIVER 0x0089FC10
void VehicleTrail::Activate(uint32_t ownerHandle, const Mat44f *initMat, const Vec4f *localOffset) {
    m_localEmitterOffset = *localOffset;
    m_samplingMode = 0;
    m_ringIndices[0] = 0;
    m_ownerHandle = ownerHandle;
    m_ringIndices[1] = 1;
    m_ringIndices[2] = 2;
    FillTrailRing(m_ringMatrices, *initMat);
}

// FUNCTION: DRIVER 0x008A0E40
void InterceptingVehicleTrail::AdvanceInterceptSegment() {
    if (m_isIntercepted) {
        ++m_interceptSegmentPos[0];
        if (m_interceptSegmentPos[0] >= 32u) {
            m_interceptSegmentPos[0] = 31u;
        }
    }
}

// --- Consolidated from build/spike/000F07EE/vehicle_trail_leaves.cpp (5 safe VAs) ---

// FUNCTION: DRIVER 0x0089FAE0
void VehicleTrail::Reset() {
    m_rgbaColor = Vec4fInit(1.0f, 1.0f, 1.0f, 0.5f);
    m_initialized = 0;
    m_ownerHandle = 0;
    m_samplingMode = 0;
    m_localEmitterOffset = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_lastEmitTime = -1.0f;
    m_smoothedSpeedMps = 0.0f;
    m_anchorVec824 = Vec4fInit(0.0f, 0.0f, 0.0f, 1.0f);
    for (uint32_t i = 0; i < 3; ++i) {
        m_ringIndices[i] = i;
    }
    m_zapWidthScale[0] = 1.0f;
    m_zapWidthScale[1] = 1.0f;
}

// FUNCTION: DRIVER 0x008A1B40
uint32_t VehicleTrailManager::GetSlotOwner(int8_t slotIdx) const {
    return m_slotPtrs[slotIdx]->m_ownerHandle;
}

// FUNCTION: DRIVER 0x008A1B60
Vec4f *VehicleTrailManager::GetSlotColorPtr(int8_t slotIdx) {
    return &m_slotPtrs[slotIdx]->m_rgbaColor;
}

// FUNCTION: DRIVER 0x008A1BD0
void VehicleTrailManager::SetSlotInitialized(int8_t slotIdx, bool8_t initialized) {
    m_slotPtrs[slotIdx]->m_initialized = initialized;
}

// FUNCTION: DRIVER 0x008A1C10
void VehicleTrailManager::SetSlotColor(int8_t slotIdx, const Vec4f *rgba) {
    m_slotPtrs[slotIdx]->m_rgbaColor = *rgba;
}

// FUNCTION: DRIVER 0x008A1C60
int32_t VehicleTrailManager::GetInterceptingTrailCount(GameVehicle *veh) const {
    int32_t count = 0;
    for (int i = 0; i < 16; ++i) {
        count += m_interceptingTrails[i].IsInterceptedBy(veh);
    }
    return count;
}

// FUNCTION: DRIVER 0x008A1CA0 SIZE 0x58
void VehicleTrailManager::SetInterceptedTrailsColor(GameVehicle *veh, const Vec4f *rgba) {
    for (int i = 0; i < 16; ++i) {
        if (m_interceptingTrails[i].IsInterceptedBy(veh)) {
            m_interceptingTrails[i].m_rgbaColor = *rgba;
        }
    }
}

// FUNCTION: DRIVER 0x008A1B20
bool8_t VehicleTrailManager::IsSlotActive(int8_t slotIdx) const {
    return m_slotActiveFlags[slotIdx];
}

// FUNCTION: DRIVER 0x008A1B30
bool VehicleTrailManager::IsInterceptingSlot(int8_t slotIdx) const {
    return slotIdx > 15;
}

// FUNCTION: DRIVER 0x008A1B80 SIZE 21
float VehicleTrailManager::GetSlotTrailLength(int8_t slotIdx) const {
    return m_slotPtrs[slotIdx]->m_trailLength;
}

// FUNCTION: DRIVER 0x008A1C40 SIZE 29
void VehicleTrailManager::SetSlotTrailLength(int8_t slotIdx, float length) {
    m_slotPtrs[slotIdx]->m_trailLength = length;
}
