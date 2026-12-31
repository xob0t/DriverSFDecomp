#include "audio/OutdoorAudioManager.h"
#include "audio/ImaAdpcm.h"
#include "audio/SoundZoneLookup.h"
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

// FUNCTION: DRIVER 0x00550230
uint32_t VehicleEngineAudio::PostEngineEvent(uint32_t id) {
    if (!alternate)
        return primaryEmitter.PostEvent(id, 0);
    return alternateEmitter.PostEvent(id, 0);
}

// FUNCTION: DRIVER 0x0054CF00
uint32_t SoundZoneLookup::QueryZoneAtPosition(const float *pos) const {
    if (!count)
        return 0;
    float x = pos[0], z = pos[2];
    int priority = -1;
    uint32_t result = 0;
    for (const SoundZoneLink *node = sentinel.next; node != &sentinel; node = node->next) {
        const SoundEnvironmentZone *zone = node->zone;
        if (zone && zone->minX < x && x < zone->maxX &&
            zone->minZ < z && z < zone->maxZ && zone->priority > priority) {
            result = zone->id;
            priority = zone->priority;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00540160
SoundReplaceService::SoundReplaceService() : active(0) {}

// FUNCTION: DRIVER 0x0084E520
void MusicManager::PruneUnloadedBanks() {
    MusicBankLink *end = &m_musicBankPool.sentinel;
    MusicBankLink *it = m_musicBankPool.sentinel.next;
    while (it != end) {
        MusicBankNode *node = static_cast<MusicBankNode *>(it);
        if (node->state == 3) {
            MusicBankLink *prev = it->prev;
            MusicBankLink *next = it->next;
            prev->next = next;
            next->prev = prev;
            node->prev = m_musicBankPool.freeHead;
            ++m_musicBankPool.freeCount;
            --m_musicBankPool.activeCount;
            m_musicBankPool.freeHead = node;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x0054FB30
void VehicleEngineAudio::SetChallengerMode(bool8_t value) {
    if (value != challenger) {
        if (value)
            primaryEmitter.PostEvent(common->enter, true);
        else
            primaryEmitter.PostEvent(common->leave, false);
        challenger = value;
    }
}

// FUNCTION: DRIVER 0x0054FB80
void VehicleEngineAudio::CheckGearShiftEvent(int32_t current) {
    if (tier == 0) {
        if (gear < current)
            primaryEmitter.PostEvent(model->up, false);
        else if (current < gear)
            primaryEmitter.PostEvent(model->down, false);
    }
}

// FUNCTION: DRIVER 0x0054FE80
bool VehicleEngineAudio::TogglePlayerEvent(int32_t route) {
    if (tier == 0) {
        uint32_t id = togglePhase ? 0x5E23EBFCu : 0xD83D5748u;
        AudioEmitter3D *target = (route == 0 || route == 2) ? &primaryEmitter : &alternateEmitter;
        if (target->PostEvent(id, false)) {
            togglePhase = (togglePhase - 1) & 1;
            return true;
        }
        return false;
    }
    return true;
}

// FUNCTION: DRIVER 0x0054FEF0
uint32_t VehicleEngineAudio::PlayEventIfActive(uint32_t eventId, bool8_t skipIfPlaying) {
    if (tier == -1 || !eventId)
        return 0;
    if (skipIfPlaying && primaryEmitter.IsEventPlaying(eventId))
        return 0;
    return primaryEmitter.PostEvent(eventId, false);
}

// FUNCTION: DRIVER 0x00551AD0
uint32_t VehicleEngineAudio::StopAndPlayOneShotEvent(uint32_t eventId) {
    if (oneShot) {
        if (tier != -1)
            primaryEmitter.StopPlayingId(oneShot);
        oneShot = 0;
    }
    if (tier != -1 && eventId && !primaryEmitter.IsEventPlaying(eventId))
        return primaryEmitter.PostEvent(eventId, false);
    return 0;
}

// FUNCTION: DRIVER 0x0084CE10
AudioPlayingEventIter AudioPlayingEventArray::Erase(AudioPlayingEventIter iter) {
    AudioPlayingEvent *pos = iter.m_ptr;
    AudioPlayingEvent *dest = pos;
    AudioPlayingEvent *it = pos + 1;
    AudioPlayingEvent *end = End();
    while (it != end) {
        *dest = *it;
        ++it;
        ++dest;
    }
    --m_count;
    return iter;
}

// Both decoders smooth the first ten interior samples of a new block.
// The output buffer must hold at least twelve samples for this filter.
static __forceinline void DecodeImaBlock(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output,
                                    const int32_t *indexTable, const int32_t *stepTable) {
    int packed = 0;
    int count = state->sampleCount;
    if (count > 11025)
        count = 11025;
    uint8_t phase = 0;
    int predictor = state->predictor;
    int index = 1;
    int step = stepTable[index];
    const int8_t *input = *source;
    for (int skip = 0; skip < state->stepIndex; ++skip)
        ++input;
    if (count > 0) {
        int16_t *dst = output;
        do {
            int code;
            if (phase == 1) {
                code = packed & 15;
            } else {
                packed = *input++;
                code = (packed >> 4) & 15;
            }
            phase = !phase;
            index += indexTable[code];
            if (index < 0)
                index = 0;
            else if (index > 88)
                index = 88;
            int delta = (((code & 7) * step) >> 2) + (step >> 3);
            if (code & 8)
                predictor -= delta;
            else
                predictor += delta;
            if (predictor > 32767)
                predictor = 32767;
            else if (predictor < -32768)
                predictor = -32768;
            step = stepTable[index];
            *dst++ = static_cast<int16_t>(predictor);
        } while (--count > 0);
    }
    for (int pass = 0; pass < 5; ++pass) {
        for (int i = 0; i < 10; ++i) {
            int16_t prev = output[i];
            int next = output[i + 2];
            output[i + 1] = static_cast<int16_t>(prev + (next - prev) * 0.5f);
        }
    }
    state->predictor = static_cast<int16_t>(predictor);
    state->stepIndex = static_cast<uint8_t>(index);
}

static __forceinline void DecodeImaStream(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output,
                                    const int32_t *indexTable, const int32_t *stepTable) {
    int packed = 0;
    bool first = false;
    int count = state->sampleCount;
    if (count > 11025)
        count = 11025;
    if (state->remainingSamples < count)
        count = state->remainingSamples;
    if (!state->byteOffset) {
        state->nibblePhase = 0;
        first = true;
    }
    int predictor = state->predictor;
    int index = state->stepIndex;
    int step = stepTable[index];
    const int8_t *input = *source;
    for (int skip = 0; skip < state->dataStartOffset + state->byteOffset; ++skip)
        ++input;
    if (count > 0) {
        int16_t *dst = output;
        do {
            int code;
            if (state->nibblePhase == 1) {
                code = packed & 15;
            } else {
                packed = *input++;
                ++state->byteOffset;
                code = (packed >> 4) & 15;
            }
            state->nibblePhase = !state->nibblePhase;
            index += indexTable[code];
            if (index < 0)
                index = 0;
            else if (index > 88)
                index = 88;
            int delta = (((code & 7) * step) >> 2) + (step >> 3);
            if (code & 8)
                predictor -= delta;
            else
                predictor += delta;
            if (predictor > 32767)
                predictor = 32767;
            else if (predictor < -32768)
                predictor = -32768;
            step = stepTable[index];
            *dst++ = static_cast<int16_t>(predictor);
        } while (--count > 0);
    }
    if (first) {
        for (int pass = 0; pass < 5; ++pass) {
            for (int i = 0; i < 10; ++i) {
                int16_t prev = output[i];
                int next = output[i + 2];
                output[i + 1] = static_cast<int16_t>(prev + (next - prev) * 0.5f);
            }
        }
    }
    state->predictor = static_cast<int16_t>(predictor);
    state->stepIndex = static_cast<uint8_t>(index);
}

// FUNCTION: DRIVER 0x00489D10 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_00489D10(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F023D8, g_ImaAdpcmStepTable_00F02418);
}

// FUNCTION: DRIVER 0x00489E80 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F023D8, g_ImaAdpcmStepTable_00F02418);
}

// FUNCTION: DRIVER 0x004A1530 SIZE 357
void __cdecl ImaAdpcm_DecodeBuffer(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_00F033D8, g_ImaAdpcm_StepTable_00F03418);
}

// FUNCTION: DRIVER 0x004A16A0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_00F033D8, g_ImaAdpcm_StepTable_00F03418);
}

// FUNCTION: DRIVER 0x005365B0 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_TU1(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_TU1, g_ImaAdpcm_StepTable_TU1);
}

// FUNCTION: DRIVER 0x00536720 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU1(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_TU1, g_ImaAdpcm_StepTable_TU1);
}

