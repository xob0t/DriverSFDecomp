#ifndef DSF_DECOMP_PROFILE_MGR_H
#define DSF_DECOMP_PROFILE_MGR_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "profile/ProfileBlob.h"
#include "profile/InputControlSetManager.h"
#include <string>
#include <vector>
#include <string.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

// Forward declarations & external helpers
extern int32_t __cdecl Str_CopySafe(char *dst, uint32_t dstCap, const char *src);
extern int32_t __cdecl WStr_CopySafe(wchar_t *dst, uint32_t dstCap, const wchar_t *src);
extern void __cdecl CallLuaFunction(const char *fn, const char *sig, ...);

// Fixed-capacity 68-byte string used for profile names (stride 0x48)
struct FixedString68 {
    char     m_buf[68];
    uint32_t m_len;

    const char *c_str() {
        m_buf[m_len] = '\0';
        return m_buf;
    }

    FixedString68 &operator=(const FixedString68 &rhs) {
        memcpy_s(m_buf, rhs.m_len, rhs.m_buf, rhs.m_len);
        m_len = rhs.m_len;
        return *this;
    }
};

extern InputControlSetManager g_InputControlSetManagerA;
extern const char *g_ActionsCtrlFilename;

class ISaveSystem {
public:
    virtual void vslot00() = 0; // +0x00
    virtual void vslot04() = 0; // +0x04
    virtual void vslot08() = 0; // +0x08
    virtual void vslot0C() = 0; // +0x0C
    virtual void vslot10() = 0; // +0x10
    virtual int32_t GetLastError() = 0; // +0x14
    virtual void vslot18() = 0; // +0x18
    virtual bool IsStorageReady() = 0; // +0x1C
    virtual void SelectSaveDevice(uint32_t userOrDevice) = 0; // +0x20
    virtual void vslot24() = 0; // +0x24
    virtual void vslot28() = 0; // +0x28
    virtual void vslot2C() = 0; // +0x2C
    virtual void vslot30() = 0; // +0x30
    virtual bool IsSecondaryReady() = 0; // +0x34
    virtual void BeginMountOrCheckDevice(uint32_t param1, uint32_t param2) = 0; // +0x38
    virtual void vslot3C() = 0; // +0x3C
    virtual void EnumerateSecondary() = 0; // +0x40
    virtual void vslot44() = 0; // +0x44
    virtual void BeginLoadSecondaryA(uint32_t param1, void *param2) = 0; // +0x48
    virtual void BeginLoadSecondaryB(uint32_t param1, void *param2) = 0; // +0x4C
    virtual void vslot50() = 0; // +0x50
    virtual void vslot54() = 0; // +0x54
    virtual void BeginDeleteSecondary(uint32_t param1) = 0; // +0x58
};

class IPlatformHost {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void vslot28() = 0;
    virtual void vslot2C() = 0;
    virtual void vslot30() = 0;
    virtual void vslot34() = 0;
    virtual void vslot38() = 0;
    virtual void vslot3C() = 0;
    virtual void vslot40() = 0;
    virtual void vslot44() = 0;
    virtual void vslot48() = 0;
    virtual void vslot4C() = 0;
    virtual void vslot50() = 0;
    virtual void vslot54() = 0;
    virtual void vslot58() = 0;
    virtual void vslot5C() = 0;
    virtual void vslot60() = 0;
    virtual void vslot64() = 0;
    virtual void vslot68() = 0;
    virtual void vslot6C() = 0;
    virtual void vslot70() = 0;
    virtual void OnInitDefaultProfile() = 0; // +0x74
};

class InputManager {
public:
    uint8_t  m_pad_000[0x654];
    uint16_t m_diCount; // +0x654
    uint16_t m_xiCount; // +0x656

    bool HasDirectInput() const { return m_diCount > 0; }
    bool HasXInput() const { return m_xiCount > 0; }
};

class StringManager {
public:
    const wchar_t *LookupByStr(const char *str);
};

class UplayManager {
public:
    void ResetRewardsSyncState();
};

class UniqueKeysManager {
public:
    uint8_t m_pad_000[0x1FC];
    bool8_t m_luaRewardsSynced; // +0x1FC
};

