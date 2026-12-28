#ifndef DSF_PROFILE_INPUT_CONTROL_SLOT_H
#define DSF_PROFILE_INPUT_CONTROL_SLOT_H

#include "common/dsf_integer_types.h"

struct InputControlSlot {
    uint32_t m_fields[5];

    bool IsPressed();
};

typedef char assert_input_control_slot_size[sizeof(InputControlSlot) == 0x14 ? 1 : -1];
typedef char assert_input_control_slot_align[__alignof(InputControlSlot) == 4 ? 1 : -1];

#endif
