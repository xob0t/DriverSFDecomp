#ifndef DSF_REPLAY_REPLAY_EVENT_ENVELOPE_H
#define DSF_REPLAY_REPLAY_EVENT_ENVELOPE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Exact 16-byte Replay event record envelope (PC 1.04 0x007467D0 / 0x00746400).
struct ReplayEventEnvelope {
    uint16_t             m_clientId;    // +0x00
    uint16_t             m_flags;       // +0x02
    float                m_timestamp;   // +0x04
    uint32_t             m_payloadSize; // +0x08
    ReplayEventEnvelope *m_next;        // +0x0C
};

DSF_LAYOUT_ASSERT(sizeof(ReplayEventEnvelope) == 0x10, ReplayEventEnvelope_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventEnvelope, m_clientId) == 0x00, ReplayEventEnvelope_m_clientId);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventEnvelope, m_flags) == 0x02, ReplayEventEnvelope_m_flags);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventEnvelope, m_timestamp) == 0x04, ReplayEventEnvelope_m_timestamp);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventEnvelope, m_payloadSize) == 0x08, ReplayEventEnvelope_m_payloadSize);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventEnvelope, m_next) == 0x0C, ReplayEventEnvelope_m_next);

#endif // DSF_REPLAY_REPLAY_EVENT_ENVELOPE_H
