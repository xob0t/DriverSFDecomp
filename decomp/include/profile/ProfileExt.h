#ifndef DSF_SPIKE_PROFILE_EXT_H
#define DSF_SPIKE_PROFILE_EXT_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "dsf_decomp.h"
#include "profile/ProfileBlob.h"
#include "profile/InputControlSetTypes.h"
#include <stddef.h>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <memory>
#include <stdio.h>
#include <string.h>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

// External free functions
extern void __cdecl CallLuaFunction(const char *fn, const char *sig, ...);
extern void __cdecl Engine_DestroyServiceSlot(int32_t slotIndex);
extern void __cdecl GameAllocator_Free(void *ptr);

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

struct ProfileSection1AudioDefaults {
    uint8_t m_vol0;
    uint8_t m_vol1;
    uint8_t m_vol2;
    uint8_t m_vol3;

    ProfileSection1AudioDefaults();
};

struct ProfileSection2MiscDefaults {
    uint8_t m_default70Byte;

    ProfileSection2MiscDefaults();
};

// This caller forwards a bool. InputControlSetManager.h declares the same
// target (0x005024A0) as void, so only the field types are shared here.
class InputControlSetManager {
public:
    void                 *m_serializedBlobBuf;       // +0x000
    uint32_t              m_serializedBlobSize;      // +0x004
    TextFileReader        m_textReader;              // +0x008
    ControlSetGroupTable  m_rawControlSets[3];       // +0x014
    ControlSetGroupTable  m_compiledPlayerMaps[2];   // +0x0D4
    int32_t               m_activeDeviceType[2];     // +0x154
    InputKeyNameEntry    *m_localizedKeyTable;       // +0x15C

    bool LoadControlSetTextFile(int32_t deviceType, const char *filename);
    ActionBindingSlot *GetActionBindingSlotPtr(int32_t deviceType, int32_t groupIdx, int32_t actionId, bool isPrimary) const;
};

#define CONTROL_STATIC_ASSERT(cond, name) typedef char control_check_##name[(cond) ? 1 : -1]
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_serializedBlobBuf) == 0x00, blob_buf);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_serializedBlobSize) == 0x04, blob_size);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_textReader) == 0x08, reader);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_rawControlSets) == 0x14, raw_sets);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_compiledPlayerMaps) == 0xD4, compiled_maps);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_activeDeviceType) == 0x154, active_device);
CONTROL_STATIC_ASSERT(offsetof(InputControlSetManager, m_localizedKeyTable) == 0x15C, key_table);
CONTROL_STATIC_ASSERT(sizeof(InputControlSetManager) == 0x160, manager_size);
CONTROL_STATIC_ASSERT(__alignof(InputControlSetManager) == 4, manager_align);
#undef CONTROL_STATIC_ASSERT

extern InputControlSetManager g_InputControlSetManagerA;
extern InputControlSetManager g_InputControlSetManagerB;
extern const char *g_InputControlSetPaths[3];

