#include "ui/ZapVehiclePreviewInfo.h"
#include "vehicle/GameVehicleKinematics.h"

// FUNCTION: DRIVER 0x008D3930
void GameVehicle::UnregisterDeletionListenerAlt(uint32_t luaRef) {
    if (m_hasDeletionListeners != 0) {
        GetService(&VehicleEngineDirectory::m_gameVehicleManager)->UnregisterLuaDeletionListener(VehicleHandle(this), luaRef);
        if (!GetService(&VehicleEngineDirectory::m_gameVehicleManager)->HasDeletionListeners(VehicleHandle(this))) {
            m_hasDeletionListeners = 0;
        }
    }
}

// FUNCTION: DRIVER 0x008D39A0
void GameVehicle::ClearAllDeletionListeners() {
    if (m_hasDeletionListeners != 0) {
        GetService(&VehicleEngineDirectory::m_gameVehicleManager)->DispatchDeletionListeners(VehicleHandle(this));
        m_hasDeletionListeners = 0;
    }
}

// FUNCTION: DRIVER 0x008D39E0
void GameVehicle::ClearTrail(uint32_t trailType) {
    if (m_towingLink != 0 && m_towingLink->m_trailer != this && m_towingLink->m_isCoupled != 0) {
        m_towingLink->m_trailer->ClearTrail(trailType);
    }
    if (m_trailComponent != 0) {
        m_trailComponent->RemoveTrailType(VehicleHandle(this), trailType);
        if (!m_trailComponent->HasActiveTrails()) {
            if (m_simMode == 3) {
                m_dynamicActor->GetPhysicsVehicle()->SetTrailComponent(TrailComponentHandle(0));
            }
            GetService(&VehicleEngineDirectory::m_gameVehicleManager)->UnregisterTrailVehicle(VehicleHandle(this));
            VehicleComponentMgr *mgr = GetVehicleComponentMgr();
            mgr->FreeTrailComponent(&m_trailComponent);
            m_trailComponent = 0;
        }
    }
}

// FUNCTION: DRIVER 0x008D3AB0
void GameVehicle::ClearAllTrails() {
    if (m_towingLink != 0 && m_towingLink->m_trailer.ptr != this && m_towingLink->m_isCoupled != 0) {
        m_towingLink->m_trailer.ptr->ClearAllTrails();
    }
    if (m_trailComponent != 0) {
        m_trailComponent->RemoveAllTrails(VehicleHandle(this));
        if (m_simMode == 3) {
            m_dynamicActor->GetPhysicsVehicle()->SetTrailComponent(TrailComponentHandle(0));
        }
        GetService(&VehicleEngineDirectory::m_gameVehicleManager)->UnregisterTrailVehicle(VehicleHandle(this));
        VehicleComponentMgr *mgr = GetVehicleComponentMgr();
        mgr->FreeTrailComponent(&m_trailComponent);
        m_trailComponent = 0;
    }
}

// FUNCTION: DRIVER 0x008D3BA0
void GameVehicle::EnsureTrailComponent() {
    if (m_trailComponent == 0) {
        m_trailComponent = GetService(&VehicleEngineDirectory::m_vehicleComponentMgr)->AllocTrailComponent().ptr;
        if (m_trailComponent != 0) {
            m_trailComponent->OnAttach(VehicleHandle(this));
            if (m_simMode == 3) {
                m_dynamicActor->GetPhysicsVehicle()->SetTrailComponent(m_trailComponent);
            }
            GetService(&VehicleEngineDirectory::m_gameVehicleManager)->RegisterTrailVehicle(VehicleHandle(this), m_trailComponent);
        }
    }
}

// FUNCTION: DRIVER 0x008D3C50
void GameVehicle::SetRenderVisibilityFlags(uint8_t mask) {
    if (m_hideReasonMask != mask) {
        m_hideReasonMask = mask;
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), mask);
        }
    }
}

