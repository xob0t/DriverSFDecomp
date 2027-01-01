#include "ai/AiSmallLeaves.h"

// FUNCTION: DRIVER 0x00473F90
AIDynamicPathPlanner::AIDynamicPathPlanner()
    : m_sliceCount(0)
    , m_candidateCount(0)
{
}

// FUNCTION: DRIVER 0x00475A30
float AIDynamicPathPlanner::GetCandidateLateralOffset(const AIDynamicPathStep *step) const {
    uint8_t packed = step->m_packedSliceLane;
    return m_slices[packed & 0xFu].m_candidates[packed >> 4][0];
}
