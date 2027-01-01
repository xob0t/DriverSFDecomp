#include "replay/ReplaySFXClient.h"
#include "replay/ReplaySystem.h"
#include <math.h>

class Engine {
public:
    uint8_t         m_pad_000[0x1C];
    IPlatformHost  *m_platformHost;       // +0x1C
    uint8_t         m_pad_020[0x5C];
    SimClock120Hz  *m_simClock120Hz;      // +0x7C
    uint8_t         m_pad_080[0x184];
    SpoolSystem    *m_spoolSystem;        // +0x204
    uint8_t         m_pad_208[0x24];
    ReplaySystem   *m_replaySystem;       // +0x22C
    uint8_t         m_pad_230[0x118];
    CameraSystem   *m_cameraSystem;       // +0x348
    uint8_t         m_pad_34C[0x20];
    ProfileManager *m_profileManager;     // +0x36C
    uint8_t         m_pad_370[0x424];
    VehicleManager *m_gameVehicleManager; // +0x794
};

#define DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(cond, name) typedef char dsf_replay_system_cpp_sa_##name[(cond) ? 1 : -1]
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_simClock120Hz) == 0x7C, Engine_m_simClock120Hz);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, Engine_m_spoolSystem);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_replaySystem) == 0x22C, Engine_m_replaySystem);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, Engine_m_cameraSystem);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_profileManager) == 0x36C, Engine_m_profileManager);
DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT(offsetof(Engine, m_gameVehicleManager) == 0x794, Engine_m_gameVehicleManager);
#undef DSF_REPLAY_SYSTEM_CPP_STATIC_ASSERT

inline VehicleManager *GetGameVehicleManager() {
    return GetEngineSingleton()->m_gameVehicleManager;
}

inline CameraSystem *GetCameraSystem() {
    return GetEngineSingleton()->m_cameraSystem;
}

// FUNCTION: DRIVER 0x00738080
void ReplaySystem::TrimClipEnd(float endTime) {
    if (endTime < 0.0f) {
        endTime = m_playbackTime;
    }
    SetTrimEndSeekIndexForTime(endTime);
    ReplayStreamHeader *header = (m_activeStream != 0) ? &m_activeStream->m_headerPage.m_header : 0;
    if (header != 0) {
        m_directorTrack.DeserializeRecordedEntries(
            header->m_metadataPayload,
            header->m_seekPoints[0].m_timeKey
        );
    }
    m_directorTrack.TrimStart(GetActiveStartTime());
    m_directorTrack.TrimEnd(GetActiveEndTime());
}

// FUNCTION: DRIVER 0x00738160
void ReplaySystem::ReleaseSaveBuffer() {
    m_saveCompleteFlag = 0;
    m_saveBufferRef.Reset();
    m_saveTargetSlot = -1;
}

// FUNCTION: DRIVER 0x00738350
bool ReplaySystem::ConsumeSavedBuffer(ReplaySaveBufferRef &outRef) {
    if (!m_saveCompleteFlag) {
        outRef.Reset();
        return false;
    }
    outRef.Assign(m_saveBufferRef.m_ptr);
    ReleaseSaveBuffer();
    return true;
}

// FUNCTION: DRIVER 0x007389B0
bool __cdecl ReplaySystem::HasValidLiveReplay() {
    Engine *engine = GetEngineSingleton();
    ReplaySystem *sys = engine->m_replaySystem;
    if (sys != 0 && sys->m_mode == 1) {
        // Keep the load at 0x00E2989C separate from the identical speed preset at 0x00E29F34.
        static const volatile float kMinLiveReplaySeconds = 2.0f;
        return sys->GetActiveDuration() > kMinLiveReplaySeconds;
    }
    char sanitized[1024];
    char path[1024];
    ProfilePath_SanitizeTrailingDot(sanitized, 0x400, engine->m_profileManager->GetName()->c_str());
    Game_Snprintf(path, 0x400, g_ReplayLiveFileFormat, sanitized);
    int handle = FileLayer_Open(path, 0);
    if (handle != -1) {
        bool valid = FileLayer_GetSize(handle) > 0x23620;
        FileLayer_Close(handle);
        return valid;
    }
    return false;
}

