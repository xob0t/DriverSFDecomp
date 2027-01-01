#include <string.h>
#include "vehicle/GameVehicleExt.h"
#include "vehicle/VehiclePhysicsPartsCore.h"

// FUNCTION: DRIVER 0x008D03D0
void GameVehicle::SetBoostActive(bool active) {
    if (m_simMode == 3) {
        m_tuning.m_flags.SetBit(5, active);
    }
}

// FUNCTION: DRIVER 0x008D0440
void GameVehicle::SetDisableHandbrake(bool disable) {
    m_tuning.m_flags.SetBit(6, disable);
}

// FUNCTION: DRIVER 0x008D0470
void GameVehicle::SetLights(int32_t targetScope, uint32_t mask, bool enable) {
    switch (targetScope) {
    case 2:
        if (m_towingLink->m_isCoupled != 0) {
            m_towingLink->m_trailer->SetLightsSingle(mask, enable);
        }
        break;
    case 3:
        if (m_towingLink != 0 && m_towingLink->m_isCoupled != 0) {
            m_towingLink->m_trailer->SetLightsSingle(mask, enable);
        }
        // fallthrough
    default:
        m_cachedLightMask ^= (static_cast<uint32_t>(-static_cast<int32_t>(static_cast<uint8_t>(enable))) ^ m_cachedLightMask) & mask;
        if (m_lightsComponent != 0) {
            if (mask != 0x1FFF) {
                m_lightsComponent->SetLights(mask, enable);
            } else {
                m_lightsComponent->SetAllLights(enable);
            }
        }
        break;
    }
}

// FUNCTION: DRIVER 0x008D0CD0
void GameVehicle::ClearDynamicActorStuckTimer() {
    if (m_dynamicActor != 0) {
        m_dynamicActor->ClearStuckTimer();
    }
}

// FUNCTION: DRIVER 0x008D0CF0
bool GameVehicle::SetCutscenePhysicsLock() {
    if (m_towingLink != 0) {
        if (m_towingLink->m_tractor->SetCutscenePhysicsLockSingle()) {
            return m_towingLink->m_trailer->SetCutscenePhysicsLockSingle();
        }
        return false;
    }
    return SetCutscenePhysicsLockSingle();
}

// FUNCTION: DRIVER 0x008D0D20
bool GameVehicle::ClearCutscenePhysicsLock() {
    if (m_towingLink != 0) {
        m_towingLink->m_tractor->ClearCutscenePhysicsLockSingleInline();
        return m_towingLink->m_trailer->ClearCutscenePhysicsLockSingleInline();
    }
    return ClearCutscenePhysicsLockSingleInline();
}

// FUNCTION: DRIVER 0x008D0D80
float GameVehicle::GetWidth() const {
    return m_width;
}

// FUNCTION: DRIVER 0x008D0D90
float GameVehicle::GetHeight() const {
    return m_height;
}

// FUNCTION: DRIVER 0x008D0DA0
float GameVehicle::GetLength() const {
    return m_length;
}

// FUNCTION: DRIVER 0x008D0DB0
void GameVehicle::GetDimensions(Vec4fInit *out) const {
    *out = Vec4fInit(m_width, m_height, m_length, 1.0f);
}

// FUNCTION: DRIVER 0x008D0E30
float GameVehicle::GetCombinedLength() const {
    if (m_towingLink != 0) {
        return m_towingLink->m_combinedLength;
    }
    return m_length;
}

// FUNCTION: DRIVER 0x008D0E50
float GameVehicle::GetCoupledSpecMetric2C70() const {
    if (m_towingLink != 0) {
        return m_towingLink->m_coupledSpecMetric2C70;
    }
    return m_vehicleSpec->GetSpecMetric2C70().value;
}

