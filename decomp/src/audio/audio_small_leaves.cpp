#include "audio/OutdoorAudioManager.h"
#include "audio/VehicleSoundState.h"
#include "audio/WorldAudioEmitter.h"
#include "audio/AudioSmallLeaves.h"
#include "audio/AudioEmitter.h"

// FUNCTION: DRIVER 0x00543C30
void GameSoundManager::SetSimTimeScale(float scale) {
    if (m_isInitialized != 0 && m_simTimeScale != scale) {
        m_simTimeScale = scale;
    }
}

// FUNCTION: DRIVER 0x005445A0
void GameSoundManager::StopFrontendEvent() {
    if (m_frontendStopEventId != 0) {
        m_audioManager->PostDefaultEvent(m_frontendStopEventId);
        m_frontendStopEventId = 0;
    }
}

// FUNCTION: DRIVER 0x00495AD0
void SubtitleManager::ClearCompletionCallback(SpeechChannel *channel) {
    if (m_completionChannel == channel) {
        m_completionCallback = 0;
        m_completionChannel = 0;
    }
}

// FUNCTION: DRIVER 0x00495740
bool SubtitleManager::IsMovieTrackPlaying(uint32_t trackCrc32) {
    return (m_playbackState == 3) && (m_activeTrackCrc32 == trackCrc32);
}

// FUNCTION: DRIVER 0x00697C80
RenderTargetHandle ShiftRenderOwner::GetPrimaryColorTarget() {
    return m_primaryColorTarget;
}

// FUNCTION: DRIVER 0x0084EA70
void MusicSubController::SetCutsceneDuck(int32_t enable) {
    (void)enable;
}

// FUNCTION: DRIVER 0x0084E400
void MusicManager::Pause(bool8_t pauseSecondary) {
    if (m_wwiseMusicEmitter != 0) {
        m_wwiseMusicEmitter->PostEventSimple(0xBC727D72u);
        if (pauseSecondary != 0) {
            m_wwiseMusicEmitter->PostEventSimple(0x7AC4ED39u);
        }
    }
}

// FUNCTION: DRIVER 0x0084E430
void MusicManager::Resume(bool8_t resumeSecondary) {
    if (m_wwiseMusicEmitter != 0) {
        m_wwiseMusicEmitter->PostEventSimple(0x979FDF25u);
        if (resumeSecondary != 0) {
            m_wwiseMusicEmitter->PostEventSimple(0xE78200FDu);
        }
    }
}

// FUNCTION: DRIVER 0x00540390
WorldAudioEnvVolume::WorldAudioEnvVolume() {
    is_inside = 0;
    env_id = 0;
    env_param = 0.0f;
}

// FUNCTION: DRIVER 0x005407E0
WorldAudioEmitter::WorldAudioEmitter() {
    wwise_obj = 0;
}

// FUNCTION: DRIVER 0x00540EA0
void WorldAudioEmitterService::Shutdown() {
    active = 0;
}

// FUNCTION: DRIVER 0x00542210
VehicleHornAudio::VehicleHornAudio(AudioEmitter3D *emitter) {
    audio_emitter = emitter;
    is_attached = 0;
    active_playing_id = 0;
    trigger_type = 0;
    state = 0;
    duration_timer_sec = 0.0f;
    model_audio_data = 0;
}

// FUNCTION: DRIVER 0x00542250
void VehicleHornAudio::Attach(const void *model) {
    model_audio_data = model;
    active_playing_id = 0;
    trigger_type = 0;
    state = 0;
    duration_timer_sec = 0.0f;
    is_attached = 1;
}

// FUNCTION: DRIVER 0x00542270
void VehicleHornAudio::SetDurationTimer(float seconds) {
    duration_timer_sec = seconds;
}

// FUNCTION: DRIVER 0x005461D0
VehiclePassByEmitter::VehiclePassByEmitter() {
    vehicle = 0;
    wwiseObject = 0;
}

// FUNCTION: DRIVER 0x00547420
int32_t GranularRpmHistory::PopDistinct(int32_t current) {
    for (int i = 14; i >= 0; --i) {
        int32_t value = values[i];
        if (value != 1200) {
            values[i] = 1200;
            if (value != current) return value;
        }
    }
    return values[0];
}

// FUNCTION: DRIVER 0x00547460
void GranularRpmHistory::ClearFrom(int32_t start) {
    for (int i = start; i < 15; ++i) values[i] = 1200;
}

// FUNCTION: DRIVER 0x00547580
void GranularGrainHistory::Push(int32_t grain) {
    for (int i = 28; i >= 0; --i) grains[i + 1] = grains[i];
    grains[0] = grain;
}

// FUNCTION: DRIVER 0x005475A0
int32_t GranularCandidateQueue::Pop() {
    int32_t index = cursor;
    int32_t value = -1;
    if (index < 10) {
        value = candidates[index];
        cursor = index + 1;
    }
    return value;
}

// FUNCTION: DRIVER 0x0081B140
void OutdoorAudioManager::Init() {
    source_count = 0;
    active_emitter_count = 0;
    is_initialized = 1;
}

