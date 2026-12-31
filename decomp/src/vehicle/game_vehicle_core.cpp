#include "vehicle/VehicleControlAndCallbacks.h"
#include "vehicle/GameVehicleCore.h"
#include "vehicle/VehicleDynamicsLeaves.h"

// TODO(match): DRIVER 0x008CF000 (currently fz=89.8% in spike)

// FUNCTION: DRIVER 0x008CF0B0
void GameVehicle::SetTrailColourForVehicle(VehicleHandle veh, const Vec4f *color) {
    if (m_trailComponent != 0) {
        m_trailComponent->SetInterceptedTrailsColor(veh, color);
    }
}

// FUNCTION: DRIVER 0x008CF0D0
bool8_t GameVehicle::IsZappableType() const {
    return m_vehicleSpec->IsZappableClass();
}

// FUNCTION: DRIVER 0x008CF0E0
void GameVehicle::SetVehicleOccupantDraw(int32_t seatIndex, bool draw) {
    uint16_t shift = static_cast<uint16_t>(seatIndex + 8);
    m_occupantSlotFlags = static_cast<uint16_t>(
        (static_cast<uint16_t>(static_cast<uint8_t>(draw) & 1) << shift) |
        (m_occupantSlotFlags & ~static_cast<uint16_t>(1 << shift)));
    if (m_simMode == 3) {
        m_dynamicActor->SetOccupantVisible(seatIndex, draw);
    }
}

// FUNCTION: DRIVER 0x008CF140
void GameVehicle::SetVehicleOccupantFrozen(int32_t seatIndex, bool frozen) {
    if (m_simMode == 3) {
        m_dynamicActor->SetOccupantFrozen(seatIndex, frozen);
    }
}

// FUNCTION: DRIVER 0x008CF160
float GameVehicle::GetEffectiveGripFactor() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->GetEffectiveWeightTransfer();
    }
    return 0.5f;
}

// FUNCTION: DRIVER 0x008CF180
float GameVehicle::GetAverageDrivenWheelSlip() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->GetAverageDrivenTireHeat();
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008CF1A0
void GameVehicle::ClearCarrierSpline() {
    m_controlProxyMode2->SetTrajectory(0);
    if (m_towingLink != 0) {
        m_towingLink->ClearTrailerPath();
    }
}

// FUNCTION: DRIVER 0x008CF220
bool GameVehicle::GetAlertEffectMask(uint32_t *outMask) const {
    if (m_alertFxComponent != 0) {
        *outMask = m_alertFxComponent->m_activeFlagMask;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008CF240
bool GameVehicle::SetCutscenePhysicsLockSingle() {
    if (m_isCutscenePhysicsLocked) {
        return true;
    }
    if (m_dynamicActor != 0) {
        m_dynamicActor->LockCutscenePhysics();
    }
    if (m_trailComponent != 0) {
        m_trailComponent->SnapTransform(m_cachedWorldMatrix);
    }
    m_isCutscenePhysicsLocked = 1;
    return true;
}

// FUNCTION: DRIVER 0x008CF290
bool GameVehicle::ClearCutscenePhysicsLockSingle() {
    if (m_isCutscenePhysicsLocked) {
        if (m_dynamicActor != 0) {
            m_dynamicActor->RestoreNormalPhysics();
        }
        m_isCutscenePhysicsLocked = 0;
    }
    return true;
}

// FUNCTION: DRIVER 0x008CF2C0
GunTargetHandle GameVehicle::GetGunTargetId() const {
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        if (phys.ptr != 0) {
            return phys.ptr->GetGunTargetId();
        }
    }
    return GunTargetHandle();
}

// FUNCTION: DRIVER 0x008CF390
bool GameVehicle::IsGrounded() const {
    uint32_t wheelCount;
    if (m_simMode == 3) {
        wheelCount = m_dynamicActor->GetWheelsInContactCount();
    } else {
        wheelCount = m_vehicleSpec->m_wheelCount;
    }
    return wheelCount > 0;
}

// FUNCTION: DRIVER 0x008CF3D0
bool GameVehicle::IsTowing() const {
    if (m_towingLink != 0 && m_towingLink->m_tractor == this) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008CF3F0
bool GameVehicle::IsBeingTowed() const {
    if (m_towingLink != 0 && m_towingLink->m_trailer == this) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008CF410
bool GameVehicle::IsArtic() const {
    if (m_towingLink != 0 && m_towingLink->m_isCoupled != 0) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008CF4B0
bool GameVehicle::HasRecentAggressorGrace() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->IsCollisionBlameActive();
    }
    return false;
}

// FUNCTION: DRIVER 0x008CF4D0
float GameVehicle::GetRecentAggressorTimer() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->GetCollisionBlameTimer();
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008CF4F0
VehicleHandle GameVehicle::GetRecentAggressorVehicle() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->GetCollisionBlameAttacker();
    }
    return VehicleHandle(0);
}

