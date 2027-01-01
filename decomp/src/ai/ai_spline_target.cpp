#include "ai/AiMathVec4Leaves.h"

// FUNCTION: DRIVER 0x00462B30
uint16_t *TrafficSplineTarget::GetNextRoadId(uint16_t *out) const {
    *out = m_nextRoadId;
    return out;
}