// FUNCTION: DRIVER 0x008D0E80
void GameVehicle::ApplyPointImpulse(const Vec4f *impulse, const Vec4f *point) {
    if (m_towingLink != 0) {
        GameVehicle *tractor = m_towingLink->m_tractor;
        if (tractor->m_simMode == 3) {
            tractor->m_dynamicActor->ApplyPointImpulse(impulse, point);
        }
        GameVehicle *trailer = m_towingLink->m_trailer;
        if (trailer->m_simMode == 3) {
            trailer->m_dynamicActor->ApplyPointImpulse(impulse, point);
        }
    } else {
        if (m_simMode == 3) {
            m_dynamicActor->ApplyPointImpulse(impulse, point);
        }
    }
}

// FUNCTION: DRIVER 0x008D1140
void GameVehicle::ApplyLinearAndAngularImpulse(const Vec4f *linear, const Vec4f *angular) {
    if (m_towingLink != 0) {
        GameVehicle *tractor = m_towingLink->m_tractor;
        if (tractor->m_simMode == 3) {
            tractor->m_dynamicActor->ApplyLinearAndAngularImpulse(linear, angular);
        }
        GameVehicle *trailer = m_towingLink->m_trailer;
        if (trailer->m_simMode == 3) {
            trailer->m_dynamicActor->ApplyLinearAndAngularImpulse(linear, angular);
        }
    } else {
        if (m_simMode == 3) {
            m_dynamicActor->ApplyLinearAndAngularImpulse(linear, angular);
        }
    }
}

// FUNCTION: DRIVER 0x008D11C0
void GameVehicle::SetDamage(float damage) {
    float maxDmg = m_tuning.m_flags.GetBit2Shift() ? m_tuning.m_maxAllowedDamage : 1.0f;
    float clamped = (damage < maxDmg) ? damage : maxDmg;
    m_cachedDamage = clamped;
    if (m_simMode == 3) {
        m_dynamicActor->SetDamage(clamped);
    }
}

// FUNCTION: DRIVER 0x008D1220
void GameVehicle::SetPerformance(float mult) {
    m_tuning.m_performanceMultiplier = mult;
    ApplyPerformanceMultiplier();
}

// FUNCTION: DRIVER 0x008D1240
void GameVehicle::ResetPerformance() {
    m_tuning.m_performanceMultiplier = 1.0f;
    ApplyPerformanceMultiplier();
}

// TODO(match): DRIVER 0x008D1E30 (currently 158/158, 8B reg-swap in wip.cpp)

// FUNCTION: DRIVER 0x008D1ED0
float GameVehicle::GetTimeSinceSpawn() const {
    return GetSimClock()->GetTime() - m_spawnTime;
}

// FUNCTION: DRIVER 0x008D1F00
void GameVehicle::TriggerVisualOverlay564(uint32_t effectId) {
    if (m_pulseEffectComponent == 0) {
        m_pulseEffectComponent = GetService(&Engine::m_vehicleComponentMgr)->AllocPulseOverlayComponent().ptr;
        if (m_pulseEffectComponent != 0) {
            GetService(&Engine::m_gameVehicleManager)->AddPulseOverlayVehicle(VehicleHandle(this));
        }
    }
    if (m_pulseEffectComponent != 0) {
        m_pulseEffectComponent->Trigger(effectId);
    }
}

// FUNCTION: DRIVER 0x008D1F80
void GameVehicle::SetTrafficAvoidanceFlagC4A(bool flag) {
    EnsureEngine();
    TrafficAvoidanceTrackHandle track = GetService(&Engine::m_trafficAvoidanceMgr)->FindVehicleTrackData(VehicleHandle(this));
    if (track.ptr != 0) {
        track->m_isPriorityOrOnline = flag;
    }
}

// FUNCTION: DRIVER 0x008D1FE0
bool GameVehicle::ReleaseRoadTracker() {
    if (m_spatialRoadProxy != 0) {
        GetService(&Engine::m_gameVehicleManager)->UnregisterSpatialRoadProxy(VehicleHandle(this));
        LaneTrackDataService *ltds = GetLaneTrackDataService();
        ltds->FreeSpatialRoadProxy(&m_spatialRoadProxy);
        m_spatialRoadProxy = 0;
    }
    return true;
}

