#ifndef DSF_DECOMP_PROFILE_BLOB_H
#define DSF_DECOMP_PROFILE_BLOB_H

#include "dsf_decomp.h"
#include <stddef.h>

static const uint32_t kProfileSentinelMagic = 0x278A106Fu;

// Section 3 has two 0x40-byte slots at +0x24 and +0x64 (0x00506C90).
struct ProfileControllerConfig {
    int32_t m_inputDeviceType;  // +0x00, passed to ResolveInputDeviceType(int32_t)
    bool8_t m_vibrationEnabled; // +0x04
    uint8_t m_data05[0x3B];
};

// Section 4 progression sub-blob (exact 0x1A58 bytes at ProfileBlob+0xA8)
struct ProfileProgressionEntry { int id; uint32_t flags; };
class ProfileProgression {
public:
    int32_t CountMissionsWithFlagMask(uint32_t mask) const;

    uint8_t  m_data00[0x24];
    uint32_t m_activeMissionIndex; // +0x24, passed to SetSelectedIndex at 0x00792C70
    uint32_t m_eboardFlags;        // +0x28, bit 0 cleared at 0x00792CF0
    uint8_t m_data2C[0x38 - 0x2C];
    ProfileProgressionEntry vehicles[304];
    ProfileProgressionEntry garages[10];
    ProfileProgressionEntry abilities[30];
    ProfileProgressionEntry missions[180];
    ProfileProgressionEntry dares[80];
    ProfileProgressionEntry challenges[100];
    ProfileProgressionEntry collectables[130];
    uint8_t m_pad1A48[8];
    int32_t last_garage_or_tail_id;
    bool8_t story_mode_complete;
    uint8_t m_pad_1A55[3];
    int32_t CountVehiclesWithFlagMask(uint32_t mask) const;
    uint32_t CountGaragesWithFlagMask(uint32_t mask) const;
    int32_t CountAbilitiesWithFlagMask(uint32_t mask) const;
    int32_t CountDaresWithFlagMask(uint32_t mask) const;
    int32_t CountChallengesWithFlagMask(uint32_t mask) const;
    int32_t CountCollectablesWithFlagMask(uint32_t mask) const;
    int32_t CountVehiclesWithFlagBit(uint32_t bit) const;
    uint32_t CountGaragesWithFlagBit(uint32_t bit) const;
    int32_t CountAbilitiesWithFlagBit(uint32_t bit) const;
    int32_t CountDaresWithFlagBit(uint32_t bit) const;
    int32_t CountChallengesWithFlagBits(const int32_t *bitIndices, int32_t bitCount) const;
    int32_t CountCollectablesWithFlagBit(uint32_t bit) const;
    void ClearGaragesAndLastGarageId();
    ProfileProgression();
    ProfileProgressionEntry * GetVehicleFlagSlot(int id);
    bool TestVehicleFlag(int id, unsigned bit) const;
    bool8_t TestGarageFlag(int id, unsigned bit) const;
    bool TestAbilityFlag(int id, unsigned variant, unsigned bit) const;
    bool TestMissionFlag(int id, unsigned bit) const;
    bool TestDareFlag(int id, unsigned bit) const;
    bool TestChallengeFlag(int id, unsigned bit) const;
    bool TestCollectableFlag(int id, unsigned bit) const;
    __declspec(noinline) ProfileProgressionEntry *GetMissionFlagSlot(int id);
    __declspec(noinline) ProfileProgressionEntry *GetCollectableFlagSlot(int id);
    void SetMissionFlag(int id, unsigned bit, bool value);
    void SetDareFlag(int id, unsigned bit, bool value);
    void SetCollectableFlag(int id, unsigned bit, bool value);
    void SetGarageFlag(int id, unsigned bit, bool value);
    void SetChallengeFlag(int id, unsigned bit, bool value);
    void ResetStoryMode();
    uint32_t GetMissionFlagsBySlot(int index) const;
    uint32_t GetChallengeFlagsBySlot(int index) const;
    uint32_t GetDareFlagsBySlot(int index) const;
    int GetDareIdBySlot(int index) const;
    int GetChallengeIdBySlot(int index) const;
    int GetMissionIdBySlot(int index) const;
};

