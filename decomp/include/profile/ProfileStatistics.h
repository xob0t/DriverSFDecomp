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

struct ProfileChallengeTimeEntry {
    int32_t id;
    float   time;
};

struct ProfileAchievementEntry {
    int32_t id;
    int32_t value;
};

struct ProfileAchievementTable {
    ProfileAchievementEntry entries[50];

    ProfileAchievementEntry *FindOrInsert(int32_t achievementId);
};

// Section 5 ProfileStatistics (0x2C60 bytes at ProfileBlob + 0x1B04).
struct ProfileStatistics {
    uint8_t                   opaque00[0x4D0];
    float                     distance_travelled_sp;       // +0x04D0
    float                     distance_travelled_alt;      // +0x04D4
    uint8_t                   opaque4D8[0x08];
    uint32_t                  vehicleBitsets[4][10];       // +0x04E0
    int32_t                   vehicle_usage_counts[304];   // +0x0580
    uint8_t                   opaqueA40[0x30];
    uint32_t                  num_zaps;                    // +0x0A70
    uint8_t                   opaqueA74[0x28];
    ProfileCountIdEntry       usage_count_id_table[40];    // +0x0A9C
    int32_t                   recorded_vehicle_ids[304];   // +0x0BDC
    uint8_t                   opaque109C[0x2FC];
    int32_t                   willpower_totals[5];         // +0x1398
    uint8_t                   opaque13AC[4];
    int32_t                   unlocked_ability_keys[30];   // +0x13B0
    int32_t                   completed_mission_ids[84];   // +0x1428
    uint32_t                  challenge_sync_bitset[16];   // +0x1578
    ProfileChallengeTimeEntry challenge_times[500];        // +0x15B8
    ProfileActivityEntry12    activity_entries_40[40];     // +0x2558
    ProfileChallengeEntry12   challenge_entries_50[50];    // +0x2738
    ProfileAchievementTable   achievements;                // +0x2990
    int32_t                   completed_dare_ids[80];      // +0x2B20

    __forceinline const ProfileChallengeTimeEntry *FindChallengeTimeEntry(int32_t statId) const {
        int32_t i = 0;
        const ProfileChallengeTimeEntry *entry = challenge_times;
        for (; i < 500; ++i, ++entry) {
            if (entry->id == statId) {
                return &challenge_times[i];
            }
        }
        return 0;
    }

    int32_t GetMostUsedSlot0A9C() const;
    void RecordAbilityUnlocked(int32_t abilityId, int32_t abilityLevel);
    int32_t GetMostPlayedEntry2558() const;
    int32_t GetMostPlayedEntry2738() const;
    int32_t CountEntries2558(bool requireFlagB) const;
    int32_t CountCompletedEntries2738() const;
    uint32_t CountPopulatedSlots0A9C() const;
    void SetVehicleTakeARide(uint32_t id);
    int32_t GetMostUsedVehicleIndex() const;
    float GetChallengeTimeStat(int32_t statId) const;
    int32_t GetTotalMissionsCompleted() const;
    int32_t CountRecordedVehicles() const;
    void ClearChallengeSyncBit(uint32_t slotIndex);
    bool IsAchievementUnlocked(int32_t achievementId) const;
    void RecordAchievementUnlocked(int32_t achievementId, int32_t value);
    bool HasEntry2558FlagA(int32_t entryId) const;
    void SetDistanceTravelled(float distance);
    void SetDistanceTravelledAlt(float distance);
    void SetWillpowerSpent(int32_t newSpent);
    void SetNumZaps(uint32_t count);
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
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, distance_travelled_sp) == 0x4D0, stats_dist_sp);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, distance_travelled_alt) == 0x4D4, stats_dist_alt);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, num_zaps) == 0xA70, stats_num_zaps);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, willpower_totals) == 0x1398, stats_willpower);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, unlocked_ability_keys) == 0x13B0, stats_abilities);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, completed_mission_ids) == 0x1428, stats_missions);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, challenge_sync_bitset) == 0x1578, stats_sync_bits);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, challenge_times) == 0x15B8, stats_chal_times);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, challenge_entries_50) == 0x2738, stats_challenges);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatistics, achievements) == 0x2990, stats_achievements);
DSF_LAYOUT_ASSERT(sizeof(ProfileStatistics) == 0x2C60, stats_full_size);

#endif