// FUNCTION: DRIVER 0x008D2040
void GameVehicle::RegisterTrafficAvoidance() {
    EnsureEngine();
    GetService(&Engine::m_trafficAvoidanceMgr)->RegisterVehicle(VehicleHandle(this));
}

// FUNCTION: DRIVER 0x008D2080
void GameVehicle::UnregisterTrafficAvoidance() {
    EnsureEngine();
    GetService(&Engine::m_trafficAvoidanceMgr)->UnregisterVehicle(VehicleHandle(this));
}

// FUNCTION: DRIVER 0x008D20C0
bool GameVehicle::IsRegisteredTrafficAvoidance() const {
    EnsureEngine();
    return GetService(&Engine::m_trafficAvoidanceMgr)->FindVehicleTrackData(VehicleHandle(const_cast<GameVehicle *>(this))).ptr != 0;
}

// FUNCTION: DRIVER 0x008D2680
void GameVehicle::SetSoftness(float softness) {
    m_tuning.m_flags.m_bits = static_cast<uint16_t>(m_tuning.m_flags.m_bits | 1u);
    m_tuning.m_softnessOverride = softness;
    IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
    if (obs != 0) {
        obs->OnSoftnessChanged(VehicleHandle(this), true, softness);
    }
}

// FUNCTION: DRIVER 0x008D26E0
void GameVehicle::ResetSoftness() {
    m_tuning.m_flags.m_bits = static_cast<uint16_t>(m_tuning.m_flags.m_bits & 0xFFFEu);
    m_tuning.m_softnessOverride = 1.0f;
    IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
    if (obs != 0) {
        obs->OnSoftnessChanged(VehicleHandle(this), false, 1.0f);
    }
}

// FUNCTION: DRIVER 0x008D2740
void GameVehicle::ForceOpenPanels(bool open, uint32_t param) {
    if (m_forceOpenPanels != open) {
        m_forceOpenPanels = open;
        IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnForceOpenPanelsChanged(VehicleHandle(this), open);
        }
        SetPhysicsPriority(3);
        if (m_simMode == 3) {
            PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
            if (phys.ptr != 0) {
                phys->SetAnimatedPanelState(open, param);
            }
        }
    }
}

// FUNCTION: DRIVER 0x008D27C0
void GameVehicle::SetBurntOut(bool burntOut) {
    if (m_isBurntOut != burntOut) {
        m_isBurntOut = burntOut;
        if (m_simMode == 3) {
            PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
            phys->m_lifecycleAndCrushFlags.m_isBurntOut = burntOut;
        }
        IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnBurntOutChanged(VehicleHandle(this), burntOut);
        }
    }
}

// FUNCTION: DRIVER 0x008D2830
void GameVehicle::SetDirtValue(float dirt) {
    m_dirtValue = dirt;
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        phys->SetDirtValue(m_dirtValue);
    }
    IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
    if (obs != 0) {
        obs->OnDirtValueChanged(VehicleHandle(this), dirt);
    }
}

// FUNCTION: DRIVER 0x008D28B0
void GameVehicle::UpgradeOccupants() {
    m_occupantsUpgraded = 1;
    if (m_dynamicActor != 0) {
        m_dynamicActor->UpgradeOccupants();
    }
    ServiceHandle<IVehicleEventObserver> obs(GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver);
    if (obs.ptr != 0) {
        obs->OnOccupantsUpgraded(VehicleHandle(this));
    }
}

// TODO(match): DRIVER 0x008D2900 (currently 184/184, 3B reg-swap or 182/184 missing 2B npad in wip.cpp)

