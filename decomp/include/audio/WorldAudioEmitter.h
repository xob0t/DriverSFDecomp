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
};

class WorldAudioEmitter {
public:
    uint8_t reserved00[4];
    AudioEmitter *wwise_obj;
    uint8_t reserved08[0x80];

    WorldAudioEmitter();
};

// Only the service's leading flag is accessed here.
class WorldAudioEmitterService {
public:
    bool8_t active;

    void Shutdown();
};

DSF_LAYOUT_ASSERT(sizeof(WorldAudioEnvVolume) == 0x8C, world_env_size);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, is_inside) == 0, world_env_inside);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, env_id) == 4, world_env_id);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEnvVolume, env_param) == 8, world_env_param);
DSF_LAYOUT_ASSERT(sizeof(WorldAudioEmitter) == 0x88, world_emitter_size);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEmitter, wwise_obj) == 4, world_emitter_object);
DSF_LAYOUT_ASSERT(offsetof(WorldAudioEmitterService, active) == 0, world_emitter_active);

#endif
