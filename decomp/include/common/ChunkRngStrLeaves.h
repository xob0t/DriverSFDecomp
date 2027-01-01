#ifndef DSF_CHUNKRNGSTRLEAVES_H
#define DSF_CHUNKRNGSTRLEAVES_H

#include "common/dsf_base.h"
#include "common/SafeString.h"
#include "common/LaggedFibRng.h"

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// =========================================================================
// Safe String Copy Utilities (TU-28)
// =========================================================================

// 0x00903BB0: ?Game_StrncpySafe@@YAHPADIPBDI@Z
int32_t __cdecl Game_StrncpySafe(char *dst, uint32_t dstSize, const char *src, uint32_t maxCount);

// 0x00903CF0: ?WStr_CopySafe@@YAHPAGIPBG@Z
int32_t __cdecl WStr_CopySafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src);

// =========================================================================
// ChunkReader (TU-28) - CHNK v3 Archive Reader
// =========================================================================

// 0x00E3AF64: primary vtable (slot 0 = 0x008FC730 scalar deleting dtor for virtual ~ChunkReader at 0x008FBE80)

#include "world/ChunkReader.h"

DSF_LAYOUT_ASSERT(__has_virtual_destructor(ChunkReader) && offsetof(ChunkReader, m_sourceMode) == 4, chunk_reader_vftable);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_sourceMode) == 0x0004, chunk_reader_source_mode);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_entries) == 0x0008, chunk_reader_entries);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_entryCount) == 0x44C8, chunk_reader_entry_count);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_payloadPtrs) == 0x44CC, chunk_reader_payload_ptrs);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_ptrCount) == 0x55FC, chunk_reader_ptr_count);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_fileHandle) == 0x5600, chunk_reader_file_handle);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_parentReader) == 0x5604, chunk_reader_parent_reader);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_parentEntryIndex) == 0x5608, chunk_reader_parent_entry_idx);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_childRefcount) == 0x560C, chunk_reader_child_refcount);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_asyncState) == 0x5610, chunk_reader_async_state);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_headerReadFlag) == 0x5614, chunk_reader_header_read_flag);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_openSucceeded) == 0x5615, chunk_reader_open_succeeded);
DSF_LAYOUT_ASSERT(sizeof(ChunkReader) == 0x5618, chunk_reader_size);

// =========================================================================
// FixedArray8Cap48 (TU-28) - VehicleSimulationArbiter Active Score Array
// =========================================================================

class GameVehicle;

struct SimScorePair {
    GameVehicle *m_vehicle; // +0x00
    float        m_score;   // +0x04

    __forceinline SimScorePair() {}
    __forceinline SimScorePair(GameVehicle *v, float s) : m_vehicle(v), m_score(s) {}
};

struct ActiveScoreIter {
    SimScorePair *m_ptr;
    ActiveScoreIter() {}
    ActiveScoreIter(SimScorePair *p) : m_ptr(p) {}
    ActiveScoreIter(const ActiveScoreIter &o) : m_ptr(o.m_ptr) {}
};

struct FixedArray8Cap48 {
    SimScorePair m_data[48]; // +0x000..+0x17F
    int32_t      m_count;    // +0x180

    ActiveScoreIter EraseAt(SimScorePair *pos); // 0x008F8CF0: ?EraseAt@FixedArray8Cap48@@QAE?AUActiveScoreIter@@PAUSimScorePair@@@Z
};

DSF_LAYOUT_ASSERT(offsetof(SimScorePair, m_vehicle) == 0x00, sim_score_pair_vehicle);
DSF_LAYOUT_ASSERT(offsetof(SimScorePair, m_score) == 0x04, sim_score_pair_score);
DSF_LAYOUT_ASSERT(sizeof(SimScorePair) == 0x08, sim_score_pair_size);
DSF_LAYOUT_ASSERT(sizeof(ActiveScoreIter) == 0x04, active_score_iter_size);
DSF_LAYOUT_ASSERT(offsetof(FixedArray8Cap48, m_data) == 0x000, fixed_array8_cap48_data);
DSF_LAYOUT_ASSERT(offsetof(FixedArray8Cap48, m_count) == 0x180, fixed_array8_cap48_count);
DSF_LAYOUT_ASSERT(sizeof(FixedArray8Cap48) == 0x184, fixed_array8_cap48_size);

#endif // DSF_CHUNKRNGSTRLEAVES_H