// FUNCTION: DRIVER 0x00738A90
void __cdecl ReplaySystem::InvalidateLiveReplayFile() {
    Engine *engine = GetEngineSingleton();
    ReplaySystem *sys = engine->m_replaySystem;
    if (sys == 0 || sys->m_mode != 1) {
        char sanitized[1024];
        char path[1024];
        ProfilePath_SanitizeTrailingDot(sanitized, 0x400, engine->m_profileManager->GetName()->c_str());
        Game_Snprintf(path, 0x400, g_ReplayLiveFileFormat, sanitized);
        int handle = FileLayer_Open(path, 1);
        if (handle != -1) {
            FileLayer_Close(handle);
        }
    }
}

// FUNCTION: DRIVER 0x00738B30
float ReplaySystem::GetPrevSeekTime(float time, bool inclusive) const {
    if (m_activeStream == 0 || GetActiveSeekPointCount() < 2) {
        if (GetEngineSingleton()->m_platformHost->IsLoggingEnabled()) {
            ReplayLog_WriteError(
                "",
                "ReplaySystem: (!m_Stream || GetActiveSeekPointCount() < 2) in System::GetPrevSeekTime(float time, bool inclusive) const"
            );
        }
        return 0.0f;
    }
    const ReplaySeekPoint *best = &m_activeStream->m_headerPage.m_header.m_seekPoints[m_trimStartSeekIdx];
    uint32_t endIdx = m_trimEndSeekIdx;
    for (uint32_t i = m_trimStartSeekIdx + 1; i <= endIdx; ++i) {
        const ReplaySeekPoint *pt = &GetActiveStreamHeader()->m_seekPoints[i];
        if ((inclusive ? (pt->m_timeKey <= time) : (pt->m_timeKey < time)) && pt->m_timeKey > best->m_timeKey) {
            best = pt;
        }
    }
    return best->m_timeKey;
}

// FUNCTION: DRIVER 0x00738C10
float ReplaySystem::GetNextSeekTime(float time, bool inclusive) const {
    if (m_activeStream == 0 || GetActiveSeekPointCount() < 2) {
        if (GetEngineSingleton()->m_platformHost->IsLoggingEnabled()) {
            ReplayLog_WriteError(
                "",
                "ReplaySystem: (!m_Stream || GetActiveSeekPointCount() < 2) in System::GetNextSeekTime(float time, bool inclusive) const"
            );
        }
        return 0.0f;
    }
    uint32_t endIdx = m_trimEndSeekIdx;
    uint32_t startIdx = m_trimStartSeekIdx;
    const ReplaySeekPoint *best = &m_activeStream->m_headerPage.m_header.m_seekPoints[endIdx];
    for (uint32_t i = startIdx; i < endIdx; ++i) {
        const ReplaySeekPoint *pt = &GetActiveStreamHeader()->m_seekPoints[i];
        if ((inclusive ? (pt->m_timeKey >= time) : (pt->m_timeKey > time)) && pt->m_timeKey < best->m_timeKey) {
            best = pt;
        }
    }
    return best->m_timeKey;
}

// FUNCTION: DRIVER 0x00738CE0
float ReplaySystem::GetCurrentTime() const {
    if (m_mode == 2) {
        return m_playbackTime;
    }
    return static_cast<float>(GetEngineSingleton()->m_simClock120Hz->m_tickCount120Hz) * (1.0f / 120.0f) - m_recordTimeOrigin;
}

// FUNCTION: DRIVER 0x00738D20
bool ReplaySystem::IsReadyForPlaybackTick() {
    if (m_mode != 0) {
        return !(m_activeStream != 0 &&
                 (!IsAnyClientSpooling() ||
                  (m_activeStream->m_reachedEndOfStream && m_activeStream->m_pendingIOBytes == 0)) &&
                 GetEngineSingleton()->m_spoolSystem->IsStalled() != 0 &&
                 (m_seekState == 0 || (m_seekState == 3 && m_gameStateClient.m_seekSpoolPending == 0)));
    }
    return false;
}

// TODO(match): DRIVER 0x00738DA0 (currently fz=94.6% in spike)

// TODO(match): DRIVER 0x00738E30 (currently fz=79.5% in spike)

// FUNCTION: DRIVER 0x00738EB0
void ReplaySystem::WriteSyncMarkerEvent() {
    float curTime = GetCurrentTime();
    m_activeStream->WriteEvent(0x0B, true, curTime, 0, 0);
}

// TODO(match): DRIVER 0x00739CB0 (currently fz=90.3% in spike)

