#include "vehicle/TrafficSpoolerSupport.h"

// ===========================================================================
// TrafficSpooler leaves (4 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x005A6250
void TrafficSpooler::SetAsPlayerVehicle(int32_t modelId) {
    if (m_playerVehicleModelId != modelId) {
        m_playerVehicleModelId = modelId;
        if (m_replaySpoolerProxy != 0) {
            m_replaySpoolerProxy->OnPlayerVehicleChanged(modelId);
        }
    }
}

// FUNCTION: DRIVER 0x005A63B0
bool TrafficSpooler::AllTrafficVehiclesLoaded() {
    return (m_playerSwapState != 1 && m_queuedTrafficModels.m_count == 0);
}

// FUNCTION: DRIVER 0x005A6F20
bool TrafficSpooler::IsRequestedOrLoaded(int32_t modelId) {
    if (std::find(m_activeTrafficList.begin(), m_activeTrafficList.end(), modelId) != m_activeTrafficList.end()) {
        return true;
    }

    FixedPoolContainer<TrafficOp, 50>::Iterator itRetained =
        std::find(m_retainedMissionList.begin(), m_retainedMissionList.end(), modelId);
    if (itRetained != m_retainedMissionList.end()) {
        return itRetained->m_refCount > 0;
    }

    FixedPoolContainer<TrafficOp, 50>::Iterator itPending =
        std::find(m_pendingOpQueue.begin(), m_pendingOpQueue.end(), modelId);
    // Original retail PC 1.04 compares against m_retainedMissionList.end() here (copy-paste quirk).
    if (itPending != m_retainedMissionList.end()) {
        return itPending->m_opType == 0;
    }

    if (m_playerSwapState == 2 ? (m_activeMissionOp == modelId) : false) {
        return true;
    }
    return false;
}


// ===========================================================================
// DamageFakerVehicleList leaf (1 function)
// ===========================================================================