// FUNCTION: DRIVER 0x008CF520
void GameVehicle::SetRecentAggressor(float duration, GameVehicle *aggressor) {
    if (m_dynamicActor != 0) {
        m_dynamicActor->SetCollisionBlameTimer(duration, aggressor);
    }
}

// FUNCTION: DRIVER 0x008CF910
RenderPoseBlock *GameVehicle::GetRenderPoseBlock() {
    return &m_renderPoseBlock;
}

// FUNCTION: DRIVER 0x008CFA10
bool GameVehicle::GetSplineStoppedFlag57() const {
    if (m_simMode != 3) {
        return false;
    }
    return m_dynamicActor->m_splineStoppedFlag;
}

// FUNCTION: DRIVER 0x008CFAD0
float GameVehicle::GetTopSpeedMps() const {
    return m_vehicleSpec->m_config.GetParamByOffset(0x2BE0).value * 0.44701925f;
}

// FUNCTION: DRIVER 0x008CFAF0
float GameVehicle::GetSpecParam_2EA4() const {
    return m_vehicleSpec->m_config.GetParamByOffset(0x2B94).value;
}

// FUNCTION: DRIVER 0x008CFB10
float GameVehicle::GetSoftness() const {
    return m_tuning.m_flags.GetBit(0) ? m_tuning.m_softnessOverride : 1.0f;
}

// FUNCTION: DRIVER 0x008CFEF0
float GameVehicle::GetMaxAllowedDamage() const {
    const uint8_t hasOverride = static_cast<uint8_t>(m_tuning.m_flags.GetBit2Shift());
    return hasOverride ? m_tuning.m_maxAllowedDamage : 1.0f;
}

// FUNCTION: DRIVER 0x008CFF50
void GameVehicle::SetSingleImpactDamageCap(float cap) {
    m_tuning.m_singleImpactDamageCap = cap;
}

// FUNCTION: DRIVER 0x008CFF70
float GameVehicle::GetSingleImpactDamageCap() const {
    return m_tuning.m_singleImpactDamageCap;
}

// FUNCTION: DRIVER 0x008CFFC0
float GameVehicle::GetCollisionDampingScale() const {
    return m_tuning.m_collisionDampingScale;
}

// FUNCTION: DRIVER 0x008D0010
float GameVehicle::GetPostCollisionSpinDamping() const {
    return m_tuning.m_postCollisionSpinDamping;
}

// FUNCTION: DRIVER 0x008D0040
void GameVehicle::SetDamageDealtMultiplier(float mult) {
    m_tuning.m_damageDealtMultiplier = mult;
}

// FUNCTION: DRIVER 0x008D0060
float GameVehicle::GetDamageDealtMultiplier() const {
    return m_tuning.m_damageDealtMultiplier;
}

// FUNCTION: DRIVER 0x008D0070
void GameVehicle::ResetDamageDealtMultiplier() {
    m_tuning.m_damageDealtMultiplier = 1.0f;
}

// FUNCTION: DRIVER 0x008D00C0
bool GameVehicle::IsVisualDeformationDisabled() const {
    return m_tuning.m_flags.GetBit(8);
}

// FUNCTION: DRIVER 0x008D0380
GameVehicleTuningOverrides *GameVehicle::GetTuningOverrides() {
    return &m_tuning;
}

// FUNCTION: DRIVER 0x008DB450
__declspec(noinline) uint32_t DynamicVehicleActor::GetWheelsInContactCount() const {
    if (m_physicsVehicle->m_vehicleDynamics != 0) {
        return m_physicsVehicle->m_vehicleDynamics->GetWheelsInContactCountThunk();
    }
    return m_physicsVehicle->m_vehicleSpec->m_wheelCount;
}

// FUNCTION: DRIVER 0x008CE530
uint32_t GameVehicle::GetWheelsInContactCount() const {
    if (m_simMode == 3) {
        return m_dynamicActor->GetWheelsInContactCount();
    }
    return m_vehicleSpec->m_wheelCount;
}

// FUNCTION: DRIVER 0x008AC700
VehicleWheel *VehicleDynamics::GetWheelThunk(uint32_t wheelIdx) {
    return GetWheel(wheelIdx);
}

