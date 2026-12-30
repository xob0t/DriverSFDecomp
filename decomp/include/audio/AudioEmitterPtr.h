#ifndef DSF_AUDIO_EMITTER_PTR_H
#define DSF_AUDIO_EMITTER_PTR_H

struct AudioEmitter;

struct AudioEmitterPtr {
    AudioEmitter *m_ptr;

    AudioEmitterPtr() {}
    AudioEmitterPtr(AudioEmitter *p) : m_ptr(p) {}
    AudioEmitterPtr(const AudioEmitterPtr &other) : m_ptr(other.m_ptr) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(AudioEmitterPtr) == 4, audio_emitter_ptr_size);
DSF_LAYOUT_ASSERT(offsetof(AudioEmitterPtr, m_ptr) == 0, audio_emitter_ptr_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