// FUNCTION: DRIVER 0x0081AFB0
void __cdecl OutdoorAudioSource_Swap(OutdoorAudioSource *a, OutdoorAudioSource *b) {
    if (a != b) {
        OutdoorAudioSource temp = *a;
        *a = *b;
        *b = temp;
    }
}

// FUNCTION: DRIVER 0x0053DDC0
void AudioEmitter3D::SetRTPC(uint32_t rtpcId, float value) {
    if (m_emitter) m_emitter->SetRTPC(rtpcId, value);
}

// FUNCTION: DRIVER 0x0053DE00
void AudioEmitter3D::SetAttenuationFactorUnchecked(float factor) {
    if (m_emitter) m_emitter->SetAttenuationScalingFactor(factor);
}

// FUNCTION: DRIVER 0x0053DB70
void AudioEmitter3D::SetAttenuationFactor(float factor) {
    if (m_emitter && factor > 0.0f) m_emitter->SetAttenuationScalingFactor(factor);
}

// FUNCTION: DRIVER 0x0053DD10
void AudioEmitter3D::StopPlayingId(uint32_t playingId) {
    if (m_emitter && playingId && m_emitter->IsPlayingID(playingId)) {
        m_emitter->StopPlayingID(playingId);
    }
}

// FUNCTION: DRIVER 0x0053DBA0
uint32_t AudioEmitter3D::PostEvent(uint32_t eventId, bool8_t skipIfPlaying) {
    if (m_emitter) {
        if (skipIfPlaying && m_emitter->IsPlayingEventId(eventId)) return 0;
        if (eventId) return m_emitter->PostEventSimple(eventId);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0053DE20
bool AudioEmitter3D::IsPlayingIdActive(uint32_t playingId) const {
    if (m_emitter) return m_emitter->IsPlayingID(playingId);
    return false;
}

// FUNCTION: DRIVER 0x0053DE40
bool AudioEmitter3D::IsEventPlaying(uint32_t eventId) const {
    if (m_emitter) return m_emitter->IsPlayingEventId(eventId);
    return false;
}

// FUNCTION: DRIVER 0x0059A430
void CommentarySpoolSlot::Stop() {
    m_state = 5;
}

// FUNCTION: DRIVER 0x00546EE0
void OneShotSoundVehicleService::Start() {
    m_isActive = 1;
    m_vehicleEntryCount = 0;
}

// FUNCTION: DRIVER 0x0084E3D0
uint32_t MusicManager::PostEvent(uint32_t eventId) {
    if (m_wwiseMusicEmitter) return m_wwiseMusicEmitter->PostEventSimple(eventId);
    return 0;
}

// FUNCTION: DRIVER 0x0084E3F0
void MusicManager::PostTrigger(uint32_t triggerId) {
    if (m_wwiseMusicEmitter) m_wwiseMusicEmitter->PostTrigger(triggerId);
}

// FUNCTION: DRIVER 0x0084E470
void MusicManager::StopPlayingID(uint32_t playingId) {
    if (m_wwiseMusicEmitter) m_wwiseMusicEmitter->StopPlayingID(playingId);
}

// FUNCTION: DRIVER 0x00495760
void SubtitleManager::StopTrack(uint32_t trackCrc32) {
    if (m_activeTrackCrc32 == trackCrc32) {
        m_activeTrackCrc32 = 0xFFFFFFFF;
        m_isDisplayActive = 0;
        return;
    }
    if (m_queuedTrackId == static_cast<int32_t>(trackCrc32)) m_queuedTrackId = -1;
    m_isDisplayActive = 0;
}

// FUNCTION: DRIVER 0x0059A440
bool CommentarySpoolSlot::QueueMissionBank(int32_t id, void *callback, void *userdata) {
    if (!m_locked && (m_curBankType != 1 || m_curBankId != id)) {
        m_reqBankId = id;
        m_pendingEntityId = static_cast<int16_t>(id);
        m_completionCallback = callback;
        m_reqBankType = 1;
        m_callbackUserdata = userdata;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0059A480
bool CommentarySpoolSlot::QueueChapterBank(int32_t id, void *callback, void *userdata) {
    if (!m_locked && (m_curBankType != 2 || m_curBankId != id)) {
        m_reqBankId = id;
        m_pendingEntityId = static_cast<int16_t>(id);
        m_reqBankType = 2;
        m_completionCallback = callback;
        m_callbackUserdata = userdata;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005422A0
void VehicleHornAudio::StopWithMode(bool postStopEvent) {
    if (active_playing_id) {
        if (postStopEvent) {
            const HornModelAudioData *model = static_cast<const HornModelAudioData *>(model_audio_data);
            audio_emitter->PostEvent(model->stopEvent, 0);
        } else {
            audio_emitter->StopPlayingId(active_playing_id);
        }
        active_playing_id = 0;
    }
}

// FUNCTION: DRIVER 0x00542400
void VehicleHornAudio::Stop() {
    StopWithMode(true);
    trigger_type = 0;
    state = 0;
    duration_timer_sec = 0;
}

// FUNCTION: DRIVER 0x005424A0
void VehicleHornAudio::Detach() {
    Stop();
    is_attached = 0;
}
