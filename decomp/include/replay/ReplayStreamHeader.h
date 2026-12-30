#ifndef DSF_REPLAY_REPLAY_STREAM_HEADER_H
#define DSF_REPLAY_REPLAY_STREAM_HEADER_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct ReplaySeekPoint {
    float    m_timeKey;      // +0x00
    uint32_t m_streamOffset; // +0x04
};

// Shared global-namespace ReplayStreamHeader (ReplayStream+0x10, size 0x7FF8).
struct ReplayStreamHeader {
    uint32_t        m_version;                  // +0x00 (ReplayStream+0x10)
    uint32_t        m_seekPointCount;           // +0x04 (ReplayStream+0x14)
    float           m_metaFloats[4];            // +0x08 (ReplayStream+0x18)
    ReplaySeekPoint m_seekPoints[64];           // +0x18 (ReplayStream+0x28)
    uint8_t         m_metadataPayload[0x7DE0];  // +0x218 (ReplayStream+0x228)
};

DSF_LAYOUT_ASSERT(sizeof(ReplaySeekPoint) == 0x08, ReplaySeekPoint_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayStreamHeader) == 0x7FF8, ReplayStreamHeader_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayStreamHeader, m_seekPoints) == 0x18, ReplayStreamHeader_m_seekPoints);
DSF_LAYOUT_ASSERT(offsetof(ReplayStreamHeader, m_metadataPayload) == 0x218, ReplayStreamHeader_m_metadataPayload);

#endif // DSF_REPLAY_REPLAY_STREAM_HEADER_H
