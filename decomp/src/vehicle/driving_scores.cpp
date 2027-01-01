#include "vehicle/DrivingTrackers.h"

// FUNCTION: DRIVER 0x007F6100
float SafeDrivingTracker::GetChannelScore(int channel) {
    return *m_scores.GetOrInsert(&channel);
}

// FUNCTION: DRIVER 0x007F6110
void SafeDrivingTracker::ResetChannelByStackArg(int channel) {
    *m_timers.GetOrInsert(&channel) = 0.0f;
    *m_scores.GetOrInsert(&channel) = 0.0f;
}

// FUNCTION: DRIVER 0x007F6140 SIZE 69
void SafeDrivingTracker::ResetAll() {
    for (int i = 0; i < 4; ++i) {
        int channel = i;
        *m_timers.GetOrInsert(&channel) = 0.0f;
        *m_scores.GetOrInsert(&channel) = 0.0f;
    }
}

// FUNCTION: DRIVER 0x007F6190
void SafeDrivingTracker::ResetChannel(int channel) {
    int key = channel;
    *m_timers.GetOrInsert(&key) = 0.0f;
    *m_scores.GetOrInsert(&key) = 0.0f;
}