// FUNCTION: DRIVER 0x0053AE40 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_TU2(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_TU2, g_ImaAdpcm_StepTable_TU2);
}

// FUNCTION: DRIVER 0x0053AFB0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU2(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_TU2, g_ImaAdpcm_StepTable_TU2);
}

// FUNCTION: DRIVER 0x0053C0D0 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_TU3(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_TU3, g_ImaAdpcm_StepTable_TU3);
}

// FUNCTION: DRIVER 0x0053C240 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU3(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_TU3, g_ImaAdpcm_StepTable_TU3);
}

// FUNCTION: DRIVER 0x00542720 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_MusicTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_MusicTU, g_ImaAdpcmStepTable_MusicTU);
}

// FUNCTION: DRIVER 0x00542890 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_MusicTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_MusicTU, g_ImaAdpcmStepTable_MusicTU);
}

// FUNCTION: DRIVER 0x00543CC0 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_00543CC0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_SoundMgrTU, g_ImaAdpcmStepTable_SoundMgrTU);
}

// FUNCTION: DRIVER 0x00543E30 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_SoundMgrTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_SoundMgrTU, g_ImaAdpcmStepTable_SoundMgrTU);
}

// FUNCTION: DRIVER 0x00546650 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_OneShotTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_OneShotTU, g_ImaAdpcmStepTable_OneShotTU);
}

