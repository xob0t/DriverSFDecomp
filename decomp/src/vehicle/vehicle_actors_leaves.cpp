#include "vehicle/VehicleActorsLeaves.h"
#include <math.h>

// Linker aliases for ABI-identical caller declarations:
#pragma comment(linker, "/alternatename:?SetTrailComponent@PhysicsVehicle@@QAEXPAVVehicleTrailComponent@@@Z=?SetTrailComponent@PhysicsVehicle@@QAEXUTrailComponentHandle@@@Z")
#pragma comment(linker, "/alternatename:?RegisterRoleOwner@GameVehicleManager@@QAEXHURoleOwnerArg@@@Z=?RegisterRoleOwner@GameVehicleManager@@QAEXHUPointerArgHandle@@@Z")


// ===========================================================================
// PhysicsVehicle leaves (5 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x0086FF70
void PhysicsVehicle::SetGunTarget(GunTargetHandle targetId, const Vec4f *pos) {
    m_gunTargetId = targetId;
    m_gunTargetPosition = *pos;
}

// FUNCTION: DRIVER 0x0086FFB0
GunTargetHandle PhysicsVehicle::GetGunTargetId() const {
    return m_gunTargetId;
}

// FUNCTION: DRIVER 0x0086FFC0
const Vec4f *PhysicsVehicle::GetGunTargetPosition() const {
    return &m_gunTargetPosition;
}

// FUNCTION: DRIVER 0x008700C0
void PhysicsVehicle::SetTrailComponent(TrailComponentHandle trail) {
    m_trailComponent = trail.ptr;
}

// FUNCTION: DRIVER 0x00870190
void PhysicsVehicle::SetPlayerGlowColor(int32_t playerIndex, const Vec4f *color) {
    m_playerGlowColors[playerIndex] = *color;
    m_playerGlowEnabled[playerIndex] = 1;
}

// ===========================================================================
// GameVehicleManager role-owner map leaves (3 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x0087EC50
Vec4f PhysicsVehicle::GetPartRestPosition(int32_t detachableIdx) const {
    int32_t nodeIdx = m_detachableNodeIndices[detachableIdx];
    int32_t partIdx = m_modelNodes[nodeIdx].partIndex;
    const VehiclePartRestTransform *part = &m_partRestTransforms[partIdx];
    return part->m_restPosition;
}

// FUNCTION: DRIVER 0x0087ECE0
void VehicleSmokeFireCtrl::StepTowardsTargets(float dt) {
    float diffs[2];
    dt *= 0.25f;
    diffs[0] = m_targetSmoke - m_smoke;
    if (fabs((double)diffs[0]) > dt) {
        diffs[0] = (diffs[0] < 0.0f ? -1.0f : 1.0f) * dt;
    }
    m_smoke += diffs[0];
    diffs[1] = m_targetFire - m_fire;
    if (fabs((double)diffs[1]) > dt) {
        diffs[1] = (diffs[1] < 0.0f ? -1.0f : 1.0f) * dt;
    }
    m_fire += diffs[1];
}

// FUNCTION: DRIVER 0x00880520 SIZE 0x1A7
void PhysicsVehicle::BlendSidePanelDeform() {
    float frontDeform[2] = { 0.0f, 0.0f };
    float rearDeform[2] = { 0.0f, 0.0f };

    PanelBodyState *panels = m_deformPanels;
    if (panels != 0) {
        int32_t frontIdx = static_cast<int32_t>(m_specialPartIndicesAndEngineDmg[0]);
        if (frontIdx != -1) {
            frontDeform[0] = panels[frontIdx].m_deformLeft;
            frontDeform[1] = panels[frontIdx].m_deformRight;
        }
        if (!m_ownerGameVehicle->IsVisualDeformationDisabled()) {
            int32_t rearIdx = static_cast<int32_t>(m_specialPartIndicesAndEngineDmg[2]);
            if (rearIdx != -1) {
                rearDeform[0] = panels[rearIdx].m_deformLeft;
                rearDeform[1] = panels[rearIdx].m_deformRight;
            } else {
                int32_t fallbackIdx = static_cast<int32_t>(m_specialPartIndicesAndEngineDmg[1]);
                if (fallbackIdx != -1) {
                    rearDeform[0] = panels[fallbackIdx].m_deformLeft;
                    rearDeform[1] = panels[fallbackIdx].m_deformRight;
                }
            }
        }
    }

    PanelBodyState *panel = m_deformPanels;
    for (int32_t i = 0; i < static_cast<int32_t>(m_detachableCount); ++i, ++panel) {
        int32_t nodeIdx = m_detachableNodeIndices[i];
        int32_t side;
        switch (m_modelNodes[nodeIdx].subType) {
        case 0x1F:
        case 0x34:
        case 0x36:
        case 0x38:
            side = 1;
            break;
        case 0x20:
        case 0x35:
        case 0x37:
        case 0x39:
            side = 0;
            break;
        default:
            continue;
        }
        float refAvg = (rearDeform[side] + frontDeform[side]) * 0.5f;
        float rightVal = panel->m_deformRight;
        float panelAvg = (rightVal + panel->m_deformLeft) * 0.5f;
        float minVal = refAvg - 0.25f;
        if (minVal < 0.0f) {
            minVal = 0.0f;
        }
        float maxVal = refAvg + 0.25f;
        if (maxVal > 1.0f) {
            maxVal = 1.0f;
        }
        if (panelAvg > maxVal) {
            panelAvg = maxVal;
        }
        if (panelAvg < minVal) {
            panelAvg = minVal;
        }
        panel->m_deformLeft = panelAvg;
        panel->m_deformRight = panelAvg;
    }
}

