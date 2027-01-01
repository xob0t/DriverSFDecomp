#include "zap/ZapCoreExtended.h"
#include <string.h>

// FUNCTION: DRIVER 0x007B0850
void ZapAutoPilot::Update() {
    if (m_autopilotMode != 0) {
        ZapLevel curLevel = Engine::Get()->m_zapController->m_zapState.GetCurrentLevel();
        if (curLevel == ZapLevel::Zero) {
            Reset();
            return;
        }
        if (curLevel.m_value == g_ZapLevel_One) {
            Vec4f pos = Engine::Get()->m_zapController->GetZapCameraTargetPos();
            m_currentPos = pos;
            switch (m_autopilotMode) {
            case 1:
                UpdateFreeRoamMode();
                break;
            case 2:
                UpdateTargetChaseMode();
                break;
            }
        }
    }
}

// FUNCTION: DRIVER 0x007B0F70
Vec4f *FloatArrayIter::DivSplatVec4(Vec4f *out, const FloatArrayIter *other) const {
    float denom = other->m_data[other->m_index];
    float numer = m_data[m_index];
    *out = Vec4Make(numer, numer, numer, numer);
    float inv = 1.0f / denom;
    *out = Vec4Make(out->x * inv, out->y * inv, out->z * inv, out->w * inv);
    return out;
}

// FUNCTION: DRIVER 0x007B1570
void ZapShieldZoneMgr::Create(Vec4f center, float radius, bool8_t blockZap, Vec4f colour) {
    m_center = center;
    m_radius = radius;
    m_blockZapEnabled = blockZap;
    m_colour = colour;
    m_isCreated = 1;
    MinimapMarkerManager *mm = Engine::Get()->m_minimapMarkerManager;
    mm->SetWorldMarkerVisible(m_worldMarkerHandle, true);
    mm->SetWorldMarkerPosition(m_worldMarkerHandle, &m_center);
    Vec4f scale = Vec4fInit(m_radius, 1.0f, m_radius, 1.0f);
    mm->SetWorldMarkerScale(m_worldMarkerHandle, &scale);
    mm->SetWorldMarkerColour(m_worldMarkerHandle, &m_colour);
    SyncCityLockOverlayUV();
    CityLockManager *clm = Engine::Get()->ReadCityLockManager();
    clm->SetShaderFocusOverride(m_colour);
}

// FUNCTION: DRIVER 0x007B2150
void ZapAttackController::ShowAttackerHudIndicator(uint8_t playerId) {
    MenuController *hud = MenuRegistry_GetControllerByName("Online_HUD");
    hud->SetStringProperty("impulse_gamertag", Engine::Get()->GetPlayerGamePlayManager()->GetPlayerName(playerId));
    if (m_hudCursorState != 3) {
        MenuController *hud2 = MenuRegistry_GetControllerByName("Online_HUD");
        hud2->SetIntProperty("iZap_Attack_Cursor", 3);
        m_hudCursorState = 3;
    }
    OnlineIconManager *iconMgr = Engine::Get()->GetOnlineIconManager();
    int32_t iconId = iconMgr->GetPlayerIconId(playerId);
    SpriteNode *spr = hud->GetSceneNode()->m_layout->FindSprite("attacker_profile_icon", 1, -1);
    void *slot = spr->m_spriteRes->GetTextureSlot();
    iconMgr->BindToTextureSlot(TextureSlotHandle(slot), iconId);
    m_hudCursorTimer = 0.0f;
}

// FUNCTION: DRIVER 0x007B22B0
void ZapAttackController::UpdateBeingAttackedSound(Vec4f pos) {
    Vec4f fwd = Vec4fInit(1.0f, 0.0f, 0.0f, 0.0f);
    Vec4f vel = Vec4fInit(0.0f, 0.0f, 0.0f, 0.0f);
    if (!m_beingAttackedSoundActive) {
        if (m_soundHandles[1] != 0) {
            Engine::Get()->GetOneShotSoundManager()->Stop(m_soundHandles[1]);
        }
        uint32_t h = Engine::Get()->GetOneShotSoundManager()->PlayAtPositionByEventId(
            0x098B815Eu, &pos, &fwd, &vel, 0, false);
        m_soundHandles[1] = h;
        if (h != 0) {
            m_beingAttackedSoundActive = 1;
        }
    }
    Engine::Get()->GetOneShotSoundManager()->UpdatePosition(m_soundHandles[1], &pos, &fwd, &vel);
}

