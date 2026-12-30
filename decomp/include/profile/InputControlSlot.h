#ifndef DSF_PROFILE_INPUT_CONTROL_SLOT_H
#define DSF_PROFILE_INPUT_CONTROL_SLOT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct InputControlSlot {
    int32_t  m_pad00;    // +0x00
    float    m_value;    // +0x04
    bool8_t  m_latched;  // +0x08
    bool8_t  m_enabled;  // +0x09
    uint16_t m_pad0A;    // +0x0A
    int32_t  m_sensMode; // +0x0C
    void    *m_self;     // +0x10

    void SetEnabled(bool8_t enabled);
    bool IsPressed();
    float GetValue() const;
};

#define INPUT_SLOT_STATIC_ASSERT(cond, name) typedef char assert_##name[(cond) ? 1 : -1]
INPUT_SLOT_STATIC_ASSERT(sizeof(InputControlSlot) == 0x14, input_control_slot_size);
INPUT_SLOT_STATIC_ASSERT(__alignof(InputControlSlot) == 4, input_control_slot_align);

INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_pad00) == 0x00, input_control_slot_pad00);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_value) == 0x04, input_control_slot_value);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_latched) == 0x08, input_control_slot_latched);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_enabled) == 0x09, input_control_slot_enabled);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_pad0A) == 0x0A, input_control_slot_pad0a);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_sensMode) == 0x0C, input_control_slot_sens_mode);
INPUT_SLOT_STATIC_ASSERT(offsetof(InputControlSlot, m_self) == 0x10, input_control_slot_self);

#undef INPUT_SLOT_STATIC_ASSERT

#endif
