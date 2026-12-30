#ifndef DSF_WORLD_FCHUNK_REQUEST_FLAGS_H
#define DSF_WORLD_FCHUNK_REQUEST_FLAGS_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace chunk request flags wrapper (size 0x04).
struct FChunkRequestFlags {
    uint32_t m_flags;

    FChunkRequestFlags() : m_flags(0) {}
    FChunkRequestFlags(const FChunkRequestFlags &other) : m_flags(other.m_flags) {}
};

DSF_LAYOUT_ASSERT(sizeof(FChunkRequestFlags) == 0x04, FChunkRequestFlags_size);
DSF_LAYOUT_ASSERT(offsetof(FChunkRequestFlags, m_flags) == 0x00, FChunkRequestFlags_m_flags);

#endif // DSF_WORLD_FCHUNK_REQUEST_FLAGS_H
