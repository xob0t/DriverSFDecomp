#include "vehicle/VehicleManagerBatch3.h"


// 1. 0x008C4860 (45B)
// FUNCTION: DRIVER 0x008C4860
void VehicleDeletionCallbackNode::ReleaseLuaRef() {
    if (callback_type == 1 && lua_ref != -1) {
        luaL_unref(g_lua_State, LUA_REGISTRYINDEX, lua_ref);
        lua_ref = -1;
    }
}

// 2. 0x008C4FA0 (56B)
// FUNCTION: DRIVER 0x008C4FA0
void GameVehicleManager::AddDefaultVehicleSimAnchor(PodVehicleHandle vehicle, int32_t priorityTier) {
    m_simArbiter.AddVehicleTargetAnchor(vehicle, priorityTier, 20.0f, 0.0f, 1.0f, 0.0f, 2, 0);
}

// 3. 0x008C5970 (44B)
// FUNCTION: DRIVER 0x008C5970
void GameVehicleManager::DispatchDynamicVehicleAsyncUpdate() {
    for (ActiveVehicleListNode *it = m_activeDynamicHead; it != 0; it = it->m_next) {
        it->m_vehicle->StepDynamicControl();
    }
    async_task_groups[1]->Dispatch();
}

// 4. 0x008C59A0 (41B)
// FUNCTION: DRIVER 0x008C59A0
void GameVehicleManager::FinishDynamicVehicleAsyncUpdate() {
    async_task_groups[1]->Wait();
    for (ActiveVehicleListNode *it = m_activeDynamicHead; it != 0; it = it->m_next) {
        it->m_vehicle->CommitAsyncCarrierStep();
    }
}

// 5. 0x008C94A0 (61B)
// FUNCTION: DRIVER 0x008C94A0
void GameVehicleManager::StepAmbientAlertEffects() {
    if (stagger_tick_counters[5] == 0) {
        AmbientAlertEffectAdapter adapter(&m_ambientAlertEffectMap);
        RefreshAmbientTrafficEffectSet(&adapter);
        stagger_tick_counters[5] = 120;
    }
    --stagger_tick_counters[5];
}

// 6. 0x008C94E0 (61B)
// FUNCTION: DRIVER 0x008C94E0
void GameVehicleManager::StepAmbientPoolEffects() {
    if (stagger_tick_counters[5] == 0) {
        AmbientPoolEffectAdapter adapter(&m_ambientPoolVehicles);
        RefreshAmbientTrafficEffectSet(&adapter);
        stagger_tick_counters[5] = 120;
    }
    --stagger_tick_counters[5];
}

// 8. 0x008CDEB0 (46B)
// FUNCTION: DRIVER 0x008CDEB0
bool GameVehicle::StepCarrierBlendTimer() {
    m_carrierActor->Tick(m_controlProxyMode2);
    if (m_carrierActor->m_blendTimer <= 0.0f) {
        return false;
    }
    return true;
}

// 9. 0x008CDEE0 (52B)
// FUNCTION: DRIVER 0x008CDEE0
void GameVehicle::SetControllingLocalPlayer(int32_t localPlayerId) {
    if (m_dynamicActor != 0) {
        PhysicsVehicle *phys = m_dynamicActor->GetPhysicsVehicle().ptr;
        phys->m_controllingLocalPlayerId = localPlayerId;
        phys->m_isPlayerControlled = (localPlayerId >= 0);
        phys->UpdateDeadCarAutoBrakeFlag();
    }
}

// 10. 0x008CDF20 (45B)
// FUNCTION: DRIVER 0x008CDF20
void GameVehicle::SetSecondaryControlFlag(int32_t controllerId) {
    if (m_dynamicActor != 0) {
        PhysicsVehicle *phys = m_dynamicActor->GetPhysicsVehicle().ptr;
        phys->m_hasSecondaryController = (controllerId >= 0);
        phys->UpdateDeadCarAutoBrakeFlag();
    }
}

// 11. 0x008CDFB0 (48B)
// FUNCTION: DRIVER 0x008CDFB0
bool GameVehicle::HasAnyWheelInContact() const {
    if (m_dynamicActor != 0) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        return phys.ptr->m_vehicleDynamics->GetWheelsInContactCountThunk() > 0;
    }
    return true;
}

// 12. 0x008CE130 (42B)
// FUNCTION: DRIVER 0x008CE130
uint32_t GameVehicle::GetActiveRenderLodMask() const {
    if (m_simMode == 3) {
        return m_dynamicActor->GetPhysicsVehicleConst().ptr->m_activeRenderLodMask;
    }
    return 4;
}

