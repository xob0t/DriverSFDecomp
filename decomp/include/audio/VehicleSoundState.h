#ifndef DSF_VEHICLE_SOUND_STATE_H
#define DSF_VEHICLE_SOUND_STATE_H

#include "common/dsf_base.h"

struct AudioEmitter;

class AudioEmitter3D {
public:
    bool8_t m_isActive;
    uint8_t m_pad01[3];
    float m_position[4];
    float m_velocity[4];
    float m_orientation[4];
    AudioEmitter *m_emitter;

    void AcquireEmitter(const char *debugName);
    bool IsPlayingIdActive(uint32_t playingId) const;
    __declspec(noinline) bool IsEventPlaying(uint32_t eventId) const;
    void SetRTPC(uint32_t rtpcId, float value);
    void SetAttenuationFactorUnchecked(float factor);
    void SetAttenuationFactor(float factor);
    __declspec(noinline) void StopPlayingId(uint32_t playingId);
    __declspec(noinline) uint32_t PostEvent(uint32_t eventId, bool8_t skipIfPlaying);
};

DSF_LAYOUT_ASSERT(offsetof(AudioEmitter3D, m_isActive) == 0, emitter3d_active);
DSF_LAYOUT_ASSERT(offsetof(AudioEmitter3D, m_position) == 4, emitter3d_position);
DSF_LAYOUT_ASSERT(offsetof(AudioEmitter3D, m_velocity) == 0x14, emitter3d_velocity);
DSF_LAYOUT_ASSERT(offsetof(AudioEmitter3D, m_orientation) == 0x24, emitter3d_orientation);
DSF_LAYOUT_ASSERT(offsetof(AudioEmitter3D, m_emitter) == 0x34, emitter3d_emitter);

class GameVehicle;

struct HornModelAudioData {
    uint8_t pad00[0x5C];
    uint32_t stopEvent;
};
DSF_LAYOUT_ASSERT(offsetof(HornModelAudioData, stopEvent) == 0x5C, horn_stop_event);

class VehicleHornAudio {
public:
    bool8_t is_attached;
    uint8_t pad_01[3];
    uint32_t active_playing_id;
    int32_t trigger_type;
    int32_t state;
    float duration_timer_sec;
    const void *model_audio_data;
    AudioEmitter3D *audio_emitter;

    explicit VehicleHornAudio(AudioEmitter3D *emitter);
    void Attach(const void *model);
    void SetDurationTimer(float seconds);
    void StopWithMode(bool postStopEvent);
    void Stop();
    void Detach();
};

DSF_LAYOUT_ASSERT(sizeof(VehicleHornAudio) == 0x1C, horn_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, is_attached) == 0, horn_attached);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, active_playing_id) == 4, horn_playing);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, trigger_type) == 8, horn_trigger);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, state) == 0xC, horn_state);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, duration_timer_sec) == 0x10, horn_duration);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, model_audio_data) == 0x14, horn_model);
DSF_LAYOUT_ASSERT(offsetof(VehicleHornAudio, audio_emitter) == 0x18, horn_emitter);

struct VehiclePassByEmitter {
    void *wwiseObject;
    GameVehicle *vehicle;

    VehiclePassByEmitter();
};

DSF_LAYOUT_ASSERT(sizeof(VehiclePassByEmitter) == 8, pass_emitter_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePassByEmitter, vehicle) == 4, pass_emitter_vehicle);

struct GranularCandidateQueue {
    int32_t unknown00;
    int32_t candidates[10];
    int32_t cursor;

    int32_t Pop();
};

struct GranularGrainHistory {
    int32_t grains[30];

    void Push(int32_t grain);
};

struct GranularRpmHistory {
    int32_t unknown00;
    int32_t values[15];

    void ClearFrom(int32_t start);
    int32_t PopDistinct(int32_t current);
};

DSF_LAYOUT_ASSERT(sizeof(GranularCandidateQueue) == 0x30, granular_queue_size);
DSF_LAYOUT_ASSERT(offsetof(GranularCandidateQueue, candidates) == 4, granular_candidates);
DSF_LAYOUT_ASSERT(offsetof(GranularCandidateQueue, cursor) == 0x2C, granular_cursor);
DSF_LAYOUT_ASSERT(sizeof(GranularGrainHistory) == 0x78, grain_history_size);
DSF_LAYOUT_ASSERT(sizeof(GranularRpmHistory) == 0x40, rpm_history_size);
DSF_LAYOUT_ASSERT(offsetof(GranularRpmHistory, values) == 4, rpm_history_values);

struct VehicleGearEvents {
    uint8_t pad00[0x3C];
    uint32_t up;
    uint32_t down;
};

struct VehicleChallengerEvents {
    uint8_t pad00[8];
    uint32_t enter;
    uint32_t leave;
};

DSF_LAYOUT_ASSERT(offsetof(VehicleGearEvents, up) == 0x3C, VehicleGearEvents_up);
DSF_LAYOUT_ASSERT(offsetof(VehicleGearEvents, down) == 0x40, VehicleGearEvents_down);
DSF_LAYOUT_ASSERT(offsetof(VehicleChallengerEvents, enter) == 0x8, VehicleChallengerEvents_enter);
DSF_LAYOUT_ASSERT(offsetof(VehicleChallengerEvents, leave) == 0xC, VehicleChallengerEvents_leave);

struct VehicleEngineAudio {
    uint8_t pad00[7];
    bool8_t challenger;
    uint8_t pad08[0x10];
    uint32_t oneShot;
    uint8_t pad1C[0x5C];
    bool8_t alternate;
    uint8_t pad79[0xF];
    int32_t tier;
    uint8_t pad8C[0x20];
    uint32_t togglePhase;
    uint8_t padB0[0xC];
    const VehicleGearEvents *model;
    const VehicleChallengerEvents *common;
    AudioEmitter3D primaryEmitter;
    AudioEmitter3D alternateEmitter;
    uint8_t pad134[0x134];
    int32_t gear;

    void SetChallengerMode(bool8_t value);
    void CheckGearShiftEvent(int32_t current);
    bool TogglePlayerEvent(int32_t route);
    uint32_t PlayEventIfActive(uint32_t eventId, bool8_t skipIfPlaying);
    uint32_t StopAndPlayOneShotEvent(uint32_t eventId);

    uint32_t PostEngineEvent(uint32_t id);
};

DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, alternate) == 0x78, VehicleEngineAudio_alternate);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, primaryEmitter) == 0xC4, VehicleEngineAudio_primaryEmitter);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, alternateEmitter) == 0xFC, VehicleEngineAudio_alternateEmitter);

DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, challenger) == 0x7, VehicleEngineAudio_challenger);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, oneShot) == 0x18, VehicleEngineAudio_oneShot);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, tier) == 0x88, VehicleEngineAudio_tier);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, togglePhase) == 0xAC, VehicleEngineAudio_togglePhase);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, model) == 0xBC, VehicleEngineAudio_model);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, common) == 0xC0, VehicleEngineAudio_common);
DSF_LAYOUT_ASSERT(offsetof(VehicleEngineAudio, gear) == 0x268, VehicleEngineAudio_gear);

#endif
