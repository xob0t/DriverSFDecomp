#ifndef DSF_DECOMP_PROFILE_MANAGER_RECORD_H
#define DSF_DECOMP_PROFILE_MANAGER_RECORD_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "profile/ProfileBlob.h"
#include <string>
#include <vector>
#include <string.h>

// Fixed-capacity 68-byte string used for profile names (stride 0x48)
struct FixedString68 {
    char     m_buf[68];
    uint32_t m_len;

    const char *c_str() {
        m_buf[m_len] = '\0';
        return m_buf;
    }

    FixedString68() : m_len(0) {}

    FixedString68(const FixedString68 &rhs) {
        m_len = rhs.m_len;
        memcpy_s(m_buf, m_len, rhs.m_buf, m_len);
    }

    FixedString68 &operator=(const FixedString68 &rhs) {
        memcpy_s(m_buf, rhs.m_len, rhs.m_buf, rhs.m_len);
        m_len = rhs.m_len;
        return *this;
    }
};

class IPlatformUserListener {
public:
    virtual ~IPlatformUserListener() {}
    virtual void OnPlatformUserEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5, bool isActiveUser) = 0;
};

class ProfileManager : public IPlatformUserListener {
public:
    FixedString68              m_profileName;            // +0x0004 (0x48 bytes)
    int32_t                    m_activeProfileIndex;     // +0x004C
    std::string                m_saveRootDir;            // +0x0050 (0x1C bytes)
    std::string                m_activeProfileDir;       // +0x006C (0x1C bytes)
    std::vector<FixedString68> m_profileList;            // +0x0088 (0x18 bytes)
    bool8_t                    m_isReady;                // +0x00A0
    bool8_t                    m_profileListEnumerated;  // +0x00A1
    uint8_t                    m_pad_00A2[0x02];         // +0x00A2
    ProfileBlob                m_activeBlob;             // +0x00A4 (0x4CF8 bytes)
    ProfileBlob                m_stagingBlob;            // +0x4D9C (0x4CF8 bytes)
    uint8_t                    m_pad_9A94[0x04];         // +0x9A94
    int64_t                    m_savingIconStartQpc;     // +0x9A98
    wchar_t                    m_saveTitleWide[32];      // +0x9AA0
    wchar_t                    m_saveSubtitleWide[32];   // +0x9AE0
    wchar_t                    m_saveDescriptionWide[96];// +0x9B20
    int32_t                    m_ioState;                // +0x9BE0
    int32_t                    m_ioStatus;               // +0x9BE4
    uint32_t                   m_lastSecondaryOpResult;  // +0x9BE8
    bool8_t                    m_hasSaveDevice;          // +0x9BEC
    bool8_t                    m_savingIconVisible;      // +0x9BED
    bool8_t                    m_isLoadedFromDisk;       // +0x9BEE
    bool8_t                    m_ioDisabledOrReadonly;   // +0x9BEF
    bool8_t                    m_pendingFlag;            // +0x9BF0

    // External methods
    void FormatSaveMetadataStrings(const wchar_t *description);
    void ApplySettingsToEngine();
    void LoadOrResetControlsAndFFB();

    // Target methods
    __declspec(noinline) virtual ~ProfileManager();
    virtual void OnPlatformUserEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5, bool isActiveUser);

    ProfileManager *ScalarDeletingDtor(uint8_t flags);
    void SetSavingIconVisible(bool visible);
    bool LoadInputControlSet(int32_t controlSetIndex);
    __declspec(noinline) static int32_t __cdecl ResolveInputDeviceType(int32_t deviceType);
    bool BeginSaveSecondaryData2Arg(uint32_t p1, void *p2, const wchar_t *description, bool showSavingIcon);
    bool BeginSaveSecondaryData3Arg(uint32_t p1, uint32_t p2, void *p3, const wchar_t *description, bool showSavingIcon);
    std::wstring GetActiveProfileNameWString();
    bool LoadProfile();
    void OnInputDeviceHotPlug();
};

#define PROFILE_MANAGER_STATIC_ASSERT(cond, name) typedef char assert_profile_manager_##name[(cond) ? 1 : -1]
PROFILE_MANAGER_STATIC_ASSERT(sizeof(FixedString68) == 0x48, name_size);
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
PROFILE_MANAGER_STATIC_ASSERT(offsetof(ProfileManager, m_activeBlob) == 0xA4, active);
PROFILE_MANAGER_STATIC_ASSERT(offsetof(ProfileManager, m_stagingBlob) == 0x4D9C, staging);
#endif
PROFILE_MANAGER_STATIC_ASSERT(sizeof(ProfileManager) == 0x9BF8, size);
#undef PROFILE_MANAGER_STATIC_ASSERT

#endif // DSF_DECOMP_PROFILE_MANAGER_RECORD_H