// 13. 0x008CE390 (45B)
// FUNCTION: DRIVER 0x008CE390
MutableVehicleDynamicsHandle GameVehicle::GetVehicleDynamics() {
    if (m_simMode != 3) {
        return MutableVehicleDynamicsHandle(0);
    }
    return m_dynamicActor->GetVehicleDynamics();
}

// 14. 0x008CEB40 (51B)
// FUNCTION: DRIVER 0x008CEB40
void GameVehicle::DetachWheelByIndex(int32_t wheelIndex, int32_t silentOnly) {
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        if (phys.ptr != 0) {
            phys.ptr->DetachWheelByIndex(wheelIndex, silentOnly);
        }
    }
}

// 15. 0x008CEE80 (49B)
// FUNCTION: DRIVER 0x008CEE80
bool GameVehicle::FillAudioRecord(void *outRecord) const {
    if (m_simMode == 3) {
        m_dynamicActor->GetPhysicsVehicleConst().ptr->FillAudioRecord(outRecord);
        return true;
    }
    return false;
}

// 16. 0x008DB150 (41B)
// FUNCTION: DRIVER 0x008DB150
void DynamicVehicleActorListener::Detach() {
    m_ownerActor->m_physicsVehicle->SetRigidBodyMotionType(3);
    m_ownerActor->m_physicsVehicle->SetRigidBodyUserData(m_savedUserData);
    m_ownerActor = 0;
    m_savedUserData = 0;
}

// 17. 0x008DBBA0 (47B)
// FUNCTION: DRIVER 0x008DBBA0
bool DynamicVehicleActor::RestoreNormalPhysics() {
    PhysicsVehicle *phys = m_physicsVehicle;
    if (phys != 0) {
        int32_t motionMode = m_ownerGameVehicle->IsMotionKeyframedFlag() ? 2 : 0;
        phys->SetMotionMode(motionMode);
        phys->SetCollisionFilterTier(6);
    }
    return true;
}

// 18. 0x008DC270 (58B)
// FUNCTION: DRIVER 0x008DC270
void DynamicVehicleActor::SetAngularVelocity(Vec4f angVel) {
    VehicleDynamicsSnapshot state;
    state.SetAngularVelocity(&angVel);
    m_physicsVehicle->ApplyTransformState(&state);
}

// 19. 0x008E4960 (47B)
// FUNCTION: DRIVER 0x008E4960
ManualControlProxyHandle VehicleControlProxyPoolMgr::CreateManualProxy() {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x100);
    ManualControlProxyHandle out(static_cast<VehicleManualControlProxy *>(h.m_ptr));
    ClassFactory_GetClassInfo(0x100);
    return out;
}

// 20. 0x008E4990 (47B)
// FUNCTION: DRIVER 0x008E4990
CarrierControlProxyHandle VehicleControlProxyPoolMgr::CreateCarrierProxy() {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x101);
    CarrierControlProxyHandle out(static_cast<VehicleCarrierControlProxy *>(h.m_ptr));
    ClassFactory_GetClassInfo(0x101);
    return out;
}

// 21. 0x008E6030 (48B)
// FUNCTION: DRIVER 0x008E6030
void VehicleRenderDamageComponent::SetPartPresent(uint32_t partIndex, bool isPresent) {
    uint64_t bit = 1ULL << partIndex;
    if (isPresent) {
        m_attachedPartMask |= bit;
    } else {
        m_attachedPartMask &= ~bit;
    }
}

// 22. 0x008E7BC0 (49B)
// FUNCTION: DRIVER 0x008E7BC0
void VehicleLightsComponent::SetAllLights(bool enable) {
    for (int32_t bit = 1; bit < 0x1FFF; bit <<= 1) {
        if ((bit & 0x1FFF) != 0) {
            SetLights(static_cast<uint32_t>(bit), enable);
        }
    }
}

// FUNCTION: DRIVER 0x008C4FE0
void GameVehicleManager::AddCustomVehicleSimAnchor(
    PodVehicleHandle vehicle,
    int32_t priorityTier,
    float innerRadius,
    float outerRadius,
    float priorityWeight,
    float secondaryPriority,
    int32_t roleMode,
    bool8_t isEnabled) {
    m_simArbiter.AddVehicleTargetAnchor(
        vehicle,
        priorityTier,
        innerRadius,
        outerRadius,
        priorityWeight,
        secondaryPriority,
        roleMode,
        isEnabled);
}
