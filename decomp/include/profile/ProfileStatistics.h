#ifndef DSF_PROFILE_STATISTICS_H
#define DSF_PROFILE_STATISTICS_H

#include "common/dsf_base.h"

struct ProfileCountIdEntry {
    uint32_t count;
    uint32_t id;
};

struct ProfileActivityEntry12 {
    int32_t id;
    int32_t count;
    bool8_t flagA;
    bool8_t flagB;
    uint8_t reserved[2];
};

struct ProfileChallengeEntry12 {
    int32_t id;
    int32_t count;
    bool8_t completed;
    uint8_t reserved[3];
};

// Statistics prefix through the challenge table.
struct ProfileStatistics {
    uint8_t opaque00[0x4E0];
    uint32_t vehicleBitsets[4][10];
    int32_t vehicle_usage_counts[304];
    uint8_t opaqueA40[0x5C];
    ProfileCountIdEntry usage_count_id_table[40];
    int32_t recorded_vehicle_ids[304];
    uint8_t opaque109C[0x14BC];
    ProfileActivityEntry12 activity_entries_40[40];
    ProfileChallengeEntry12 challenge_entries_50[50];

    int32_t CountEntries2558(bool requireFlagB) const;
    int32_t CountCompletedEntries2738() const;
    uint32_t CountPopulatedSlots0A9C() const;
    void SetVehicleTakeARide(uint32_t id);
    int32_t GetMostUsedVehicleIndex() const;
};

DSF_LAYOUT_ASSERT(sizeof(ProfileCountIdEntry) == 8, usage_entry_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileCountIdEntry, id) == 4, usage_entry_id);
DSF_LAYOUT_ASSERT(sizeof(ProfileActivityEntry12) == 12, activity_entry_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileActivityEntry12, flagA) == 8, activity_entry_a);
DSF_LAYOUT_ASSERT(offsetof(ProfileActivityEntry12, flagB) == 9, activity_entry_b);
DSF_LAYOUT_ASSERT(sizeof(ProfileChallengeEntry12) == 12, challenge_entry_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileChallengeEntry12, completed) == 8, challenge_entry_completed);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, vehicleBitsets) == 0x4E0, stats_vehicle_bitsets);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, vehicleBitsets) + 3 * sizeof(uint32_t[10]) == 0x558, stats_take_a_ride);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, vehicle_usage_counts) == 0x580, stats_vehicle_usage);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, usage_count_id_table) == 0xA9C, stats_usage_slots);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, recorded_vehicle_ids) == 0xBDC, stats_recorded_vehicles);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, activity_entries_40) == 0x2558, stats_activities);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, challenge_entries_50) == 0x2738, stats_challenges);

#endif
