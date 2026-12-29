#ifndef DSF_WORLD_ANIMATED_PROP_HANDLE_H
#define DSF_WORLD_ANIMATED_PROP_HANDLE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct AnimatedPropInstance;

struct AnimatedPropHandle {
    AnimatedPropInstance *m_instance; // +0x00
    int32_t               m_generation; // +0x04

    AnimatedPropHandle() : m_instance(0), m_generation(0) {}
};

extern AnimatedPropHandle g_InvalidAnimatedPropHandle;

#define ANIM_HANDLE_STATIC_ASSERT(cond, name) typedef char assert_anim_handle_##name[(cond) ? 1 : -1]
ANIM_HANDLE_STATIC_ASSERT(sizeof(AnimatedPropHandle) == 8, handle_size);
ANIM_HANDLE_STATIC_ASSERT(__alignof(AnimatedPropHandle) == 4, handle_alignment);
ANIM_HANDLE_STATIC_ASSERT(offsetof(AnimatedPropHandle, m_instance) == 0, instance_ptr);
ANIM_HANDLE_STATIC_ASSERT(offsetof(AnimatedPropHandle, m_generation) == 4, generation);
#undef ANIM_HANDLE_STATIC_ASSERT

#endif
