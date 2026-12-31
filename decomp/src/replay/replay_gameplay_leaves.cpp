#include "replay/CollisionBodyData.h"
#include "replay/ReplayLeaves.h"


#include "citylock/GameplayTrackingLeaves.h"
#include "zap/ZapControllerLeaves.h"
#include "audio/AudioEmitter.h"
#include "audio/CommentaryEvent.h"

struct CommentaryEventData {
    char m_eventName[64]; // +0x00..+0x3F (matches decomp/include/audio/CommentaryManagerCore.h)
};

// =========================================================================
// ReplayDirectorHUD (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x006D9810
void ReplayDirectorHUD::SetCurrentSpeed(uint32_t speedIndex) {
    *m_currentSpeedVar = speedIndex;
}

// FUNCTION: DRIVER 0x006D98E0
void ReplayDirectorHUD::SetUploadProgressKB(uint32_t currentKB, uint32_t totalKB) {
    const float kInv1024 = 1.0f / 1024.0f;
    if (m_uploadCurrentMB != 0) {
        *m_uploadCurrentMB = static_cast<float>(static_cast<int32_t>(currentKB)) * kInv1024;
    }
    if (m_uploadTotalMB != 0) {
        *m_uploadTotalMB = static_cast<float>(static_cast<int32_t>(totalKB)) * kInv1024;
    }
}

// FUNCTION: DRIVER 0x006D9D30
void ReplayDirectorHUD::SetLeftStickIconVisible(bool8_t visible) {
    if (m_leftStickIconVar != 0) {
        *m_leftStickIconVar = (visible != 0);
    }
}

// FUNCTION: DRIVER 0x006D9D80
void ReplayDirectorHUD::SetRightStickIconVisible(bool8_t visible) {
    if (m_rightStickIconVar != 0) {
        *m_rightStickIconVar = (visible != 0);
    }
}

// =========================================================================
// CommentaryEvent (1 function VA, emits both CommentaryEvent & CommentaryEventExtern)
// =========================================================================

// FUNCTION: DRIVER 0x00730F50
const char *CommentaryEvent::GetName() const {
    return m_data->m_eventName;
}

const char *CommentaryEventExtern::GetName() const {
    return m_data->m_eventName;
}

// =========================================================================
// ReplaySystemFull & ReplaySystem (5 functions)
// =========================================================================

// FUNCTION: DRIVER 0x00737090
void ReplaySystemFull::SetPlaybackSpeed(float speed) {
    m_system.m_playbackSpeed = speed;
}

