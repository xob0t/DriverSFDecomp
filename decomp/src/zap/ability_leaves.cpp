#include "zap/AbilityLeaves.h"

// FUNCTION: DRIVER 0x007A8090
RamAbility *AbilityController::GetRamSettings(int32_t localId) {
    return &m_abilityControllers[localId].m_ramAbility;
}

// FUNCTION: DRIVER 0x007A8DC0
void AbilityPhysicsSnapshot::Reset() {
    m_worldMatrix.SetIdentity();
    m_impulseForce = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_impulseTorque = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_linearVelocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_angularVelocity = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    m_signedForwardSpeed = 0.0f;
    m_vehicleMass = 0.0f;
    m_vehicleInertiaDiag[0] = 0.0f;
    m_vehicleInertiaDiag[1] = 0.0f;
    m_vehicleInertiaDiag[2] = 0.0f;
    *const_cast<volatile float *>(&m_captureSimTime) = -1.0f;
    m_vehicle = 0;
    m_nitroExhaustActive = 0;
    m_isAirborne = 0;
    m_isUpsideDown = 0;
    m_tickCounter = 0;
}

// FUNCTION: DRIVER 0x007AABA0
void RamAbility::RestoreVehicleOverrides() {
    if (m_savedSoftness >= 0.0f) {
        if (m_savedSoftness != 1.0f) {
            m_embeddedSnapshot.m_vehicle->SetSoftness(m_savedSoftness);
        } else {
            m_embeddedSnapshot.m_vehicle->ResetSoftness();
        }
    }
    if (m_savedTargetDamageScale >= 0.0f) {
        if (m_savedTargetDamageScale != 1.0f) {
            m_embeddedSnapshot.m_vehicle->SetDamageDealtMultiplier(m_savedTargetDamageScale);
        } else {
            m_embeddedSnapshot.m_vehicle->ResetDamageDealtMultiplier();
        }
    }
    m_savedSoftness = -1.0f;
    m_savedTargetDamageScale = -1.0f;
}

// FUNCTION: DRIVER 0x007A8070
NitroAbility *AbilityController::GetNitroSettings(int32_t localId) {
    return &m_abilityControllers[localId].m_nitroAbility;
}

// FUNCTION: DRIVER 0x007A80B0
PlayerAbilityController *AbilityController::GetAbilityController(int32_t localId) {
    return &m_abilityControllers[localId];
}

// FUNCTION: DRIVER 0x007A8F00
AbilityPhysicsSnapshot::AbilityPhysicsSnapshot() {
    Reset();
}

// FUNCTION: DRIVER 0x007A94C0
bool8_t PlayerAbilityController::IsAttached() {
    return m_isAttached;
}

// FUNCTION: DRIVER 0x007AA840
float RamAbility::GetEffectParamA() {
    return m_effectParamA;
}

// FUNCTION: DRIVER 0x007AA850
float RamAbility::GetEffectParamB() {
    return m_effectParamB;
}

// FUNCTION: DRIVER 0x007AA860
int32_t RamAbility::GetState() {
    return m_ramState;
}
