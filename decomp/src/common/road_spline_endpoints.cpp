#include "common/RoadSplineSpan.h"

// FUNCTION: DRIVER 0x00910DF0
Vec4f RoadSplineSpan::GetSubsegmentStartPosition(int32_t index) const {
    Vec4f t = {0, 0, 0, 0};
    return EvaluateSubsegmentPosition(t, index);
}

// FUNCTION: DRIVER 0x009119D0
Vec4f RoadSplineSpan::EvaluateEndpointPosition(int32_t end) const {
    if (end == 0) {
        Vec4f t = {0, 0, 0, 0};
        return EvaluateSubsegmentPosition(t, 0);
    }
    return GetSubsegmentEndPosition(m_subsegmentCount - 1);
}
