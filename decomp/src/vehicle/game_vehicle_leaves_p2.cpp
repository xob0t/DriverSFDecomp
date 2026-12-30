#include "vehicle/GameVehicleLeavesP2.h"
#include <string.h>

// ===========================================================================
// TrackedNearbyVehicleSet (1 function)
// ===========================================================================

// FUNCTION: DRIVER 0x008CCDC0
void TrackedNearbyVehicleSet::UnregisterDeletionListeners() {
    dsf::PoolListLink<GameVehicle *> *end = &m_vehicles.m_sentinel;
    for (dsf::PoolListLink<GameVehicle *> *it = m_vehicles.m_sentinel.next; it != end; it = it->next) {
        static_cast<dsf::PoolListNode<GameVehicle *> *>(it)->value->UnregisterDeletionListener(
            DeletionListenerPtr(this), 0);
    }
}

// ===========================================================================
// OccupantModelIdSet (1 function)
// ===========================================================================

// FUNCTION: DRIVER 0x008CD1B0
void OccupantModelIdSet::Remove(int16_t modelId) {
    uint16_t n = m_numEntries;
    int32_t i = 0;
    if (static_cast<uint16_t>(i) < n) {
        do {
            if (m_modelIds[i] == modelId) {
                m_numEntries = static_cast<uint16_t>(n - 1);
                m_modelIds[i] = m_modelIds[m_numEntries];
                // Copy the 16-bit sentinel without sign-extending the immediate.
                const uint16_t empty = 0xFFFF;
                memcpy(&m_modelIds[m_numEntries], &empty, sizeof(empty));
                return;
            }
            ++i;
        } while (i < static_cast<int32_t>(m_numEntries));
    }
}

// ===========================================================================
// GameVehicle & VehicleSpec leaves (21 functions)
// ===========================================================================

// FUNCTION: DRIVER 0x008CD2B0
Vec4f GameVehicle::GetPlayerGlowColor(int32_t playerIndex) const {
    return m_playerGlowColors[playerIndex];
}

// FUNCTION: DRIVER 0x008CD340
bool GameVehicle::IsOccupantSeatOverrideActive(uint8_t seatIndex) const {
    return (m_occupantSlotFlags.m_bits & (1u << seatIndex)) != 0;
}

// FUNCTION: DRIVER 0x008CD360
bool GameVehicle::HasSavedOccupantBackup(uint8_t seatIndex) const {
    return (m_occupantSlotFlags.m_bits & (1u << static_cast<uint8_t>(seatIndex + 4))) != 0;
}

// FUNCTION: DRIVER 0x008CD4C0
PtrHandleArg<void> GameVehicle::GetZapFlashSlot(int32_t playerIndex) const {
    return PtrHandleArg<void>(m_zapFlashSlots[playerIndex]);
}

// FUNCTION: DRIVER 0x008CD4F0
void GameVehicle::SetZapFlashSlot(int32_t playerIndex, void *slotPtr) {
    m_zapFlashSlots[playerIndex] = slotPtr;
}

// FUNCTION: DRIVER 0x008CD5E0
void GameVehicle::SetNonPlayerDamageCap(float cap) {
    m_nonPlayerDamageCap = cap;
}

// FUNCTION: DRIVER 0x008CDF50
void GameVehicle::SetDynamicActorControllerLink(AIVehicleController *aiController) {
    if (m_dynamicActor != 0) {
        m_dynamicActor->m_controllerLink = aiController;
    }
}

// FUNCTION: DRIVER 0x008CE0F0
void GameVehicle::SetVisualLodHint(uint32_t lodHint) {
    m_visualLodHint = lodHint;
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        if (phys.ptr != 0) {
            phys.ptr->m_dynamicFlags = m_visualLodHint;
        }
    }
}

// FUNCTION: DRIVER 0x008CE1A0
float GameVehicle::GetSplineCollisionScale04() const {
    if (m_simMode != 3) {
        return 0.0f;
    }
    return m_dynamicActor->m_splineCollisionScale;
}

#include <string.h>

// FUNCTION: DRIVER 0x008CE240
Vec4f *GameVehicle::GetSplineAccumulatedImpulse(Vec4f *out) const {
    if (m_simMode != 3) {
        *out = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
        return out;
    }
    const DynamicVehicleActor *actor = m_dynamicActor;
    uint32_t x, y;
    uint64_t zw;
    memcpy(&x, &actor->m_splineAccumulatedImpulse.x, 4);
    memcpy(&out->x, &x, 4);
    memcpy(&y, &actor->m_splineAccumulatedImpulse.y, 4);
    memcpy(&out->y, &y, 4);
    memcpy(&zw, &actor->m_splineAccumulatedImpulse.z, 8);
    memcpy(&out->z, &zw, 8);
    return out;
}