// FUNCTION: DRIVER 0x005467C0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_OneShotTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_OneShotTU, g_ImaAdpcmStepTable_OneShotTU);
}

// FUNCTION: DRIVER 0x00548290 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_EngineRevTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_EngineRevTU, g_ImaAdpcmStepTable_EngineRevTU);
}

// FUNCTION: DRIVER 0x00548400 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_EngineRevTU(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_EngineRevTU, g_ImaAdpcmStepTable_EngineRevTU);
}

// FUNCTION: DRIVER 0x0054B1E0 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_0054B1E0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU1_00F06A90, g_ImaAdpcmStepTable_TU1_00F06AD0);
}

// FUNCTION: DRIVER 0x0054B350 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU1_0054B350(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU1_00F06A90, g_ImaAdpcmStepTable_TU1_00F06AD0);
}

// FUNCTION: DRIVER 0x0054D710 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU2(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU2_00F06C48, g_ImaAdpcmStepTable_TU2_00F06C88);
}

// FUNCTION: DRIVER 0x0054D880 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU2_0054D880(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU2_00F06C48, g_ImaAdpcmStepTable_TU2_00F06C88);
}

// FUNCTION: DRIVER 0x00550380 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU3(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU3_00F06E00, g_ImaAdpcmStepTable_TU3_00F06E40);
}

// FUNCTION: DRIVER 0x005504F0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU3_005504F0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU3_00F06E00, g_ImaAdpcmStepTable_TU3_00F06E40);
}

// FUNCTION: DRIVER 0x00554960 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU4(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU4_00F07020, g_ImaAdpcmStepTable_TU4_00F07060);
}

// FUNCTION: DRIVER 0x00554AD0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU4(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU4_00F07020, g_ImaAdpcmStepTable_TU4_00F07060);
}

// FUNCTION: DRIVER 0x005ACC30 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F08760, g_ImaAdpcmStepTable_00F087A0);
}

// FUNCTION: DRIVER 0x005ACDA0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamAndSmooth(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F08760, g_ImaAdpcmStepTable_00F087A0);
}

// FUNCTION: DRIVER 0x005BB260 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_005BB260(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexDeltaTable_TU10, g_ImaAdpcm_StepSizeTable_TU10);
}

// FUNCTION: DRIVER 0x005BB3D0 SIZE 420
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Alt(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexDeltaTable_TU10, g_ImaAdpcm_StepSizeTable_TU10);
}

// FUNCTION: DRIVER 0x005D3A80 SIZE 357
void __cdecl ImaAdpcm_DecodeBlockFiltered_TU10A(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, kImaAdpcmIndexTable_TU10A, kImaAdpcmStepTable_TU10A);
}

// FUNCTION: DRIVER 0x005D3BF0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_TU10A(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, kImaAdpcmIndexTable_TU10A, kImaAdpcmStepTable_TU10A);
}