struct ProfileSection6 {
    uint8_t  m_data[0x400];
    uint32_t m_count;

    ProfileSection6();
};

class ProfileBlob {
public:
    uint32_t m_sentinel0;       // +0x0000
    uint8_t  m_pad_0004[0x0C];
    uint32_t m_sentinel1;       // +0x0010
    uint8_t  m_pad_0014[0x04];
    uint32_t m_sentinel2;       // +0x0018
    uint8_t  m_pad_001C[0x04];
    uint32_t m_sentinel3;       // +0x0020
    ProfileControllerConfig m_playerSettings[2]; // +0x0024
    uint32_t m_sentinel4;       // +0x00A4
    ProfileProgression m_progression; // +0x00A8
    uint32_t m_sentinel5;       // +0x1B00
    uint8_t  m_pad_1B04[0x2C60];
    uint32_t m_sentinel6;       // +0x4764
    uint8_t  m_pad_4768[0x404];
    uint32_t m_sentinel7;       // +0x4B6C
    uint8_t  m_pad_4B70[0x130];
    uint32_t m_sentinel8;       // +0x4CA0
    int32_t  m_spSeriousCollisionCount; // +0x4CA4
    uint8_t  m_pad_4CA8[0x14];          // +0x4CA8..+0x4CBB
    int32_t  m_telemetryWillpowerSpent; // +0x4CBC
    uint8_t  m_pad_4CC0[0x2C];          // +0x4CC0..+0x4CEB
    uint32_t m_sentinel9;       // +0x4CEC
    int32_t  m_profileVersion;  // +0x4CF0 (LoadProfile prints with %d)
    float    m_trailerFloat;    // +0x4CF4

    ProfileBlob();
    int32_t ValidateSentinels() const;
};

#define PROFILE_STATIC_ASSERT(cond, name) typedef char assert_profile_##name[(cond) ? 1 : -1]
PROFILE_STATIC_ASSERT(sizeof(ProfileControllerConfig) == 0x40, controller_size);
PROFILE_STATIC_ASSERT(offsetof(ProfileControllerConfig, m_inputDeviceType) == 0, device_type);
PROFILE_STATIC_ASSERT(offsetof(ProfileControllerConfig, m_vibrationEnabled) == 4, vibration);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_playerSettings) == 0x24, controller_start);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_sentinel4) == 0xA4, sentinel4);
PROFILE_STATIC_ASSERT(sizeof(ProfileProgressionEntry) == 8, progression_entry_size);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgressionEntry, flags) == 4, progression_entry_flags);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, vehicles) == 0x38, progression_vehicles);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, garages) == 0x9b8, progression_garages);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, abilities) == 0xa08, progression_abilities);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, collectables) == 0x1638, progression_collectables);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, missions) == 0xaf8, progression_missions);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, dares) == 0x1098, progression_dares);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, challenges) == 0x1318, progression_challenges);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, last_garage_or_tail_id) == 0x1a50, progression_last_garage);
PROFILE_STATIC_ASSERT(sizeof(ProfileProgression) == 0x1A58, progression_size);
PROFILE_STATIC_ASSERT(__alignof(ProfileProgression) == 4, progression_align);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, m_activeMissionIndex) == 0x24, mission);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, m_eboardFlags) == 0x28, eboard);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_progression) == 0xA8, progression_start);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_sentinel5) == 0x1B00, sentinel5);
PROFILE_STATIC_ASSERT(sizeof(ProfileSection6) == 0x404, section6_size);
PROFILE_STATIC_ASSERT(offsetof(ProfileSection6, m_count) == 0x400, section6_count);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_spSeriousCollisionCount) == 0x4CA4, blob_sp_serious_coll);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_telemetryWillpowerSpent) == 0x4CBC, blob_wp_spent);
PROFILE_STATIC_ASSERT(sizeof(ProfileBlob) == 0x4CF8, blob_size);
PROFILE_STATIC_ASSERT(__alignof(ProfileBlob) == 4, blob_align);
#undef PROFILE_STATIC_ASSERT

#endif // DSF_DECOMP_PROFILE_BLOB_H