// FUNCTION: DRIVER 0x0073A720
void ReplaySystem::SetRecordingPaused(bool8_t paused) {
    if (m_mode == 1) {
        if (paused) {
            if (m_pauseRefCount == 0) {
                PauseRecordingInternal();
            }
            ++m_pauseRefCount;
        } else {
            --m_pauseRefCount;
            if (m_pauseRefCount == 0) {
                ResumeRecordingInternal();
            }
        }
    }
}

// FUNCTION: DRIVER 0x0073B230
void ReplaySystem::RestartLiveRecording() {
    ReplayRecordedCamEntry lastEntry = m_directorTrack.m_recordedEntries.m_sentinel.prev->value;
    bool8_t wasScripted = m_directorTrack.m_scriptedCamActive;
    uint32_t savedPauseCount = m_pauseRefCount;
    SetMode(0);
    SetMode(1);
    if (savedPauseCount > 0) {
        PauseRecordingInternal();
        m_pauseRefCount = savedPauseCount;
    }
    m_directorTrack.RecordCameraModeChange(lastEntry.m_camMode);
    if (wasScripted) {
        m_directorTrack.StartScriptedCamera();
    }
}

// FUNCTION: DRIVER 0x0073B4F0
float ReplaySystem::GetActiveDuration() const {
    return GetActiveEndTime() - GetActiveStartTime();
}

// FUNCTION: DRIVER 0x0073BAB0
void ReplayCamera::SetPrimaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1) {
    m_primaryKf0 = *kf0;
    m_primaryKf1 = *kf1;
}

// FUNCTION: DRIVER 0x0073BAE0
void ReplayCamera::SetSecondaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1) {
    m_secondaryKf0 = *kf0;
    m_secondaryKf1 = *kf1;
}

// FUNCTION: DRIVER 0x0073BB10
void ReplayCamera::RequestSnapCut() {
    m_snapPrevTransform = 1;
}

// TODO(match): DRIVER 0x0073C3C0 (currently fz=88.0% in spike)

// FUNCTION: DRIVER 0x0073C4D0
void ReplayCamera::UpdateFreeCam(float dt) {
    (void)dt;
    if (m_currentCamera != 0 && m_mode == 7) {
        m_freeCamController.Update();
        ApplyTransform(&m_freeCamController.m_worldMatrix, m_freeCamController.m_fov);
    }
}

static inline float MinF(float a, float b) {
    return (a < b) ? a : b;
}

static inline float MaxF(float a, float b) {
    return (a > b) ? a : b;
}

// FUNCTION: DRIVER 0x0073D2E0
float __cdecl ReplayMath_InverseLerpClamped(float minVal, float maxVal, float value) {
    float t;
    if (maxVal == minVal) {
        t = 0.0f;
    } else {
        t = (value - minVal) / (maxVal - minVal);
    }
    return MaxF(0.0f, MinF(1.0f, t));
}

// FUNCTION: DRIVER 0x0073D380
int32_t __cdecl ReplayDirector_QuantizeSpeedPreset(float speed) {
    static const float kPresets[6] = { 1.0f, 4.0f, 2.0f, 0.5f, 0.25f, 0.1f };
    int best = 0;
    float bestDiff = fabsf(kPresets[0] - speed);
    for (int i = 1; i < 6; ++i) {
        float diff = fabsf(kPresets[i] - speed);
        if (diff < bestDiff) {
            best = i;
            bestDiff = diff;
        }
    }
    return best;
}

const char *g_ReplayLiveFileFormat = "HDD:%s\\replays\\dng.replay"; // 0x00F28AA4

// FUNCTION: DRIVER 0x007379D0
bool ReplaySystem::IsAnyClientSpooling() {
    if (m_mode == 2) {
        for (ReplayClientMapNode *node = m_clientListHead; node != 0; node = node->m_iterNext) {
            if (node->m_client->IsSpooling()) {
                return true;
            }
        }
    }
    return m_trafficSpoolerTracker.IsBusyBool();
}

// FUNCTION: DRIVER 0x00737A10
bool ReplaySystem::IsAnyClientPending() {
    if (m_mode == 2) {
        for (ReplayClientMapNode *node = m_clientListHead; node != 0; node = node->m_iterNext) {
            if (node->m_client->IsPending()) {
                return true;
            }
        }
    }
    return m_trafficSpoolerTracker.IsBusyBool();
}

#include "camera/CameraSystemService.h"
#include "common/ServiceSlotRef.h"

static inline ServiceSlotRef<CameraSystem> GetCameraSystemRef() {
    ServiceSlotRef<CameraSystem> ref;
    ref.ptr = GetEngineSingleton()->m_cameraSystem;
    return ref;
}

