#ifndef DSF_DECOMP_PROFILE_BLOB_H
#define DSF_DECOMP_PROFILE_BLOB_H

#include "dsf_decomp.h"

static const uint32_t kProfileSentinelMagic = 0x278A106Fu;

// Section 4 progression sub-blob (exact 0x1A58 bytes at ProfileBlob+0xA8)
class ProfileProgression {
public:
    uint8_t m_data[0x1A58];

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
    int32_t  m_inputDeviceType; // +0x0024 (first controller)
    uint8_t  m_pad_0028[0x7C];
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

typedef char assert_profile_blob_size[sizeof(ProfileBlob) == 0x4CF8 ? 1 : -1];
typedef char assert_profile_blob_align[__alignof(ProfileBlob) == 4 ? 1 : -1];

#endif // DSF_DECOMP_PROFILE_BLOB_H