class Engine {
public:
    uint8_t            m_pad_000[0x1C];
    IPlatformHost     *m_platformHost;      // +0x01C
    uint8_t            m_pad_020[0x48];
    InputManager      *m_inputMgr;          // +0x068
    ISaveSystem       *m_saveSystem;        // +0x06C
    uint8_t            m_pad_070[0xAC];
    StringManager     *m_stringManager;     // +0x11C
    uint8_t            m_pad_120[0x4BC];
    UplayManager      *m_uplayManager;      // +0x5DC
    uint8_t            m_pad_5E0[0x08];
    UniqueKeysManager *m_uniqueKeysManager; // +0x5E8

    static Engine *GetSingleton();
};

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

inline Engine *Engine::GetSingleton() {
    if (g_Engine == NULL) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

extern bool __cdecl ProfileManager_LoadInputControlSet_unused(int32_t);
extern void __cdecl ProfilePath_SanitizeTrailingDot(char *dst, uint32_t dstCap, const char *src);

class DirectoryDeleter {
public:
    void Execute();
};

extern DirectoryDeleter * __stdcall DirectoryDeleter_ForPath(const wchar_t *path);

class ProfileManager {
public:
    void **m_vftable;                            // +0x0000
    FixedString68 m_profileName;                 // +0x0004 (0x48 bytes: buf[68] + len @ +0x48)
    int32_t m_activeProfileIndex;                // +0x004C
    std::string m_saveRootDir;                   // +0x0050 (0x1C bytes)
    std::string m_activeProfileDir;              // +0x006C (0x1C bytes)
    std::vector<FixedString68> m_profileList;    // +0x0088 (0x18 bytes: first +0x94, last +0x98, end +0x9C)
    bool8_t m_isReady;                           // +0x00A0
    bool8_t m_profileListEnumerated;             // +0x00A1
    uint8_t m_pad_00A2[0x02];                    // +0x00A2
    ProfileBlob m_activeBlob;                    // +0x00A4 (0x4CF8 bytes)
    ProfileBlob m_stagingBlob;                   // +0x4D9C (0x4CF8 bytes)
    uint8_t m_pad_9A94[0x04];                    // +0x9A94
    int64_t m_savingIconStartQpc;                // +0x9A98
    wchar_t m_saveTitleWide[32];                 // +0x9AA0
    wchar_t m_saveSubtitleWide[32];              // +0x9AE0
    wchar_t m_saveDescriptionWide[96];           // +0x9B20
    int32_t m_ioState;                           // +0x9BE0
    int32_t m_ioStatus;                          // +0x9BE4
    uint32_t m_lastSecondaryOpResult;            // +0x9BE8
    bool8_t m_hasSaveDevice;                     // +0x9BEC
    bool8_t m_savingIconVisible;                 // +0x9BED
    bool8_t m_isLoadedFromDisk;                  // +0x9BEE
    bool8_t m_ioDisabledOrReadonly;              // +0x9BEF
    bool8_t m_pendingFlag;                       // +0x9BF0

    // External methods in this class
    void ApplySettingsToEngine();
    bool LoadInputControlSet(int32_t controlSetIndex);
    std::wstring GetActiveProfileNameWString();
    bool SelectProfileByIndex(uint32_t profileIndex);
    void EnumerateProfileDirs();

    // Target methods
    int32_t GetIOStateOrStatus() const;
    const char *GetName() const;
    int32_t GetProfileCount() const;
    void SaveControlsAndQueueProfileWrite();
    bool CreateProfileDirectory(const char *profileName);
    const char *GetProfileNameByIndex(uint32_t index);
    int32_t FindProfileIndexByName(const char *profileName);
    void SelectSaveDevice(uint32_t userOrDevice);
    bool BeginAsyncLoadProfile();
    bool BeginAsyncSaveProfile(bool snapshotActive, bool commitToDisk);
    bool BeginEnumerateSecondaryFiles();
    bool BeginLoadSecondaryDataB(uint32_t param1, void *param2);
    bool BeginDeleteSecondaryData(uint32_t param1);
    void BeginMountOrCheckDevice(uint32_t param1, uint32_t param2);
    bool BeginLoadSecondaryDataA(uint32_t param1, void *param2);
    void ResetBonusContentAndOnlineFlags();
    void FormatSaveMetadataStrings(const wchar_t *description);
    bool LoadAllInputControlSets();
    static int32_t ResolveInputDeviceType(int32_t deviceType);
    void InitDefaultProfile();
    void ClearProgressionAndResetOnline();
    void ResetStoryModeAndOnline();
    bool SelectProfileByName(const char *profileName);
    bool DeleteProfileByIndex(uint32_t profileIndex);
};

#endif // DSF_DECOMP_PROFILE_MGR_H