// FUNCTION: DRIVER 0x007B38A0
void ZapAttackController::UpdateIdle() {
    if (m_postAttackCooldownTicks != 0) {
        --m_postAttackCooldownTicks;
    }
    PlayerZapController *owner = m_owner;
    ZapLevel req = owner->m_zapState.GetRequestedLevel();
    if (owner->m_settings.m_levels[req.m_value].m_flag4C) {
        if (m_owner->m_inputController.IsZapAttackTriggered()) {
            BeginCharge();
            m_state = 1;
            m_chargeTicks = 0;
            if (m_targetVehicle != 0) {
                m_targetVehicle->UnregisterDeletionListener(this, 0);
                m_targetVehicle = 0;
            }
            PlayerZapController *o = m_owner;
            m_savedLevel1CamParams[0] = o->m_settings.m_levels[g_ZapLevel_One].m_panDamping;
            m_savedLevel1CamParams[1] = o->m_settings.m_levels[g_ZapLevel_One].m_zoomRate34;
            o->m_settings.m_levels[g_ZapLevel_One].m_panDamping = m_chargePanDamping;
            m_owner->m_settings.m_levels[g_ZapLevel_One].m_zoomRate34 = m_chargeZoomRate;
            if (m_hudCursorState != 1) {
                MenuController *hud = MenuRegistry_GetControllerByName("Online_HUD");
                hud->SetIntProperty("iZap_Attack_Cursor", 1);
                m_hudCursorState = 1;
            }
        }
    }
}

// FUNCTION: DRIVER 0x007B3F90
void ZapAttackController::SetLocalAttackTargetAndBroadcast(WeakHandle<GameVehicle> target, uint32_t state) {
    uint8_t localId = Engine::Get()->GetPlayerGamePlayManager()->m_localPlayerIds[0];
    if (localId != 0xFF) {
        if (m_attackerSlots[localId].m_target != target.ptr || m_attackerSlots[localId].m_state != state) {
            SetPlayerAttackTargetState(localId, target.ptr, state);
            ObjPtrHandle<SNV> snv = (target.ptr != 0)
                ? Engine::Get()->GetSNVManager()->FindByGameVehicle(target.ptr)
                : ObjPtrHandle<SNV>(0);
            NetMsg_ZapAttackTargetState msg;
            msg.m_vftable = &g_vftable_NetMsg_ZapAttackTargetState;
            msg.m_msgId = 0x1D;
            uint32_t snvId = (snv.ptr != 0) ? (uint32_t)snv.ptr->m_snvId : 0;
            msg.m_targetSnvId = snvId;
            msg.m_stateByte = (uint8_t)state;
            Engine::Get()->GetNetzNetworkController()->DBGSendMSG(static_cast<const void *>(&msg), true, 0xFF);
        }
    }
}

// FUNCTION: DRIVER 0x007B4650
void ZapAttackController::CancelAndReset() {
    SetLocalAttackTargetAndBroadcast(WeakHandle<GameVehicle>(0), 0);
    SetMoodFocusOverride(0, true);
    lua_pushinteger(g_lua_State, m_luaCallbackRefs[3]);
    lua_gettable(g_lua_State, -10000);
    Lua_PCall(g_lua_State, 0, 0, 1);
    PlayerZapController *owner = m_owner;
    m_state = 0;
    owner->m_settings.m_shakeSub.ResetShake();
    m_chargeTicks = 0;
    m_hasReticleTarget = 0;
    m_overchargeShakeMode = 0;
    if (m_savedLevel1CamParams[0] != 0.0f) {
        m_owner->m_settings.m_levels[g_ZapLevel_One].m_panDamping = m_savedLevel1CamParams[0];
        m_owner->m_settings.m_levels[g_ZapLevel_One].m_zoomRate34 = m_savedLevel1CamParams[1];
    }
    if (m_targetVehicle != 0 && m_targetVehicle->IsActive()) {
        m_targetVehicle->SetZapAttackGlowAlpha(0.0f);
        m_targetVehicle->SetZapAttackGlowEnabled(false);
    }
    StopWindupSound(false);
    if (m_hudCursorState != 2 && m_hudCursorState != 0) {
        MenuController *hud = MenuRegistry_GetControllerByName("Online_HUD");
        hud->SetIntProperty("iZap_Attack_Cursor", 0);
    }
    m_hudCursorState = 0;
}

