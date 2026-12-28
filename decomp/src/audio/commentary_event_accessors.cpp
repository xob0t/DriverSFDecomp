#include "audio/CommentaryManagerCore.h"

// FUNCTION: DRIVER 0x00730F80
int32_t CommentaryEventExtern::GetField8A() const {
    return m_data->m_field8A;
}

// FUNCTION: DRIVER 0x00731000
uint32_t CommentaryEventExtern::GetCurrentLine(uint32_t *outSubtitleId) const {
    int32_t idx = m_data->m_currentVariationIdx;
    if (idx >= 0 && static_cast<uint32_t>(idx) < 3u) {
        if (outSubtitleId != 0) {
            *outSubtitleId = m_data->m_subtitleIds[idx];
        }
        return m_data->m_wwiseEventIds[idx];
    }
    return 0;
}

// FUNCTION: DRIVER 0x007310B0
bool CommentaryEvent::HasStickyQueueFlag() const {
    return m_data->m_stickyQueue != 0;
}

// FUNCTION: DRIVER 0x007310F0
const char *CommentaryEvent::GetFollowUpEventName() const {
    return m_data->m_followUpEvent;
}

// FUNCTION: DRIVER 0x007312A0
uint8_t CommentaryEvent::GetEffectivePriority() const {
    if (m_data->HasForcePriority1()) {
        return 1;
    }
    return m_data->m_currentPriority;
}
