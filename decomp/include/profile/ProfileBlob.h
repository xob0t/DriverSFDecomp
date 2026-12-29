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
class ProfileProgression {
public:
    uint8_t  m_data00[0x24];
    uint32_t m_activeMissionIndex; // +0x24, passed to SetSelectedIndex at 0x00792C70
    uint32_t m_eboardFlags;        // +0x28, bit 0 cleared at 0x00792CF0
    uint8_t  m_data2C[0x1A58 - 0x2C];

    ProfileProgression();
    void ResetStoryMode();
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
    uint8_t  m_pad_4CA4[0x48];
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
PROFILE_STATIC_ASSERT(sizeof(ProfileProgression) == 0x1A58, progression_size);
PROFILE_STATIC_ASSERT(__alignof(ProfileProgression) == 4, progression_align);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, m_activeMissionIndex) == 0x24, mission);
PROFILE_STATIC_ASSERT(offsetof(ProfileProgression, m_eboardFlags) == 0x28, eboard);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_progression) == 0xA8, progression_start);
PROFILE_STATIC_ASSERT(offsetof(ProfileBlob, m_sentinel5) == 0x1B00, sentinel5);
PROFILE_STATIC_ASSERT(sizeof(ProfileBlob) == 0x4CF8, blob_size);
PROFILE_STATIC_ASSERT(__alignof(ProfileBlob) == 4, blob_align);
#undef PROFILE_STATIC_ASSERT

#endif // DSF_DECOMP_PROFILE_BLOB_H
