#ifndef DSF_WORLD_CHUNK_READER_H
#define DSF_WORLD_CHUNK_READER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct ChunkFileHeader {
    uint32_t m_magic;       // +0x00 ('CHNK' = 0x4B4E4843)
    uint32_t m_reserved04;  // +0x04
    uint32_t m_entryCount;  // +0x08
    uint32_t m_version;     // +0x0C
};

struct ChunkEntry {
    uint32_t m_tag;        // +0x00: FourCC chunk type tag
    uint32_t m_offset;     // +0x04: byte offset of chunk payload from archive start
    uint8_t  m_version;    // +0x08: per-entry format version byte
    uint8_t  m_nameLen;    // +0x09: trailing entry name byte length
    uint8_t  m_alignShift; // +0x0A: log2 alignment
    uint8_t  m_isBorrowed; // +0x0B: 1 if payload pointer aliases external memory
    uint32_t m_size;       // +0x0C: unaligned payload byte length
};

template <typename T, uint32_t Capacity>
struct ChunkFixedArray {
    T        m_data[Capacity];
    uint32_t m_count;

    void Resize(uint32_t newCount, const T &fillValue);
};

typedef ChunkFixedArray<ChunkEntry, 1100> ChunkEntryArray;
typedef ChunkFixedArray<void *, 1100> ChunkPtrArray;

class ChunkReader {
public:
    int32_t       m_sourceMode;        // +0x0004
    union {
        struct {
            ChunkEntry m_entries[1100]; // +0x0008..+0x44C7
            uint32_t   m_entryCount;    // +0x44C8
        };
        ChunkEntryArray m_entriesArr;
    };
    union {
        struct {
            void     *m_payloadPtrs[1100]; // +0x44CC..+0x55FB
            uint32_t  m_ptrCount;          // +0x55FC
        };
        ChunkPtrArray m_payloadPtrsArr;
    };
    int32_t       m_fileHandle;        // +0x5600
    ChunkReader  *m_parentReader;      // +0x5604
    int32_t       m_parentEntryIndex;  // +0x5608
    int32_t       m_childRefcount;     // +0x560C
    uint32_t      m_asyncState;        // +0x5610
    uint8_t       m_headerReadFlag;    // +0x5614
    bool          m_openSucceeded;     // +0x5615
    uint8_t       m_pad_5616[2];       // +0x5616..+0x5617 (total 0x5618)

    ChunkReader();
    virtual ~ChunkReader();
    bool OpenFromMemory(void *data, uint32_t flags);
    bool OpenSyncHeader();
    bool SerializeEntryPayload(uint32_t index, uint8_t *out);
    void Close();
    void CloseThunk();
    bool LoadMem(const void *buf, int32_t isBorrowed, uint32_t unusedFlag);
    bool Open(const char *path, bool async, bool flag200);
    uint32_t ChainSize();
    void ChainRead(void *dst, uint32_t size);
    void ChainWait();
    bool8_t ChainBusy();
    void Seek(uint32_t offset);
    void SetData(uint32_t entryIndex, void *data, uint32_t size, int32_t isBorrowed, int32_t alignment);
    uint32_t GetEntryCount() const;
    uint32_t GetTag(uint32_t entryIndex) const;
    uint8_t GetVersion(uint32_t entryIndex) const;
    void *GetPtr(uint32_t entryIndex) const;
    uint32_t GetSize(uint32_t entryIndex);
    void GetName(uint32_t idx, char *outName);
    bool RequiresAsyncCopy();
    uint32_t Size(int32_t entryIndex);
    void *Ptr(int32_t entryIndex);
    uint32_t ReadSize(int32_t entryIndex, int32_t sectorSize);
    void *ReadEntry(uint32_t entryIndex, void *dst, int32_t storePtr);
    bool Poll();
    void FillPaddingPattern(void *dst, uint32_t byteCount) const;
    uint32_t MaxEntryAlignment() const;
    void SetEntry(uint32_t entryIndex, uint32_t size, uint8_t isBorrowed, int32_t alignment);
    uint32_t AlignedSize(uint32_t entryIndex) const;
};

#define CHUNK_READER_STATIC_ASSERT(cond, name) typedef char assert_chunk_reader_##name[(cond) ? 1 : -1]
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkFileHeader) == 0x10, hdr_size);
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkEntry) == 0x10, entry_size);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkEntryArray, m_count) == 0x44C0, entry_arr_count);
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkEntryArray) == 0x44C4, entry_arr_size);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkPtrArray, m_count) == 0x1130, ptr_arr_count);
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkPtrArray) == 0x1134, ptr_arr_size);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_entries) == 0x0008, entries);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_entryCount) == 0x44C8, count);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_payloadPtrs) == 0x44CC, payload);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_ptrCount) == 0x55FC, ptr_count);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_parentReader) == 0x5604, parent);
CHUNK_READER_STATIC_ASSERT(offsetof(ChunkReader, m_openSucceeded) == 0x5615, open);
CHUNK_READER_STATIC_ASSERT(sizeof(ChunkReader) == 0x5618, size);
#undef CHUNK_READER_STATIC_ASSERT

#endif
