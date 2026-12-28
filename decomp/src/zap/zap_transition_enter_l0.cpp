#include "zap/ZapTransitionEnterL0.h"

// FUNCTION: DRIVER 0x007C1790
void ZapCallbackHelper::EmitCallbackOnZapToVehicle(GameVehicle *veh, bool8_t showPreview) {
    lua_getfield(g_lua_State, -10002, "CallbackOnZapToVehicle");
    lua_createtable(g_lua_State, 0, 0);
    lua_pushstring(g_lua_State, "GameVehicle");
    Lua_PushGameVehicle(g_lua_State, GameVehicleHandleCopy(veh));
    lua_rawset(g_lua_State, -3);
    lua_pushstring(g_lua_State, "ShowPreview");
    if (showPreview == 0) {
        lua_pushinteger(g_lua_State, 0);
    } else {
        lua_pushinteger(g_lua_State, 1);
    }
    lua_rawset(g_lua_State, -3);
    lua_pushstring(g_lua_State, "localID");
    lua_pushinteger(g_lua_State, m_owner->m_localId);
    lua_rawset(g_lua_State, -3);
    Lua_PCall(g_lua_State, 1, 0, 1);
}

// FUNCTION: DRIVER 0x007C2020
void PlayerZapTransitionMgr::CreateEnterLevel0Task(
    GameVehicleHandle targetVeh,
    bool8_t isZapReturn,
    bool8_t flag4,
    bool8_t isLongDistance,
    bool8_t isTwoPhaseLongZap,
    bool8_t flag6,
    float param8) {
    ResetForNewTask();
    ZapTransitionTask_EnterLevel0 *task = ClassFactory_CreateTask<ZapTransitionTask_EnterLevel0>(0xC2);
    Vec4Vector zero;
    task->Init(m_owner, targetVeh, flag4, isZapReturn, flag6, isLongDistance, isTwoPhaseLongZap, 0, &zero.value, param8);
    m_activeTask = reinterpret_cast<IZapTransitionTask *>(task);
}

// FUNCTION: DRIVER 0x007C2140
void PlayerZapTransitionMgr::Dispatch(const ZapLevel &fromLevel, const ZapLevel &toLevel) {
    m_owner->m_eventDispatcher.EmitTransitionStarted();
    m_owner->m_zapState.UpdateTransitionMetrics();
    if (g_ZapLevel_Zero == toLevel) {
        GameVehicleHandle target = m_owner->m_targetSelector.GetTarget();
        m_owner->m_targetSelector.SetTarget(GameVehicleHandleCopy(0), false);
        CreateEnterLevel0Task(target, 0, 0, 0, 0, 0, FLT_MAX);
        m_owner->m_eventDispatcher.OnArriveLevel0(g_ZapLevel_Zero, target, 0, 0, 0);
        return;
    }
    if (g_ZapLevel_Zero == fromLevel) {
        float param = m_owner->m_settings.m_leaveLevel0Param;
        if (g_ZapLevel_Six == toLevel) {
            param = m_owner->GetLevelSettings(toLevel)->m_transitionTime14;
        }
        if (g_ZapLevel_Seven == toLevel) {
            param = m_owner->GetLevelSettings(toLevel)->m_transitionTime14;
        }
        CreateLeaveLevel0Task(param);
        return;
    }
    if (g_ZapLevel_Five == toLevel) {
        CreateEnterLevel5Task();
        return;
    }
    if (g_ZapLevel_Five == fromLevel) {
        CreateLeaveLevel5Task();
        return;
    }
    CreateStandardTask();
}

// FUNCTION: DRIVER 0x007C2BF0
void ZapTargetSelector::ClearTargets() {
    m_targetDirty = 0;
    if (m_rayTargetVehicle != 0) {
        m_rayTargetVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
    }
    ClearSlot(m_rayTargetVehicle);
    if (m_candidateVehicle != 0) {
        m_candidateVehicle->UnregisterDeletionListener(ActiveLifeListenerArg<DeletionListenerPtr>(this), 0);
    }
    m_candidateVehicle = 0;
    m_candidateDwellTime = 0.0f;
}

// FUNCTION: DRIVER 0x007C5410
void ZapTransitionTask_LeaveLevel0::StepCameraPitch(float cur, float target, float duration) {
    if (m_useEaseInT8 != 0) {
        float t = m_elapsedTime / m_duration;
        ZapCamera *cam = m_owner->m_zapCamera;
        float t4 = t * t * t * t;
        cam->m_param4BC = (target - m_startCameraParam4BC) * (t4 * t4) + m_startCameraParam4BC;
        cam->m_flag4E4 = 1;
        return;
    }
    if (fabsf(target - cur) > 0.01f && duration > 0.001f) {
        ZapCamera *cam = m_owner->m_zapCamera;
        cam->m_param4BC = ((target - cur) / duration) * (1.0f / 120.0f) + cur;
        cam->m_flag4E4 = 1;
        return;
    }
    ZapCamera *cam = m_owner->m_zapCamera;
    cam->m_param4BC = target;
    cam->m_flag4E4 = 1;
}

