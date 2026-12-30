#ifndef DSF_VEHICLE_DRIVING_TRACKERS_H
#define DSF_VEHICLE_DRIVING_TRACKERS_H

#include "common/dsf_base.h"

class HighSpeedDrivingTracker {
public:
    float m_value;
    HighSpeedDrivingTracker();
};

class DrivingInAnAlleyTracker {
public:
    float m_value;
    DrivingInAnAlleyTracker();
    int32_t GetMetricId() const;
};

DSF_LAYOUT_ASSERT(sizeof(DrivingInAnAlleyTracker) == 4, alley_tracker_size);
DSF_LAYOUT_ASSERT(sizeof(HighSpeedDrivingTracker) == 4, speed_tracker_size);

#endif
