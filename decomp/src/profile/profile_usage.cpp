#include "profile/ProfileStatistics.h"

// FUNCTION: DRIVER 0x005078A0
__declspec(noinline) int32_t __cdecl Profile_MakeAbilityKey(int32_t abilityId, int32_t abilityLevel) {
    // The native key wraps to the low 32 bits.
    return static_cast<int32_t>(static_cast<uint32_t>(abilityId) * 3u + static_cast<uint32_t>(abilityLevel));
}

// FUNCTION: DRIVER 0x00509730
int32_t ProfileStatistics::GetMostPlayedEntry2558() const {
    const ProfileActivityEntry12 *entry = activity_entries_40;
    int32_t best = 1;
    int32_t result = -1;
    for (int i = 0; i < 40; ++i, ++entry) {
        if (entry->id != -1 && entry->count > best) {
            best = entry->count;
            result = entry->id;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00509840
int32_t ProfileStatistics::GetMostPlayedEntry2738() const {
    const ProfileChallengeEntry12 *entry = challenge_entries_50;
    int32_t best = 1;
    int32_t result = -1;
    for (int i = 0; i < 50; ++i, ++entry) {
        if (entry->id != -1 && entry->count > best) {
            best = entry->count;
            result = entry->id;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x005099E0
int32_t ProfileStatistics::GetMostUsedSlot0A9C() const {
    int32_t result = -1;
    int32_t best = 0;
    const ProfileCountIdEntry *entry = usage_count_id_table;
    for (int i = 0; i < 10; ++i, ++entry) {
        if (entry->id != -1 && static_cast<int32_t>(entry->count) > best) {
            best = static_cast<int32_t>(entry->count);
            result = entry->id;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00509C60
void ProfileStatistics::RecordAbilityUnlocked(int32_t abilityId, int32_t abilityLevel) {
    int32_t key = Profile_MakeAbilityKey(abilityId, abilityLevel);
    int i = 0;
    int32_t *entry = unlocked_ability_keys;
    while (i < 30) {
        if (*entry == key) return;
        ++i;
        ++entry;
    }
    i = 0;
    entry = unlocked_ability_keys;
    while (i < 30) {
        if (*entry == -1) {
            unlocked_ability_keys[i] = key;
            return;
        }
        ++i;
        ++entry;
    }
}