// FUNCTION: DRIVER 0x007C5E00
void ZapTransitionTask_Standard::StepHeight(float cur, float target, float scale) {
    float diff = fabsf(cur - target);
    if (diff > 1.0f) {
        float dir = (target > cur) ? 1.0f : -1.0f;
        float rate = g_ZapStandardTransitionGain * diff;
        float maxRate = m_owner->m_settings.m_angleRateClamp;
        if (rate > maxRate) {
            rate = maxRate;
        }
        if (rate < 0.0f) {
            rate = 0.0f;
        }
        m_owner->m_cameraHeightController.m_baseHeight = rate * dir * scale * (1.0f / 120.0f) + cur;
        return;
    }
    m_owner->m_cameraHeightController.m_baseHeight = target;
}

// FUNCTION: DRIVER 0x007C5EA0
void ZapTransitionTask_Standard::StepCameraPitch(float cur, float target, float scale) {
    float diff = fabsf(cur - target);
    float dir = (target > cur) ? 1.0f : -1.0f;
    float rate = g_ZapStandardTransitionGain * diff;
    float maxRate = m_owner->m_settings.m_angleRateClamp;
    if (rate > maxRate) {
        rate = maxRate;
    }
    if (rate < 0.0f) {
        rate = 0.0f;
    }
    ZapCamera *cam = m_owner->m_zapCamera;
    cam->m_param4BC = rate * dir * scale * (1.0f / 120.0f) + cur;
    cam->m_flag4E4 = 1;
}

// FUNCTION: DRIVER 0x007C6A10
void ZapCameraTargetController::StartPointTracking(const Vec4f &pt, float duration) {
    m_lerpTargetPos = pt;
    m_lerpStartPos = GetTargetPos();
    m_lerpDuration = duration;
    m_lerpElapsed = 0.0f;
    m_mode = 3;
}

// FUNCTION: DRIVER 0x007C6A90
void ZapTransitionTask_EnterLevel0::RetargetPoint(const Vec4f *pt, float yawRad) {
    if (m_isPointTracking != 0 && m_targetVehicle == 0) {
        m_owner->m_cameraTargetController.StartPointTracking(*pt, 0.0f);
        m_owner->m_zapCamera->SetTargetVec(*pt);
        m_owner->m_cameraTargetController.SetTargetPos(*pt);
        if (yawRad < FLT_MAX) {
            m_owner->m_yawController.SetEnabled(true);
            m_owner->m_yawController.StartTimedTransition(yawRad, 0.0f);
        }
        m_owner->SyncCameraAndGroundHeight();
        m_owner->m_cameraTargetController.m_velocity.value = Vec4MakeZero();
        m_owner->m_cameraTargetController.SyncGroundHeight();
    }
}

// FUNCTION: DRIVER 0x007C6BB0
ZapTransitionTask_EnterLevel0::ZapTransitionTask_EnterLevel0()
    : m_isLongDistance(0)
    , m_useEasedCurve(0)
    , m_useFastZapNonResidentFx(0)
    , m_isTwoPhaseLongZap(0)
    , m_useSplinePath(1)
    , m_phase2Active(0)
    , m_splinePathObj(0)
    , m_vehicleTracker6A(0)
    , m_fieldB0(0.0f)
    , m_fieldB4(0.0f)
    , m_fieldB8(0.0f)
    , m_fieldBC(0.0f)
    , m_fieldC0(0.0f)
    , m_fieldD4(0)
    , m_isZapReturn(0)
    , m_sourceVehicleHidden(0)
    , m_zapInputDisabled(0)
    , m_screenFadeActive(0)
    , m_savedHudVisFlag(0)
    , m_abortHandled(0)
    , m_isAborted(0) {}

// FUNCTION: DRIVER 0x007C8770
void ZapTransitionTask_EnterLevel0::ReleasePathResources() {
    if (m_pathQueryHandle != -1) {
        AIManager *aiMgr = GetEngine()->m_aiManager;
        if (aiMgr != 0) {
            aiMgr->m_highLevelRouteManager.CancelRequest(m_pathQueryHandle.Ptr());
        }
        m_pathQueryHandle = -1;
    }
    if (m_splinePathObj != 0) {
        AIRoute *route = m_splinePathObj;
        int32_t classId = ClassFactory_ClassOf(route);
        if (classId != 0x5B) {
            route->Clear();
            ClassFactory_FreeObject(classId, route);
        } else {
            if (route != 0) {
                route->Clear();
                GameAllocator_Free(route);
            }
        }
        m_splinePathObj = 0;
    }
    if (m_vehicleTracker6A != 0) {
        m_vehicleTracker6A->Stop();
        ClassFactory_DestroyObject(m_vehicleTracker6A);
        m_vehicleTracker6A = 0;
    }
}