class IHudManager {
public:
    virtual void vslot000() = 0;
    virtual void vslot004() = 0;
    virtual void vslot008() = 0;
    virtual void vslot00C() = 0;
    virtual void vslot010() = 0;
    virtual void vslot014() = 0;
    virtual void vslot018() = 0;
    virtual void vslot01C() = 0;
    virtual void vslot020() = 0;
    virtual void vslot024() = 0;
    virtual void vslot028() = 0;
    virtual void vslot02C() = 0;
    virtual void vslot030() = 0;
    virtual void vslot034() = 0;
    virtual void vslot038() = 0;
    virtual void vslot03C() = 0;
    virtual void vslot040() = 0;
    virtual void vslot044() = 0;
    virtual void vslot048() = 0;
    virtual void vslot04C() = 0;
    virtual void vslot050() = 0;
    virtual void vslot054() = 0;
    virtual void vslot058() = 0;
    virtual void vslot05C() = 0;
    virtual void vslot060() = 0;
    virtual void vslot064() = 0;
    virtual void vslot068() = 0;
    virtual void vslot06C() = 0;
    virtual void vslot070() = 0;
    virtual void vslot074() = 0;
    virtual void vslot078() = 0;
    virtual void vslot07C() = 0;
    virtual void vslot080() = 0;
    virtual void vslot084() = 0;
    virtual void vslot088() = 0;
    virtual void vslot08C() = 0;
    virtual void vslot090() = 0;
    virtual void vslot094() = 0;
    virtual void vslot098() = 0;
    virtual void vslot09C() = 0;
    virtual void vslot0A0() = 0;
    virtual void vslot0A4() = 0;
    virtual void vslot0A8() = 0;
    virtual void vslot0AC() = 0;
    virtual void vslot0B0() = 0;
    virtual void vslot0B4() = 0;
    virtual void vslot0B8() = 0;
    virtual void vslot0BC() = 0;
    virtual void vslot0C0() = 0;
    virtual void vslot0C4() = 0;
    virtual void vslot0C8() = 0;
    virtual void vslot0CC() = 0;
    virtual void vslot0D0() = 0;
    virtual void vslot0D4() = 0;
    virtual void vslot0D8() = 0;
    virtual void vslot0DC() = 0;
    virtual void vslot0E0() = 0;
    virtual void vslot0E4() = 0;
    virtual void vslot0E8() = 0;
    virtual void vslot0EC() = 0;
    virtual void vslot0F0() = 0;
    virtual void vslot0F4() = 0;
    virtual void vslot0F8() = 0;
    virtual void vslot0FC() = 0;
    virtual void vslot100() = 0;
    virtual void vslot104() = 0;
    virtual void vslot108() = 0;
    virtual void vslot10C() = 0;
    virtual void vslot110() = 0;
    virtual void vslot114() = 0;
    virtual void vslot118() = 0;
    virtual void vslot11C() = 0;
    virtual void vslot120() = 0;
    virtual void vslot124() = 0;
    virtual void vslot128() = 0;
    virtual void vslot12C() = 0;
    virtual void vslot130() = 0;
    virtual void vslot134() = 0;
    virtual void vslot138() = 0;
    virtual void vslot13C() = 0;
    virtual void vslot140() = 0;
    virtual void vslot144() = 0;
    virtual void vslot148() = 0;
    virtual void vslot14C() = 0;
    virtual void vslot150() = 0;
    virtual void vslot154() = 0;
    virtual void vslot158() = 0;
    virtual void vslot15C() = 0;
    virtual void vslot160() = 0;
    virtual void vslot164() = 0;
    virtual void vslot168() = 0;
    virtual void vslot16C() = 0;
    virtual void vslot170() = 0;
    virtual void vslot174() = 0;
    virtual void vslot178() = 0;
    virtual void vslot17C() = 0;
    virtual void vslot180() = 0;
    virtual void vslot184() = 0;
    virtual void vslot188() = 0;
    virtual void vslot18C() = 0;
    virtual void vslot190() = 0;
    virtual void vslot194() = 0;
    virtual void vslot198() = 0;
    virtual void vslot19C() = 0;
    virtual void vslot1A0() = 0;
    virtual void vslot1A4() = 0;
    virtual void vslot1A8() = 0;
    virtual void vslot1AC() = 0;
    virtual void vslot1B0() = 0;
    virtual void vslot1B4() = 0;
    virtual void vslot1B8() = 0;
    virtual void vslot1BC() = 0;
    virtual void vslot1C0() = 0;
    virtual void vslot1C4() = 0;
    virtual void vslot1C8() = 0;
    virtual void vslot1CC() = 0;
    virtual void vslot1D0() = 0;
    virtual void vslot1D4() = 0;
    virtual void vslot1D8() = 0;
    virtual void vslot1DC() = 0;
    virtual void vslot1E0() = 0;
    virtual void vslot1E4() = 0;
    virtual void vslot1E8() = 0;
    virtual void vslot1EC() = 0;
    virtual void vslot1F0() = 0;
    virtual void vslot1F4() = 0;
    virtual void vslot1F8() = 0;
    virtual void vslot1FC() = 0;
    virtual void vslot200() = 0;
    virtual void vslot204() = 0;
    virtual void vslot208() = 0;
    virtual void vslot20C() = 0;
    virtual void vslot210() = 0;
    virtual void vslot214() = 0;
    virtual void vslot218() = 0;
    virtual void SetHudBoolParam(const char *category, const char *name, int32_t value) = 0; // +0x21C
};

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
    virtual void vslot20() = 0; // +0x20
    virtual void vslot24() = 0; // +0x24
    virtual void vslot28() = 0; // +0x28
    virtual void vslot2C() = 0; // +0x2C
    virtual void vslot30() = 0; // +0x30
    virtual bool IsSecondaryReady() = 0; // +0x34
    virtual void vslot38() = 0; // +0x38
    virtual void vslot3C() = 0; // +0x3C
    virtual void vslot40() = 0; // +0x40
    virtual void vslot44() = 0; // +0x44
    virtual void vslot48() = 0; // +0x48
    virtual void vslot4C() = 0; // +0x4C
    virtual void BeginSaveSecondary3Arg(uint32_t p1, uint32_t p2, void *p3, const wchar_t *title, const wchar_t *subtitle, const wchar_t *desc) = 0; // +0x50
    virtual void BeginSaveSecondary2Arg(uint32_t p1, void *p2, const wchar_t *title, const wchar_t *subtitle, const wchar_t *desc) = 0; // +0x54
    virtual void vslot58() = 0; // +0x58
};

