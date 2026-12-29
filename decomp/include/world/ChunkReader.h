#ifndef DSF_WORLD_CHUNK_READER_H
#define DSF_WORLD_CHUNK_READER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class ChunkReader {
public:
    void        **m_vftable;           // +0x0000
    int32_t       m_sourceMode;        // +0x0004
    uint8_t       m_entries[17600];    // +0x0008
    uint32_t      m_entryCount;        // +0x44C8
    void         *m_payloadPtrs[1100]; // +0x44CC
    uint32_t      m_ptrCount;          // +0x55FC
    int32_t       m_fileHandle;        // +0x5600
    ChunkReader  *m_parentReader;      // +0x5604
    int32_t       m_parentEntryIndex;  // +0x5608
    int32_t       m_childRefcount;     // +0x560C
    uint32_t      m_asyncState;        // +0x5610
    uint8_t       m_headerReadFlag;    // +0x5614
    bool8_t       m_openSucceeded;     // +0x5615
    uint8_t       m_pad_5616[2];       // +0x5616 (total 0x5618)

    ChunkReader();
    ~ChunkReader();
    bool OpenFromMemory(void *data, uint32_t flags);
    uint32_t GetEntryCount() const;
    uint32_t GetTag(uint32_t entryIndex) const;
    uint8_t GetVersion(uint32_t entryIndex) const;
    void *GetPtr(uint32_t entryIndex) const;
};

#define CHUNK_READER_STATIC_ASSERT(cond, name) typedef char assert_chunk_reader_##name[(cond) ? 1 : -1]
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_entryCount) == 0x44C8, count);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_payloadPtrs) == 0x44CC, payload);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_ptrCount) == 0x55FC, ptr_count);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_openSucceeded) == 0x5615, open);
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkReader) == 0x5618, size);
#undef CHUNK_READER_STATIC_ASSERT

#endif