// FUNCTION: DRIVER 0x008D2C00
void GameVehicle::ApplyVisualPanelStateFallback(uint32_t partId, int32_t state) {
    VehicleModelNode *nodes = m_vehicleSpec->m_data.m_modelSubHeader->rootNodes;
    for (VehicleLodRenderEntry *entry = m_vehicleSpec->m_data.m_activeLodRenderList->entries; entry->nodeIndex != 0xFFFFFFFF; ++entry) {
        VehicleModelNode *node = &nodes[entry->nodeIndex];
        if (node->subType == partId) {
            if (m_renderDamageComponent == 0) {
                m_renderDamageComponent = GetService(&Engine::m_vehicleComponentMgr)->AllocRenderDamageComponent().ptr;
            }
            if (m_renderDamageComponent != 0) {
                m_renderDamageComponent->Init(m_vehicleSpec, m_colourIndex);
                m_renderDamageComponent->SetPartState(node->panelPartIndex, state);
            }
            return;
        }
    }
}

// FUNCTION: DRIVER 0x008D2CC0
void GameVehicle::SetFlashColour(int32_t playerIndex, const Vec4f *color) {
    m_playerGlowColors[playerIndex] = *color;
    m_playerGlowEnabled[playerIndex] = 1;
    if (m_simMode == 3) {
        m_dynamicActor->GetPhysicsVehicle()->SetPlayerGlowColor(playerIndex, color);
    }
    IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
    if (obs != 0) {
        obs->OnFlashColourChanged(VehicleHandle(this), true, *color);
    }
}

// FUNCTION: DRIVER 0x008D2D70
void GameVehicle::ResetFlashColour(int32_t playerIndex) {
    if (m_playerGlowEnabled[playerIndex] != 0) {
        m_playerGlowEnabled[playerIndex] = 0;
        if (m_simMode == 3) {
            m_dynamicActor->GetPhysicsVehicle()->m_playerGlowEnabled[playerIndex] = 0;
        }
        IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            Vec4f zero = { 0.0f, 0.0f, 0.0f, 0.0f };
            obs->OnFlashColourChanged(VehicleHandle(this), false, zero);
        }
    }
}

// FUNCTION: DRIVER 0x008D2E30
void GameVehicle::StepKinematicControlAndTransform(TrajectoryHandle trajectory) {
    if (m_controlProxyMode2->GetTrajectory().ptr != 0) {
        m_initialTransformPending = 0;
    }
    m_controlProxyMode2->SetTrajectory(trajectory);
    m_cachedWorldMatrix = *RefreshWorldMatrix();
    float t = GetSimClock()->GetTime();
    m_lastMatrixTime = t;
    if (m_towingLink != 0) {
        m_towingLink->BuildTrailerPathFromCarrier(trajectory);
    }
}

// FUNCTION: DRIVER 0x008D2EC0
void GameVehicle::SyncLightsComponent(bool forceCreate) {
    if (m_cachedLightMask == 0 && !m_sirenActive && !forceCreate) {
        if (m_lightsComponent != 0 && !m_lightsComponent->HasActiveLights()) {
            Engine_GetSlot(0x1E5).As<GameVehicleManager>()->ReleaseLightsComponent(VehicleHandle(this));
        }
    } else if (m_lightsComponent == 0) {
        GetService(&Engine::m_gameVehicleManager)->AcquireLightsComponent(VehicleHandle(this), forceCreate);
    }
}

// FUNCTION: DRIVER 0x008D2F50
void GameVehicle::SetSiren(bool active) {
    uint32_t sirenType;
    if (m_vehicleSpec->m_data.GetModelId() == 0xBC && m_colourIndex == 1) {
        sirenType = 2;
    } else {
        sirenType = m_vehicleSpec->m_data.GetSirenType();
        if (sirenType == 0) {
            return;
        }
    }
    if (m_sirenActive != active) {
        IVehicleEventObserver *obs = GetService(&Engine::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnSirenChanged(VehicleHandle(this), active);
        }
        m_sirenActive = active;
    }
    uint32_t variant = g_EmergencyTypeToSirenVariant[sirenType];
    GetService(&Engine::m_vehicleSirenAudioService)->SetSirenActive(VehicleHandle(this), static_cast<uint8_t>(active), variant);
    if (m_lightsComponent != 0) {
        m_lightsComponent->m_sirenLightsActive = active;
    }
}