class IPlatformUserListener;

struct PlatformUserListenerPtr {
    IPlatformUserListener *m_ptr;
    PlatformUserListenerPtr() {}
    PlatformUserListenerPtr(IPlatformUserListener *p) : m_ptr(p) {}
};

struct PadBindingInfo {
    uint32_t m_field00;
    int32_t  m_userId;
};

class InputManager {
public:
    uint8_t  m_pad_000[0x654];
    uint16_t m_diCount; // +0x654
    uint16_t m_xiCount; // +0x656

    bool HasDirectInput() const { return m_diCount > 0; }
    bool HasXInput() const { return m_xiCount > 0; }

    bool GetPadBindingForUser(int32_t padIndex, PadBindingInfo *outInfo);
    uint16_t GetDeviceVendorId(int32_t deviceIndex);
    uint16_t GetDeviceProductId(int32_t deviceIndex);
    void ApplyDeadzonesFromProfile();
};

class IPlatformUserListener {
public:
    virtual ~IPlatformUserListener() {}
    virtual void OnPlatformUserEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5, bool isActiveUser) = 0;
};

struct PlatformUserEvent {
    uint32_t m_field00;
    uint32_t m_field04;
    int32_t  m_userId;
    uint32_t m_field0C;
    uint32_t m_field10;
};

struct PlatformUserEventBatch {
    PlatformUserEvent m_events[16];
    int32_t           m_count;
};

template <typename T, int Capacity>
struct PlatformFixedPoolList {
    void                     *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    PlatformFixedPoolList() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        sentinel.next = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.prev = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
    }

    ~PlatformFixedPoolList() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        sentinel.next = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.prev = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
    }

    void Remove(const T &val);
};

class PlatformUserService {
public:
    PlatformFixedPoolList<PlatformUserListenerPtr, 10> m_listeners; // +0x04
    int32_t                                            m_activeUserId; // +0x90

    PlatformUserService();
    virtual ~PlatformUserService();

    void BroadcastEvent(uint32_t p1, uint32_t p2, int32_t userId, uint32_t p4, uint32_t p5);
    void BroadcastEventBatch(PlatformUserEventBatch *batch);
    __declspec(noinline) void UnregisterListener(PlatformUserListenerPtr listener);
    int32_t FindPadForUser(int32_t userId);
};

class Engine {
public:
    uint8_t              m_pad_000[0x68];
    InputManager        *m_inputMgr;            // +0x068
    ISaveSystem         *m_saveSystem;          // +0x06C
    uint8_t              m_pad_070[0x300];
    PlatformUserService *m_platformUserService; // +0x370
    uint8_t              m_pad_374[0x3A4];
    IHudManager         *m_hudManager;          // +0x718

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

typedef char assert_input_mgr_offset[offsetof(Engine, m_inputMgr) == 0x68 ? 1 : -1];

inline InputManager *Engine_GetInputMgr(const volatile Engine *engine) {
    return engine->m_inputMgr;
}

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

// Clean derived adapters to anchor MSVC 2008 SP1 STL template instantiations in TU-05
class VectorFixedString68Match : public std::vector<FixedString68> {
public:
    iterator EraseRange(const_iterator firstArg, const_iterator lastArg);
    pointer UfillWrapper(pointer ptr, size_type count, const FixedString68 &val);
    pointer UcopyWrapper(pointer first, pointer last, pointer ptr);
    void PushBack(const FixedString68 &val);
};

class StringMatch : public std::string {
public:
    void ClearViaEraseRange();
};

class IfstreamMatch : public std::ifstream {
public:
    void Close();
};

#endif // DSF_SPIKE_PROFILE_EXT_H