// FUNCTION: DRIVER 0x008D4160
void GameVehicle::SetVehicleIsGhost(bool isGhost) {
    if (isGhost != m_isGhost) {
        m_isGhost = isGhost;
        if (m_dynamicActor != 0) {
            PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
            if (m_isGhost) {
                phys->SetCollisionFilterTier(7);
            } else {
                phys->SetCollisionFilterTier(m_physicsPriority);
            }
        }
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnIsGhostChanged(VehicleHandle(this), isGhost);
        }
    }
}

// FUNCTION: DRIVER 0x008D41E0
void GameVehicle::SetGunTarget(GunTargetHandle targetId, const Vec4f *targetPos) {
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        if (phys.ptr != 0) {
            if (targetId == phys->GetGunTargetId()) {
                const Vec4f *curPos = phys->GetGunTargetPosition();
                if (reinterpret_cast<const Vec4fCtor *>(targetPos)->ApproxEquals(curPos)) {
                    return;
                }
            }
            phys->SetGunTarget(targetId, targetPos);
            IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
            if (obs != 0) {
                obs->OnGunTargetChanged(VehicleHandle(this), targetId, targetPos);
            }
        }
    }
}

// FUNCTION: DRIVER 0x008D4680
const Vec4f *GameVehicle::GetVelocityWithMaxAge(float maxAge) {
    float age = GetSimClock()->GetTime() - m_lastVelocityTime;
    if (age >= -FLT_EPSILON && age <= maxAge) {
        return &m_cachedVelocity;
    }
    return GetVelocity();
}

// FUNCTION: DRIVER 0x008D46E0
Vec4 GameVehicle::GetVelocityAtTime(float time) {
    if (m_controlMode == 2) {
        return m_controlProxyMode2->GetTrajectory()->SampleVelocityAtTime(time);
    }
    return *GetVelocity();
}

// FUNCTION: DRIVER 0x008D4960
void GameVehicle::SetAngularVelocity(const Vec4f *angVel) {
    if (m_simMode == 3) {
        m_dynamicActor->SetAngularVelocity(*angVel);
        m_cachedAngularVelocity = *angVel;
        m_lastAngularVelocityTime = GetSimClock()->GetTime();
    }
}

// FUNCTION: DRIVER 0x008D49F0
void GameVehicle::SetVelocitySingle(Vec4f vel) {
    if (m_simMode == 3) {
        m_dynamicActor->SetLinearVelocity(vel);
    }
    m_cachedVelocity = vel;
    m_lastVelocityTime = GetSimClock()->GetTime();
}

// FUNCTION: DRIVER 0x008D4A80
GameVehicle::GameVehicle() {
    new (&m_tuning) GameVehicleTuningOverridesInit();
    new (&m_renderState) VehicleRenderVisualStateInit();
    m_pendingDamage.m_count = 0;
    m_shaderParams.m_param1 = 0;
}

// FUNCTION: DRIVER 0x008D4FA0
void GameVehicle::SetVehicleRole(uint32_t role) {
    if (m_role != role) {
        if (m_role != 0) {
            RoleOwnerHandle owner = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->FindRoleOwner(m_role);
            if (owner.ptr != 0) {
                owner->OnVehicleRoleChanged(VehicleHandle(this));
            }
        }
        ReleaseRoadTracker();
        if (role == 2) {
            m_damageGraceGuard = 1;
            m_roleParam528 = 0.0f;
        }
        m_role = role;
        m_roleState5BC = 0x10;
    }
}

static inline Vec4f Vec4_SplatDot(const Vec4f &a, const Vec4f &b) {
    float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    Vec4f r;
    r.x = d;
    r.y = d;
    r.z = d;
    r.w = d;
    return r;
}

// FUNCTION: DRIVER 0x008D5030
float GameVehicle::GetSpeed() {
    float now = GetNetworkClock()->m_simTimeSec;
    if (now == m_lastSpeedTime) {
        return m_cachedSpeed;
    }
    m_lastSpeedTime = now;
    const Vec4f *vel = GetVelocity();
    Vec4f dot = Vec4_SplatDot(*vel, *vel);
    float speed = sqrtf(dot.x);
    m_cachedSpeed = speed;
    return speed;
}

