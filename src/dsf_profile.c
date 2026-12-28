#include "dsf_reconstructions.h"

#include <string.h>

/* Exact 10 DWORD offsets checked against 0x278A106F by ProfileBlob_ValidateSentinels (0x00503B50) */
static const size_t kProfileSentinelOffsets[10] = {
    0x0000u, /* sentinel_0 */
    0x0010u, /* sentinel_1 */
    0x0018u, /* sentinel_2 */
    0x0020u, /* sentinel_3 */
    0x00A4u, /* sentinel_4 */
    0x1B00u, /* sentinel_5 */
    0x4764u, /* sentinel_6 */
    0x4B6Cu, /* sentinel_7 */
    0x4CA0u, /* sentinel_8 */
    0x4CECu  /* sentinel_9 */
};

static void clear_id_flag_table(dsf_ProfileIdFlagEntry *entries, size_t count) {
    for (size_t i = 0; i < count; ++i) {
        entries[i].id = -1;
        entries[i].flags = 0u;
    }
}

/* 0x00507500 + 0x00506C80 + 0x00507000 + 0x00508760 + 0x0050A790 + 0x005073A0:
 * Initialize default 0x4CF8-byte profile blob (Audit A2-010 verified non-zero defaults) */
void dsf_profile_init_defaults(dsf_ProfileBlob *blob) {
    if (!blob) {
        return;
    }
    memset(blob, 0, sizeof(*blob));

    blob->sentinel_0 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_1 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_2 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_3 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_4 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_5 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_6 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_7 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_8 = DSF_PROFILE_SENTINEL_MAGIC;
    blob->sentinel_9 = DSF_PROFILE_SENTINEL_MAGIC;

    /* 0x00506C80: 4 default audio volumes = 70% (0x46); 0x00507000: s2_misc[0] = 0x46 */
    for (size_t i = 0; i < 4; ++i) {
        blob->s1_audio_volumes[i] = (int8_t)0x46;
    }
    blob->s2_misc[0] = 0x46u;

    /* 0x00508760: Section 4 header defaults u32[5]=-1, u32[6]=1, u32[9]=-1 and tail u32[2]=-1 */
    {
        int32_t neg1 = -1;
        uint32_t one = 1u;
        memcpy(blob->s4_prog_header + 5u * 4u, &neg1, sizeof(neg1));
        memcpy(blob->s4_prog_header + 6u * 4u, &one,  sizeof(one));
        memcpy(blob->s4_prog_header + 9u * 4u, &neg1, sizeof(neg1));
        memcpy(blob->s4_prog_tail   + 2u * 4u, &neg1, sizeof(neg1));
    }

    clear_id_flag_table(blob->vehicles, 304);
    clear_id_flag_table(blob->garages, 10);
    clear_id_flag_table(blob->abilities, 30);
    clear_id_flag_table(blob->missions, 180);
    clear_id_flag_table(blob->dares, 80);
    clear_id_flag_table(blob->challenges, 100);
    clear_id_flag_table(blob->collectables, 130);

    for (size_t i = 0; i < 84; ++i) {
        blob->completed_mission_ids[i] = -1;
    }
    for (size_t i = 0; i < 500; ++i) {
        blob->challenge_times[i].stat_id = -1;
        blob->challenge_times[i].seconds = 0.0f;
    }

    /* 0x00506C90 (Audit C6-02): Section 3 controller slots runtime_flag = 1 at slot+0x3C */
    blob->s3_controllers[0x3C] = 1u;
    blob->s3_controllers[0x7C] = 1u;

    /* 0x005073A0 (Audit C6-02): Section 7 4 x 10-byte Unix-epoch DateTime structs at s7_data+0x100..+0x127 + flags +0x128..+0x12B = 1 */
    for (size_t i = 0; i < 4u; ++i) {
        dsf_ProfileDateTime epoch_dt;
        dsf_profile_datetime_init_epoch(&epoch_dt);
        memcpy(blob->s7_data + 0x100u + i * sizeof(epoch_dt), &epoch_dt, sizeof(epoch_dt));
    }
    blob->s7_data[0x128] = 1u;
    blob->s7_data[0x129] = 1u;
    blob->s7_data[0x12A] = 1u;
    blob->s7_data[0x12B] = 1u;

    blob->profile_version = DSF_PROFILE_VERSION;
    blob->trailer_float = 0.5f;
}

