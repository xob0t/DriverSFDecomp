#include <stdlib.h>
extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)
#include "network/SnvMgrLeaves.h"

// FUNCTION: DRIVER 0x007A5360 SIZE 0x10D
ObjPtrHandle<SNV> SNVMgr::ResolveTrafficPromotionConflict(
    int32_t laneTrackId,
    int32_t vehicleIndex,
    bool8_t incomingIsScripted,
    uint32_t incomingSnvId,
    uint32_t incomingPulseMs,
    uint32_t *outResolution) {
    PoolNode<SNV> *it = m_snvPoolList.Begin();
    PoolNode<SNV> *end = m_snvPoolList.End();
    while (it != end) {
        TrafficVehicleId existing = it->value.m_trafficIds;
        if (existing.lane_track_id == laneTrackId &&
            existing.vehicle_index == vehicleIndex) {
            uint32_t existingPulse = it->value.m_creationPulseTimeMs;
            uint32_t pulseDiff = (incomingPulseMs > existingPulse)
                ? (incomingPulseMs - existingPulse)
                : (existingPulse - incomingPulseMs);
            if (pulseDiff > 5000u) {
                it->value.m_trafficIds.lane_track_id = -1;
                it->value.m_trafficIds.vehicle_index = -1;
                break;
            }
            if (incomingIsScripted != 0 && it->value.m_isScriptedOrLocalInit == 0) {
                *outResolution = 1;
                return ObjPtrHandle<SNV>(&it->value);
            }
            if (it->value.m_isScriptedOrLocalInit != 0 && incomingIsScripted == 0) {
                *outResolution = 2;
                return ObjPtrHandle<SNV>(0);
            }
            if (static_cast<uint32_t>(it->value.m_netId) > incomingSnvId) {
                *outResolution = 1;
                return ObjPtrHandle<SNV>(&it->value);
            }
            *outResolution = 2;
            return ObjPtrHandle<SNV>(0);
        }
        it = it->next;
    }
    *outResolution = 0;
    return ObjPtrHandle<SNV>(0);
}

// FUNCTION: DRIVER 0x007A56C0
bool8_t SNVMgr::IsLocal(int32_t snvId) const {
    return FindRawByIdConst(snvId)->m_isLocal;
}

// FUNCTION: DRIVER 0x007A5B50
void SNVMgr::SetFlashColour(uint32_t flashModeOrIdx, int32_t snvId, const Vec4f *rgbaColour) {
    SNV *snv = FindRawById(snvId);
    snv->GetGameVehicle().ptr->SetFlashColour(static_cast<int32_t>(flashModeOrIdx), rgbaColour);
    snv->m_flashColour = *rgbaColour;
}

// FUNCTION: DRIVER 0x007A5BC0 SIZE 0xAD
void SNVMgr::ResetFlashColour(int32_t playerIndex, int32_t snvId) {
    SNV *snv = FindRawById(snvId);
    if (snv != 0 && snv->GetGameVehicle().ptr != 0) {
        snv->GetGameVehicle().ptr->ResetFlashColour(playerIndex);
        snv->m_flashColour = MakeVec4f(0.0f, 0.0f, 0.0f, 0.0f);
    }
}

// FUNCTION: DRIVER 0x007A5CB0
void SNVMgr::SetSNVInitialised(int32_t snvId) {
    FindRawById(snvId)->SetInitialised();
}

// FUNCTION: DRIVER 0x0068D370
void SNVDamageEventComponent::AccumulateDamage(float damage_delta, uint32_t attacker_snv_id) {
    m_pendingDamageDelta += damage_delta;
    m_lastAttackerSnvId = attacker_snv_id;
}

// FUNCTION: DRIVER 0x0068D3B0
int32_t __cdecl SNVDamageEventComponent::GetPacketByteSize(const void *bitstream, int32_t snapshot_kind) {
    (void)bitstream;
    return (snapshot_kind == 0) ? 2 : 0;
}

// FUNCTION: DRIVER 0x0068D3C0
SNVDamageEventComponent::SNVDamageEventComponent()
    : m_lastSendTimeMs(0)
    , m_pendingDamageDelta(0.0f)
    , m_lastAttackerSnvId(0)
    , m_gameVehicle(0) {
}

// FUNCTION: DRIVER 0x0068DB80
dsf::ObjectHandle<SNVDamageEventComponent> SNVEventSyncComponentMgr::FindByGameVehicle(const GameVehicle *gv) {
    const void *end = &this->prev;
    for (PoolNode<SNVDamageEventComponent> *it = this->next; it != end; it = it->next) {
        if (it->value.m_gameVehicle == gv) {
            return dsf::ObjectHandle<SNVDamageEventComponent>(&it->value);
        }
    }
    return dsf::ObjectHandle<SNVDamageEventComponent>(0);
}

// FUNCTION: DRIVER 0x0068DC60
SNVEventSyncComponentMgr::~SNVEventSyncComponentMgr() {
}

// FUNCTION: DRIVER 0x0068DDD0
dsf::ObjectHandle<void> SNVTransformSyncComponent::GetKinematicState() const {
    return dsf::ObjectHandle<void>(m_kinematicState);
}

// FUNCTION: DRIVER 0x0068DE00
uint32_t SNVTransformSyncComponent::ClampPacketTimestamp(uint32_t incoming_time_ms) const {
    uint32_t last = m_lastRxTimestampMs;
    uint32_t minTs = (last > 350u) ? (last - 350u) : 0u;
    uint32_t maxTs = last + 100u;
    uint32_t clamped = (incoming_time_ms < maxTs) ? incoming_time_ms : maxTs;
    return (clamped > minTs) ? clamped : minTs;
}

// FUNCTION: DRIVER 0x00694720
bool __cdecl SNVQuantizedDelta_ExceedsDeadzone(uint16_t qx, uint16_t qz) {
    int dx = abs(static_cast<int>(qx) - 2000);
    int dz = abs(static_cast<int>(qz) - 2000);
    int maxDelta = (dx > dz) ? dx : dz;
    return maxDelta > 20;
}
