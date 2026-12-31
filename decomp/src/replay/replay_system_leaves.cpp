#include "replay/ReplaySystemLeaves.h"

// FUNCTION: DRIVER 0x00737990
float ReplaySystem::GetStreamStartTime() const {
    if (m_activeStream != 0 && m_activeStream->m_headerPage.m_header.m_seekPointCount != 0) {
        return m_activeStream->m_headerPage.m_header.m_seekPoints[0].m_timeKey;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x007379B0
float ReplaySystem::GetStreamEndTime() const {
    ReplayStream *stream = m_activeStream;
    if (stream != 0 && stream->m_headerPage.m_header.m_seekPointCount != 0) {
        _ReadWriteBarrier();
        return stream->m_headerPage.m_header.m_seekPoints[stream->m_headerPage.m_header.m_seekPointCount - 1].m_timeKey;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00737BD0
uint32_t ReplaySystem::GetSeekPointCount() const {
    ReplayStreamHeader *hdr = GetActiveStreamHeaderInline();
    if (hdr != 0) {
        return hdr->m_seekPointCount;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00737BF0
float ReplaySystem::GetSeekPointTime(uint32_t index) const {
    ReplayStreamHeader *hdr = GetActiveStreamHeaderInline();
    if (hdr != 0 && index < hdr->m_seekPointCount) {
        return hdr->m_seekPoints[index].m_timeKey;
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00737C50
void ReplaySystem::ResetTrimToFullStream() {
    m_trimStartSeekIdx = 0;
    m_trimEndSeekIdx = GetActiveStreamHeaderInline()->m_seekPointCount - 1;
    m_directorTrack.DeserializeRecordedEntries(
        GetActiveStreamHeaderInline()->m_metadataPayload,
        GetActiveStreamHeaderInline()->m_seekPoints[0].m_timeKey);
}

// FUNCTION: DRIVER 0x00737E00 SIZE 0x63
void ReplaySystem::SetTrimStartSeekIndexForTime(float targetTime) {
    ReplayStreamHeader *hdr = GetActiveStreamHeaderInline();
    if (GetActiveSeekPointCount() > 2) {
        for (uint32_t idx = m_trimStartSeekIdx; idx < m_trimEndSeekIdx; ++idx) {
            if (hdr->m_seekPoints[idx + 1].m_timeKey > targetTime) {
                m_trimStartSeekIdx = idx;
                return;
            }
        }
    }
}