/* 0x00503B50: ProfileBlob_ValidateSentinels */
bool dsf_profile_validate_sentinels(const dsf_ProfileBlob *blob, int32_t *out_failed_index) {
    if (out_failed_index) {
        *out_failed_index = -1;
    }
    if (!blob) {
        if (out_failed_index) {
            *out_failed_index = 0;
        }
        return false;
    }
    const uint8_t *base = (const uint8_t *)blob;
    for (int32_t i = 0; i < 10; ++i) {
        uint32_t val = 0u;
        memcpy(&val, base + kProfileSentinelOffsets[i], sizeof(val));
        if (val != DSF_PROFILE_SENTINEL_MAGIC) {
            if (out_failed_index) {
                *out_failed_index = i;
            }
            return false;
        }
    }
    return true;
}

/* 0x00503B50 + 0x00505A10: Full load validation on raw 0x4CF8 bytes */
bool dsf_profile_validate_blob(const uint8_t *raw_bytes, size_t len, int32_t *out_failed_sentinel) {
    if (out_failed_sentinel) {
        *out_failed_sentinel = -1;
    }
    if (!raw_bytes || len != DSF_PROFILE_BLOB_SIZE) {
        return false;
    }
    dsf_ProfileBlob tmp;
    memcpy(&tmp, raw_bytes, sizeof(tmp));
    if (!dsf_profile_validate_sentinels(&tmp, out_failed_sentinel)) {
        return false;
    }
    return tmp.profile_version == DSF_PROFILE_VERSION;
}

int32_t dsf_profile_ability_key(int32_t ability_id, int32_t ability_level) {
    return ability_id * 3 + ability_level;
}

static bool get_table_span(
    dsf_ProfileBlob *blob,
    dsf_ProfileTableKind table,
    dsf_ProfileIdFlagEntry **out_ptr,
    size_t *out_cap
) {
    if (!blob || !out_ptr || !out_cap) {
        return false;
    }
    switch (table) {
        case DSF_PROF_VEHICLES:     *out_ptr = blob->vehicles;     *out_cap = 304; return true;
        case DSF_PROF_GARAGES:      *out_ptr = blob->garages;      *out_cap =  10; return true;
        case DSF_PROF_ABILITIES:    *out_ptr = blob->abilities;    *out_cap =  30; return true;
        case DSF_PROF_MISSIONS:     *out_ptr = blob->missions;     *out_cap = 180; return true;
        case DSF_PROF_DARES:        *out_ptr = blob->dares;        *out_cap =  80; return true;
        case DSF_PROF_CHALLENGES:   *out_ptr = blob->challenges;   *out_cap = 100; return true;
        case DSF_PROF_COLLECTABLES: *out_ptr = blob->collectables; *out_cap = 130; return true;
        default: return false;
    }
}

/* 0x00507D30..0x00508510: Profile_Test*Flag (Audit A2-006: scans ALL cap slots, NEVER breaks on -1!) */
bool dsf_profile_test_flag(const dsf_ProfileBlob *blob, dsf_ProfileTableKind table, int32_t id, uint32_t bit) {
    if (!blob || id < 0) {
        return false;
    }
    dsf_ProfileIdFlagEntry *entries = NULL;
    size_t cap = 0u;
    if (!get_table_span((dsf_ProfileBlob *)blob, table, &entries, &cap)) {
        return false;
    }
    uint32_t mask = 1u << (bit & 31u);
    for (size_t i = 0; i < cap; ++i) {
        if (entries[i].id == id) {
            return (entries[i].flags & mask) != 0u;
        }
    }
    return false;
}