// FUNCTION: DRIVER 0x008809A0
float PhysicsVehicle::GetDamageMultiplier() const {
    if ((m_ownerGameVehicle->GetTuningOverrides()->m_flags.m_bits & 1u) != 0) {
        return m_ownerGameVehicle->GetTuningOverrides()->m_softnessOverride;
    }
    GameVehicle *gv = m_ownerGameVehicle;
    const SpecFloatValue specMult = m_vehicleSpec->m_config.GetParamByOffset(0x3134);
    return gv->GetTuningOverrides()->m_damageReceivedMultiplier * specMult.value;
}

// ===========================================================================
// GameVehicleManager role-owner map leaves (3 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x008C67F0
void GameVehicleManager::RegisterRoleOwner(int32_t role, PointerArgHandle owner) {
    if (m_roleOwnerMap.m_activeCount != 16) {
        m_roleOwnerMap.OperatorIndex(role).m_ptr = owner.m_ptr;
    }
}

// FUNCTION: DRIVER 0x008C6820
void GameVehicleManager::UnregisterRoleOwner(int32_t role) {
    KeyedMap16Node *node = m_roleOwnerMap.FindNode(role);
    if (node != m_roleOwnerMap.End()) {
        m_roleOwnerMap.EraseNode(node);
    }
}

// FUNCTION: DRIVER 0x008C6880
RoleOwnerHandle GameVehicleManager::FindRoleOwner(uint32_t role) {
    KeyedMap16Node *node = m_roleOwnerMap.FindNode(reinterpret_cast<const int32_t &>(role));
    if (node != m_roleOwnerMap.End()) {
        return RoleOwnerHandle(static_cast<IRoleOwner *>(node->entry.m_value.m_ptr));
    }
    return RoleOwnerHandle(0);
}

// ===========================================================================
// DynamicVehicleActor leaves (7 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x008DAFF0
PhysicsVehicleHandle DynamicVehicleActor::GetPhysicsVehicle() const {
    return PhysicsVehicleHandle(m_physicsVehicle);
}

// FUNCTION: DRIVER 0x008DB000
OccupantAnimController *DynamicVehicleActor::GetOccupantActor(uint32_t seatIndex) {
    return m_occupantActors[seatIndex];
}

// FUNCTION: DRIVER 0x008DB070
void DynamicVehicleActor::SetOccupantVisible(int32_t seatIndex, bool visible) {
    OccupantAnimController *occ = m_occupantActors[seatIndex];
    if (occ != 0) {
        occ->m_hidden = !visible;
    }
}

// FUNCTION: DRIVER 0x008DB090
void DynamicVehicleActor::SetOccupantFrozen(int32_t seatIndex, bool frozen) {
    OccupantAnimController *occ = m_occupantActors[seatIndex];
    if (occ != 0) {
        occ->m_frozen = frozen;
    }
}

// FUNCTION: DRIVER 0x008DB100
VehicleHandle DynamicVehicleActor::GetCollisionBlameAttacker() const {
    return VehicleHandle(m_collisionBlameAttacker);
}

// FUNCTION: DRIVER 0x008DC930
bool DynamicVehicleActor::IsCollisionBlameActive() const {
    return m_collisionBlameTimer > 1e-5f;
}

// FUNCTION: DRIVER 0x008DC950
float DynamicVehicleActor::GetCollisionBlameTimer() const {
    return m_collisionBlameTimer;
}

// ===========================================================================
// VehicleCarrierControlProxy leaves (3 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x008E4BC0
void VehicleCarrierControlProxy::SetTrajectory(TrajectoryHandle trajectory) {
    m_trajectory = trajectory.ptr;
}

// FUNCTION: DRIVER 0x008E4BD0
TrajectoryHandle VehicleCarrierControlProxy::GetTrajectory() const {
    return TrajectoryHandle(m_trajectory);
}

// FUNCTION: DRIVER 0x008E4C10
float VehicleCarrierControlProxy::GetSpeedAtTime(float time) const {
    if (m_trajectory != 0) {
        return m_trajectory->SampleSpeedAtTime(time);
    }
    return 0.0f;
}

// ===========================================================================
// RoadSegment leaves (2 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x00906E80
uint8_t RoadSegment::GetAdjacentLinkCount(int32_t endIdx) const {
    return m_adjLinkCount[endIdx];
}

// FUNCTION: DRIVER 0x00906F10
uint8_t RoadSegment::GetJunctionLinkCount(int32_t endIdx) const {
    return m_juncLinkCount[endIdx];
}

// ===========================================================================
// PhysicsVehicle camera hide leaf (TU-10: 0x005B49B0, 1 function)
// ===========================================================================

// FUNCTION: DRIVER 0x005B49B0
void PhysicsVehicle::SetCameraHideBit(bool hide, uint8_t viewportBit) {
    if (hide) {
        m_cameraHideBitmask |= static_cast<uint8_t>(1 << viewportBit);
    } else {
        m_cameraHideBitmask &= static_cast<uint8_t>(~(1 << viewportBit));
    }
}

// FUNCTION: DRIVER 0x008E4BA0
VehicleCarrierControlProxy::~VehicleCarrierControlProxy() {
}

// FUNCTION: DRIVER 0x008E4BE0
void VehicleCarrierControlProxy::SetFlag04(bool8_t value) {
    m_carrierFlag04 = value;
}
