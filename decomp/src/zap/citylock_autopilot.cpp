#include "zap/CityLockAutoPilot.h"

// FUNCTION: DRIVER 0x007B0550
void ZapAutoPilot::UpdateFollowedVehicleZapTimer() {
    if (m_followedVehicle != 0) {
        ZapController *zap = GetEngine()->m_zapController;
        if (zap->GetTargetedGameVehicle(0).ptr == m_followedVehicle) {
            m_followedVehicleZapTimer -= (1.0f / 120.0f);
            if (m_followedVehicleZapTimer <= 0.0f) {
                GetEngine()->m_zapController->InjectAutoPilotInput(0, 0.0f, 0.0f, 1);
                m_followedVehicle = 0;
            }
            return;
        }
    }
    m_followedVehicleZapTimer = m_rng.NextFloat01() * 2.0f;
}

// FUNCTION: DRIVER 0x007B06F0
void ZapAutoPilot::ReplanRouteIfNeeded() {
    if (m_currentRoadSegment != 0 && m_destinationRoadSegment != 0 && m_plannedRoute.m_count == 0) {
        bool8_t found = 0;
        ZapAutoPilot_PlanRoadRoute(
            m_currentRoadSegment,
            m_roadDirection,
            RouteGoalFilter(m_destinationRoadSegment),
            &m_destinationPos,
            &m_plannedRoute,
            &found,
            ZapAutoPilot_IsRoadSegmentNavigable);
    }
}

// FUNCTION: DRIVER 0x007B0760
void ZapAutoPilot::UpdateFreeRoamMode() {
    AcquireInitialRoadSegment();
    ResolveInitialDirection();
    PickRandomDestinationRoad();
    ReplanRouteIfNeeded();
    UpdateFollowedVehicleLookAhead();
    UpdateLaneOffset();
    UpdateRoadSegmentFollow();
    UpdateJunctionTurn();
    ComputeAndInjectSteeringInput();
    AcquireNearbyVehicleToFollow();
    UpdateFollowedVehicleZapTimer();
}

// FUNCTION: DRIVER 0x007B07B0
void ZapAutoPilot::UpdateTargetChaseMode() {
    AcquireInitialRoadSegment();
    ResolveDirectionToTargetVehicle();
    SyncDestinationFromTargetVehicle();
    ReplanRouteIfNeeded();
    UpdateFollowedVehicleLookAhead();
    UpdateLaneOffset();
    UpdateRoadSegmentFollow();
    UpdateJunctionTurn();
    CheckTargetVehicleProximityCapture();
    if (m_targetVehicle != 0 && m_targetVehicle->GetSpatialRoadProxy() != 0) {
        GameVehicle *target = m_targetVehicle;
        if (target->GetSpatialRoadProxy()->m_roadSegment != m_destinationRoadSegment) {
            m_plannedRoute.m_count = 0;
        }
    }
    ComputeAndInjectSteeringInput();
    UpdateFollowedVehicleZapTimer();
}

// FUNCTION: DRIVER 0x007B0920
ZapAutoPilotRoute &ZapAutoPilotRoute::operator=(const ZapAutoPilotRoute &src) {
    if (this != &src) {
        m_count = 0;
        const RouteStep *begin = src.m_steps;
        const RouteStep *end = src.m_steps + src.m_count;
        if (begin != end) {
            memcpy(m_steps, begin, (const char *)end - (const char *)begin);
        }
        m_count = src.m_count;
    }
    return *this;
}