/* 0x00507CF0: FindOrInsert (Audit A2-007: scans whole table for existing id while recording first -1 hole) */
bool dsf_profile_set_flag(dsf_ProfileBlob *blob, dsf_ProfileTableKind table, int32_t id, uint32_t bit, bool value) {
    if (!blob || id < 0) {
        return false;
    }
    dsf_ProfileIdFlagEntry *entries = NULL;
    size_t cap = 0u;
    if (!get_table_span(blob, table, &entries, &cap)) {
        return false;
    }
    uint32_t mask = 1u << (bit & 31u);
    size_t first_free = cap;
    for (size_t i = 0; i < cap; ++i) {
        if (entries[i].id == id) {
            if (value) {
                entries[i].flags |= mask;
            } else {
                entries[i].flags &= ~mask;
            }
            return true;
        }
        if (entries[i].id == -1 && first_free == cap) {
            first_free = i;
        }
    }
    if (first_free < cap) {
        entries[first_free].id = id;
        entries[first_free].flags = value ? mask : 0u;
        return true;
    }
    return false; /* table full */
}

/* 0x00509D60: Profile_GetTotalMissionsCompleted (verified: breaks on -1, max 84) */
uint32_t dsf_profile_get_total_missions_completed(const dsf_ProfileBlob *blob) {
    if (!blob) {
        return 0u;
    }
    uint32_t count = 0u;
    for (size_t i = 0; i < 84; ++i) {
        if (blob->completed_mission_ids[i] == -1) {
            break;
        }
        ++count;
    }
    return count;
}

/* 0x005096C0: Profile_GetChallengeTimeStat (Audit A2-008: full 500-slot scan, returns 0.0f when absent!) */
float dsf_profile_get_challenge_time(const dsf_ProfileBlob *blob, int32_t stat_id) {
    if (!blob || stat_id < 0) {
        return 0.0f;
    }
    for (size_t i = 0; i < 500; ++i) {
        if (blob->challenge_times[i].stat_id == stat_id) {
            return blob->challenge_times[i].seconds;
        }
    }
    return 0.0f;
}

/* 0x0050ACE0: FindOrInsert challenge time (Audit A2-009: scans all 500 slots for existing stat_id first) */
bool dsf_profile_set_challenge_time(dsf_ProfileBlob *blob, int32_t stat_id, float seconds) {
    if (!blob || stat_id < 0) {
        return false;
    }
    size_t first_free = 500u;
    for (size_t i = 0; i < 500; ++i) {
        if (blob->challenge_times[i].stat_id == stat_id) {
            blob->challenge_times[i].seconds = seconds;
            return true;
        }
        if (blob->challenge_times[i].stat_id == -1 && first_free == 500u) {
            first_free = i;
        }
    }
    if (first_free < 500u) {
        blob->challenge_times[first_free].stat_id = stat_id;
        blob->challenge_times[first_free].seconds = seconds;
        return true;
    }
    return false;
}

/* Band 6A (0x00508AE0): Exact 9 bonus/Uplay challenge IDs preserved across story reset / New Game+ */
bool dsf_profile_is_bonus_challenge_id(int32_t challenge_id) {
    static const int32_t kBonusIds[9] = { 76, 110, 118, 150, 168, 169, 170, 171, 172 };
    for (size_t i = 0; i < 9u; ++i) {
        if (kBonusIds[i] == challenge_id) {
            return true;
        }
    }
    return false;
}

/* Band 6A (0x005073A0): Section 7 DateTime default = Unix epoch 1970-01-01 Thu 00:00:00.000 */
void dsf_profile_datetime_init_epoch(dsf_ProfileDateTime *dt) {
    if (!dt) {
        return;
    }
    dt->year = 1970u;
    dt->month = 1u;
    dt->day = 1u;
    dt->day_of_week = 4u;
    dt->hour = 0u;
    dt->minute = 0u;
    dt->second = 0u;
    dt->millisecond = 0u;
}