// FUNCTION: DRIVER 0x007B5070 SIZE 0xFC
void ZapAttackController::Update() {
    if (m_owner->m_zapCamera != 0) {
        m_reticleChargeScale = 1.0f;
        UpdateFovAndImpactMarker();
        if (m_state == 2) {
            StartChargeLoopSound();
        } else {
            StopChargeLoopSound();
        }
        switch (m_state) {
        case 0:
            UpdateIdle();
            return;
        case 1:
            UpdateWindup();
            return;
        case 2:
            UpdateCharging();
            return;
        case 4:
            m_fovSmoother.StepTo(0.017453292f);
            if (m_fovSmoother.m_current < 0.17453294f) {
                m_state = 5;
            }
            break;
        case 5:
            ResolveAttack();
            return;
        }
    }
}

// FUNCTION: DRIVER 0x007B6500
ZapLevel ZapLevel::operator--() {
    if (m_value > 0) {
        int32_t v = m_value;
        ZapLevel old(v);
        --v;
        if (IsValidValue(v)) {
            *this = ZapLevel(v);
        }
        return old;
    }
    return *this;
}

// FUNCTION: DRIVER 0x007B6860
void ZapCameraYawController::StartTimedTransition(float targetYawRad, float duration) {
    ZapCamera *cam = static_cast<ZapCamera *>(m_owner->ReadZapCamera());
    const float twoPi = 6.2831855f;
    float a0 = (float)fmod((double)cam->m_orbitYawRad, (double)twoPi);
    float a1 = (float)fmod((double)targetYawRad, (double)twoPi);
    if (a0 < 0.0f) {
        a0 += twoPi;
    }
    if (a1 < 0.0f) {
        a1 += twoPi;
    }
    m_transitionState[2] = 0.0f;
    m_transitionState[1] = duration;
    m_transitionState[0] = a1;
    m_transitionState[3] = a0;
    m_transitionState[4] = a1 - a0;
    m_transitionState[5] = 1.0f;
    if (a1 - a0 > 3.1415927f) {
        m_transitionState[0] = a1 - twoPi;
        m_transitionState[5] = -1.0f;
        m_transitionState[4] = fabsf(m_transitionState[0] - a0);
    }
    m_mode = 1;
    if (m_transitionState[4] < -3.1415927f) {
        m_transitionState[0] = m_transitionState[0] + twoPi;
        m_transitionState[4] = m_transitionState[0] - a0;
        m_transitionState[5] = 1.0f;
    }
}

