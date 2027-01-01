#ifndef DSF_WORLD_AUDIO_EMITTER_H
#define DSF_WORLD_AUDIO_EMITTER_H

#include "common/dsf_base.h"

struct AudioEmitter;

class WorldAudioEnvVolume {
public:
    bool8_t is_inside;
    uint8_t reserved01[3];
    uint32_t env_id;
    float env_param;
    uint8_t reserved0C[0x80];

    WorldAudioEnvVolume();
    __declspec(noinline) ~WorldAudioEnvVolume();
    __declspec(noinline) void Deactivate();
};

class WorldAudioEmitter {
public:
    uint8_t reserved00[4];
    AudioEmitter *wwise_obj;
    uint8_t reserved08[0x80];

    WorldAudioEmitter();
    __declspec(noinline) ~WorldAudioEmitter();
    __declspec(noinline) void Stop();
};

struct WorldAudioEmitterSlot {
    uint32_t m_uid;
    WorldAudioEmitter m_emitter;
    int32_t m_ttl;
    bool8_t m_isFree;
    uint8_t m_pad91[3];
    inline void Reset() { m_uid = 0; m_ttl = 0; m_isFree = 1; }
};

class WorldAudioEmitterService {
public:
    bool8_t active;
    uint8_t m_pad01[3];
    int32_t m_queryTickCountdown;
    WorldAudioEmitterSlot m_emitterSlots[3];
    WorldAudioEnvVolume m_envVolumes[5];
    WorldAudioEmitterService();
    ~WorldAudioEmitterService();
    void Start();
    void Shutdown();
};
DSF_LAYOUT_ASSERT(sizeof(WorldAudioEmitterSlot) == 0x94, world_emitter_slot_size);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEmitterService, m_envVolumes) == 0x1c4, world_service_volumes);
DSF_LAYOUT_ASSERT(sizeof(WorldAudioEmitterService) == 0x480, world_service_size);

DSF_LAYOUT_ASSERT(sizeof(WorldAudioEnvVolume) == 0x8C, world_env_size);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, is_inside) == 0, world_env_inside);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, env_id) == 4, world_env_id);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, env_param) == 8, world_env_param);
DSF_LAYOUT_ASSERT(sizeof(WorldAudioEmitter) == 0x88, world_emitter_size);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEmitter, wwise_obj) == 4, world_emitter_object);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEmitterService, active) == 0, world_emitter_active);

#endif