// FUNCTION: DRIVER 0x005E1880 SIZE 357
void __cdecl ImaAdpcm_DecodeBlockFiltered_TU10B(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, kImaAdpcmIndexTable_TU10B, kImaAdpcmStepTable_TU10B);
}

// FUNCTION: DRIVER 0x005E19F0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_TU10B(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, kImaAdpcmIndexTable_TU10B, kImaAdpcmStepTable_TU10B);
}

// FUNCTION: DRIVER 0x00639010 SIZE 357
void __cdecl ImaAdpcm_Commentary_Decode(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_Commentary_ImaAdpcmIndexTable, g_Commentary_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x00639180 SIZE 420
void __cdecl ImaAdpcm_Commentary_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_Commentary_ImaAdpcmIndexTable, g_Commentary_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063A140 SIZE 357
void __cdecl ImaAdpcm_Music_Decode(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_Music_ImaAdpcmIndexTable, g_Music_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063A2B0 SIZE 420
void __cdecl ImaAdpcm_Music_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_Music_ImaAdpcmIndexTable, g_Music_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063AD10 SIZE 357
void __cdecl ImaAdpcm_OneShotSound_Decode(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_OneShotSound_ImaAdpcmIndexTable, g_OneShotSound_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063AE80 SIZE 420
void __cdecl ImaAdpcm_OneShotSound_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_OneShotSound_ImaAdpcmIndexTable, g_OneShotSound_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063C090 SIZE 357
void __cdecl ImaAdpcm_Sound_Decode(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_Sound_ImaAdpcmIndexTable, g_Sound_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063C200 SIZE 420
void __cdecl ImaAdpcm_Sound_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_Sound_ImaAdpcmIndexTable, g_Sound_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063DE10 SIZE 357
void __cdecl ImaAdpcm_Speech_Decode(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_Speech_ImaAdpcmIndexTable, g_Speech_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x0063DF80 SIZE 420
void __cdecl ImaAdpcm_Speech_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_Speech_ImaAdpcmIndexTable, g_Speech_ImaAdpcmStepTable);
}

// FUNCTION: DRIVER 0x00708980 SIZE 357
void __cdecl ImaAdpcm_DecodeBuffer_00708980(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F176A8, g_ImaAdpcmStepTable_00F176E8);
}

// FUNCTION: DRIVER 0x00708AF0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_00708AF0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F176A8, g_ImaAdpcmStepTable_00F176E8);
}

// FUNCTION: DRIVER 0x007370B0 SIZE 357
void __cdecl ReplayAudio_DecodeImaAdpcmBlock_TuA(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TuA, g_ImaAdpcmStepTable_TuA);
}

// FUNCTION: DRIVER 0x00737220 SIZE 420
void __cdecl ReplayAudio_DecodeImaAdpcmStream_TuA(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TuA, g_ImaAdpcmStepTable_TuA);
}

// FUNCTION: DRIVER 0x0073BB40 SIZE 357
void __cdecl ReplayAudio_DecodeImaAdpcmBlock(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F28B30, g_ImaAdpcmStepTable_00F28B70);
}

// FUNCTION: DRIVER 0x0073BCB0 SIZE 420
void __cdecl ReplayAudio_DecodeImaAdpcmStream(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F28B30, g_ImaAdpcmStepTable_00F28B70);
}

// FUNCTION: DRIVER 0x007750F0 SIZE 357
void __cdecl Audio_DecodeImaAdpcmBlock(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F2A470, g_ImaAdpcmStepTable_00F2A4B0);
}

// FUNCTION: DRIVER 0x00775260 SIZE 420
void __cdecl Audio_DecodeImaAdpcmStream(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F2A470, g_ImaAdpcmStepTable_00F2A4B0);
}

// FUNCTION: DRIVER 0x00789D30 SIZE 357
void __cdecl ImaAdpcm_DecodeInitial_TU1(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU1_00F2AB40, g_ImaAdpcmStepTable_TU1_00F2AB80);
}

// FUNCTION: DRIVER 0x00789EA0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_TU1(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU1_00F2AB40, g_ImaAdpcmStepTable_TU1_00F2AB80);
}

// FUNCTION: DRIVER 0x0078EB10 SIZE 357
void __cdecl ImaAdpcm_DecodeInitial_TU2(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU2_00F2AFC8, g_ImaAdpcmStepTable_TU2_00F2B008);
}

