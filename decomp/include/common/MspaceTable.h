#ifndef DSF_COMMON_MSPACE_TABLE_H
#define DSF_COMMON_MSPACE_TABLE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class MspaceTable {
public:
    void *m_mspaces[7]; // +0x00

    bool CreateSlot(uint32_t capacity, int32_t slot, bool threadSafe);
    void DestroySlot(int32_t slot);
    void SetSlotThreadSafe(int32_t slot, bool threadSafe);
    void *Alloc(uint32_t size, int32_t slot);
    void *Memalign(uint32_t alignment, uint32_t size, int32_t slot);
    void *Realloc(void *ptr, uint32_t size, int32_t slot);
    void Free(void *ptr, int32_t slot);
    void GetSlotStats(int32_t slot, uint32_t *outA, uint32_t *outB, uint32_t *outC);
    void DestroyAll();
};

#define MSPACE_STATIC_ASSERT(cond, name) typedef char assert_##name[(cond) ? 1 : -1]
MSPACE_STATIC_ASSERT(offsetof(MspaceTable, m_mspaces) == 0, mspace_table_slots);
MSPACE_STATIC_ASSERT(sizeof(MspaceTable) == 0x1C, mspace_table_size);
#undef MSPACE_STATIC_ASSERT

extern MspaceTable *g_HeapManager;

#endif
