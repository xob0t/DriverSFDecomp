#ifndef DSF_AUDIO_EMITTER_PTR_H
#define DSF_AUDIO_EMITTER_PTR_H

struct AudioEmitter;

struct AudioEmitterPtr {
    AudioEmitter *m_ptr;

    AudioEmitterPtr() {}
    AudioEmitterPtr(AudioEmitter *p) : m_ptr(p) {}
    AudioEmitterPtr(const AudioEmitterPtr &other) : m_ptr(other.m_ptr) {}
};

#endif
