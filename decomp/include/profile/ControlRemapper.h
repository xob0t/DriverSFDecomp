#ifndef DSF_PROFILE_CONTROL_REMAPPER_H
#define DSF_PROFILE_CONTROL_REMAPPER_H

#include "common/dsf_base.h"

// Field groups mirror the offsets in the PC control-remapper record.
struct ControlRemapper {
    void NoOpDtor();
    int32_t active_device_type;
    int32_t pad_index;
    uint32_t pending_action_category_prevkey[3];
    uint8_t slot_flag_listening_completed[3];
    uint8_t m_pad_17;
    uint32_t pending_row_and_active_page[2];

    uint32_t GetRowCount() const;
    bool8_t IsListening() const;
    bool8_t IsRemapCompleted() const;
    void ClearRemapCompleted();
    void MarkRemapCompleted();
};

DSF_LAYOUT_ASSERT(offsetof(ControlRemapper, slot_flag_listening_completed) == 0x14, remap_flags);
DSF_LAYOUT_ASSERT(offsetof(ControlRemapper, pending_row_and_active_page) == 0x18, remap_row);
DSF_LAYOUT_ASSERT(sizeof(ControlRemapper) == 0x20, remap_prefix);

extern uint32_t g_ControlRemapPageRowCounts[2];

#endif
