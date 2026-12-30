#ifndef DSF_SPIKE_000F07DF_PLAYER_VEHICLE_MGR_LEAVES_H
#define DSF_SPIKE_000F07DF_PLAYER_VEHICLE_MGR_LEAVES_H

#include "common/dsf_base.h"
#include "ai/AIMat44.h"
#include <stddef.h>

class RoadSegment;

#include "ai/PtrHandleArg.h"

// SpatialRoadProxy / RoadLocationTracker layout (0xA0 bytes, PC 1.04 symbols/fields.jsonl).
// Matches decomp/include/world/SpatialRoadProxy.h (+0x78 m_roadSegment) and extends to +0xA0.
struct SpatialRoadProxy {
    float        m_distanceAlongRoad;         // +0x00
    float        m_lateralOffset;             // +0x04
    uint8_t      m_pad_08[0x20];              // +0x08..+0x27
    AIMat44      m_roadBasisMatrix;           // +0x28..+0x67
    uint8_t      m_pad_68[0x10];              // +0x68..+0x77
    RoadSegment *m_roadSegment;               // +0x78
    int32_t      m_currentLaneIndex;          // +0x7C
    int32_t      m_roadDirection;             // +0x80
    int32_t      m_headingDirection;          // +0x84
    uint32_t     m_junctionEndFlag;           // +0x88
    int32_t      m_roadSegmentIndex;          // +0x8C
    bool8_t      m_isWithTrafficDirection;    // +0x90
    uint8_t      m_pad_91[3];                 // +0x91..+0x93
    float        m_maxSameDirSpeedLimit;      // +0x94
    float        m_maxOppositeDirSpeedLimit;  // +0x98
    uint16_t     m_roadZoneId;                // +0x9C
    uint16_t     m_pad_9E;                    // +0x9E
};

class GameVehicle {
public:
    void *m_vftable; // +0x00

    // Direct provider (0x008CE490): ?GetSpatialRoadProxy@GameVehicle@@QBE?AU?$PtrHandleArg@USpatialRoadProxy@@@@XZ
    PtrHandleArg<SpatialRoadProxy> GetSpatialRoadProxy() const;
};

class PlayerVehicleMgr {
public:
    uint8_t      m_pad_000[0x678];          // +0x000..+0x677 (two 0x33C-byte proximity lists)
    GameVehicle *m_attachedVehicle[2];      // +0x678..+0x67F
    int32_t      m_attachedCamera[2];       // +0x680..+0x687
    uint32_t     m_attachmentState[2];      // +0x688..+0x68F (0=vehicle, 1=camera, 2=unattached)
    uint32_t     m_savedPhysicsPriority[2]; // +0x690..+0x697
    bool8_t      m_autoDowngrade;           // +0x698
    uint8_t      m_pad_699;                 // +0x699
    bool8_t      m_attachSpecialFlag[2];    // +0x69A..+0x69B
    bool8_t      m_enableTanner[2];         // +0x69C..+0x69D
    bool8_t      m_isInitialized;           // +0x69E
    uint8_t      m_pad_69F;                 // +0x69F

    uint32_t GetAttachmentType(int32_t localId) const;
    void Init();
    void *GetClosestRoad(int32_t localId) const;
    AIMat44 *GetClosestTransformOnRoad(AIMat44 *outMat, int32_t localId) const;
    float GetClosestDistanceAcrossRoad(int32_t localId) const;
    float GetClosestDistanceAlongRoad(int32_t localId) const;
    uint32_t GetClosestJunctionRoadExtremity(int32_t localId) const;
    bool8_t IsDrivingWithTrafficFlow(int32_t localId) const;
};

DSF_LAYOUT_ASSERT(sizeof(SpatialRoadProxy) == 0xA0, pvm_spatial_road_proxy_size);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_distanceAlongRoad) == 0x00, pvm_srp_dist_along);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_lateralOffset) == 0x04, pvm_srp_lateral);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_roadBasisMatrix) == 0x28, pvm_srp_basis_mat);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_roadSegment) == 0x78, pvm_srp_road_seg);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_junctionEndFlag) == 0x88, pvm_srp_junction_end);
DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_isWithTrafficDirection) == 0x90, pvm_srp_traffic_dir);

DSF_LAYOUT_ASSERT(sizeof(PlayerVehicleMgr) == 0x6A0, pvm_size);
DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleMgr, m_attachedVehicle) == 0x678, pvm_attached_veh);
DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleMgr, m_attachedCamera) == 0x680, pvm_attached_cam);
DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleMgr, m_attachmentState) == 0x688, pvm_attach_state);
DSF_LAYOUT_ASSERT(offsetof(PlayerVehicleMgr, m_isInitialized) == 0x69E, pvm_is_init);

#endif // DSF_SPIKE_000F07DF_PLAYER_VEHICLE_MGR_LEAVES_H