// FUNCTION: DRIVER 0x008D3020
bool GameVehicle::EnsureRenderDamageComponent() {
    if (m_renderDamageComponent == 0) {
        m_renderDamageComponent = GetService(&Engine::m_vehicleComponentMgr)->AllocRenderDamageComponent().ptr;
        if (m_renderDamageComponent != 0) {
            m_renderDamageComponent->Init(m_vehicleSpec, m_colourIndex);
        }
    }
    return m_renderDamageComponent != 0;
}

// TODO(match): DRIVER 0x008D3650 (currently 174/174, 3B reg-swap in wip.cpp)

// FUNCTION: DRIVER 0x008D3700 SIZE 0x39
void GameVehicle::RestoreAllSavedOccupants() {
    for (int32_t i = 0; i < 4; ++i) {
        if (m_occupantSlotFlags.GetBit(static_cast<uint8_t>(i + 4))) {
            RestoreSavedOccupantModel(i);
        }
    }
}

// FUNCTION: DRIVER 0x008D3740
void GameVehicle::SetAndShowOccupantModel(int32_t seatIndex, uint16_t modelId) {
    m_occupantSlots[seatIndex] = static_cast<int16_t>(modelId);
    m_occupantSlotFlags.SetBit(static_cast<uint32_t>(modelId) + 8, true);
    GetService(&Engine::m_characterOccupantModelMgr)->m_modelIdSet.Add(static_cast<int16_t>(modelId));
    if (m_dynamicActor != 0) {
        m_dynamicActor->SetOccupantVisible(seatIndex, true);
        m_dynamicActor->SpawnOccupantSeat(seatIndex, VehicleHandle(this), m_vehicleSpec);
    }
}

// FUNCTION: DRIVER 0x008D37D0
OccupantModelNameHandle GameVehicle::GetOriginalOccupantModelName(int32_t seatIndex) const {
    int16_t modelId;
    if (m_occupantSlotFlags.GetBit(static_cast<uint8_t>(seatIndex)) &&
        m_occupantSlotFlags.GetBit(static_cast<uint8_t>(seatIndex + 4))) {
        modelId = m_savedOccupantSlots[seatIndex];
    } else {
        modelId = m_occupantSlots[seatIndex];
    }
    return OccupantModelNameHandle(GetService(&Engine::m_characterOccupantModelMgr)->GetOccupantModelEntry(static_cast<uint16_t>(modelId)));
}

// FUNCTION: DRIVER 0x008D3840
void GameVehicle::RegisterDeletionListener(PointerArgHandle listener, int32_t priority) {
    (void)priority;
    if (GetService(&Engine::m_gameVehicleManager)->RegisterNativeDeletionListener(VehicleHandle(this), listener.m_ptr)) {
        m_hasDeletionListeners = 1;
    }
}

// FUNCTION: DRIVER 0x008D3880
void GameVehicle::UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority) {
    (void)priority;
    if (m_hasDeletionListeners != 0) {
        GetService(&Engine::m_gameVehicleManager)->UnregisterNativeDeletionListener(VehicleHandle(this), listener.ptr);
        if (!GetService(&Engine::m_gameVehicleManager)->HasDeletionListeners(VehicleHandle(this))) {
            m_hasDeletionListeners = 0;
        }
    }
}

// FUNCTION: DRIVER 0x0087E790
void DashGaugeStateArray::UnbindVehicle(int32_t viewportIdx, PhysicsVehicle *vehicle) {
    DashGaugeState *slot = &m_slots[viewportIdx];
    if (slot->m_attachedVehicle == vehicle) {
        slot->m_attachedVehicle = 0;
    }
}

