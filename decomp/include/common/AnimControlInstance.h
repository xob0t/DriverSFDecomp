#ifndef DSF_ANIM_CONTROL_INSTANCE_H
#define DSF_ANIM_CONTROL_INSTANCE_H
#include "common/dsf_base.h"
#include <stddef.h>
struct AnimEventKey;

struct AnimControlParam {
    uint32_t param_id;                          // +0x00
    float values[4];                            // +0x04
    void *desc;                                 // +0x14
};

DSF_LAYOUT_ASSERT(offsetof(AnimControlParam, param_id) == 0x00, AnimControlParam_param_id);
DSF_LAYOUT_ASSERT(offsetof(AnimControlParam, values) == 0x04, AnimControlParam_values);
DSF_LAYOUT_ASSERT(offsetof(AnimControlParam, desc) == 0x14, AnimControlParam_desc);
DSF_LAYOUT_ASSERT(sizeof(AnimControlParam) == 0x18, AnimControlParam_size);

struct AnimControlInstance {
    uint32_t state_00;                          // +0x00
    void *owner_or_asset;                       // +0x04
    uint8_t block_a[56];                        // +0x08
    uint8_t block_b[56];                        // +0x40
    void *last_non_transient_node;              // +0x78
    float transition_elapsed;                   // +0x7C
    float prev_transition_elapsed;              // +0x80
    float random_phase;                         // +0x84
    uint32_t active_event_mask;                 // +0x88
    uint32_t param_count;                       // +0x8C
    AnimControlParam params[16];                // +0x90
    uint32_t event_count;                       // +0x210
    uint32_t events[8];                         // +0x214
    bool8_t flag_234;                           // +0x234
    uint8_t opaque_235[0x3];                    // +0x235
    uint32_t field_238;                         // +0x238
    float float_23c;                            // +0x23C
    float float_240;                            // +0x240
    uint32_t field_244;                         // +0x244
    void *active_transition;                    // +0x248

    __declspec(noinline) ~AnimControlInstance();
    void Construct();
    void PushEvent(const uint32_t *eventId);
    bool HasTransitionForEvent(const AnimEventKey &eventKey);
    __declspec(noinline) void ClearActiveHeaders();
    AnimControlParam **FindParam(AnimControlParam **out, const uint32_t *name);
};

DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, state_00) == 0x00, AnimControlInstance_state_00);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, owner_or_asset) == 0x04, AnimControlInstance_owner_or_asset);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, block_a) == 0x08, AnimControlInstance_block_a);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, block_b) == 0x40, AnimControlInstance_block_b);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, last_non_transient_node) == 0x78, AnimControlInstance_last_non_transient_node);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, transition_elapsed) == 0x7C, AnimControlInstance_transition_elapsed);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, prev_transition_elapsed) == 0x80, AnimControlInstance_prev_transition_elapsed);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, random_phase) == 0x84, AnimControlInstance_random_phase);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, active_event_mask) == 0x88, AnimControlInstance_active_event_mask);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, param_count) == 0x8C, AnimControlInstance_param_count);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, params) == 0x90, AnimControlInstance_params);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, event_count) == 0x210, AnimControlInstance_event_count);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, events) == 0x214, AnimControlInstance_events);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, flag_234) == 0x234, AnimControlInstance_flag_234);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, field_238) == 0x238, AnimControlInstance_field_238);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, float_23c) == 0x23C, AnimControlInstance_float_23c);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, float_240) == 0x240, AnimControlInstance_float_240);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, field_244) == 0x244, AnimControlInstance_field_244);
DSF_LAYOUT_ASSERT(offsetof(AnimControlInstance, active_transition) == 0x248, AnimControlInstance_active_transition);
DSF_LAYOUT_ASSERT(sizeof(AnimControlInstance) == 0x24C, AnimControlInstance_size);

#endif