// FUNCTION: DRIVER 0x008CE330
PhysicsVehicleHandle GameVehicle::GetPhysicsVehicle() {
    if (m_simMode != 3) {
        return PhysicsVehicleHandle(0);
    }
    return m_dynamicActor->GetPhysicsVehicle();
}

// FUNCTION: DRIVER 0x008CE4E0
uint8_t __cdecl VehicleSpec_SelectRandomColourIndex(VehicleSpecPtrArg spec) {
    uint8_t idx = 0;
    uint8_t count = spec.ptr->GetRandomColourCount();
    if (count <= 0) {
        idx = static_cast<uint8_t>(FastRand_NextFloat01() * count);
    }
    return idx;
}

// FUNCTION: DRIVER 0x008CE980
void GameVehicle::SetSteeringWheelAngle(float angleRad) {
    if (m_simMode == 3) {
        PhysicsVehicle *phys = m_dynamicActor->GetPhysicsVehicle().ptr;
        phys->m_prevSteeringWheelAngle = phys->m_currSteeringWheelAngle;
        phys->m_currSteeringWheelAngle = angleRad;
    }
}

// FUNCTION: DRIVER 0x008CE9F0
float GameVehicle::GetSpecDimensionByAxis(int32_t axis) const {
    return m_vehicleSpec->m_dimensions[axis];
}

// FUNCTION: DRIVER 0x008CEC70
TrajectoryHandle GameVehicle::GetCarrierSpline() const {
    return m_controlProxyMode2->GetTrajectory();
}

// FUNCTION: DRIVER 0x008CED90
float GameVehicle::ComputeLightsPoolPriority(float recentCutoffTime, bool8_t assumeLit) const {
    if (m_hideReasonMask != 0) {
        return 0.0f;
    }
    float priority = 0.0f;
    if ((m_cachedLightMask & 0x40) != 0) {
        priority = 1.0f;
    }
    if (m_simMode == 3 || (m_hasValidTowedRenderMat != 0 && !(recentCutoffTime > m_lastRenderMatrixTime))) {
        bool lit;
        if (m_lightsComponent != 0) {
            lit = m_lightsComponent->HasActiveLights();
        } else {
            lit = (m_cachedLightMask != 0 || m_sirenActive || assumeLit != 0);
        }
        if (lit) {
            priority += m_lastRenderLodDistance;
        }
    }
    return priority;
}

// FUNCTION: DRIVER 0x008CEE30
int32_t GameVehicle::GetSirenType() const {
    if (m_vehicleSpec->GetModelId() == 0xBC && m_colourIndex == 1) {
        return 2;
    }
    return static_cast<int32_t>(m_vehicleSpec->GetSirenType());
}

// FUNCTION: DRIVER 0x008CF300
Vec4f GameVehicle::GetGunTargetPosition() const {
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        if (phys.ptr != 0) {
            return *phys.ptr->GetGunTargetPosition();
        }
    }
    return Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: DRIVER 0x008CF9A0
Vec4f GameVehicle::GetSplineErrorVec10() const {
    if (m_simMode != 3) {
        return Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    }
    return m_dynamicActor->m_splineErrorVec;
}

static __forceinline float ClampFloatRange(float v, float lo, float hi) {
    if (v > hi) {
        v = hi;
    } else if (v < lo) {
        return lo;
    }
    return v;
}

// FUNCTION: DRIVER 0x008CFBE0
float GameVehicle::GetEffectivePerformanceMultiplier(const AIVehicleController *fallbackController) const {
    float mult = m_tuning.m_performanceMultiplier;
    const AIVehicleController *ctrl = fallbackController;
    if (m_simMode == 3) {
        const AIVehicleController *actorCtrl = m_dynamicActor->m_controllerLink;
        if (actorCtrl != 0) {
            ctrl = actorCtrl;
        }
    }
    if (ctrl != 0) {
        mult = ClampFloatRange(mult + ctrl->m_performanceBonus, 0.5f, 2.0f);
    }
    return mult;
}

static __forceinline Vec4 Vec4ScaleLeft(float s, const Vec4 &v) {
    return Vec4(s * v.x, s * v.y, s * v.z, s * v.w);
}