// FUNCTION: DRIVER 0x0087E9C0
int32_t __cdecl VehiclePart_IsProtectedExplosionPart(int32_t partType, int32_t partId) {
    if (partType == 1 && partId >= 0x42 && partId <= 0x45) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0087E9E0
bool8_t __cdecl VehiclePart_IsSideDoorOrWindow(int32_t partId) {
    if (partId == 0x1F || partId == 0x20 || (partId >= 0x34 && partId <= 0x39)) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0087EA00
int32_t __cdecl VehiclePart_CanHingeOpen(int32_t partId, uint32_t partFlags) {
    (void)partId;
    if ((partFlags & 0x3F0000u) != 0 && (partFlags & 1u) != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0087EA20
bool8_t __cdecl VehiclePart_CanBreakLoose(int32_t partType, int32_t partId, uint32_t partFlags) {
    if (VehiclePart_IsSideDoorOrWindow(partId) || partId == 0x21 || partId == 0x22) {
        return 0;
    }
    return static_cast<bool8_t>(VehiclePart_CanHingeOpen(partType, partFlags));
}

// FUNCTION: DRIVER 0x0087EA60 SIZE 0xDC
int32_t __cdecl VehiclePart_MapWheelPartIdToIndex(int32_t partId) {
    switch (partId) {
    case 0x1B:
        return 2;
    case 0x1E:
        return 1;
    case 0x1D:
        return 3;
    case 0x2B:
        return 4;
    case 0x2A:
        return 5;
    case 0x8A:
        return 7;
    case 0x89:
        return 6;
    case 0x1C:
        return 0;
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x0087EBA0
Vec4f PhysicsVehicle::GetPrevAngularVelocity() const {
    return m_cachedVelocities[1];
}

// FUNCTION: DRIVER 0x0087EBD0
Vec4f PhysicsVehicle::GetCachedLinearVelocity() const {
    return m_cachedVelocities[0];
}

// FUNCTION: DRIVER 0x0087EDB0
bool8_t PhysicsVehicle::IsWreckedOrExploded() const {
    if (m_fakeVisualDamageOnly) {
        return 0;
    }
    if (m_isExploded || m_lifecycleAndCrushFlags.m_isWrecked) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0087EDE0
float PhysicsVehicle::GetNormalizedDamage() const {
    if (m_fakeVisualDamageOnly) {
        return 0.0f;
    }
    if (m_isExploded || m_lifecycleAndCrushFlags.m_isWrecked) {
        return 1.0f;
    }
    return m_normalizedDamage;
}

// ===========================================================================
// VehicleSpec::GetWheelGroundRestPosition (TU-10: 0x005B3B30, 1 function)
// ===========================================================================

// FUNCTION: DRIVER 0x005B3B30
AIVec4 VehicleSpec::GetWheelGroundRestPosition(int32_t wheelIdx, const VehicleSpecConfig *cfg) const {
    AIVec4 pos = ComputeCollisionBoxHalfExtents(wheelIdx, cfg);
    AIVec4 offset = m_data.m_wheelGroundOffsets[wheelIdx];
    AIVec4 drop;
    AIVec4 res;
    drop.u[0] = 0;
    res.x = pos.x - drop.x;
    drop.u[1] = offset.u[1];
    res.y = pos.y - drop.y;
    drop.u[2] = 0;
    res.z = pos.z - drop.z;
    drop.u[3] = 0;
    res.w = pos.w - drop.w;
    pos = res;
    return pos;
}

// FUNCTION: DRIVER 0x008F9EF0
__declspec(noinline) TrafficAvoidanceTrackHandle TrafficAvoidanceManager::FindVehicleTrackData(VehicleHandle veh) {
    TrafficAvoidanceVehicleMapLink *found = m_vehicleMap.Find(veh.ptr);
    if (&m_vehicleMap.m_sentinel != found)
        return TrafficAvoidanceTrackHandle(static_cast<TrafficAvoidanceVehicleMapNode *>(found)->m_entry.m_trackData);
    return TrafficAvoidanceTrackHandle();
}

// FUNCTION: DRIVER 0x008E6360
void VehicleRenderDamageComponent::Reset() {
    m_attachedPartMask = m_modelVariantMeta->m_data.m_regions[m_variantIndex].regionMask;
    m_ajarPartMask = 0;
    m_detachedPartMask = 0;
    m_deformSnapshot.Clear();
    m_zoneDamage[0] = 0.0f;
    m_zoneDamage[1] = 0.0f;
    m_zoneDamage[2] = 0.0f;
    m_zoneDamage[3] = 0.0f;
    m_overallDamage = 0.0f;
}

// FUNCTION: DRIVER 0x008E6120
void VehicleRenderDamageComponent::SerializeState(VehicleDamageStatePayload *out) const {
    out->attached = m_attachedPartMask;
    out->ajar = m_ajarPartMask;
    out->detached = m_detachedPartMask;
    memcpy(out->zones, m_zoneDamage, sizeof(out->zones));
    out->overall = m_overallDamage;
    memcpy(out->deform, m_deformSnapshot.m_data, sizeof(out->deform));
}

// FUNCTION: DRIVER 0x008E6180
void VehicleRenderDamageComponent::DeserializeState(const VehicleDamageStatePayload *in) {
    m_attachedPartMask = in->attached;
    m_ajarPartMask = in->ajar;
    m_detachedPartMask = in->detached;
    memcpy(m_zoneDamage, in->zones, sizeof(in->zones));
    m_overallDamage = in->overall;
    memcpy(m_deformSnapshot.m_data, in->deform, sizeof(in->deform));
}

// FUNCTION: DRIVER 0x008E6060
bool VehicleRenderDamageComponent::HasAnyVisualDamage() const {
    if (((m_ajarPartMask | m_detachedPartMask) & m_attachedPartMask) != 0) return true;
    if (m_deformSnapshot.IsValid()) return true;
    for (uint32_t i = 0; i < 4; ++i) {
        if (m_zoneDamage[i] > 0.05f) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008F9BF0
int32_t TrafficAvoidanceManager::CollectValidOnlineTrackData(int32_t frame, LaneTrackData **out, int32_t capacity) const {
    int32_t slot = frame % 2;
    int32_t count = 0;
    const TrafficAvoidanceOnlineMapLink *it = m_onlineMap.m_sentinel.m_next;
    const TrafficAvoidanceOnlineMapLink *end = &m_onlineMap.m_sentinel;
    for (; it != end && count < capacity; it = it->m_next) {
        LaneTrackData *track = static_cast<const TrafficAvoidanceOnlineMapNode *>(it)->m_entry.m_trackData[slot];
        if (track->m_isValid) out[count++] = track;
    }
    return count;
}

// FUNCTION: DRIVER 0x008F9C50
int32_t TrafficAvoidanceManager::CollectValidSinglePlayerTrackData(LaneTrackData **out, int32_t capacity) const {
    int32_t count = 0;
    const TrafficAvoidanceVehicleMapLink *it = m_vehicleMap.m_sentinel.m_next;
    const TrafficAvoidanceVehicleMapLink *end = &m_vehicleMap.m_sentinel;
    for (; it != end && count < capacity; it = it->m_next) {
        LaneTrackData *track = static_cast<const TrafficAvoidanceVehicleMapNode *>(it)->m_entry.m_trackData;
        if (track->m_isValid) out[count++] = track;
    }
    return count;
}

// FUNCTION: DRIVER 0x008E63B0
bool VehicleRenderDamageComponent::IsDirtyOrDamaged() const {
    if (m_attachedPartMask != m_modelVariantMeta->m_data.m_regions[m_variantIndex].regionMask)
        return true;
    return HasAnyVisualDamage();
}

// FUNCTION: DRIVER 0x008E63E0
void VehicleRenderDamageComponent::Init(VehicleSpec *spec, uint8_t variantIndex) {
    m_variantIndex = variantIndex;
    m_modelVariantMeta = spec;
    m_attachedPartMask = spec->m_data.m_regions[variantIndex].regionMask;
    m_ajarPartMask = 0;
    m_detachedPartMask = 0;
    m_deformSnapshot.Clear();
    m_zoneDamage[0] = 0.0f;
    m_zoneDamage[1] = 0.0f;
    m_zoneDamage[2] = 0.0f;
    m_zoneDamage[3] = 0.0f;
    m_overallDamage = 0.0f;
}

// FUNCTION: DRIVER 0x008CE360
VehicleDynamicsHandle GameVehicle::GetVehicleDynamicsConst() const {
    if (m_simMode != 3)
        return VehicleDynamicsHandle();
    return m_dynamicActor->GetVehicleDynamicsConst();
}

// FUNCTION: DRIVER 0x008CEA80
void GameVehicle::TriggerNitroBurst(float p1, float p2, float p3, float p4, float p5,
                              float p6, float p7, float p8, float p9) {
    if (m_simMode == 3)
        m_dynamicActor->ConfigureBoostParams(p1, p2, p3, p4, p5, p6, p7, p8, p9);
}

// FUNCTION: DRIVER 0x008E5E50 SIZE 0x7
uint8_t VehicleRenderDamageComponent::GetVariantIndex() const {
    return m_variantIndex;
}

// FUNCTION: DRIVER 0x008E60F0 SIZE 0x1E
void VehicleRenderDamageComponent::SetZoneDamage(const float *zones) {
    memcpy(m_zoneDamage, zones, sizeof(m_zoneDamage));
}

// FUNCTION: DRIVER 0x008E6110 SIZE 0xE
void VehicleRenderDamageComponent::SetOverallDamage(float damage) {
    m_overallDamage = damage;
}

// PC 1.04 0x00E3A728, including emergency type 4 from 0x0088CF90.
const uint32_t g_EmergencyTypeToSirenVariant[5] = { 0xFFFFFFFFu, 2, 0, 1, 3 };

// FUNCTION: DRIVER 0x0054DF90 SIZE 61
bool8_t VehicleSirenAudioService::ContainsVehicle(GameVehicle *vehicle) const {
    if (vehicle) {
        for (const VehicleSirenAudioEntry *it = m_active.Begin(); it != m_active.End(); ++it) {
            if (it->vehicle == vehicle) return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x008CE040
void GameVehicle::EndClosePanelsForSimDemotion() {
    PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
    phys.ptr->EndClosePanelsForChain();
}

// FUNCTION: DRIVER 0x008CE560
uint32_t GameVehicle::GetWheelsOnMovingBodyCount() const {
    if (m_simMode == 3) {
        return m_dynamicActor->GetWheelsOnMovingBodyCount();
    }
    return 0;
}

// FUNCTION: DRIVER 0x008CE590
bool GameVehicle::GetWheelSurfaceTypes(int32_t *outTypes, uint32_t maxWheels) const {
    if (m_simMode == 3) {
        return m_dynamicActor->GetWheelSurfaceTypes(outTypes, maxWheels);
    }
    return false;
}

// FUNCTION: DRIVER 0x008CE810
float GameVehicle::GetDamage() const {
    if (m_simMode == 3) {
        return m_dynamicActor->GetDamage();
    }
    return m_cachedDamage;
}

// FUNCTION: DRIVER 0x008CEA40
void GameVehicle::SetupInCarArms() {
    if (m_dynamicActor != 0) {
        m_dynamicActor->SetupPlayerInCarArms(VehicleHandle(this));
    }
}

// FUNCTION: DRIVER 0x008E6290
int32_t VehicleRenderDamageComponent::IsPartInVariantDefaultMask(uint32_t partIdx) const {
    uint64_t mask = m_modelVariantMeta->m_data.m_regions[m_variantIndex].regionMask;
    return (mask & (1ULL << partIdx)) != 0 ? 1 : 0;
}

// FUNCTION: DRIVER 0x008E62D0
int32_t VehicleRenderDamageComponent::IsDefaultPartMissing(uint32_t partIdx) const {
    uint64_t defaultMask = m_modelVariantMeta->m_data.m_regions[m_variantIndex].regionMask;
    uint64_t bit = 1ULL << partIdx;
    return ((defaultMask & bit & ~m_attachedPartMask) != 0) ? 1 : 0;
}