// FUNCTION: DRIVER 0x008D50D0
float GameVehicle::GetSpeedAtTime(float time) {
    if (m_controlMode == 2) {
        return m_controlProxyMode2->GetSpeedAtTime(time);
    }
    return GetSpeed();
}

// FUNCTION: DRIVER 0x008D5100
const Mat44f *GameVehicle::GetWorldMatrix() {
    float now = GetSimClock()->GetTime();
    if (now == m_lastMatrixTime) {
        return &m_cachedWorldMatrix;
    }
    m_lastMatrixTime = now;
    return RefreshWorldMatrix();
}

// FUNCTION: DRIVER 0x008D5150
const Mat44f *GameVehicle::GetWorldMatrixWithMaxAge(float maxAge) {
    float now = GetSimClock()->GetTime();
    float age = now - m_lastMatrixTime;
    if (age >= -FLT_EPSILON && age <= maxAge) {
        return &m_cachedWorldMatrix;
    }
    m_lastMatrixTime = now;
    return RefreshWorldMatrix();
}

// FUNCTION: DRIVER 0x008D52D0
float GameVehicle::GetHeading() {
    float heading = 0.0f;
    switch (m_simMode) {
    case 1:
    case 2: {
        const Vec4f &fwd = GetWorldMatrix()->row2;
        float fz = fwd.z;
        float fx = fwd.x;
        heading = ZapCameraGetTargetHeading(fx, fz);
        break;
    }
    case 3:
        return m_dynamicActor->GetHeading();
    default:
        break;
    }
    return heading;
}

// FUNCTION: DRIVER 0x008D5430
void GameVehicle::ResetDamageLocal() {
    float maxDmg = m_tuning.m_flags.GetBit2Shift() ? m_tuning.m_maxAllowedDamage : 1.0f;
    float clamped = (0.0f < maxDmg) ? 0.0f : maxDmg;
    m_cachedDamage = clamped;
    if (m_simMode == 3) {
        m_dynamicActor->SetDamage(clamped);
    }
    SetDirtValue(0.0f);
    SetBurntOut(false);
    m_pendingDamage.Clear();
    _ReadWriteBarrier();
    m_hasPendingVisualDamage = 0;
    if (m_lightsComponent != 0) {
        m_lightsComponent->ResetAllLights();
    }
    if (m_renderDamageComponent != 0) {
        m_renderDamageComponent->Reset();
    }
}

// FUNCTION: DRIVER 0x008D54D0
bool GameVehicle::DowngradeOccupants(bool force) {
    if (m_occupantsUpgraded != 0) {
        m_occupantsUpgraded = 0;
        if (m_dynamicActor != 0) {
            bool hasSaved = ((m_occupantSlotFlags.m_bits >> 4) & 1) != 0;
            uint16_t saved = m_savedOccupantSlots[0];
            if (hasSaved && saved != 0xFFFF && !force) {
                m_occupantsUpgraded = 1;
                RestoreSavedOccupantModel(0);
                m_dynamicActor->UpgradeOccupants();
                return false;
            }
            m_dynamicActor->DowngradeOccupants();
        }
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnOccupantsDowngraded(VehicleHandle(this), force);
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x008D5580
void GameVehicle::ForceOpenPanels(int32_t state, uint32_t partId, float p4, uint32_t p5, uint32_t p6) {
    if (m_simMode == 3) {
        PhysicsVehicleHandle phys = m_dynamicActor->GetPhysicsVehicle();
        phys->ForceDetachablePanelsState(partId, state, p4, p5, 0, p6);
    } else {
        ApplyVisualPanelStateFallback(partId, state);
    }
    IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
    if (obs != 0) {
        obs->OnForceDetachablePanels(VehicleHandle(this), state, partId, p4, p5);
    }
}

// FUNCTION: DRIVER 0x008D5A60
void GameVehicle::DetachTrailerIfDamageExceeds(float threshold) {
    if (m_simMode == 3) {
        if (m_dynamicActor->GetDamage() >= threshold) {
            DetachTrailer(true);
        }
    }
}

// FUNCTION: DRIVER 0x008D5A90
void GameVehicle::SetTrail(uint32_t trailType, float p3, uint32_t p4, uint32_t p5, uint32_t p6) {
    if (m_towingLink != 0 && m_towingLink->m_trailer != this && m_towingLink->m_isCoupled != 0) {
        m_towingLink->m_trailer->SetTrail(trailType, p3, p4, p5, p6);
        return;
    }
    if (m_trailComponent != 0 || (EnsureTrailComponent(), m_trailComponent != 0)) {
        m_trailComponent->AddTrailType(VehicleHandle(this), trailType, p6);
        m_trailComponent->SetTrailAppearance(VehicleHandle(this), trailType, p3, p4, p5, p6);
    }
}

// FUNCTION: DRIVER 0x008D66D0
void GameVehicle::SetHideFlagBit0(bool hide) {
    uint8_t oldMask = m_hideReasonMask;
    uint32_t newMask = oldMask;
    if (hide) {
        newMask |= 1u;
    } else {
        newMask &= ~1u;
    }
    if (oldMask != static_cast<uint8_t>(newMask)) {
        m_hideReasonMask = static_cast<uint8_t>(newMask);
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), static_cast<uint8_t>(newMask));
        }
    }
}

