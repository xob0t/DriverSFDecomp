#include "zap/PlayerVehicleMgrLeaves.h"

// FUNCTION: DRIVER 0x007A7340
void PlayerVehicleMgr::Init() {
    m_isInitialized = 1;
    for (int32_t i = 0; i < 2; ++i) {
        m_attachmentState[i] = 2;
        m_attachedCamera[i] = -1;
    }
}

// FUNCTION: DRIVER 0x007A7480
void *PlayerVehicleMgr::GetClosestRoad(int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        if (proxy.ptr != 0) {
            return proxy.ptr->m_roadSegment;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x007A74C0
AIMat44 *PlayerVehicleMgr::GetClosestTransformOnRoad(AIMat44 *outMat, int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        *outMat = proxy.ptr->m_roadBasisMatrix;
        return outMat;
    }
    outMat->SetIdentity();
    return outMat;
}

// FUNCTION: DRIVER 0x007A7510
float PlayerVehicleMgr::GetClosestDistanceAcrossRoad(int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        return proxy.ptr->m_lateralOffset;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x007A7550
float PlayerVehicleMgr::GetClosestDistanceAlongRoad(int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        return proxy.ptr->m_distanceAlongRoad;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x007A7590
uint32_t PlayerVehicleMgr::GetClosestJunctionRoadExtremity(int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        return proxy.ptr->m_junctionEndFlag;
    }
    return 2u;
}

// FUNCTION: DRIVER 0x007A7610
bool8_t PlayerVehicleMgr::IsDrivingWithTrafficFlow(int32_t localId) const {
    if (m_attachmentState[localId] == 0 && m_attachedVehicle[localId] != 0) {
        PtrHandleArg<SpatialRoadProxy> proxy = m_attachedVehicle[localId]->GetSpatialRoadProxy();
        if (proxy.ptr != 0) {
            return proxy.ptr->m_isWithTrafficDirection;
        }
        return 0;
    }
    return 1;
}

// FUNCTION: DRIVER 0x007A7370
uint32_t PlayerVehicleMgr::GetAttachmentType(int32_t localId) const {
    return m_attachmentState[localId];
}