// FUNCTION: DRIVER 0x0078EC80 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_TU2_0078EC80(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU2_00F2AFC8, g_ImaAdpcmStepTable_TU2_00F2B008);
}

// FUNCTION: DRIVER 0x0078F860 SIZE 357
void __cdecl ImaAdpcm_DecodeInitial_TU3(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU3_00F2B1E0, g_ImaAdpcmStepTable_TU3_00F2B220);
}

// FUNCTION: DRIVER 0x0078F9D0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_TU3_0078F9D0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU3_00F2B1E0, g_ImaAdpcmStepTable_TU3_00F2B220);
}

// FUNCTION: DRIVER 0x00790850 SIZE 357
void __cdecl ImaAdpcm_DecodeInitial_TU4(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU4_00F2B420, g_ImaAdpcmStepTable_TU4_00F2B460);
}

// FUNCTION: DRIVER 0x007909C0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_TU4_007909C0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU4_00F2B420, g_ImaAdpcmStepTable_TU4_00F2B460);
}

// FUNCTION: DRIVER 0x00791A90 SIZE 357
void __cdecl ImaAdpcm_DecodeInitial_TU5(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU5, g_ImaAdpcmStepTable_TU5);
}

// FUNCTION: DRIVER 0x00791C00 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_TU5(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU5, g_ImaAdpcmStepTable_TU5);
}

// FUNCTION: DRIVER 0x00793C10 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Tu19a(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_Tu19a, g_ImaAdpcmStepTable_Tu19a);
}

// FUNCTION: DRIVER 0x00793D80 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_Tu19a(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_Tu19a, g_ImaAdpcmStepTable_Tu19a);
}

// FUNCTION: DRIVER 0x00795640 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Tu19b(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_Tu19b, g_ImaAdpcmStepTable_Tu19b);
}

// FUNCTION: DRIVER 0x007957B0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_Tu19b(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_Tu19b, g_ImaAdpcmStepTable_Tu19b);
}

// FUNCTION: DRIVER 0x007966A0 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Tu19c(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_Tu19c, g_ImaAdpcmStepTable_Tu19c);
}

// FUNCTION: DRIVER 0x00796810 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_Tu19c(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_Tu19c, g_ImaAdpcmStepTable_Tu19c);
}

// FUNCTION: DRIVER 0x0079A590 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Tu19d(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_Tu19d, g_ImaAdpcmStepTable_Tu19d);
}

// FUNCTION: DRIVER 0x0079A700 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_Tu19d(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_Tu19d, g_ImaAdpcmStepTable_Tu19d);
}

// FUNCTION: DRIVER 0x0079C860 SIZE 357
void __cdecl ImaAdpcm_DecodeChunkAndSmooth_Tu19e(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_Tu19e, g_ImaAdpcmStepTable_Tu19e);
}

// FUNCTION: DRIVER 0x0079C9D0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_Tu19e(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_Tu19e, g_ImaAdpcmStepTable_Tu19e);
}

// FUNCTION: DRIVER 0x0079DB70 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_0079DB70(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F2D460, g_ImaAdpcmStepTable_00F2D4A0);
}

// FUNCTION: DRIVER 0x0079DCE0 SIZE 420
void __cdecl ImaAdpcm_DecodeBlock_0079DCE0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F2D460, g_ImaAdpcmStepTable_00F2D4A0);
}

// FUNCTION: DRIVER 0x007AE4C0 SIZE 357
void __cdecl ImaAdpcm_DecodeChunk(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_00F2DB40, g_ImaAdpcmStepTable_00F2DB80);
}

// FUNCTION: DRIVER 0x007AE630 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_007AE630(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_00F2DB40, g_ImaAdpcmStepTable_00F2DB80);
}

// FUNCTION: DRIVER 0x007B8340 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_TU21(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_TU21, g_ImaAdpcm_StepTable_TU21);
}

// FUNCTION: DRIVER 0x007B84B0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU21(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_TU21, g_ImaAdpcm_StepTable_TU21);
}

// FUNCTION: DRIVER 0x007E27D0 SIZE 357
void __cdecl Audio_DecodeImaAdpcmBlock_tu22(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_tu22, g_ImaAdpcmStepTable_tu22);
}