// FUNCTION: DRIVER 0x008D6730
void GameVehicle::SetHideFlagBit3(bool hide) {
    uint8_t oldMask = m_hideReasonMask;
    uint32_t newMask = oldMask;
    if (hide) {
        newMask |= 8u;
    } else {
        newMask &= ~8u;
    }
    if (oldMask != static_cast<uint8_t>(newMask)) {
        m_hideReasonMask = static_cast<uint8_t>(newMask);
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), static_cast<uint8_t>(newMask));
        }
    }
}

// FUNCTION: DRIVER 0x008D6790
void GameVehicle::SetHideFlagBit1(bool8_t hide) {
    uint8_t oldMask = m_hideReasonMask;
    uint32_t newMask = oldMask;
    if (hide) {
        newMask |= 2u;
    } else {
        newMask &= ~2u;
    }
    if (oldMask != static_cast<uint8_t>(newMask)) {
        m_hideReasonMask = static_cast<uint8_t>(newMask);
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), static_cast<uint8_t>(newMask));
        }
    }
}

// FUNCTION: DRIVER 0x008D67F0
void GameVehicle::SetHideFlagBit2(bool hide) {
    uint8_t oldMask = m_hideReasonMask;
    uint32_t newMask = oldMask;
    if (hide) {
        newMask |= 4u;
    } else {
        newMask &= ~4u;
    }
    if (oldMask != static_cast<uint8_t>(newMask)) {
        m_hideReasonMask = static_cast<uint8_t>(newMask);
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), static_cast<uint8_t>(newMask));
        }
    }
}

// FUNCTION: DRIVER 0x008D6850
void GameVehicle::SetHideFlagBit4(bool hide) {
    uint8_t oldMask = m_hideReasonMask;
    uint32_t newMask = oldMask;
    if (hide) {
        newMask |= 0x10u;
    } else {
        newMask &= ~0x10u;
    }
    if (oldMask != static_cast<uint8_t>(newMask)) {
        m_hideReasonMask = static_cast<uint8_t>(newMask);
        IVehicleEventObserver *obs = GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver;
        if (obs != 0) {
            obs->OnHideReasonMaskChanged(VehicleHandle(this), static_cast<uint8_t>(newMask));
        }
    }
}

// FUNCTION: DRIVER 0x008D6990
void GameVehicle::SetIsGhost(bool isGhost) {
    if (m_towingLink != 0) {
        m_towingLink->m_tractor->SetVehicleIsGhost(isGhost);
        m_towingLink->m_trailer->SetVehicleIsGhost(isGhost);
    } else {
        SetVehicleIsGhost(isGhost);
    }
}

// FUNCTION: DRIVER 0x008D69D0
void GameVehicle::SetVelocity(Vec4f vel) {
    if (m_towingLink != 0) {
        m_towingLink->m_tractor->SetVelocitySingle(vel);
        if (m_simMode != 3) {
            m_towingLink->m_trailer->SetVelocitySingle(vel);
        }
    } else {
        SetVelocitySingle(vel);
    }
}

