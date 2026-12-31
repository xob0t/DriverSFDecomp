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

// FUNCTION: DRIVER 0x00730F60 SIZE 6
const char *CommentaryEvent::GetNameSuffix() const {
    return m_data->m_eventName + 32;
}

// FUNCTION: DRIVER 0x00730FD0 SIZE 45
uint32_t CommentaryEvent::GetLine(int32_t index, uint32_t *outSubtitleId) const {
    if (index >= 0 && static_cast<uint32_t>(index) < 3u) {
        if (outSubtitleId)
            *outSubtitleId = m_data->m_subtitleIds[index];
        return m_data->m_wwiseEventIds[index];
    }
    return 0;
}

// FUNCTION: DRIVER 0x00731030 SIZE 19
int32_t CommentaryEvent::GetFallbackIndex(int32_t index) const {
    return m_data->m_fallbackWwiseIds[index] ? index : -1;
}

// FUNCTION: DRIVER 0x00731050 SIZE 37
uint8_t CommentaryEvent::FindFallbackIndex(uint32_t id) const {
    for (uint8_t i = 0; i < 2; ++i) {
        if (id == m_data->m_fallbackWwiseIds[i])
            return i;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00731080 SIZE 9
uint8_t CommentaryEvent::GetField8B() const {
    return m_data->m_field8B;
}

// FUNCTION: DRIVER 0x00731090 SIZE 15
void CommentaryEvent::SetField8B(uint8_t value) {
    m_data->m_field8B = value;
}

// FUNCTION: DRIVER 0x007310C0 SIZE 15
bool CommentaryEvent::HasFlagBit1() const {
    return m_data->m_flagBit1 != 0;
}

// FUNCTION: DRIVER 0x007310D0 SIZE 16
bool CommentaryEvent::HasForcePriority1() const {
    return m_data->m_forcePriority1 != 0;
}

// FUNCTION: DRIVER 0x00731190 SIZE 10
void CommentaryEvent::ClearLastVariation() {
    m_data->m_lastVariationIdx = 0xFF;
}

// FUNCTION: DRIVER 0x00731250 SIZE 9
uint8_t CommentaryEvent::GetLastVariation() const {
    return m_data->m_lastVariationIdx;
}
