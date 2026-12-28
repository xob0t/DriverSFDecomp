#ifndef DSF_AUDIO_PARTICLE_SOUND_EMITTER_H
#define DSF_AUDIO_PARTICLE_SOUND_EMITTER_H

#include "dsf_decomp.h"
#include <stddef.h>

typedef uint32_t AkPlayingID;
struct AudioEmitter;

// Keep the union ABI for position arguments and by-value copies.
union Vec4Union {
    Vec4f value;
};

struct ParticleSoundEmitter {
    AudioEmitter *m_wwiseEmitter;   // +0x00
    uint32_t      m_particleHandle; // +0x04
    Vec4Union     m_worldPos;       // +0x08..+0x17
    AkPlayingID   m_playingId;      // +0x18
    int32_t       m_state;          // +0x1C

    ParticleSoundEmitter() {
        m_wwiseEmitter = 0;
        m_particleHandle = 0;
        m_state = 0;
    }

    Vec4Union GetPosition() const {
        return m_worldPos;
    }

    void StopPlayback();
    __declspec(noinline) void Initialize(uint32_t handle);
    void Release();
    void Start();
    __declspec(noinline) void Stop();
};

#define PARTICLE_SOUND_STATIC_ASSERT(cond, name) typedef char particle_sound_check_##name[(cond) ? 1 : -1]
PARTICLE_SOUND_STATIC_ASSERT(sizeof(Vec4f) == 0x10, vector_size);
PARTICLE_SOUND_STATIC_ASSERT(sizeof(Vec4Union) == 0x10, position_size);
PARTICLE_SOUND_STATIC_ASSERT(offsetof(Vec4Union, value) == 0, position_value);
PARTICLE_SOUND_STATIC_ASSERT(sizeof(ParticleSoundEmitter) == 0x20, emitter_size);
PARTICLE_SOUND_STATIC_ASSERT(offsetof(ParticleSoundEmitter, m_worldPos) == 0x08, emitter_position);
PARTICLE_SOUND_STATIC_ASSERT(offsetof(ParticleSoundEmitter, m_playingId) == 0x18, emitter_playing_id);
#undef PARTICLE_SOUND_STATIC_ASSERT

struct ParticleSoundDistanceLess {
    Vec4f m_listenerPos;

    __declspec(noinline) bool operator()(const ParticleSoundEmitter &a, const ParticleSoundEmitter &b) const;
};

#endif // DSF_AUDIO_PARTICLE_SOUND_EMITTER_H
