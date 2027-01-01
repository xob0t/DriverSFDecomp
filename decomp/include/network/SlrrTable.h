#ifndef DSF_NETWORK_SLRR_TABLE_H
#define DSF_NETWORK_SLRR_TABLE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct SlrrEntry {
    uint32_t m_stringOffset; // +0x00
    uint32_t m_stringId;     // +0x04
};

class ChunkReader;

class SlrrTable {
public:
    int32_t   *m_headerPtr;     // +0x00 (*m_headerPtr == entry count)
    SlrrEntry *m_entriesPtr;    // +0x04
    uint8_t   *m_stringDataPtr; // +0x08

    SlrrTable();
    ~SlrrTable();
    void Reset();
    bool Load(ChunkReader *source, uint32_t index);
    const uint8_t *FindById(uint32_t stringId) const;
    SlrrEntry *BinarySearchEntry(uint32_t stringId) const;
};

#define DSF_SLRR_TABLE_STATIC_ASSERT(cond, name) typedef char dsf_slrr_table_sa_##name[(cond) ? 1 : -1]
DSF_SLRR_TABLE_STATIC_ASSERT(sizeof(SlrrEntry) == 8, SlrrEntry_size);
DSF_SLRR_TABLE_STATIC_ASSERT(offsetof(SlrrEntry, m_stringOffset) == 0, SlrrEntry_offset);
DSF_SLRR_TABLE_STATIC_ASSERT(offsetof(SlrrEntry, m_stringId) == 4, SlrrEntry_id);
DSF_SLRR_TABLE_STATIC_ASSERT(sizeof(SlrrTable) == 12, SlrrTable_size);
DSF_SLRR_TABLE_STATIC_ASSERT(offsetof(SlrrTable, m_headerPtr) == 0, SlrrTable_hdr);
DSF_SLRR_TABLE_STATIC_ASSERT(offsetof(SlrrTable, m_entriesPtr) == 4, SlrrTable_entries);
DSF_SLRR_TABLE_STATIC_ASSERT(offsetof(SlrrTable, m_stringDataPtr) == 8, SlrrTable_strdata);
#undef DSF_SLRR_TABLE_STATIC_ASSERT

#endif // DSF_NETWORK_SLRR_TABLE_H
