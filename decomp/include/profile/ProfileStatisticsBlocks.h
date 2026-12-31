#ifndef DSF_PROFILE_PROFILESTATISTICSBLOCKS_H
#define DSF_PROFILE_PROFILESTATISTICSBLOCKS_H

#include "common/dsf_base.h"

// Section 5 subobject at +0x1298.
struct ProfileStats1298 {
    uint32_t counters[41];
    int32_t ids[20];
    uint32_t tail;
    uint8_t enabled;

    ProfileStats1298();
};

// Section 8 at blob +0x4CA4. The two bytes at +0x2A are padding.
struct ProfileTelemetry {
    uint32_t counters[9];
    uint8_t counts[6];
    float values[7];

    ProfileTelemetry();
    void Reset();
};

DSF_LAYOUT_ASSERT(offsetof(ProfileStats1298, ids) == 0xA4, ProfileStats1298_ids);
DSF_LAYOUT_ASSERT(offsetof(ProfileStats1298, tail) == 0xF4, ProfileStats1298_tail);
DSF_LAYOUT_ASSERT(offsetof(ProfileStats1298, enabled) == 0xF8, ProfileStats1298_enabled);
DSF_LAYOUT_ASSERT(offsetof(ProfileTelemetry, counts) == 0x24, ProfileTelemetry_counts);
DSF_LAYOUT_ASSERT(offsetof(ProfileTelemetry, values) == 0x2C, ProfileTelemetry_values);
DSF_LAYOUT_ASSERT(sizeof(ProfileStats1298) == 0xFC, stats1298_size);
DSF_LAYOUT_ASSERT(sizeof(ProfileTelemetry) == 0x48, telemetry_size);

#endif