// FUNCTION: DRIVER 0x007CA460
RoutePathCallbackHandle::RoutePathCallbackHandle(ZapTransitionTask_EnterLevel0 *p)
    : ptr(p) {}

static inline PointerArgHandle CameraDeletionListenerArg(ZapCameraTargetController *controller) {
    return PointerArgHandle(static_cast<IVehicleDeletionListener *>(controller));
}

// FUNCTION: DRIVER 0x007CA480
void ZapCameraTargetController::SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool8_t stopOnInput) {
    if (m_trackedVehicle != 0) {
        m_trackedVehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
    }
    m_trackedVehicle = vehicle.ptr;
    if (vehicle.ptr != 0) {
        m_trackedVehicle->RegisterDeletionListener(CameraDeletionListenerArg(this), 0);
    }
    m_breakTrackOnInput = stopOnInput;
    m_mode = 1;
}

// FUNCTION: DRIVER 0x007CA510
ZapTransitionTask_EnterLevel0 *ZapTransitionTask_EnterLevel0::ScalarDeletingDtor(uint8_t flags) {
    this->ZapTransitionTask_EnterLevel0::~ZapTransitionTask_EnterLevel0();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007CA5B0
ZapTransitionTask_EnterLevel0Base::ZapTransitionTask_EnterLevel0Base()
    : m_targetVehicle(0)
    , m_sourceVehicle(0)
    , m_targetCamera(0)
    , m_isFinalized(0)
    , m_transitionOverEmitted(0)
    , m_isComplete(0)
    , m_durationSec(0.0f)
    , m_curveInputOffset(0.0f)
    , m_curveEvalOffset(0.0f)
    , m_curveInputScale(1.0f)
    , m_curveEvalScale(1.0f)
    , m_startCameraFov(0.0f)
    , m_isPointTracking(0)
    , m_useDelayedRotBlend(0)
    , m_rotBlendStarted(0)
    , m_rotBlendDelaySec(0.0f)
    , m_rotBlendStartT(0.0f)
    , m_rotBlendInvSpan(1.0f)
    , m_savedSlowMoMult(1.0f)
    , m_restorePlayerFlag450(0)
    , m_elapsedSec(0.0f) {}

// FUNCTION: DRIVER 0x007CA640
void ZapTransitionTask_EnterLevel0Base::InitDefault(PlayerZapController *owner) {
    Vec4Vector zero;
    InitExtended(owner, GameVehicleHandleCopy(0), 0, 0, 0, 0, &zero.value, FLT_MAX);
}

// FUNCTION: DRIVER 0x007CA6B0
bool ZapTransitionTask_EnterLevel0Base::IsCameraInsideTargetVehicle() {
    if (m_targetVehicle != 0 && m_isPointTracking == 0) {
        if (m_owner->m_transitionMgr.GetResolvedCameraMode() != 1 &&
            m_owner->m_transitionMgr.GetResolvedCameraMode() != 10) {
            return m_owner->IsCameraInsideVehicleBounds(m_transitionCameraHandle, m_targetVehicle);
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x007CA730
void ZapTransitionTask_EnterLevel0Base::CleanupTransitionCamera() {
    if (m_isPointTracking == 0) {
        Camera *targetCam = m_targetCamera;
        if (targetCam != 0) {
            CameraController *camCtrl = GetEngine()->m_cameraController;
            camCtrl->DeleteCamera(targetCam->GetHandle());
            ClearSlot(m_targetCamera);
            m_owner->m_timeController.m_forceSlowMoAtLevel0 = 0;
            return;
        }
    }
    bool needDelete = true;
    if (m_owner->m_zapCamera != 0) {
        needDelete = (m_owner->m_zapCamera->GetHandle() != m_transitionCameraHandle);
    }
    if (needDelete) {
        GetEngine()->m_cameraController->DeleteCamera(m_transitionCameraHandle);
    }
    ZapCamera *zapCam = m_owner->m_zapCamera;
    if (zapCam != 0) {
        zapCam->vslot8(m_owner->m_localId);
    }
}

// FUNCTION: DRIVER 0x007CAE40
ZapTransitionTask_EnterLevel0Base::~ZapTransitionTask_EnterLevel0Base() {
    if (m_isFinalized == 0) {
        CleanupTransitionCamera();
        if (m_targetVehicle != 0) {
            m_targetVehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
            ClearSlot(m_targetVehicle);
            m_owner->m_transitionMgr.SetAttachedVehicle(0);
        }
        if (m_sourceVehicle != 0) {
            m_sourceVehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
            m_sourceVehicle = 0;
        }
        if (m_isPointTracking != 0) {
            m_owner->m_roadBoundaryController.m_flag1C = 0;
        }
        m_isFinalized = 1;
    }
}

// FUNCTION: DRIVER 0x007CB940
ZapTransitionTask_EnterLevel0Base *ZapTransitionTask_EnterLevel0Base::ScalarDeletingDtor(uint8_t flags) {
    this->ZapTransitionTask_EnterLevel0Base::~ZapTransitionTask_EnterLevel0Base();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x007CC600
void PlayerZapController::SetAllComponentsEnabled(bool enabled) {
    m_roadTracker.SetEnabled(enabled);
    m_inputController.SetEnabled(enabled);
    m_targetSelector.SetEnabled(enabled);
    m_transitionMgr.SetEnabled(enabled);
    m_zapState.SetEnabled(enabled);
    m_cameraTargetController.SetEnabled(enabled);
    m_visualController.SetEnabled(enabled);
    m_yawController.SetEnabled(enabled);
    m_cameraHeightController.SetEnabled(enabled);
    m_rollController.SetEnabled(enabled);
    m_vehicleLists.SetEnabled(enabled);
    m_attackController.SetEnabled(enabled);
    m_spawnController.SetEnabled(enabled);
    m_timeController.SetEnabled(enabled);
    m_roadBoundaryController.SetEnabled(enabled);
    m_timeController.SetTimeControlDisabled(!enabled);
    m_targetSelector.m_selectionSuppressed = !enabled;
}

// FUNCTION: DRIVER 0x007CCA40
void PlayerZapController::EnterZapLevel(ZapLevel level) {
    ZapLevel prev = m_zapState.GetRequestedLevel();
    m_zapState.RequestLevel(level);
    if (m_zapCamera == 0 && level != g_ZapLevel_Zero) {
        m_transitionMgr.CameraHandoff();
    }
    m_eventDispatcher.OnLevelChanged(prev, level);
}

// FUNCTION: DRIVER 0x007CCAE0
void PlayerZapController::SyncCameraAndGroundHeight() {
    bool8_t savedFlag = 0;
    if (m_zapCamera != 0) {
        savedFlag = m_zapCamera->m_lowLevelFlagB;
        m_zapCamera->m_lowLevelFlagB = 0;
        m_zapCamera->SnapFiltersToTarget();
    }
    m_roadTracker.UpdateProjection();
    m_cameraTargetController.SyncGroundHeight();
    if (m_zapCamera != 0) {
        m_zapCamera->m_lowLevelFlagB = savedFlag;
        if (savedFlag != 0) {
            m_roadBoundaryController.ResolveCollision();
        }
        m_zapCamera->Tick();
    }
}

// FUNCTION: DRIVER 0x007CCCD0
PlayerZapController::~PlayerZapController() {
    m_transitionMgr.DestroyActiveTask();
}

// FUNCTION: DRIVER 0x007CCEE0
void PlayerZapController::CaptureCutsceneState(ZapCutsceneStateSnapshot *out) {
    out->m_componentEnabled00 = m_roadTracker.m_enabled;
    out->m_componentEnabled01 = m_inputController.m_enabled;
    out->m_componentEnabled02 = m_targetSelector.m_enabled;
    out->m_componentEnabled03 = m_transitionMgr.m_enabled;
    out->m_componentEnabled04 = m_zapState.m_enabled;
    out->m_componentEnabled05 = m_cameraTargetController.m_enabled;
    out->m_componentEnabled06 = m_visualController.m_enabled;
    out->m_componentEnabled07 = m_yawController.m_enabled;
    out->m_componentEnabled08 = m_cameraHeightController.m_enabled;
    out->m_componentEnabled09 = m_rollController.m_enabled;
    out->m_componentEnabled10 = m_vehicleLists.m_enabled;
    out->m_componentEnabled11 = m_attackController.m_enabled;
    out->m_componentEnabled12 = m_spawnController.m_enabled;
    out->m_componentEnabled13 = m_timeController.m_enabled;
    out->m_componentEnabled14 = m_roadBoundaryController.m_enabled;
    out->m_timeControlDisabled = m_timeController.m_timeControlDisabled;
    out->m_selectionSuppressed = m_targetSelector.m_selectionSuppressed;
    out->m_savedCurrentLevel = m_zapState.GetCurrentLevel();
    out->m_savedRequestedLevel = m_zapState.GetRequestedLevel();
}