// FUNCTION: DRIVER 0x008DB560
float DynamicVehicleActor::GetAverageDrivenTireHeat() const {
    float heat = 0.0f;
    float drivenCount = 0.0f;
    uint32_t wheelCount = m_physicsVehicle->m_vehicleDynamics->GetWheelCount();
    for (uint32_t i = 0; i != wheelCount; ++i) {
        VehicleWheel *wheel = m_physicsVehicle->m_vehicleDynamics->GetWheelThunk(i);
        if (wheel && wheel->m_isDriven) {
            heat += wheel->m_tireHeat;
            drivenCount += 1.0f;
        }
    }
    if (drivenCount > 0.0f) {
        return heat / drivenCount;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x008C4900
VehicleDeletionCallbackNode::VehicleDeletionCallbackNode() {
    callback_type = 0;
    lua_ref = 0;
    native_listener = 0;
    next = 0;
    prev = 0;
}

// FUNCTION: DRIVER 0x008C4920
void VehicleDeletionCallbackNode::InitLuaRef(int32_t ref) {
    lua_ref = ref;
    callback_type = 1;
    native_listener = 0;
    next = 0;
    prev = 0;
}

// FUNCTION: DRIVER 0x008C4940
void VehicleDeletionCallbackNode::InitNativeListener(void *listener) {
    native_listener = listener;
    callback_type = 2;
    lua_ref = 0;
    next = 0;
    prev = 0;
}

// FUNCTION: DRIVER 0x008E64B0
VehicleLightSlot::VehicleLightSlot() {
    flags = 0x200;
    current_intensity = 0;
    pattern_timer = 0;
    light_type = 0;
    pattern_index = 0;
    color_index = 0;
}

// FUNCTION: DRIVER 0x008E4AA0
void VehicleManualControlProxy::SetThrottle(float value) { input.throttle_minus_brake = value; }

// FUNCTION: DRIVER 0x008E4AB0
void VehicleManualControlProxy::SetSteering(float value) { input.steering = value; }

// FUNCTION: DRIVER 0x008E4AC0
void VehicleManualControlProxy::SetBrakeOrBurnout(float value) { input.dual_pedal_overlap = value; }

// FUNCTION: DRIVER 0x008E4AD0
void VehicleManualControlProxy::SetHandbrake(bool8_t value) { input.digital_action_4e = value; }

// FUNCTION: DRIVER 0x008E4AE0
void VehicleManualControlProxy::SetActionFlag10(bool8_t value) { input.handbrake_or_action_51 = value; }

// FUNCTION: DRIVER 0x008E4AF0
void VehicleManualControlProxy::SetActionFlag12(bool8_t value) { input.reserved_flags[0] = value; }

// FUNCTION: DRIVER 0x008E4B00
void VehicleManualControlProxy::CopyInput(const VehicleControlInput *value) { input = *value; }

// FUNCTION: DRIVER 0x008E4B40
VehicleControlInput *VehicleManualControlProxy::GetInputPtr() { return &input; }

// FUNCTION: DRIVER 0x008AC8A0
void VehicleDynamics::ClearTrailerMassRatio() {
    m_trailerMassRatio = 0.0f;
}

// FUNCTION: DRIVER 0x008CD470
int32_t GameVehicle::GetTrailerAttachLuaCallbackRef() const {
    return m_trailerAttachLuaRef;
}

// FUNCTION: DRIVER 0x008CD480
int32_t GameVehicle::GetTrailerDetachLuaCallbackRef() const {
    return m_trailerDetachLuaRef;
}

// FUNCTION: DRIVER 0x008CEC90
void GameVehicle::SetCarrierSplinePaused(bool8_t paused) {
    if (m_controlProxyMode2) {
        m_controlProxyMode2->SetFlag04(paused);
    }
}

// FUNCTION: DRIVER 0x008CE5B0
int32_t GameVehicle::IsUpsideDownOrRolledOver() const {
    uint32_t contacts = m_simMode == 3 ? m_dynamicActor->GetWheelsInContactCount() : m_vehicleSpec->m_wheelCount;
    return m_cachedWorldMatrix.row1.y < 0.5f - (contacts * 0.15f) / m_vehicleSpec->m_wheelCount;
}

// FUNCTION: DRIVER 0x008DB300
float DynamicVehicleActor::GetDamage() const {
    return m_physicsVehicle->GetNormalizedDamage();
}

// FUNCTION: DRIVER 0x008DB470
uint32_t DynamicVehicleActor::GetWheelsOnMovingBodyCount() const {
    VehicleDynamics *dynamics = m_physicsVehicle->m_vehicleDynamics;
    return dynamics ? dynamics->GetWheelsOnMovingBodyCount() : m_physicsVehicle->m_vehicleSpec->m_wheelCount;
}

// FUNCTION: DRIVER 0x008AD700
float VehicleDynamics::GetSteerAngleRadThunk() const {
    return GetSteerAngleRad();
}

// FUNCTION: DRIVER 0x008DB310
void DynamicVehicleActor::SetDamage(float damage) {
    m_physicsVehicle->SetDamage(damage);
}

// FUNCTION: DRIVER 0x008DB330
Vec4f DynamicVehicleActor::GetAngularVelocity() const {
    return m_physicsVehicle->GetDynamicsVec4_ABC50();
}

// FUNCTION: DRIVER 0x008DB350
Vec4f DynamicVehicleActor::GetRawLinearAcceleration() const {
    return m_physicsVehicle->m_vehicleDynamics->GetWorldAcceleration();
}

// FUNCTION: DRIVER 0x008DB370
Vec4f DynamicVehicleActor::GetLinearAcceleration() const {
    return m_physicsVehicle->m_vehicleDynamics->GetFilteredWorldAccel();
}

// FUNCTION: DRIVER 0x008E9780
VehicleAlertFxComponent::~VehicleAlertFxComponent() {
    m_ownerVehicle->SetLights(3, 1, false);
    m_ownerVehicle = 0;
}