// FUNCTION: DRIVER 0x00737930
float ReplaySystemFull::GetClipStartTime() const {
    if (m_system.m_activeStream != 0 && m_system.GetActiveSeekPointCount() != 0) {
        return m_system.m_activeStream->m_headerPage.m_header.m_seekPoints[m_system.m_trimStartSeekIdx].m_timeKey;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00737960
float ReplaySystemFull::GetClipEndTime() const {
    if (m_system.m_activeStream != 0 && m_system.GetActiveSeekPointCount() != 0) {
        return m_system.m_activeStream->m_headerPage.m_header.m_seekPoints[m_system.m_trimEndSeekIdx].m_timeKey;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00737E70 SIZE 0x6E
void ReplaySystem::SetTrimEndSeekIndexForTime(float targetTime) {
    ReplayStreamHeader *header = (m_activeStream != 0) ? &m_activeStream->m_headerPage.m_header : 0;
    if (GetActiveSeekPointCount() > 2) {
        for (uint32_t i = m_trimStartSeekIdx + 2; i <= m_trimEndSeekIdx; ++i) {
            if (header->m_seekPoints[i].m_timeKey > targetTime &&
                header->m_seekPoints[i - 1].m_timeKey >= targetTime) {
                m_trimEndSeekIdx = i - 1;
                return;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00737F60
ReplaySFXClient *ReplaySystem::FindClientById(uint32_t clientId) {
    ReplayClientHashMap::Iterator it = m_clientMap.find_inline(clientId);
    if (it != m_clientMap.end()) {
        return reinterpret_cast<ReplaySFXClient *>(it.m_node->m_client);
    }
    return 0;
}

// =========================================================================
// ReplayCamera (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x0073C440
void ReplayCamera::ApplyTransform(const Mat44f *mat, float fov) {
    if (m_snapPrevTransform == 0) {
        m_currentCamera->SetPrevMatrix(m_cachedMatrix);
        m_currentCamera->SetPrevFov(m_cachedFov);
    } else {
        m_currentCamera->SetPrevMatrix(*mat);
        m_currentCamera->SetPrevFov(fov);
        m_snapPrevTransform = 0;
    }
    m_currentCamera->SetMatrix(*mat);
    m_currentCamera->SetFov(fov);
    static_cast<Mat44f &>(m_cachedMatrix) = *mat;
    m_cachedFov = fov;
}

// =========================================================================
// ReplayDirectorTrack (4 functions)
// =========================================================================

// FUNCTION: DRIVER 0x0073D520 SIZE 0x176
uint32_t ReplayDirectorTrack::SerializeCustomShots(void *outBuf, float clipStartTime) {
    SerializedDirectorShot *dst = static_cast<SerializedDirectorShot *>(outBuf);
    PoolListNode<DirectorShotRef> *end = reinterpret_cast<PoolListNode<DirectorShotRef> *>(&m_customShots.m_sentinel);
    uint32_t count = 0;
    for (PoolListNode<DirectorShotRef> *it = m_customShots.m_sentinel.next; it != end; it = it->next) {
        if (count >= 128u) {
            break;
        }
        DirectorShot *shot = it->value.m_ptr;
        dst[count].m_startTime50Hz = static_cast<uint16_t>(static_cast<int32_t>((shot->m_startTime - clipStartTime) * 50.0f));
        dst[count].m_duration50Hz = static_cast<uint16_t>(static_cast<int32_t>(shot->m_duration * 50.0f));
        dst[count].m_cameraMode = static_cast<uint8_t>(shot->m_cameraMode);
        dst[count].m_speedPreset = static_cast<uint8_t>(shot->m_speedPreset);
        dst[count].m_cameraOptionFlag = (shot->m_cameraOptionFlag != 0);
        dst[count].m_position = SerializedVec3(shot->m_position.x, shot->m_position.y, shot->m_position.z);
        if (shot->m_lookAtPlayer != 0) {
            dst[count].m_orientation = SerializedVec4(0.0f, 0.0f, 0.0f, 0.0f);
        } else {
            dst[count].m_orientation = SerializedVec4(
                shot->m_orientation.x, shot->m_orientation.y, shot->m_orientation.z, shot->m_orientation.w);
        }
        dst[count].m_fov = shot->m_fov;
        ++count;
    }
    return m_customShots.m_count;
}

// FUNCTION: DRIVER 0x0073D6A0
void ReplayDirectorTrack::ResetPlaybackShotState() {
    m_playbackShotPtr = 0;
    m_playbackShotTime = 0;
    m_playbackShotActive = 0;
}

// Forward-declared .rdata float constant (0x00E29F24) keeps VC9 from hoisting 0.02f out of the loop.
// FUNCTION: DRIVER 0x0073E1B0
FloatRange ReplayDirectorTrack::GetShotResizeBounds(DirectorShotRef shot, float clipStart, float clipEnd) {
    FloatRange bounds(clipStart, clipEnd);
    ReplayFixedPoolList<DirectorShotRef, 128>::Iterator shotIt =
        std::find(m_customShots.begin(), m_customShots.end(), shot);
    if (shotIt != m_customShots.end()) {
        if (shotIt != m_customShots.begin()) {
            --shotIt;
            bounds.m_min = (*shotIt)->m_duration + (*shotIt)->m_startTime;
            ++shotIt;
        }
        ++shotIt;
        if (shotIt != m_customShots.end()) {
            bounds.m_max = (*shotIt)->m_startTime;
        }
    }

    ReplayFixedPoolList<ReplayRecordedCamEntry, 2048>::Iterator recIt = m_recordedEntries.begin();
    bool inRestricted = false;
    while (recIt != m_recordedEntries.end()) {
        if (recIt->m_time >= shot->m_startTime) {
            if (inRestricted) {
                bounds.m_min = shot->m_startTime;
            }
            break;
        }
        if (inRestricted && recIt->m_time > bounds.m_min) {
            bounds.m_min = recIt->m_time;
        }
        inRestricted = IsRestrictedCamMode(recIt->m_camMode);
        ++recIt;
    }

    while (recIt != m_recordedEntries.end()) {
        if (recIt->m_time >= bounds.m_max) {
            break;
        }
        if (IsRestrictedCamMode(recIt->m_camMode)) {
            float shotEndTime = shot->m_duration + shot->m_startTime;
            if (shotEndTime > recIt->m_time) {
                bounds.m_max = shotEndTime;
            } else {
                bounds.m_max = recIt->m_time;
            }
            return bounds;
        }
        ++recIt;
    }

    return bounds;
}

// =========================================================================
// ZapController (3 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007AD9E0
bool8_t ZapController::IsInZapOrTransitioning(int32_t playerIdx) {
    return m_players[playerIdx].IsInZapOrTransitioning();
}

// FUNCTION: DRIVER 0x007ADA80
GameVehicleHandle ZapController::GetTargetedGameVehicle(int32_t localId) const {
    return m_players[localId].GetTargetedVehicle();
}

// FUNCTION: DRIVER 0x007ADFB0
void ZapController::InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn) {
    m_players[localId].InjectAutoPilotInput(steer, accel, static_cast<bool8_t>(triggerZapIn));
}

// =========================================================================
// GameplayTracking & SubTrackers (13 functions)
// =========================================================================

// FUNCTION: DRIVER 0x007D7480
GameplayDrivingTracker *GameplaySubTrackers::GetDrivingTracker() {
    return &m_drivingTracker;
}

// FUNCTION: DRIVER 0x007D7490
GameplayZapTracker *GameplaySubTrackers::GetZapTracker() {
    return &m_zapTracker;
}

// FUNCTION: DRIVER 0x007D74B0
GameplayMissionTracker *GameplaySubTrackers::GetMissionTracker() {
    return &m_missionTracker;
}

// FUNCTION: DRIVER 0x007D75C0
const char *GameplayMissionTracker::GetCurrentMissionName() const {
    return (m_hasActiveMission == 0) ? "Freedrive" : m_missionName;
}

// FUNCTION: DRIVER 0x007D75D0
void GameplayMissionTracker::ClearMissionVehicles() {
    ClearMissionVehiclesBody();
}

// FUNCTION: DRIVER 0x007D7630
void GameplayMissionTracker::OnMissionFail() {
    ++m_failCount;
    ClearMissionVehiclesBody();
}

// FUNCTION: DRIVER 0x007D7C90
void GameplayPositionTracker::Reset() {
    m_samples.Clear();
    m_hasPosition = 0;
}

// FUNCTION: DRIVER 0x007D9CD0
void GameplayZapTracker::IncrementImpulseCount() {
    ++m_counters.m_impulseCount;
}

// FUNCTION: DRIVER 0x007D9CE0
void GameplayZapTracker::IncrementZapAttackHitCount() {
    ++m_counters.m_zapAttackHitCount;
}

// FUNCTION: DRIVER 0x007D9CF0
void GameplayZapTracker::IncrementZapAttackMissCount() {
    ++m_counters.m_zapAttackMissCount;
}

// FUNCTION: DRIVER 0x007D9E60
void GameplayZapTracker::IncrementActiveSlotSwitchCount() {
    ++m_counters.m_activeSlotSwitchCount;
}

// FUNCTION: DRIVER 0x007DA0D0
void GameplayZapTracker::IncrementZapAttackLockOnMissCount() {
    ++m_counters.m_zapAttackLockOnMissCount;
}

// FUNCTION: DRIVER 0x007DAD20
void GameplayTracking::MarkQuitReasonDisconnect() {
    m_subTrackers.m_drivingTracker.m_quitReason = 1;
}

// =========================================================================
// AudioEmitter (1 function)
// =========================================================================

// FUNCTION: DRIVER 0x0084CDC0
AkPlayingID AudioEmitter::PostEventSimple(AkUniqueID eventId) {
    return PostEvent(eventId, static_cast<AudioEmitterUserCallback>(0), 0, 5);
}

// FUNCTION: DRIVER 0x007DA0E0
void GameplayZapTracker::ResetMissionCounters() {
    ZapCounterBlock counters;
    counters.m_zapCount = 0;
    counters.m_zapAttackHitCount = 0;
    counters.m_zapAttackMissCount = 0;
    counters.m_swapCount = 0;
    counters.m_activeSlotSwitchCount = 0;
    counters.m_impulseCount = 0;
    counters.m_spawnCount = 0;
    counters.m_totalZapTime = 0;
    counters.m_currentZapTime = 0;
    counters.m_unknown74 = 0;
    counters.m_zapAttackLockOnMissCount = 0;
    counters.m_avgZapInDuration = 0;
    counters.m_avgCameraSpeed = 0;
    counters.m_avgZapDistance = 0;
    counters.m_level1Time = 0;
    counters.m_level2Time = 0;
    counters.m_level3Time = 0;
    counters.m_level4Time = 0;
    counters.m_succeededLevel1 = 0;
    counters.m_cancelledLevel1 = 0;
    counters.m_succeededLevel2 = 0;
    counters.m_cancelledLevel2 = 0;
    counters.m_succeededLevel3 = 0;
    counters.m_cancelledLevel3 = 0;
    counters.m_succeededLevel4 = 0;
    counters.m_cancelledLevel4 = 0;
    counters.m_succeededLevel5 = 0;
    counters.m_cancelledLevel5 = 0;
    counters.m_slot1Hits = 0;
    counters.m_slot2Hits = 0;
    m_counters = counters;
    m_state = 2;
    m_zapInStartTime = 0;
    m_accumZapInDuration[0] = 0;
    m_accumZapInDuration[1] = 0;
    m_accumZapDistance[0] = 0;
    m_accumZapDistance[1] = 0;
}

// FUNCTION: DRIVER 0x007DA1C0
void GameplayZapTracker::Reset() { ResetMissionCounters(); }

// FUNCTION: DRIVER 0x007D8490
void GameplayDrivingTracker::UnregisterCollidedVehicleListener() {
    if (m_lastCollidedVehicle) {
        m_lastCollidedVehicle->UnregisterDeletionListener(
            DeletionListenerPtr(static_cast<IActiveLifeBehaviour *>(this)), 0);
        m_lastCollidedVehicle = 0;
    }
}

// FUNCTION: DRIVER 0x007DA020
void GameplayZapTracker::SnapshotMissionStart() {
    m_cumulativeCounters = m_counters;
    m_accumZapInDuration[1] = 0;
    m_cumulativeCounters.m_avgZapInDuration = 0;
    m_accumZapDistance[1] = 0;
}

// FUNCTION: DRIVER 0x007D9F10
void ZapCounterBlock::SubtractSnapshot(const ZapCounterBlock *s) {
    m_zapCount = s->m_zapCount;
    m_zapAttackHitCount -= s->m_zapAttackHitCount;
    m_zapAttackMissCount -= s->m_zapAttackMissCount;
    m_swapCount -= s->m_swapCount;
    m_impulseCount -= s->m_impulseCount;
    m_spawnCount -= s->m_spawnCount;
    m_slot1Hits -= s->m_slot1Hits;
    m_slot2Hits -= s->m_slot2Hits;
    m_activeSlotSwitchCount -= s->m_activeSlotSwitchCount;
    m_totalZapTime -= s->m_totalZapTime;
    m_currentZapTime -= s->m_currentZapTime;
    m_avgCameraSpeed -= s->m_avgCameraSpeed;
    m_unknown74 -= s->m_unknown74;
    m_zapAttackLockOnMissCount -= s->m_zapAttackLockOnMissCount;
    m_level1Time -= s->m_level1Time;
    m_cancelledLevel1 -= s->m_cancelledLevel1;
    m_level2Time -= s->m_level2Time;
    m_cancelledLevel2 -= s->m_cancelledLevel2;
    m_level3Time -= s->m_level3Time;
    m_cancelledLevel3 -= s->m_cancelledLevel3;
    m_level4Time -= s->m_level4Time;
    m_cancelledLevel4 -= s->m_cancelledLevel4;
    m_succeededLevel1 -= s->m_succeededLevel1;
    m_succeededLevel2 -= s->m_succeededLevel2;
    m_succeededLevel3 -= s->m_succeededLevel3;
    m_succeededLevel4 -= s->m_succeededLevel4;
    m_succeededLevel5 -= s->m_succeededLevel5;
    m_avgZapInDuration = s->m_avgZapInDuration;
    m_avgZapDistance = s->m_avgZapDistance;
}

// FUNCTION: DRIVER 0x007DA060
ZapCounterBlock *GameplayZapTracker::ComputeMissionDelta(ZapCounterBlock *out) const {
    *out = m_counters;
    out->SubtractSnapshot(&m_cumulativeCounters);
    return out;
}

// FUNCTION: DRIVER 0x00757BA0 SIZE 65
CollisionBodyData::CollisionBodyData() {
    bodies[0].enabled = 1;
    bodies[0].scale = 1.0f;
    bodies[0].index = 0xFF;
    bodies[1].enabled = 1;
    bodies[1].scale = 1.0f;
    bodies[1].index = 0xFF;
    flags = 0;
}

// FUNCTION: DRIVER 0x007D7CC0 SIZE 52
GameplayPositionTracker::GameplayPositionTracker() {
    m_samples.Clear();
    m_elapsed = 3.402823466e+38F;
    m_hasPosition = 0;
}

// FUNCTION: DRIVER 0x007D8020 SIZE 17
void GameplayDrivingTracker::SetSeriousCollisionDeltaVThreshold(float threshold) {
    m_seriousCollisionDeltaVThreshold = threshold;
}