// FUNCTION: DRIVER 0x007F30F0 SIZE 0x10C
void DamageFakerVehicleList::UnregisterAndClear() {
    PoolListNode<GameVehicle *> *endV = m_victimVehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_victimVehicles.next; it != endV; it = it->next) {
        it->value->UnregisterDeletionListener(DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
    }
    m_victimVehicles.ClearPtrList();
    m_victimTimers.ClearValueListCountsFirst();

    PoolListNode<GameVehicle *> *endA = m_attackerVehicles.End();
    for (PoolListNode<GameVehicle *> *it = m_attackerVehicles.next; it != endA; it = it->next) {
        it->value->UnregisterDeletionListener(DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
    }
    m_attackerVehicles.ClearPtrList();
    m_attackerTimers.ClearValueListCountsFirst();
}

// ===========================================================================
// VehicleLodSpooler leaves (TU-09: 0x005A8490..0x005A8640, 8 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x005A8490
void VehicleLodSpooler::LockVehicle(int32_t modelId, bool locked) {
    for (uint32_t i = 0; i < 2; ++i) {
        if ((m_slots[i].m_state == 1 && m_slots[i].m_loadedModelId == modelId) ||
            m_slots[i].m_requestedModelId == modelId) {
            m_slots[i].m_isLocked = static_cast<bool8_t>(locked);
            return;
        }
    }
}

// FUNCTION: DRIVER 0x005A84D0
void VehicleLodSpooler::SetVehicleAge(int32_t modelId, int32_t ageFrames) {
    for (uint32_t i = 0; i < 2; ++i) {
        if (m_slots[i].m_state == 1 && m_slots[i].m_loadedModelId == modelId) {
            m_slots[i].m_ageFrames = ageFrames;
            return;
        }
    }
}

// FUNCTION: DRIVER 0x005A8510
bool VehicleLodSpooler::IsVehicleLoaded(int32_t modelId) const {
    for (uint32_t i = 0; i < 2; ++i) {
        if (m_slots[i].m_state == 1 && m_slots[i].m_loadedModelId == modelId) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x005A85A0
int32_t VehicleLodSpooler::GetSlotRequestedModel(uint32_t slotIdx) const {
    if (slotIdx < 2) {
        return m_slots[slotIdx].m_requestedModelId;
    }
    return -1;
}

// FUNCTION: DRIVER 0x005A85C0
int32_t VehicleLodSpooler::GetSlotAge(uint32_t slotIdx) const {
    if (slotIdx < 2) {
        return m_slots[slotIdx].m_ageFrames;
    }
    return 0x7FFFFFFF;
}

// FUNCTION: DRIVER 0x005A85E0
bool8_t VehicleLodSpooler::IsSlotLocked(uint32_t slotIdx) const {
    if (slotIdx < 2) {
        return m_slots[slotIdx].m_isLocked;
    }
    return 0;
}

// FUNCTION: DRIVER 0x005A8600
bool VehicleLodSpooler::IsVehicleRequested(int32_t modelId) const {
    for (uint32_t i = 0; i < 2; ++i) {
        if (m_slots[i].m_requestedModelId == modelId) {
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x005A8640 SIZE 0x1C
void VehicleLodSpooler::UnlockAll() {
    for (uint32_t i = 0; i < 2; ++i) {
        m_slots[i].m_isLocked = 0;
    }
}

// ===========================================================================
// QuadBatcher_FillQuads (TU-09: 0x005A99D0, 1 function)
// ===========================================================================

template <class FwdIt, class T>
static __forceinline void FillUninitializedRange(FwdIt first, FwdIt last, const T &val) {
    for (; first != last; ++first) {
        new (static_cast<void *>(first)) T(val);
    }
}

// FUNCTION: DRIVER 0x005A99D0
void __cdecl QuadBatcher_FillQuads(
    const QuadBatcherEntry *srcQuad,
    QuadBatcherEntry *dstFirst,
    QuadBatcherEntry *dstLast)
{
    FillUninitializedRange(dstFirst, dstLast, *srcQuad);
}

// FUNCTION: DRIVER 0x005A8430
void VehicleLodSpooler::Shutdown() {
    for (uint32_t i = 0; i < 2; ++i)
        m_slots[i].Shutdown();
}

// FUNCTION: DRIVER 0x005A8630
void VehicleLodSpooler::ExpireAllAges() {
    for (uint32_t i = 0; i < 2; ++i)
        m_slots[i].m_ageFrames = 0x7FFFFFFF;
}

// FUNCTION: DRIVER 0x005A6480
int32_t TrafficSpooler::CountNetPendingDelta() {
    int32_t count = 0;
    FixedPoolContainer<TrafficOp, 50>::Node *end = m_pendingOpQueue.End();
    for (FixedPoolContainer<TrafficOp, 50>::Node *it = m_pendingOpQueue.next; it != end; it = it->next) {
        if (it->value.m_opType == 0) ++count;
        else if (it->value.m_opType == 1) --count;
    }
    if (m_playerSwapState == 2) return count + 1;
    if (m_playerSwapState == 3) --count;
    return count;
}

// FUNCTION: DRIVER 0x005A7E90
PoolListNode<TrafficOp> *__cdecl TrafficOpList_FindByModelId(PoolListNode<TrafficOp> *first, PoolListNode<TrafficOp> *last, const int32_t *id) {
    while (first != last && first->value.m_modelId != *id) first = first->next;
    return first;
}

// FUNCTION: DRIVER 0x007E87F0
void VehicleLauncherItem::UnregisterTargetListener() {
    if (target_vehicle) {
        target_vehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
        target_vehicle = 0;
    }
}

// FUNCTION: DRIVER 0x005A8540 SIZE 45
bool VehicleLodSpooler::IsInteriorLoaded(int32_t modelId) const {
    for (uint32_t i = 0; i < 2; ++i) {
        if (m_slots[i].m_loadedModelId == modelId && m_slots[i].m_interiorReady)
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A8570 SIZE 45
bool VehicleLodSpooler::IsExteriorLoaded(int32_t modelId) const {
    for (uint32_t i = 0; i < 2; ++i) {
        if (m_slots[i].m_loadedModelId == modelId && m_slots[i].m_exteriorReady)
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A6440
bool TrafficSpooler::IncrementPendingRequest(int32_t modelId) {
    FixedPoolContainer<TrafficOp, 50>::Node *it = m_pendingOpQueue.next;
    FixedPoolContainer<TrafficOp, 50>::Node *end = m_pendingOpQueue.End();
    while (it != end) {
        if (it->value.m_modelId == modelId && it->value.m_opType == 0) {
            ++it->value.m_refCount;
            return true;
        }
        it = it->next;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A6810
bool TrafficSpooler::IncrementRetainedRef(int32_t modelId) {
    FixedPoolContainer<TrafficOp, 50>::Iterator it =
        std::find(m_retainedMissionList.begin(), m_retainedMissionList.end(), modelId);
    if (it != m_retainedMissionList.end() && it->m_refCount > 0) {
        ++it->m_refCount;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A7EB0
TrafficListenerCallback __cdecl TrafficListenerList_ForEach(
    PoolListIter<ITrafficSpoolerListener *> first,
    PoolListIter<ITrafficSpoolerListener *> last,
    TrafficListenerCallback fn) {
    PoolListNode<ITrafficSpoolerListener *> *end = last.m_node;
    for (PoolListNode<ITrafficSpoolerListener *> *it = first.m_node; it != end; it = it->next) {
        fn(it->value);
    }
    return fn;
}

// FUNCTION: DRIVER 0x005A7F70
void VehicleLodSlot::Reset() {
    m_state = 1;
    m_loadedModelId = -1;
    m_activeInterior = 0xFFFF;
    m_activeExterior = 0xFFFF;
    m_requestedModelId = -1;
    m_desiredInterior = 0xFFFF;
    m_desiredExterior = 0xFFFF;
    m_unloadingInterior = 0xFFFF;
    m_unloadingExterior = 0xFFFF;
    m_ageFrames = 0;
    m_interiorReady = 0;
    m_exteriorReady = 0;
    m_isLocked = 0;
}

// FUNCTION: DRIVER 0x005A7FF0
void VehicleLodSlot::CancelModel(int32_t modelId) {
    if (m_loadedModelId == modelId && m_requestedModelId == modelId) {
        m_desiredInterior = 0xFFFF;
        m_desiredExterior = 0xFFFF;
        m_requestedModelId = -1;
        m_isLocked = 0;
    }
    if (m_loadedModelId != modelId && m_requestedModelId == modelId) {
        m_requestedModelId = m_loadedModelId;
    }
}
