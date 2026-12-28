#ifndef DSF_PROFILE_INPUT_CONTROL_SET_TYPES_H
#define DSF_PROFILE_INPUT_CONTROL_SET_TYPES_H

#include "dsf_decomp.h"

struct InputKeyNameEntry {
    const char *m_tokenName;     // +0x00
    uint16_t    m_inputCode;     // +0x04
    uint16_t    m_uiIconGlyphId; // +0x06
};

struct ActionBindingSlot {
    uint16_t m_code;      // +0x00 (0x8000 = unbound)
    uint8_t  m_isButton;  // +0x02 (1 = button, 0 = axis)
    uint8_t  m_inverted;  // +0x03 (axis invert flag)
};

struct ControlSetRawEntryHeader {
    uint8_t m_isAxis;    // +0x00
    uint8_t m_slotCount; // +0x01 (2)
    uint8_t m_pad_02[2]; // +0x02
};

struct ControlSetRawEntry {
    union {
        struct {
            uint8_t           m_isAxis;     // +0x00
            uint8_t           m_slotCount;  // +0x01 (2)
            uint8_t           m_pad_02[2];  // +0x02
            ActionBindingSlot m_slots[2];   // +0x04 (primary=[0], secondary=[1])
        };
        ActionBindingSlot m_slotWords[3];   // [0]=header, [1]=primary, [2]=secondary
    };
};

struct ControlSetRawTable {
    int32_t            m_count;      // +0x00
    ControlSetRawEntry m_entries[1]; // +0x04
};

struct ControlSetActionRange {
    ControlSetRawTable *m_table;         // +0x00
    int32_t             m_firstActionId; // +0x04
    int32_t             m_endActionId;   // +0x08
    uint32_t            m_tableByteSize; // +0x0C

    ControlSetActionRange();
};

struct ControlSetGroupTable {
    ControlSetActionRange m_groups[4];
};

class TextFileReader {
public:
    char    *m_buffer;     // +0x00
    int32_t  m_length;     // +0x04
    int32_t  m_fileHandle; // +0x08

    TextFileReader();
    ~TextFileReader();
};

#define CONTROL_STATIC_ASSERT(cond, name) typedef char control_check_##name[(cond) ? 1 : -1]
CONTROL_STATIC_ASSERT(sizeof(ActionBindingSlot) == 4, slot_size);
CONTROL_STATIC_ASSERT(sizeof(ControlSetRawEntryHeader) == 4, entry_header_size);
CONTROL_STATIC_ASSERT(sizeof(ControlSetRawEntry) == 12, entry_size);
CONTROL_STATIC_ASSERT(sizeof(ControlSetActionRange) == 16, range_size);
CONTROL_STATIC_ASSERT(sizeof(ControlSetGroupTable) == 64, group_size);
#undef CONTROL_STATIC_ASSERT

#endif // DSF_PROFILE_INPUT_CONTROL_SET_TYPES_H