// FUNCTION: DRIVER 0x007B0960
ZapAutoPilot * __cdecl ZapAutoPilot_CreateInstance() {
    ZapAutoPilot *inst = (ZapAutoPilot *)GameAllocator_Allocate(sizeof(ZapAutoPilot));
    if (inst != 0) {
        new (&inst->m_rng) LaggedFibRng();
        inst->m_plannedRoute.m_count = 0;
        LargeInteger counter;
        QueryPerformanceCounter(&counter.Ticks);
        inst->m_rng.Seed(counter.LowPart);
        return inst;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007B0F30
void __cdecl ZapAutoPilot_PlanRoadRoute(
    RoadSegment *startSeg,
    int32_t startDir,
    const RouteGoalFilter &destFilter,
    const Vec4f *destPos,
    ZapAutoPilotRoute *outRoute,
    bool8_t *outFound,
    RoadNavPredicateFn navPred) {
    outRoute->m_count = 0;
    *outFound = 0;
    ZapAutoPilotRoute curPath;
    ZapAutoPilot_SearchRoadRouteRecursive(
        startSeg, startDir, destFilter, destPos, &curPath, navPred, outRoute, outFound);
}

// FUNCTION: DRIVER 0x007CD690
void ZapAIPresenceMgr::Initialize() {
    for (int32_t i = 0; i < 8; ++i) {
        m_slots[i].m_ownerMgr = this;
    }
}

// FUNCTION: DRIVER 0x007CD6F0
void ZapAIPresence::CompleteAndCleanup() {
    if (m_luaCompleteCallbackRef != 0) {
        lua_pushinteger(g_luaState, m_luaCompleteCallbackRef);
        lua_gettable(g_luaState, -10000);
        Lua_PCall(g_luaState, 0, 0, 1);
    }
    m_active = 0;
    if (m_targetVehicle != 0) {
        m_targetVehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
        m_targetVehicle = 0;
    }
    if (m_sourceVehicle != 0) {
        m_sourceVehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
        m_sourceVehicle = 0;
    }
}

// FUNCTION: DRIVER 0x007CD7A0
ZapAIPresenceConfig::ZapAIPresenceConfig() {
    m_flashLightParams = Color4f(40.0f, 40.0f, 40.0f, 0.2f);
    m_reserved10 = Color4f(0.0f, 0.0f, 0.0f, 0.0f);
    m_totalDuration = 0.17f;
    m_effectDuration = 0.40f;
    m_delayBeforeFx = 0.14f;
    m_particleScale = 1.0f;
    m_particleAlpha = 1.0f;
    m_enableZapFlash = 1;
    m_attachFxToVehicle = 1;
}

// FUNCTION: DRIVER 0x007CDBA0
void ZapAIPresence::StartTransition(GameVehicle *srcVeh, GameVehicle *dstVeh, int32_t playerIdx) {
    const ZapAIPresenceConfig &cfg = m_ownerMgr->m_config;
    BeginTransition(
        srcVeh,
        dstVeh,
        playerIdx,
        cfg.m_totalDuration,
        cfg.m_delayBeforeFx,
        cfg.m_effectDuration);
}

// FUNCTION: DRIVER 0x007CE500
void ZapAIPresence::Update() {
    if (m_active) {
        m_elapsedSec += (1.0f / 120.0f);
        if (m_targetVehicle != 0 && m_targetVehicle->IsActive() && !m_fxSpawned && m_elapsedSec > m_delayBeforeFx) {
            SpawnTransitionParticlesAndLight();
        }
        if (m_elapsedSec > m_totalDuration && m_elapsedSec > m_delayBeforeFx + m_effectDuration) {
            CompleteAndCleanup();
        }
    }
}

// FUNCTION: DRIVER 0x007CE570
void ZapAIPresenceMgr::Update() {
    for (int32_t i = 0; i < 8; ++i) {
        m_slots[i].Update();
    }
}

// FUNCTION: DRIVER 0x007CEA80
bool8_t CityLockManager::IsBoundaryActive() const {
    return m_boundaryActive;
}

// FUNCTION: DRIVER 0x007CEA90
void CityLockManager::SetBoundaryActive(bool active) {
    if (active) {
        m_suppressWorldMask = 0;
        m_barrierQueryEnabled = 1;
        m_boundaryActive = 1;
    } else {
        m_boundaryActive = 0;
    }
}

// FUNCTION: DRIVER 0x007CEAB0
float CityLockManager::GetPushbackThresholdDistance() const {
    return m_pushbackThresholdDistance;
}

// FUNCTION: DRIVER 0x007CEB10
void CityLockManager::SetShaderFocusOverride(Vec4f focusPos) {
    m_shaderFocusPos = focusPos;
    m_trackFocusFromCamera = 0;
}

// FUNCTION: DRIVER 0x007CEB50
void CityLockManager::RestoreCameraFocusTracking() {
    m_trackFocusFromCamera = 1;
}

// FUNCTION: DRIVER 0x007CEB60
void CityLockManager::SetActiveMaskTextureId(const uint64_t &textureId) {
    m_activeMaskTextureId = textureId;
}

// FUNCTION: DRIVER 0x007CEBB0
void CityLockManager::OnPackageUnloadStageComplete(int32_t stageId) {
    if (m_spoolState != 6 && m_spoolState != 5) {
        m_spoolState = (stageId == 1) ? 6 : 5;
        return;
    }
    m_loadedPackageId = 0;
    m_boundaryActive = 0;
    m_barrierQueryEnabled = 0;
    m_cityLockEnabled = 0;
    m_spoolState = 0;
}

// FUNCTION: DRIVER 0x007CEC10
bool8_t CityLockManager::IsPushbackEnabled() const {
    return m_pushbackEnabled;
}

// FUNCTION: DRIVER 0x007CEC20
uint16_t CityLockManager::GetPendingPackageId() const {
    return m_pendingPackageId;
}

// FUNCTION: DRIVER 0x007CFB00
uint64_t CityLockManager::GetActiveMaskTextureId() const {
    if (m_cityLockEnabled && m_boundaryActive && !m_suppressWorldMask) {
        return m_activeMaskTextureId;
    }
    return g_CityLockDefaultMaskTextureId;
}

// FUNCTION: DRIVER 0x007CFB70
Vec4f CityLockManager::GetActiveFocusOrDefault() const {
    if (m_cityLockEnabled && m_boundaryActive && !m_suppressWorldMask) {
        return m_shaderFocusPos;
    }
    Vec4f def = { 1.0f, 1.0f, 1.0f, 1.0f };
    return def;
}

// FUNCTION: DRIVER 0x007CFC40
float __cdecl CityLockManager_ScaleBarrierDistanceByPlayerSpeed(float baseDistance) {
    float scale = 1.0f;
    CityLockEngineDirectory *eng = GetEngine();
    if (!eng->GetSplitScreenManager()->m_splitscreenEnabled) {
        if (eng->GetLocalPlayerCountService()->m_count == 1) {
            Vec4f vel = eng->GetPlayerVehicleMgr()->GetPlayerVelocity(0);
            float speed = sqrtf(vel.w * vel.w + vel.y * vel.y + vel.z * vel.z + vel.x * vel.x);
            float clamped = (speed < 100.0f) ? speed : 100.0f;
            scale = clamped * 0.05f;
            if (!(scale > 1.0f)) {
                scale = 1.0f;
            }
        }
    }
    return scale * baseDistance;
}

// FUNCTION: DRIVER 0x007CD770 SIZE 43
void ZapAIPresence::OnVehicleDeleted(GameVehicle *vehicle) {
    if (vehicle == m_targetVehicle) m_targetVehicle = 0;
    else if (vehicle == m_sourceVehicle) m_sourceVehicle = 0;
    m_active = 0;
}

// FUNCTION: DRIVER 0x007CE950 SIZE 0x7
const int32_t *CityLockManager::GetMaxBarrierVisibleZapLevel() const {
    return &m_maxBarrierVisibleZapLevel;
}

// FUNCTION: DRIVER 0x007CE9B0 SIZE 0x11
void CityLockManager::SetUpperBarrierHeightOffset(float value) {
    m_upperBarrierHeightOffset = value;
}

// FUNCTION: DRIVER 0x007CE9D0 SIZE 0x7
float CityLockManager::GetBarrierCullDistance() const {
    return m_barrierCullDistParam;
}

// FUNCTION: DRIVER 0x007CE9E0 SIZE 0x7
float CityLockManager::GetBarrierActivationDistance() const {
    return m_barrierActivateDistParam;
}

// FUNCTION: DRIVER 0x007CE9F0 SIZE 0x7
float CityLockManager::GetBarrierFadeInnerRadius() const {
    return m_barrierFadeInnerRadius;
}

// FUNCTION: DRIVER 0x007CEA00 SIZE 0x11
void CityLockManager::SetBarrierCullDistance(float value) {
    m_barrierCullDistParam = value;
}

// FUNCTION: DRIVER 0x007CEA20 SIZE 0x11
void CityLockManager::SetBarrierActivationDistance(float value) {
    m_barrierActivateDistParam = value;
}

// FUNCTION: DRIVER 0x007CEA40 SIZE 0x11
void CityLockManager::SetBarrierFadeInnerRadius(float value) {
    m_barrierFadeInnerRadius = value;
}

// FUNCTION: DRIVER 0x007CEA60 SIZE 0x7
bool8_t CityLockManager::GetSuppressWorldMask() const {
    return m_suppressWorldMask;
}

// FUNCTION: DRIVER 0x007CEA70 SIZE 0xD
void CityLockManager::SetSuppressWorldMask(bool8_t value) {
    m_suppressWorldMask = value;
}

// FUNCTION: DRIVER 0x007CEAC0 SIZE 0x11
void CityLockManager::SetPushbackThresholdDistance(float value) {
    m_pushbackThresholdDistance = value;
}

// FUNCTION: DRIVER 0x007CEAE0 SIZE 0x7
float CityLockManager::GetMinZapCameraVelocityMultiplier() const {
    return m_boundaryParamA70;
}

// FUNCTION: DRIVER 0x007CEAF0 SIZE 0x11
void CityLockManager::SetMinZapCameraVelocityMultiplier(float value) {
    m_boundaryParamA70 = value;
}