static __forceinline Vec4 Vec4Add(const Vec4 &a, const Vec4 &b) {
    return Vec4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

// FUNCTION: DRIVER 0x008D06B0
void GameVehicle::BuildRenderBoundingBoxMatrix(OBB *outBox) const {
    float len = m_length;
    Vec4 axisX = Vec4ScaleLeft(len, Vec4(1.0f, 0.0f, 0.0f, 0.0f));
    Vec4 axisY = Vec4ScaleLeft(len, Vec4(0.0f, 1.0f, 0.0f, 0.0f));
    Vec4 axisZ = Vec4ScaleLeft(len, Vec4(0.0f, 0.0f, 1.0f, 0.0f));
    Vec4 center = m_renderWorldMatrix.row3;
    outBox->SetOriginAndAxes(
        center - Vec4Add(Vec4Add(axisY, axisX), axisZ) * 0.5f,
        axisX,
        axisY,
        axisZ);
}

// FUNCTION: DRIVER 0x008CE160
bool8_t GameVehicle::IsSplineFollowerDeviated() const {
    if (m_simMode != 3) return false;
    return m_dynamicActor->IsOffSplineTrack();
}

// FUNCTION: DRIVER 0x008CE300
ObjPtrHandle<const PhysicsVehicle> GameVehicle::GetPhysicsVehicleConst() const {
    if (m_simMode != 3) return ObjPtrHandle<const PhysicsVehicle>();
    return m_dynamicActor->GetPhysicsVehicleConst();
}

// FUNCTION: DRIVER 0x008CD5C0
void GameVehicle::SetDamageGraceGuard(bool8_t enabled) {
    m_damageGraceGuard = enabled;
}

// FUNCTION: DRIVER 0x008CD5D0
bool8_t GameVehicle::GetDamageGraceGuard() const {
    return m_damageGraceGuard;
}

// FUNCTION: DRIVER 0x008CD600
float GameVehicle::GetNonPlayerDamageCap() const {
    return m_nonPlayerDamageCap;
}

// FUNCTION: DRIVER 0x008CE180
float GameVehicle::GetSplineDeviationTime() const {
    if (m_simMode != 3) return 0.0f;
    return m_dynamicActor->GetLastTrackDisturbanceTime();
}

// FUNCTION: DRIVER 0x008CE2C0
bool8_t GameVehicle::HasSplineCollisionEvent() const {
    if (m_simMode != 3) return 0;
    return m_dynamicActor->HasSplineCollisionImpulse();
}

// FUNCTION: DRIVER 0x008CE2E0
void GameVehicle::ClearSplineCollisionEvent() {
    if (m_simMode == 3) m_dynamicActor->ClearSplineCollisionImpulse();
}

// FUNCTION: DRIVER 0x008CE9C0
uint8_t GameVehicle::GetWheelAudioDamageFlag(int32_t wheelIndex) const {
    if (m_simMode == 3) return m_dynamicActor->GetWheelAudioDamageFlag(wheelIndex);
    return 0;
}

// FUNCTION: DRIVER 0x008CEB90
void GameVehicle::SetThrottle(float value) {
    m_controlProxyPlayer->SetThrottle(value);
}

// FUNCTION: DRIVER 0x008CEBB0
void GameVehicle::SetSteering(float value) {
    m_controlProxyPlayer->SetSteering(value);
}

// FUNCTION: DRIVER 0x008CEBD0
void GameVehicle::SetBrakeOrBurnout(float value) {
    m_controlProxyPlayer->SetBrakeOrBurnout(value);
}

// FUNCTION: DRIVER 0x008CEC00
void GameVehicle::SetHornOrSirenInput(bool8_t pressed) {
    m_controlProxyPlayer->SetActionFlag10(pressed);
}

// FUNCTION: DRIVER 0x008CEC10
void GameVehicle::SetBoostInput(bool8_t boost) {
    m_controlProxyPlayer->SetActionFlag12(boost);
}

// FUNCTION: DRIVER 0x008CEC20
void GameVehicle::ApplyControlInput(const VehicleControlInput *input) {
    if (m_controlMode == 1) m_controlProxyPlayer->CopyInput(input);
}

// FUNCTION: DRIVER 0x008CEC40
const VehicleControlInput *GameVehicle::GetControlInput() const {
    return m_controlProxyPlayer->GetInputPtr();
}

// FUNCTION: DRIVER 0x0040F840
DynamicVehicleActor **GameVehicle::CopyDynamicActorPtr(DynamicVehicleActor **outActor) const {
    *outActor = m_dynamicActor;
    return outActor;
}

// FUNCTION: DRIVER 0x008CEBF0
void GameVehicle::SetHandbrake(bool8_t engaged) {
    m_controlProxyPlayer->SetHandbrake(engaged);
}