// FUNCTION: DRIVER 0x007B7960
bool ZapCameraRoadBoundaryController::CanCameraMoveToPosition(const Vec4f &startPos, const Vec4f &endPos) {
    if (m_owner->m_zapState.m_cameraLevelFloat >= g_ZapRoadBoundary_YawCheckMaxLevelFloat) {
        return true;
    }
    if (m_owner->GetZapState()->GetRequestedLevel().m_value == g_ZapLevel_One) {
        PlayerZapController *owner = m_owner;
        Camera *cam = owner->ReadZapCamera();
        if (cam != 0 && owner->m_transitionMgr.m_state != 1) {
            CameraSweepResult res = SweepCameraSegment(startPos, endPos);
            return res.m_hit == 0;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x007B7AB0
RoadNavProbeResult::RoadNavProbeResult() {
    const Vec4f origin = Vec4Make(0.0f, 0.0f, 0.0f, 1.0f);
    m_vec00 = origin;
    m_vec20 = Vec4Make(1.0f, 0.0f, 0.0f, 0.0f);
    m_vec30 = origin;
    m_closestPoint = Vec4Make(FLT_MAX, FLT_MAX, FLT_MAX, 1.0f);
    m_roadId = 0xFFFF;
    m_isValid = 0;
}

// FUNCTION: DRIVER 0x007B7BC0
void ZapRoadTracker::ProjectPointToRoad(Vec4f pt, bool8_t findOverlap, ZapRoadProjection *outProj, int32_t flags) {
    (void)flags;
    Vec4f localPt = pt;
    if (findOverlap) {
        RoadProjectionQuery q(g_ZapRoadTracker_OverlapSearchRadius);
        outProj->m_roadSegment = q.FindHighestOverlappingRoad(&localPt, outProj, 0);
    } else {
        RoadProjectionQuery q(g_ZapRoadTracker_TrackSearchRadius);
        outProj->m_roadSegment = q.TrackPointOnRoadOrNeighbors(outProj->m_roadSegment, &localPt, outProj);
    }
    outProj->m_roadId = 0xFFFF;
    RoadSegment *seg = outProj->m_roadSegment;
    if (outProj->m_distanceAlongRoad <= 0.0f) {
        if (seg->GetJunction(0) != 0) {
            outProj->m_roadId = RoadSpatial_GetIdForJunction(outProj->m_roadSegment->GetJunction(0));
        }
    } else if (outProj->m_distanceAlongRoad >= seg->m_totalLength) {
        if (seg->GetJunction(1) != 0) {
            outProj->m_roadId = RoadSpatial_GetIdForJunction(outProj->m_roadSegment->GetJunction(1));
        }
    }
    if (outProj->m_roadId == 0xFFFF) {
        outProj->m_roadId = RoadSpatial_GetIdForRoadSegment(outProj->m_roadSegment);
    }
}

// FUNCTION: DRIVER 0x007B7CC0
ZapRoadTracker::ZapRoadTracker() {
    m_roadProjection0.m_roadId = 0;
    m_roadProjection0.m_position = Vec4Make(0.0f, 0.0f, 0.0f, 0.0f);
    m_roadProjection1.m_roadId = 0;
    m_roadProjection1.m_position = Vec4Make(0.0f, 0.0f, 0.0f, 0.0f);
    m_roadProjection0.m_roadSegment = 0;
    m_roadProjection1.m_roadSegment = 0;
    m_fieldB8 = 0xC;
    m_fieldBC = 2;
    m_roadProjection0.m_distanceAlongRoad = 0.0f;
    m_roadProjection0.m_lateralOffset = 0.0f;
    m_roadProjection1.m_distanceAlongRoad = 0.0f;
    m_roadProjection1.m_lateralOffset = 0.0f;
    m_lastProbeResult.m_isValid = 1;
}

// FUNCTION: DRIVER 0x007B81E0
void ZapVisualController::UpdateLevel5RenderDetail() {
    bool8_t enabled = (m_owner->GetZapState()->GetCurrentLevel().m_value != g_ZapLevel_Five &&
                       m_owner->GetZapState()->GetRequestedLevel().m_value != g_ZapLevel_Five) ? 1 : 0;
    WorldLightmap_SetChannelEnabled(enabled, enabled);
}

// FUNCTION: DRIVER 0x007B8EF0
ZapVisualController::~ZapVisualController() {
    CityStateSlot *slot = Engine::GetCityState(m_owner->m_localId);
    if (slot != 0 && slot->m_coronaRenderer != 0) {
        slot->m_coronaRenderer->SetVisible(false);
    }
}

// FUNCTION: DRIVER 0x007B8FA0
void ZapVisualController::SetCoronaVisible(bool visible) {
    m_coronaVisible = visible;
    if (!visible) {
        Engine::GetCityState(m_owner->m_localId)->GetCoronaRenderer()->SetVisible(false);
    }
}

// FUNCTION: DRIVER 0x007B9410
void ZapVisualController::UpdateCoronaFromPanInput() {
    CityStateSlot *slot = Engine::GetCityState(m_owner->m_localId);
    Vec4f offset;
    offset.x = m_owner->m_inputController.GetPanY();
    offset.y = m_owner->m_inputController.GetPanX();
    slot->GetCoronaRenderer()->SetPanOffset(offset);
    slot->GetCoronaRenderer()->SetVisible(true);
}

// FUNCTION: DRIVER 0x007B94A0
void ZapVisualController::SetOrOverrideCorona(uint32_t coronaType, float unusedParam, bool8_t isOverride) {
    (void)unusedParam;
    uint32_t *typePtr = &m_overrideCoronaType;
    float *paramPtr = &m_overrideCoronaParam;
    if (isOverride) {
        m_coronaOverrideActive = 1;
        *typePtr = coronaType;
    } else {
        m_baseCoronaType = coronaType;
        if (!m_coronaOverrideActive) {
            typePtr = &m_baseCoronaType;
            paramPtr = &m_defaultCoronaParam;
        }
    }
    Engine::GetCityState(m_owner->m_localId)->GetCoronaRenderer()->SetModeTransition(
        *typePtr, *paramPtr, true);
}

// FUNCTION: DRIVER 0x007B9A90
void ZapVisualController::PlayZoomInDeniedSound() {
    if (m_targetBlockedFlag || m_blockedFadeTimer > 0.0f) {
        Engine::Get()->GetOneShotSoundManager()->PlayUIOrCountdownByEventId(0xBC41D02Bu, true);
        return;
    }
    Engine::Get()->GetSoundTransitionAmbienceService()->PlayZapZoomDeniedSound(false);
}

// FUNCTION: DRIVER 0x007B9B30
void ZapClipPlaneController::SyncWithZapCamera(ZapCameraHandle zapCamera) {
    if (zapCamera.ptr != 0) {
        m_nearZ[3] = zapCamera.ptr->GetNearZ();
        m_farZ[3] = zapCamera.ptr->GetFarZ();
    } else {
        int32_t id0 = m_owner->m_localId;
        if (Engine::Get()->GetCameraSystem()->GetCameraByViewport(id0).m_ptr != 0) {
            int32_t id1 = m_owner->m_localId;
            Engine::Get()->GetCameraSystem()->GetCameraByViewport(id1).m_ptr->SetNearZ(m_nearZ[3]);
            int32_t id2 = m_owner->m_localId;
            Engine::Get()->GetCameraSystem()->GetCameraByViewport(id2).m_ptr->SetFarZ(m_farZ[3]);
        }
    }
    m_nearZ[2] = m_nearZ[3];
    m_nearZ[1] = m_nearZ[3];
    m_nearZ[0] = m_nearZ[3];
    m_farZ[2] = m_farZ[3];
    m_farZ[1] = m_farZ[3];
    m_farZ[0] = m_farZ[3];
}

// FUNCTION: DRIVER 0x007B9DE0
void ZapVisualController::DestroyShiftRenderEffect() {
    if (m_shiftRenderEffect.m_ptr != 0) {
        m_shiftRenderEffect.Release();
        m_shiftRenderEffect.m_ptr = 0;
    }
}

// FUNCTION: DRIVER 0x007BAC40
bool PlayerZapState::StepRequestedLevelDown() {
    ZapLevel prev = m_requestedLevel;
    --m_requestedLevel;
    if (m_owner->m_settings.m_levels[m_requestedLevel.m_value].m_isLockedOrSkipped == 1) {
        ZapLevel cur = m_requestedLevel;
        while (ZapSettings_GetLevelPtr(m_owner->m_settings, cur.m_value)->m_isLockedOrSkipped == 1 &&
               ZapSettings_GetLevelPtr(m_owner->m_settings, cur.m_value)->m_canZoomIn == 1 &&
               ZapLevel::IsValidValue(cur.m_value)) {
            --cur;
        }
        m_requestedLevel = cur;
        if (m_owner->m_settings.m_levels[cur.m_value].m_isLockedOrSkipped == 1) {
            m_requestedLevel = prev;
        }
    }
    return prev != m_requestedLevel;
}

// FUNCTION: DRIVER 0x007BB150
void PlayerZapState::SetCurrentLevel(ZapLevel level) {
    m_owner->GetCallbackMgr()->OnLeaveLevel(m_currentLevel);
    m_currentLevel = level;
    m_transitionProgress = 1.0f;
    m_owner->GetCallbackMgr()->OnArriveLevel0(level, WeakHandle<GameVehicle>(), false, false, false);
    m_owner->m_visualController.OnLevelChanged_UpdateClipPlanes(m_currentLevel, m_requestedLevel);
}

inline PlayerZapState::~PlayerZapState() {}

// FUNCTION: DRIVER 0x007BB850
PlayerZapState *PlayerZapState::ScalarDeletingDtor(uint8_t flags) {
    this->PlayerZapState::~PlayerZapState();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007BB880
ZapLevel ZapLevel::operator++() {
    int32_t v = m_value;
    int32_t oldVal = v++;
    ZapLevel old(oldVal);
    if (IsValidValue(v)) {
        *this = ZapLevel(v);
    }
    return old;
}

// FUNCTION: DRIVER 0x007BBAA0
bool ZapVehicleListMgr::RemoveLockedVehicle(GameVehicle *veh, bool8_t skipUnregister) {
    uint32_t prevCount = m_lockedPool.Size();
    m_lockedPool.Remove(veh);
    bool removed = (prevCount == m_lockedPool.Size() + 1);
    if (!skipUnregister && removed) {
        veh->UnregisterDeletionListener(this, 0);
    }
    return removed;
}

// FUNCTION: DRIVER 0x007BBAF0
bool ZapVehicleListMgr::RemoveUnlockedVehicle(GameVehicle *veh, bool8_t skipUnregister) {
    uint32_t prevCount = m_unlockedPool.Size();
    m_unlockedPool.Remove(veh);
    bool removed = (prevCount == m_unlockedPool.Size() + 1);
    if (!skipUnregister && removed) {
        veh->UnregisterDeletionListener(this, 0);
    }
    return removed;
}

// FUNCTION: DRIVER 0x007BC070
ZapVehicleListMgr *ZapVehicleListMgr::ScalarDeletingDtor(uint8_t flags) {
    this->ZapVehicleListMgr::~ZapVehicleListMgr();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007BD9C0
void ZapTimeController::SetTimeControlDisabled(bool8_t disabled) {
    m_forceApplySpeed = (m_timeControlDisabled && !disabled) ? 1 : 0;
    m_timeControlDisabled = disabled;
    if (disabled == 1) {
        PlayerZapController *owner = m_owner;
        if (owner->m_transitionMgr.m_state == 1) {
            CameraPtr cam = Engine::GetViewportCamera(owner->m_localId);
            if (cam.m_ptr != 0) {
                Camera *p = cam.m_ptr;
                p->SetPrevMatrix(p->GetMatrix());
            }
        } else {
            Camera *cam = owner->m_zapCamera;
            if (cam != 0) {
                cam->SetPrevMatrix(cam->GetMatrix());
            }
        }
    }
}

// FUNCTION: DRIVER 0x007BDA60
void ZapTimeController::Update() {
    if (m_timeControlDisabled) {
        return;
    }
    ZapLevel cur = m_owner->m_zapState.GetCurrentLevel();
    ZapLevel req = m_owner->m_zapState.GetRequestedLevel();
    m_desiredSimSpeed = 1.0f;
    if (ZapLevel::Zero != cur && ZapLevel::Zero != req) {
        m_desiredSimSpeed = m_slowMotionMultiplier;
    }
    if (ZapLevel::Zero == cur && m_forceSlowMoAtLevel0) {
        m_desiredSimSpeed = m_slowMotionMultiplier;
    }
    if (ZapLevel::Zero == cur && ZapLevel::Zero != req) {
        m_desiredSimSpeed = m_slowMotionMultiplier;
    }
    if (m_forceApplySpeed && ZapLevel::Zero == cur && req == ZapLevel::Zero) {
        m_forceApplySpeed = 0;
    }
    float spd = m_desiredSimSpeed;
    if (!m_timeControlDisabled && (spd != m_appliedSimSpeed || m_forceApplySpeed)) {
        Sim_SetSpeed(spd);
        m_appliedSimSpeed = spd;
    }
    m_forceApplySpeed = 0;
    if (ZapLevel::Zero == cur && ZapLevel::Zero == req && !m_forceSlowMoAtLevel0) {
        SetTimeControlDisabled(1);
    }
}

inline ZapTimeController::~ZapTimeController() {}

// FUNCTION: DRIVER 0x007BDB70
ZapTimeController *ZapTimeController::ScalarDeletingDtor(uint8_t flags) {
    this->ZapTimeController::~ZapTimeController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x004E4080
uint32_t NetMsg_ZapAttackTargetState::Deserialize(const uint8_t *src) {
    m_msgId = src[0];
    uint32_t packed;
    memcpy(&packed, src + 1, sizeof(packed));
    m_targetSnvId = packed >> 22;
    m_stateByte = static_cast<uint8_t>(packed >> 14);
    return 5;
}

// PC 1.04 initial values in .data.
float g_ZapRoadBoundary_YawCheckMaxLevelFloat = 1.20000005f; // 0x00F2E200
float g_ZapRoadTracker_TrackSearchRadius = 10.0f; // 0x00F2E280
float g_ZapRoadTracker_OverlapSearchRadius = 1.0f; // 0x00F2E284

// FUNCTION: DRIVER 0x007B1860 SIZE 7
float *ZapAttackController::GetChargePanDamping() {
    return &m_chargePanDamping;
}

// FUNCTION: DRIVER 0x007BB900 SIZE 13
void ZapVehicleListMgr::SetAllVehiclesLocked(bool8_t locked) {
    m_allVehiclesLockedByDefault = locked;
}

// FUNCTION: DRIVER 0x007B8E60 SIZE 12
int32_t ZapVisualController::HasShiftRenderEffect() const {
    return m_shiftRenderEffect.m_ptr != 0;
}
