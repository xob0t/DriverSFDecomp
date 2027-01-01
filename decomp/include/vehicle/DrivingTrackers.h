#ifndef DSF_VEHICLE_DRIVING_TRACKERS_H
#define DSF_VEHICLE_DRIVING_TRACKERS_H

#include "common/dsf_base.h"

struct KeyedMap16Cap4 {
    uint32_t m_storage[0x58 / 4];
    float *GetOrInsert(const int32_t *key);
};
DSF_LAYOUT_ASSERT(sizeof(KeyedMap16Cap4) == 0x58, driving_map_size);

class SafeDrivingTracker {
public:
    KeyedMap16Cap4 m_scores;
    KeyedMap16Cap4 m_timers;

    float GetChannelScore(int32_t channel);
    void ResetChannelByStackArg(int32_t channel);
    void ResetChannel(int32_t channel);
    SafeDrivingTracker();
    int32_t GetMetricId() const;
    void ResetAll();
};

DSF_LAYOUT_ASSERT(offsetof(SafeDrivingTracker, m_timers) == 0x58, driving_timer_offset);
DSF_LAYOUT_ASSERT(sizeof(SafeDrivingTracker) == 0xB0, safe_driving_size);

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