// FUNCTION: DRIVER 0x0073C790
void ReplayCamera::DestroyActiveCamera() {
    if (m_currentCamera != 0) {
        m_currentCamera = 0;
        GetCameraSystemRef()->DeleteCamera(m_cameraHandle);
    }
    g_ReplayCameraNonBumperFlag = 1;
    m_snapPrevTransform = 0;
}

// FUNCTION: DRIVER 0x0073CC00
ReplayCamera::~ReplayCamera() { DestroyActiveCamera(); }

// FUNCTION: DRIVER 0x0073E850
void ReplayDirectorTrack::StartScriptedCamera() {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        RecordCameraModeChange(9);
        m_scriptedCamActive = 1;
    }
}

// FUNCTION: DRIVER 0x0073E890
void ReplayDirectorTrack::StopScriptedCamera() {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        m_scriptedCamActive = 0;
        SetOverrideCameraState(m_shiftOrCutsceneCamOverride, true);
    }
}

uint8_t g_ReplayCameraNonBumperFlag = 1; // 0x00F3CFE8

namespace {
struct ReplayBoolEvent { uint32_t kind; bool8_t value; };
struct ReplayWordEvent { uint32_t kind; uint32_t value; };
struct ReplayFloatEvent { uint32_t kind; float value; };
struct ReplaySoundEvent { uint32_t kind; ReplaySoundReplace sound; };

typedef char assert_replay_flag_event_size[sizeof(ReplayBoolEvent) == 8 ? 1 : -1];
typedef char assert_replay_id_event_size[sizeof(ReplayWordEvent) == 8 ? 1 : -1];
typedef char assert_replay_density_event_size[sizeof(ReplayFloatEvent) == 8 ? 1 : -1];
typedef char assert_replay_sound_event_size[sizeof(ReplaySoundEvent) == 16 ? 1 : -1];
}

// FUNCTION: DRIVER 0x00751340
void ReplayPedestrianClient::RecordSetDensityMultiplier(float value) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayFloatEvent event;
        event.kind = 0;
        event.value = value;
        stream->WriteEvent(8, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x007513B0
void ReplayPedestrianClient::RecordSetBoolFlag1(bool8_t enabled) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayBoolEvent event;
        event.kind = 1;
        event.value = enabled != 0;
        stream->WriteEvent(8, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00751420
void ReplayPedestrianClient::RecordSetBoolFlag2(bool8_t enabled) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayBoolEvent event;
        event.kind = 2;
        event.value = enabled != 0;
        stream->WriteEvent(8, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00751490
void ReplayPedestrianClient::RecordSetBoolFlag3(bool8_t enabled) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayBoolEvent event;
        event.kind = 3;
        event.value = enabled != 0;
        stream->WriteEvent(8, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00751500
void ReplayPedestrianClient::RecordSetBoolFlag4(bool8_t enabled) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayBoolEvent event;
        event.kind = 4;
        event.value = enabled != 0;
        stream->WriteEvent(8, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00753A80
void ReplaySFXClient::RecordDestroyBlastCloud(int32_t cloudId) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayWordEvent event;
        event.kind = 3;
        event.value = cloudId;
        stream->WriteEvent(9, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00753B80
void ReplaySFXClient::RecordStopBlastCloud(int32_t cloudId) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayWordEvent event;
        event.kind = 5;
        event.value = cloudId;
        stream->WriteEvent(9, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00753BF0
void ReplaySFXClient::RecordClearAllBlastClouds() {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        uint32_t event = 7;
        stream->WriteEvent(9, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00753C50
void ReplaySFXClient::RecordSoundReplace(const ReplaySoundReplace *sound) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplaySoundEvent event;
        event.kind = 8;
        event.sound = *sound;
        stream->WriteEvent(9, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}

// FUNCTION: DRIVER 0x00753CD0
void ReplaySFXClient::RecordSoundResetReplace(uint32_t value) {
    ReplaySystem *sys = GetEngineSingleton()->m_replaySystem;
    if (sys->m_mode == 1 && !(sys->m_pauseRefCount > 0)) {
        ReplayStream *stream = sys->m_activeStream;
        ReplayWordEvent event;
        event.kind = 9;
        event.value = value;
        stream->WriteEvent(9, true, sys->GetCurrentTime(), &event, sizeof(event));
    }
}
