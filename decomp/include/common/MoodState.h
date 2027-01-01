#ifndef DSF_COMMON_MOOD_STATE_H
#define DSF_COMMON_MOOD_STATE_H

#include "dsf_decomp.h"
#include <stddef.h>

struct MoodBlendSlot {
    uint16_t m_a;
    uint16_t m_b;
    float    m_weight;
};

__forceinline MoodBlendSlot MakeMoodBlendSlot(uint16_t a, uint16_t b, float w) {
    MoodBlendSlot s;
    s.m_a = a;
    s.m_b = b;
    s.m_weight = w;
    return s;
}

struct MoodState {
    Vec4f         vec4_params[20];     // +0x000
    float         scalar_params[48];   // +0x140
    MoodBlendSlot blend_slots[2];      // +0x200
    float         group_weights[14];   // +0x210
    float         discrete_threshold;  // +0x248

    __declspec(noinline) MoodState();
    void ResetDefaults();
    MoodState(const MoodState &rhs);

    void ZeroAll();
};

#define MOOD_STATE_STATIC_ASSERT(cond, name) typedef char assert_mood_state_##name[(cond) ? 1 : -1]
MOOD_STATE_STATIC_ASSERT(sizeof(MoodBlendSlot) == 0x08, blend_slot_size);
MOOD_STATE_STATIC_ASSERT(offsetof(MoodState, vec4_params) == 0x000, vec4_params);
MOOD_STATE_STATIC_ASSERT(offsetof(MoodState, scalar_params) == 0x140, scalar_params);
MOOD_STATE_STATIC_ASSERT(offsetof(MoodState, blend_slots) == 0x200, blend_slots);
MOOD_STATE_STATIC_ASSERT(offsetof(MoodState, group_weights) == 0x210, group_weights);
MOOD_STATE_STATIC_ASSERT(offsetof(MoodState, discrete_threshold) == 0x248, threshold);
MOOD_STATE_STATIC_ASSERT(sizeof(MoodState) == 0x24C, size);
#undef MOOD_STATE_STATIC_ASSERT

#endif // DSF_COMMON_MOOD_STATE_H