// FUNCTION: DRIVER 0x008D6A90
bool GameVehicle::EnsureSpatialProxy() {
    if (m_spatialRoadProxy == 0) {
        m_spatialRoadProxy = GetLaneTrackDataService()->AllocSpatialRoadProxy().m_ptr;
        if (m_spatialRoadProxy != 0) {
            float now = GetNetworkClock()->m_simTimeSec;
            GetService(&VehicleEngineDirectory::m_gameVehicleManager)->RegisterSpatialRoadProxy(VehicleHandle(this), m_spatialRoadProxy);
            UpdateSpatialProxy(now);
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x008D6BB0
Mat44f GameVehicle::GetInterpolatedWorldMatrix(float alpha) {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->GetInterpolatedWorldMatrix(alpha);
    }
    return *GetWorldMatrixInline();
}

// FUNCTION: DRIVER 0x008D7020
void GameVehicle::ResetDamage() {
    VehicleHandle other(0);
    bool hasLink = (m_towingLink != 0);
    if (hasLink) {
        GameVehicle *tractor = m_towingLink->m_tractor.ptr;
        other = (tractor == this) ? VehicleHandle(m_towingLink->m_trailer.ptr) : VehicleHandle(tractor);
    }
    if (m_simMode == 3) {
        m_dynamicActor->GetPhysicsVehicle()->ResetDamage();
        if (hasLink) {
            other.ptr->m_dynamicActor->GetPhysicsVehicle()->ResetDamage();
        }
    } else {
        ResetDamageLocal();
        if (hasLink) {
            other.ptr->ResetDamageLocal();
        }
    }
    ServiceHandle<IVehicleEventObserver> obs(GetService(&VehicleEngineDirectory::m_gameVehicleManager)->m_vehicleEventObserver);
    if (obs.ptr != 0) {
        obs->OnDamageReset(VehicleHandle(this));
    }
}

// FUNCTION: DRIVER 0x008D7500
Mat44f GameVehicle::PredictTransform(float dt, bool flag) {
    Vec4f vel;
    return PredictTransformAndVelocity(dt, &vel, flag);
}

static inline Vec4f MakeVec4fZero() {
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

// FUNCTION: DRIVER 0x008D7530
Mat44f GameVehicle::PredictTransformAndSpeed(float dt, float *outSpeed, bool flag) {
    Vec4f vel = MakeVec4fZero();
    Mat44f mat = PredictTransformAndVelocity(dt, &vel, flag);
    *outSpeed = sqrtf(vel.y * vel.y + vel.z * vel.z + vel.w * vel.w + vel.x * vel.x);
    return mat;
}

// FUNCTION: DRIVER 0x008D75C0
void GameVehicle::ZapFlash(int32_t slot, const Vec4f *color, int16_t fadeInFrames, int16_t holdFrames, int16_t fadeOutFrames, int32_t targetMode) {
    if (m_towingLink != 0 && m_towingLink->m_isCoupled != 0) {
        if (m_towingLink->m_tractor != this) {
            m_towingLink->m_tractor->ZapFlashSingle(slot, color, fadeInFrames, holdFrames, fadeOutFrames, targetMode);
        } else {
            m_towingLink->m_trailer->ZapFlashSingle(slot, color, fadeInFrames, holdFrames, fadeOutFrames, targetMode);
        }
    }
    ZapFlashSingle(slot, color, fadeInFrames, holdFrames, fadeOutFrames, targetMode);
}

// FUNCTION: DRIVER 0x008D7640
void GameVehicle::SetWorldMatrix(const Mat44f *mat) {
    if (m_isActive == 0) {
        return;
    }
    if (m_towingLink != 0) {
        if (m_towingLink->m_trailer == this && m_towingLink->m_isCoupled == 0) {
            DetachTrailer(true);
            ApplyWorldMatrix(mat);
        } else {
            ApplyWorldMatrix(mat);
            m_towingLink->ClearTrailerPath();
            Mat44f trailerMat = m_towingLink->ComputeAlignedTrailerMatrix(*mat);
            m_towingLink->m_trailer->ApplyWorldMatrix(&trailerMat);
            m_towingLink->SyncCachedTrailerPose(*mat);
        }
    } else {
        ApplyWorldMatrix(mat);
    }
    GetService(&VehicleEngineDirectory::m_gameVehicleManager)->UpdateSpatialGridCell(VehicleHandle(this));
}

// FUNCTION: DRIVER 0x008D7EC0
int32_t GameVehicle::Explode(int32_t targetScope, uint32_t p3, float p4, float p5, bool p6, bool p7) {
    int32_t count = 0;
    switch (targetScope) {
    case 2:
        count = m_towingLink->m_trailer->ExplodeSingle(p3, p4, p5, p6, p7);
        break;
    case 3:
        if (m_towingLink != 0) {
            count = m_towingLink->m_trailer->ExplodeSingle(p3, p4, p5, p6, p7);
        }
        // fallthrough
    default:
        count += ExplodeSingle(p3, p4, p5, p6, p7);
        break;
    }
    return count;
}

// FUNCTION: DRIVER 0x008D8F30
void GameVehicle::SwapModelSimple(int32_t modelId) {
    VehicleShaderParams params;
    params.m_hasCustom = 0;
    params.m_param1 = 1;
    SwapModel(modelId, params, true);
}

// FUNCTION: DRIVER 0x008D8F60
void GameVehicle::RequestSimModeSingle(int32_t simMode, int32_t lockBit) {
    if (lockBit >= static_cast<int32_t>(m_simModeLockMask) || simMode == m_simMode) {
        if (m_simMode != simMode && !TransitionSimulationMode(simMode)) {
            return;
        }
        m_simModeLockMask |= static_cast<uint8_t>(lockBit);
    }
}

// FUNCTION: DRIVER 0x008D8FA0
void GameVehicle::SwapModelPreservingKinematics(int32_t modelId, VehicleShaderParams shaderParams, bool flag) {
    Mat44f mat = *RefreshWorldMatrix();
    Vec4f vel = *GetVelocity();
    SetControlMode(0);
    SwapModel(modelId, shaderParams, flag);
    SetWorldMatrix(&mat);
    SetVelocity(vel);
    SetControlMode(1);
}

// FUNCTION: DRIVER 0x008D9030
void GameVehicle::SwapModelPreservingKinematicsDefault(int32_t modelId) {
    VehicleShaderParams params;
    params.m_hasCustom = 0;
    params.m_param1 = 1;
    SwapModelPreservingKinematics(modelId, params, true);
}

// FUNCTION: DRIVER 0x008D9B90
template <>
FixedArrayIter<uint32_t> FixedArray<uint32_t, 4>::EraseRange(FixedArrayIter<uint32_t> first, FixedArrayIter<uint32_t> last) {
    uint32_t *src = last.m_ptr;
    uint32_t *dst = first.m_ptr;
    uint32_t *end = m_data + m_count;
    for (; src != end; ++src, ++dst) {
        *dst = *src;
    }
    m_count -= static_cast<uint32_t>(src - dst);
    return first;
}

// FUNCTION: DRIVER 0x008D9BD0
__declspec(noinline) FixedArrayIter<uint32_t> __cdecl Std_RemoveCopyIfNotEqual_U32(
    FixedArrayIter<uint32_t> first,
    FixedArrayIter<uint32_t> last,
    FixedArrayIter<uint32_t> dest,
    const uint32_t &val,
    UncheckedIteratorTag) {
    for (; first != last; ++first) {
        if (!(*first == val)) {
            *dest++ = *first;
        }
    }
    return dest;
}

static inline FixedArrayIter<uint32_t> FindU32(
    FixedArrayIter<uint32_t> first,
    FixedArrayIter<uint32_t> last,
    const uint32_t &val) {
    for (; first != last; ++first) {
        if (*first == val) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x008D9C10
FixedArrayIter<uint32_t> __cdecl Std_Remove_U32(
    FixedArrayIter<uint32_t> first,
    FixedArrayIter<uint32_t> last,
    const uint32_t &val) {
    first = FindU32(first, last, val);
    if (first != last) {
        FixedArrayIter<uint32_t> next = first;
        UncheckedIteratorTag tag;
        tag.m_dummy = 0;
        return Std_RemoveCopyIfNotEqual_U32(++next, last, first, val, tag);
    }
    return first;
}

// FUNCTION: DRIVER 0x008D9C60
void GameVehicleManager::UpdateSpatialGridCell(VehicleHandle veh) {
    const Mat44f *mat = veh->GetWorldMatrixInline();
    m_spatialGrid.UpdateVehiclePosition(veh.ptr, mat->row3);
}

// FUNCTION: DRIVER 0x008D9D10
int32_t VehicleSwapMgr::ShouldCancelSwapLua(VehicleHandle veh) {
    lua_getfield(g_lua_State, -10002, "shouldCancelSwap");
    Lua_PushGameVehicle(g_lua_State, veh);
    Lua_PCall(g_lua_State, 1, 1, 1);
    int32_t res = lua_toboolean(g_lua_State, -1);
    lua_settop(g_lua_State, -2);
    return res;
}

// FUNCTION: DRIVER 0x008C4E30 SIZE 0x49
ListenerRange *VehicleDeletionCallbackMap::EqualRange(ListenerRange *range, GameVehicle *const *key) const {
    ListenerMapLink *first = sentinel.next;
    const ListenerMapLink *end = &sentinel;
    while (first != end &&
           reinterpret_cast<uintptr_t>(static_cast<ListenerMapNode *>(first)->key) < reinterpret_cast<uintptr_t>(*key)) {
        first = first->next;
    }
    ListenerMapLink *last = first;
    while (last != end &&
           !(reinterpret_cast<uintptr_t>(*key) < reinterpret_cast<uintptr_t>(static_cast<ListenerMapNode *>(last)->key))) {
        last = last->next;
    }
    range->first = first;
    range->last = last;
    return range;
}

// FUNCTION: DRIVER 0x008C4C40
bool VehicleDeletionCallbackMap::HasListeners(GameVehicle *vehicle) const {
    ListenerRange range;
    EqualRange(&range, &vehicle);
    const ListenerMapLink *found = range.first;
    if (range.first == range.last) found = &sentinel;
    if (found != &sentinel) return true;
    return false;
}

// FUNCTION: DRIVER 0x008C5140
bool GameVehicleManager::HasDeletionListeners(VehicleHandle vehicle) const {
    return m_deletionCallbacks.HasListeners(vehicle.ptr);
}

// FUNCTION: DRIVER 0x008A7800
bool VehicleLightsComponent::HasActiveLights() const {
    return m_activeLightMasks[0] != 0 || m_activeLightMasks[1] != 0 ||
           m_overrideActiveFlagA != 0 || m_sirenLightsActive != 0;
}

// FUNCTION: DRIVER 0x0040D4D0
uint32_t GameVehicle::GetSimMode() const {
    return static_cast<uint32_t>(m_simMode);
}

// FUNCTION: DRIVER 0x00427090
uint32_t GameVehicle::GetModelId() const {
    return m_modelId;
}

// FUNCTION: DRIVER 0x008CD250
uint32_t GameVehicle::GetPhysicsPriority() const {
    return m_physicsPriority;
}

// FUNCTION: DRIVER 0x008CD260
bool8_t GameVehicle::IsBurntOut() const {
    return m_isBurntOut;
}

// FUNCTION: DRIVER 0x008CD270
float GameVehicle::GetDirtValue() const {
    return m_dirtValue;
}

// FUNCTION: DRIVER 0x008CD280
GameVehicleTuningOverrides *GameVehicle::GetTuningOverridesForControl() {
    return &m_tuning;
}

// FUNCTION: DRIVER 0x008CD290
bool8_t GameVehicle::AreOccupantsUpgraded() const {
    return m_occupantsUpgraded;
}

// FUNCTION: DRIVER 0x008CD570
bool8_t GameVehicle::GetInitialTransformPending() const {
    return m_initialTransformPending;
}

// FUNCTION: DRIVER 0x008CD580
bool8_t GameVehicle::IsGhost() const {
    return m_isGhost;
}

// FUNCTION: DRIVER 0x008CD5B0
bool8_t GameVehicle::IsMotionKeyframedFlag() const {
    return m_isMotionKeyframed;
}

// FUNCTION: DRIVER 0x008CE4A0
bool GameVehicle::HasSpatialRoadProxy() const {
    if (m_spatialRoadProxy) {
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x007AD6C0
uint32_t ZapVehiclePreviewInfo::GetModelId() const {
    return m_vehicle->GetModelId();
}

// FUNCTION: DRIVER 0x008CD210 SIZE 0x7
VehicleShaderParams * GameVehicle::GetShaderParams() {
    return &m_shaderParams;
}

// FUNCTION: DRIVER 0x008CD310 SIZE 0xF
VehicleRenderDamageComponent ** GameVehicle::GetRenderComponent(VehicleRenderDamageComponent **out) const {
    *out = m_renderDamageComponent;
    return out;
}

// FUNCTION: DRIVER 0x008CD490 SIZE 0xF
TrailComponentHandle GameVehicle::GetTrailComponent() const {
    return TrailComponentHandle(m_trailComponent);
}

// FUNCTION: DRIVER 0x008CD4A0 SIZE 0xF
VehiclePulseOverlayComponent ** GameVehicle::GetPulseEffectComponent(VehiclePulseOverlayComponent **out) const {
    *out = m_pulseEffectComponent;
    return out;
}

// FUNCTION: DRIVER 0x008CD4B0 SIZE 0xD
void GameVehicle::SetPulseEffectComponent(VehiclePulseOverlayComponent *component) {
    m_pulseEffectComponent = component;
}

// FUNCTION: DRIVER 0x008CD520 SIZE 0xB
uint32_t GameVehicle::GetHideFlagBit0() const {
    return m_hideReasonMask & 1u;
}

// FUNCTION: DRIVER 0x008CD560 SIZE 0xE
uint32_t GameVehicle::GetHideFlagBit4() const {
    return (m_hideReasonMask >> 4) & 1u;
}

// FUNCTION: DRIVER 0x008CBE00 SIZE 0xC
GameVehicle **VehicleCellList::GetHead(GameVehicle **out) const {
    *out = m_head;
    return out;
}

// FUNCTION: DRIVER 0x008CBE10 SIZE 0x4
uint32_t VehicleCellList::GetCount() const {
    return m_count;
}

// FUNCTION: DRIVER 0x008CC0C0 SIZE 0x8
void VehicleCellList::ClearHead() {
    m_head = 0;
}

// FUNCTION: DRIVER 0x008CD2A0 SIZE 0xE
bool8_t GameVehicle::GetPlayerVisFlag(int32_t playerIndex) const {
    return m_playerGlowEnabled[playerIndex];
}

// FUNCTION: DRIVER 0x008CD320 SIZE 0xF
int16_t GameVehicle::GetOccupantModel(int32_t seatIndex) const {
    return static_cast<int16_t>(m_occupantSlots[seatIndex]);
}

// FUNCTION: DRIVER 0x008CD330 SIZE 0xF
int16_t GameVehicle::GetSavedOccupantModel(int32_t seatIndex) const {
    return static_cast<int16_t>(m_savedOccupantSlots[seatIndex]);
}

// FUNCTION: DRIVER 0x0087ECB0 SIZE 0x7
float PhysicsVehicle::GetFrontEngineDamage() const {
    return m_frontEngineDamage;
}

// FUNCTION: DRIVER 0x0087ECC0 SIZE 0x11
void PhysicsVehicle::SetFrontEngineDamage(float damage) {
    m_frontEngineDamage = damage;
}

// FUNCTION: DRIVER 0x00872F40 SIZE 0xD
bool8_t PhysicsVehicle::IsAllDamageDisabled() const {
    return m_ownerGameVehicle->m_disableAllDamage;
}

// FUNCTION: DRIVER 0x008700F0 SIZE 0x1B
float PhysicsVehicle::GetSpecTopSpeedMps() const {
    return m_handlingAndVariantSpec->GetTopSpeed().value * 0.44701925f;
}
