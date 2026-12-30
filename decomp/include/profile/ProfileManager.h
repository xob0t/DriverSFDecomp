#ifndef DSF_DECOMP_PROFILE_MGR_H
#define DSF_DECOMP_PROFILE_MGR_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "profile/ProfilePath.h"
#include "common/SafeString.h"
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

#include <stddef.h>

// Forward declarations & external helpers
extern int32_t __cdecl WStr_CopySafe(wchar_t *dst, uint32_t dstCap, const wchar_t *src);
extern void __cdecl CallLuaFunction(const char *fn, const char *sig, ...);

// Fixed-capacity 68-byte string used for profile names (stride 0x48)
#include "common/FixedString68.h"

extern InputControlSetManager g_InputControlSetManagerA;
extern const char *g_ActionsCtrlFilename;

class ISaveSystem {
public:
    virtual void vslot00() = 0; // +0x00
    virtual void vslot04() = 0; // +0x04
    virtual void vslot08() = 0; // +0x08
    virtual void Shutdown() = 0; // +0x0C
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
    virtual void BeginSaveSecondary3Arg(uint32_t p1, uint32_t p2, void *p3, const wchar_t *title, const wchar_t *subtitle, const wchar_t *desc) = 0; // +0x50
    virtual void BeginSaveSecondary2Arg(uint32_t p1, void *p2, const wchar_t *title, const wchar_t *subtitle, const wchar_t *desc) = 0; // +0x54
    virtual void BeginDeleteSecondary(uint32_t param1) = 0; // +0x58
};

#include "common/IPlatformHost.h"

class InputManager {
public:
    void   **m_vftable; // +0x000
    uint8_t  m_pad_004[0x650];
    uint16_t m_diCount; // +0x654
    uint16_t m_xiCount; // +0x656

    bool HasDirectInput() const { return m_diCount > 0; }
    bool HasXInput() const { return m_xiCount > 0; }
};

class StringManager {
public:
    const wchar_t *LookupByStr(const char *str);
    bool8_t ParseIdStr(const char *str, int32_t *outId) const;
};

class UplayManager {
public:
    void ResetRewardsSyncState();
    bool8_t IsUplayEnabledForRegion();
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
    FixedString68 *GetName();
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


class SelectSaveDeviceTask {
public:
    void    **m_vftable;       // +0x00
    bool8_t   m_isFinished;    // +0x04
    uint8_t   m_pad_05[0x0B];  // +0x05..+0x0F
    uint32_t  m_deviceParam;   // +0x10
    uint8_t   m_pad_14[0x58];  // +0x14..+0x6B
    bool8_t   m_flag6C;        // +0x6C
    bool8_t   m_flag6D;        // +0x6D
    bool8_t   m_flag6E;        // +0x6E
    bool8_t   m_flag6F;        // +0x6F

    void BeginDeviceOperation(ProfileManager **profileMgrSlot);
};

#define DSF_PROFILE_MANAGER_STATIC_ASSERT(cond, name) typedef char dsf_profile_manager_sa_##name[(cond) ? 1 : -1]
DSF_PROFILE_MANAGER_STATIC_ASSERT(sizeof(FixedString68) == 0x48, FixedString68_size);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(FixedString68, m_buf) == 0, FixedString68_m_buf);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(FixedString68, m_len) == 0x44, FixedString68_m_len);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(InputManager, m_diCount) == 0x654, InputManager_m_diCount);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(InputManager, m_xiCount) == 0x656, InputManager_m_xiCount);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(UniqueKeysManager, m_luaRewardsSynced) == 0x1FC, UniqueKeysManager_m_luaRewardsSynced);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_inputMgr) == 0x68, Engine_m_inputMgr);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_saveSystem) == 0x6C, Engine_m_saveSystem);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_stringManager) == 0x11C, Engine_m_stringManager);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_uplayManager) == 0x5DC, Engine_m_uplayManager);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(Engine, m_uniqueKeysManager) == 0x5E8, Engine_m_uniqueKeysManager);
DSF_PROFILE_MANAGER_STATIC_ASSERT(sizeof(ProfileManager) == 0x9BF8, ProfileManager_size);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(SelectSaveDeviceTask, m_deviceParam) == 0x10, SelectSaveDeviceTask_param);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(SelectSaveDeviceTask, m_flag6C) == 0x6C, SelectSaveDeviceTask_f6c);
DSF_PROFILE_MANAGER_STATIC_ASSERT(offsetof(SelectSaveDeviceTask, m_flag6F) == 0x6F, SelectSaveDeviceTask_f6f);
DSF_PROFILE_MANAGER_STATIC_ASSERT(sizeof(SelectSaveDeviceTask) == 0x70, SelectSaveDeviceTask_size);
#undef DSF_PROFILE_MANAGER_STATIC_ASSERT

#endif // DSF_DECOMP_PROFILE_MGR_H
