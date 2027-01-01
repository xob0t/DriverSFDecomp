#include "common/RoadJunctionArm.h"
#include <math.h>

// FUNCTION: DRIVER 0x0090B6E0
float RoadJunctionArm::GetSignalCycleTiming(float time, float *phase, float *cycle) const {
    *cycle = signal_green_duration + signal_amber_duration + signal_red_duration + signal_clearance_duration;
    *phase = (float)fmod(time - signal_time_offset, *cycle);
    float remaining = signal_green_duration - *phase;
    return remaining + (remaining < 0.0f ? *cycle : 0.0f);
}
