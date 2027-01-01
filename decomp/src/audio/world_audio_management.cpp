#include "audio/AudioEmitterPtr.h"
#include "audio/AudioSubsystems.h"
#include "audio/AudioOverrideSettings.h"
#include "audio/WorldAudioEmitter.h"
#include "audio/SoundAudioStateService.h"
#include "audio/VehicleSoundState.h"
#include "common/ServiceSlotRef.h"
static inline ServiceSlotRef<AudioManager> GetAudioManagerRef() {
    ServiceSlotRef<AudioManager> ref;
    ref.ptr = GetEngine()->m_audioManager;
    return ref;
}

// FUNCTION: DRIVER 0x0053D2A0
bool __cdecl SoundAudioStateSlot_PostEnterEvent(void *userData) {
    AudioStateSlot *slot = static_cast<AudioStateSlot *>(userData);
    if (slot != NULL && slot->m_enterEventId != 0) {
        return GetAudioManagerRef().ptr->PostDefaultEvent(slot->m_enterEventId) != 0;
    }
    return false;
}

// FUNCTION: DRIVER 0x0053DF70
void AudioEmitter3D::AcquireEmitter(const char *debugName) {
    (void)debugName;
    if (m_emitter == NULL) {
        m_emitter = GetAudioManagerRef().ptr->CreateEmitter(NULL).m_ptr;
    }
    m_isActive = 1;
}

// FUNCTION: DRIVER 0x00540E10
WorldAudioEmitterService::~WorldAudioEmitterService() {
}

// FUNCTION: DRIVER 0x00540F10
WorldAudioEmitterService::WorldAudioEmitterService() {
    active = 0;
}

// FUNCTION: DRIVER 0x005406F0
void WorldAudioEnvVolume::Deactivate() {
    if (is_inside != 0) {
        SoundEnvironmentOverrideService *envSvc =
            GetEngine()->m_soundEnvironmentOverrideService;
        if (envSvc != NULL) {
            envSvc->ClearZoneOverride();
        }
    }
    env_id = 0;
}

// FUNCTION: DRIVER 0x005407A0
WorldAudioEnvVolume::~WorldAudioEnvVolume() {
    if (is_inside != 0) {
        SoundEnvironmentOverrideService *envSvc =
            GetEngine()->m_soundEnvironmentOverrideService;
        if (envSvc != NULL) {
            envSvc->ClearZoneOverride();
        }
    }
    env_id = 0;
}

// FUNCTION: DRIVER 0x00540A10
void WorldAudioEmitter::Stop() {
    if (wwise_obj != NULL) {
        wwise_obj->StopAll();
        GetAudioManagerRef().ptr->ReleaseEmitter(&wwise_obj);
        wwise_obj = NULL;
    }
}

// FUNCTION: DRIVER 0x00540B00
WorldAudioEmitter::~WorldAudioEmitter() {
    if (wwise_obj != NULL) {
        wwise_obj->StopAll();
        GetAudioManagerRef().ptr->ReleaseEmitter(&wwise_obj);
        wwise_obj = NULL;
    }
}

// FUNCTION: DRIVER 0x00540E60
void WorldAudioEmitterService::Start() {
    m_queryTickCountdown = 1;
    for (int32_t i = 0; i < 3; ++i) m_emitterSlots[i].Reset();
    active = 1;
}