// FUNCTION: DRIVER 0x007E2940 SIZE 420
void __cdecl Audio_DecodeImaAdpcmStream_tu22(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_tu22, g_ImaAdpcmStepTable_tu22);
}

// FUNCTION: DRIVER 0x00826D30 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_00826D30(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcm_IndexTable_00F30CE8, g_ImaAdpcm_StepTable_00F30D28);
}

// FUNCTION: DRIVER 0x00826EA0 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_00826EA0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcm_IndexTable_00F30CE8, g_ImaAdpcm_StepTable_00F30D28);
}

// FUNCTION: DRIVER 0x00848460 SIZE 357
void __cdecl ImaAdpcm_DecodeOneShot_TU25(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU25, g_ImaAdpcmStepTable_TU25);
}

// FUNCTION: DRIVER 0x008485D0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU25(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU25, g_ImaAdpcmStepTable_TU25);
}

// FUNCTION: DRIVER 0x00863890 SIZE 357
void __cdecl AudioAdpcm_DecodeBlockSingle_TU26(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU26, g_ImaAdpcmStepTable_TU26);
}

// FUNCTION: DRIVER 0x00863A00 SIZE 420
void __cdecl AudioAdpcm_DecodeBlockStreaming_TU26(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU26, g_ImaAdpcmStepTable_TU26);
}

// FUNCTION: DRIVER 0x0086EE80 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU0, g_ImaAdpcmStepTable_TU0);
}

// FUNCTION: DRIVER 0x0086EFF0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU0, g_ImaAdpcmStepTable_TU0);
}

// FUNCTION: DRIVER 0x00870230 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU1_00870230(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU1_00F3CDB8, g_ImaAdpcmStepTable_TU1_00F3CDF8);
}

// FUNCTION: DRIVER 0x008703A0 SIZE 420
void __cdecl ImaAdpcm_DecodeStream_TU1_008703A0(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU1_00F3CDB8, g_ImaAdpcmStepTable_TU1_00F3CDF8);
}

// FUNCTION: DRIVER 0x0087EE10 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_0087EE10(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTableA, g_ImaAdpcmStepTableA);
}

// FUNCTION: DRIVER 0x0087EF80 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_0087EF80(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTableA, g_ImaAdpcmStepTableA);
}

// FUNCTION: DRIVER 0x00887D90 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_Dup(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTableB, g_ImaAdpcmStepTableB);
}

// FUNCTION: DRIVER 0x00887F00 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_Dup(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTableB, g_ImaAdpcmStepTableB);
}

// FUNCTION: DRIVER 0x008CD610 SIZE 357
void __cdecl ImaAdpcm_DecodeBlock_TU27(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaBlock(source, state, output, g_ImaAdpcmIndexTable_TU27, g_ImaAdpcmStepTable_TU27);
}

// FUNCTION: DRIVER 0x008CD780 SIZE 420
void __cdecl ImaAdpcm_DecodeStreamChunk_TU27(const int8_t **source, ImaAdpcmDecodeState *state, int16_t *output) {
    DecodeImaStream(source, state, output, g_ImaAdpcmIndexTable_TU27, g_ImaAdpcmStepTable_TU27);
}

// FUNCTION: DRIVER 0x005401E0 SIZE 0x5
void SoundReplaceService::Start() {
    active = 1;
}

// FUNCTION: DRIVER 0x005401F0 SIZE 0x5
void SoundReplaceService::Stop() {
    active = 0;
}

// FUNCTION: DRIVER 0x00543C20 SIZE 0x7
void GameSoundManager::ClearCameraTypeOverride() {
    m_cameraTypeOverride = -1;
}

// FUNCTION: DRIVER 0x00543C80 SIZE 0x8
bool8_t GameSoundManager::IsChapterLoadIdle() const {
    return m_chapterLoadState == 0;
}

// FUNCTION: DRIVER 0x00542530 SIZE 0xE
void GameMusicManager::SetLoadingScreen(uint8_t enabled) {
    m_inLoadingScreen = enabled != 0;
}

// FUNCTION: DRIVER 0x0054CE00 SIZE 0x1A
void SoundEnvironmentOverrideService::RestoreEnvironment() {
    m_luaEnvironmentId = 0;
    m_luaOverrideActive = 0;
    m_luaVolume = 0.0f;
}

