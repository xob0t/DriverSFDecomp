#include "zap/ZapCore.h"

// FUNCTION: DRIVER 0x007B18F0
bool ZapAttackController::IsUnblocked() const {
    return m_postAttackCooldownTicks == 0;
}

// FUNCTION: DRIVER 0x007BAA80
ZapLevel PlayerZapState::GetCurrentLevel() const {
    return ZapLevel(m_currentLevel);
}

// FUNCTION: DRIVER 0x007BAA90
ZapLevel PlayerZapState::GetRequestedLevel() const {
    return ZapLevel(m_requestedLevel);
}

// FUNCTION: DRIVER 0x007BBBC0
bool ZapVehicleListMgr::IsChallengeVehicle(GameVehicle *veh) const {
    return m_challengePoolA.Contains(veh);
}

// FUNCTION: DRIVER 0x007BBC30
bool ZapVehicleListMgr::IsLockedVehicle(GameVehicle *veh) const {
    return m_lockedPool.Contains(veh);
}

// FUNCTION: DRIVER 0x007BBC60
bool ZapVehicleListMgr::IsUnlockedVehicle(GameVehicle *veh) const {
    return m_unlockedPool.Contains(veh);
}

// FUNCTION: DRIVER 0x007BD970
void ZapTimeController::ApplySpeed(float speed) {
    if (!m_timeControlDisabled && (speed != m_appliedSimSpeed || m_forceApplySpeed)) {
        Sim_SetSpeed(speed);
        m_appliedSimSpeed = speed;
    }
}

// FUNCTION: DRIVER 0x007C1780
int32_t PlayerZapTransitionMgr::GetResolvedCameraMode() const {
    if (m_overrideCameraType != 10) {
        return m_overrideCameraType;
    }
    return m_savedCameraType;
}

// FUNCTION: DRIVER 0x007C18A0
void PlayerZapTransitionMgr::SetTransitionTargetPoint(const Vec4f *pt, float param) {
    IZapTransitionTask *task = m_activeTask;
    if (task != 0) {
        task->RetargetPoint(pt, param);
    }
}

// FUNCTION: DRIVER 0x007BF8B0
Vec4f ZapCameraTargetController::GetTargetPos() const {
    return m_targetPos;
}

// FUNCTION: DRIVER 0x007BF8D0
void ZapCameraTargetController::SetTargetPos(const Vec4f &pos) {
    m_targetPos = pos;
    m_groundHeightOffset = 0.0f;
}

// FUNCTION: DRIVER 0x007C28E0
GameVehicleHandle ZapTargetSelector::GetTarget() const {
    if (m_overrideVehicle != 0) {
        return GameVehicleHandle(m_overrideVehicle);
    }
    return GameVehicleHandle(m_rayTargetVehicle);
}
