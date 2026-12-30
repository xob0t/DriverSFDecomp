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