// FUNCTION: DRIVER 0x0054CE50 SIZE 0xF
void SoundEnvironmentOverrideService::ClearZoneOverride() {
    m_zoneOverrideActive = 0;
    m_tunnelRtpcState = 2;
}

// FUNCTION: DRIVER 0x0054B170 SIZE 0x9
bool SoundTransitionAmbienceService::IsZapBackActive() const {
    return m_zapBackPlayingId != 0;
}

// FUNCTION: DRIVER 0x0054B180 SIZE 0x4
bool8_t SoundTransitionAmbienceService::IsZapAmbienceActive() const {
    return m_zapAudioStateActive;
}

// FUNCTION: DRIVER 0x00546420 SIZE 0x28
void VehiclePassByAudioService::Start() {
    m_pruneCountdown = 1;
    for (int i = 0; i < 8; ++i) {
        m_slots[i].vehicle = 0;
    }
    m_allowAttach = 1;
    m_isActive = 1;
}

// FUNCTION: DRIVER 0x005477B0 SIZE 0x32
void EngineRevBank::SetRevLimiterParams(uint8_t active, int32_t grain, int32_t maxGrain, int32_t mode) {
    m_limiterActive = active;
    m_grainIndex = grain;
    m_maxGrainIndex = maxGrain;
    m_limiterMode = mode;
    m_limiterDirty = 1;
}

// FUNCTION: DRIVER 0x00548220 SIZE 0x2D
void EngineRevSlot::SetVehicleRpmBounds(float minRpm, float maxRpm, float scale) {
    m_vehicleRpmBounds[0] = minRpm;
    m_vehicleRpmBounds[1] = maxRpm;
    m_rpmScale = scale;
}

// FUNCTION: DRIVER 0x00697CA0 SIZE 0xC
RenderTargetHandle ShiftRenderOwner::GetSecondaryColorTarget() {
    return m_secondaryColorTarget;
}

// FUNCTION: DRIVER 0x00697CB0 SIZE 0xC
RenderTargetHandle ShiftRenderOwner::GetTertiaryColorTarget() {
    return m_tertiaryColorTarget;
}

// FUNCTION: DRIVER 0x00697CC0 SIZE 0xC
RenderTargetHandle ShiftRenderOwner::GetQuarterResTarget() {
    return m_quarterResTarget;
}

// FUNCTION: DRIVER 0x0084E9F0 SIZE 0xD
MusicSubController::MusicSubController() {
    m_flags[0] = 0;
    m_flags[1] = 0;
    m_flags[2] = 0;
}

// FUNCTION: DRIVER 0x0084EA10 SIZE 0x4
void MusicSubController::Init() {
    m_flags[0] = 1;
}

// FUNCTION: DRIVER 0x0084EA20 SIZE 0x4
void MusicSubController::Shutdown() {
    m_flags[0] = 0;
}

// FUNCTION: DRIVER 0x0054B1D0 SIZE 0xF
void SoundTransitionAmbienceService::EnableScoring(int32_t channelIndex, bool8_t enabled) {
    m_scoringEnabled[channelIndex] = enabled;
}

// FUNCTION: DRIVER 0x0059A4C0
bool CommentarySpoolSlot::IsIdleAndEmpty() const {
    return m_state == 1 && m_curBankId == 0 && m_reqBankId == 0;
}

// FUNCTION: DRIVER 0x0059A4E0
bool CommentarySpoolSlot::IsRequestingMissionBank(int32_t id) const {
    return m_reqBankId == id && m_reqBankType == 1;
}

// FUNCTION: DRIVER 0x0059A520
bool CommentarySpoolSlot::IsRequestingChapterBank(int32_t id) const {
    return m_reqBankId == id && m_reqBankType == 2;
}

// FUNCTION: DRIVER 0x0081B090
OutdoorAudioSourceIter __cdecl OutdoorAudioSource_FindByGroupId(
    OutdoorAudioSourceIter first,
    OutdoorAudioSourceIter last,
    OutdoorAudioSourceGroupPred pred) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0081B0F0
OutdoorAudioEmitterIter __cdecl OutdoorAudioEmitter_FindByGroupId(
    OutdoorAudioEmitterIter first,
    OutdoorAudioEmitterIter last,
    OutdoorAudioEmitterGroupPred pred) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x0084E3B0
void MusicManager::SetEventCallback(void *callback, void *userData) {
    m_eventCallbackFn = callback;
    m_eventCallbackUserdata = userData;
}
