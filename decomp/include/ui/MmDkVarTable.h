#ifndef DSF_DECOMP_UI_MMDK_VAR_TABLE_H
#define DSF_DECOMP_UI_MMDK_VAR_TABLE_H

#include "dsf_decomp.h"

class MmDkVarTableOverflow {
public:
    void *GetSlot(int32_t idx);
};

class MmDkVarTable {
public:
    uint32_t             m_unk00;       // +0x00
    void                *m_slots[0xE6]; // +0x04
    MmDkVarTableOverflow m_overflow;    // +0x39C

    void *GetSlot(int32_t idx);
    __forceinline void *GetSlotInline(int32_t idx) {
        if (idx < 0) {
            return 0;
        }
        if (idx < 0xE6) {
            return m_slots[idx];
        }
        return m_overflow.GetSlot(idx);
    }
};

#endif
