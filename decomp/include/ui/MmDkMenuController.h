#ifndef DSF_SPIKE_MMDK_MENU_CONTROLLER_H
#define DSF_SPIKE_MMDK_MENU_CONTROLLER_H

#include "common/dsf_base.h"
#include <stddef.h>
#include <string.h>
#include <wchar.h>
#include <intrin.h>
#pragma intrinsic(wcslen)

extern int32_t __cdecl StrCopySafe(char *dst, uint32_t dstSize, const char *src, uint32_t maxCount);

// =========================================================================
// MmDk Stream / Font / Resource Base & Resource Subclasses
// =========================================================================

struct MmDkStreamWrapper {
    uint8_t _pad_00[0x08];
    void   *m_rawStream; // +0x08

    void *GetRawStream() const {
        return *static_cast<void * const volatile *>(&m_rawStream);
    }
};

struct MmDkFontData {
    uint8_t _pad_00[0x08];

    MmDkFontData();
    ~MmDkFontData();
};

class MmDkIResBase {
public:
    uint8_t _pad_04[0x28]; // +0x04..+0x2B (sizeof = 0x2C)

    MmDkIResBase(void *owner);
    virtual ~MmDkIResBase();                                                                   // +0x00 (slot 0)
    virtual void VSlot01();                                                                    // +0x04
    virtual void VSlot02();                                                                    // +0x08
    virtual void VSlot03();                                                                    // +0x0C
    virtual bool CheckVersion(int32_t version);                                                // +0x10 (slot 4)
    virtual uint32_t GetTypeId();                                                              // +0x14 (slot 5)
    virtual void VSlot06();                                                                    // +0x18
    virtual void VSlot07();                                                                    // +0x1C
    virtual void VSlot08();                                                                    // +0x20
    virtual void VSlot09();                                                                    // +0x24
    virtual void VSlot10();                                                                    // +0x28
    virtual void VSlot11();                                                                    // +0x2C
    virtual void VSlot12();                                                                    // +0x30
    virtual void VSlot13();                                                                    // +0x34
    virtual void VSlot14();                                                                    // +0x38
    virtual void VSlot15();                                                                    // +0x3C
    virtual void VSlot16();                                                                    // +0x40
    virtual void VSlot17();                                                                    // +0x44
    virtual void VSlot18();                                                                    // +0x48
    virtual void VSlot19();                                                                    // +0x4C
    virtual void VSlot20();                                                                    // +0x50
    virtual void VSlot21();                                                                    // +0x54
    virtual void VSlot22();                                                                    // +0x58
    virtual void VSlot23();                                                                    // +0x5C
    virtual bool ReadFromStream(MmDkStreamWrapper *stream, uint32_t a2, uint32_t a3);          // +0x60 (slot 24)
    virtual bool ReadFromStreamImpl(void *rawStream, uint32_t a2, uint32_t a3);                // +0x64 (slot 25)
    virtual bool WriteToStream(MmDkStreamWrapper *stream, uint32_t a2, uint32_t a3);           // +0x68 (slot 26)
    virtual bool WriteToStreamImpl(void *rawStream, uint32_t a2, uint32_t a3);                 // +0x6C (slot 27)
};

class MmDkCResFont : public MmDkIResBase {
public:
    MmDkFontData m_fontData; // +0x2C..+0x33 (sizeof = 0x34)

    MmDkCResFont(void *owner);
    virtual ~MmDkCResFont();
    virtual float ReturnZeroFloat(uint32_t arg);

    MmDkCResFont *ScalarDeletingDtor(uint8_t flags);
};

class MmDkCResSprite : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x40]; // sizeof = 0x6C
    MmDkCResSprite(void *owner);
};

class MmDkCResText : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x0C]; // sizeof = 0x38
    MmDkCResText(void *owner);

    virtual void VSlot28(); // +0x70
    virtual void VSlot29(); // +0x74
    virtual void VSlot30(); // +0x78
    virtual void VSlot31(); // +0x7C
    virtual void VSlot32(); // +0x80
    virtual void VSlot33(); // +0x84
    virtual void VSlot34(); // +0x88
    virtual void VSlot35(); // +0x8C
    virtual void VSlot36(); // +0x90
    virtual void VSlot37(); // +0x94
    virtual void VSlot38(); // +0x98
    virtual void VSlot39(); // +0x9C
    virtual void VSlot40(); // +0xA0
    virtual void VSlot41(); // +0xA4
    virtual void VSlot42(); // +0xA8
    virtual int32_t IsLocalized();                        // +0xAC (slot 43)
    virtual uint32_t GetValueA();                         // +0xB0 (slot 44)
    virtual uint16_t *GetWideString();                    // +0xB4 (slot 45)
    virtual void SetWideString(const uint16_t *wideText); // +0xB8 (slot 46)
    virtual void SetString(const char *text);             // +0xBC (slot 47)
};

class MmDkCLocalize : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x04]; // sizeof = 0x30
    MmDkCLocalize(void *owner);
};

class MmDkCResMesh3D : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x08]; // sizeof = 0x34
    MmDkCResMesh3D(void *owner);
};

class MmDkCResMesh2D : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x24]; // sizeof = 0x50
    MmDkCResMesh2D(void *owner);
};

class MmDkCResSound : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x0C]; // sizeof = 0x38
    MmDkCResSound(void *owner);
};

class MmDkCResLines : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x74]; // sizeof = 0xA0
    MmDkCResLines(void *owner);
};

class MmDkCResStillImage : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x0C]; // sizeof = 0x38
    MmDkCResStillImage(void *owner);
};

class MmDkCResSpecialTexture : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x04]; // sizeof = 0x30
    MmDkCResSpecialTexture(void *owner);
};

class MmDkCResVideo : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x14]; // sizeof = 0x40
    MmDkCResVideo(void *owner);
};

class MmDkCResCamera : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x08]; // sizeof = 0x34
    MmDkCResCamera(void *owner);
};

class MmDkCResRenderTarget : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x04]; // sizeof = 0x30
    MmDkCResRenderTarget(void *owner);
};

class MmDkCResLight3D : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x08]; // sizeof = 0x34
    MmDkCResLight3D(void *owner);
};

class MmDkCResCamera3D : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x08]; // sizeof = 0x34
    MmDkCResCamera3D(void *owner);
};

class MmDkCResMaterial : public MmDkIResBase {
public:
    uint8_t _pad_2C[0x08]; // sizeof = 0x34
    MmDkCResMaterial(void *owner);
};

class MmDkCResData : public MmDkIResBase {
public:
    // sizeof = 0x2C
    MmDkCResData(void *owner);
};

// =========================================================================
// MmDk ResourceFactory
// =========================================================================

class MmDkIResourceFactory {
public:
    void *m_owner; // +0x04

    MmDkIResourceFactory(void *owner) : m_owner(owner) {}

    virtual ~MmDkIResourceFactory(); // +0x00 (slot 0)
    virtual void VSlot01();          // +0x04
    virtual void VSlot02();          // +0x08
    virtual void VSlot03();          // +0x0C
    virtual void VSlot04();          // +0x10
    virtual void VSlot05();          // +0x14
    virtual void VSlot06();          // +0x18
    virtual void VSlot07();          // +0x1C
    virtual void VSlot08();          // +0x20
    virtual void VSlot09();          // +0x24
    virtual void VSlot10();          // +0x28
    virtual void VSlot11();          // +0x2C
    virtual void VSlot12();          // +0x30
    virtual void VSlot13();          // +0x34
    virtual void VSlot14();          // +0x38
    virtual void VSlot15();          // +0x3C
    virtual void VSlot16();          // +0x40
    virtual void VSlot17();          // +0x44
    virtual void VSlot18();          // +0x48
    virtual void VSlot19();          // +0x4C
    virtual void VSlot20();          // +0x50
    virtual void VSlot21();          // +0x54
    virtual void VSlot22();          // +0x58
    virtual void VSlot23();          // +0x5C
    virtual void VSlot24();          // +0x60
    virtual void VSlot25();          // +0x64
    virtual void VSlot26();          // +0x68
    virtual void VSlot27();          // +0x6C
    virtual void VSlot28();          // +0x70
    virtual void VSlot29();          // +0x74
    virtual void VSlot30();          // +0x78
    virtual void VSlot31();          // +0x7C
    virtual void VSlot32();          // +0x80
    virtual void VSlot33();          // +0x84
    virtual void VSlot34();          // +0x88
    virtual MmDkIResBase *CreateResourceByType(void *owner, int32_t typeIndex, int32_t flags) = 0; // +0x8C (slot 35)
};

class MmDkResourceFactory : public MmDkIResourceFactory {
public:
    uint32_t m_typeIds[17]; // +0x08..+0x4B

    MmDkResourceFactory(void *owner);

    virtual MmDkIResBase *CreateResourceByType(void *owner, int32_t typeIndex, int32_t flags);

    __forceinline MmDkIResBase *CreateRes(void *owner, int32_t typeIndex, int32_t flags) {
        return CreateResourceByType(owner, typeIndex, flags);
    }

    MmDkIResBase *CreateCResFont(void *owner);
    MmDkIResBase *CreateCResSprite(void *owner);
    MmDkIResBase *CreateCResText(void *owner);
    MmDkIResBase *CreateCLocalize(void *owner);
    MmDkIResBase *CreateCResMesh3D(void *owner);
    MmDkIResBase *CreateCResMesh2D(void *owner);
    MmDkIResBase *CreateCResSound(void *owner);
    MmDkIResBase *CreateCResLines(void *owner);
    MmDkIResBase *CreateCResStillImage(void *owner);
    MmDkIResBase *CreateCResSpecialTexture(void *owner);
    MmDkIResBase *CreateCResVideo(void *owner);
    MmDkIResBase *CreateCResCamera(void *owner);
    MmDkIResBase *CreateCResRenderTarget(void *owner);
    MmDkIResBase *CreateCResLight3D(void *owner);
    MmDkIResBase *CreateCResCamera3D(void *owner);
    MmDkIResBase *CreateCResMaterial(void *owner);
    MmDkIResBase *CreateCResData(void *owner);
    void DestroyResource(MmDkIResBase *res);
};

// =========================================================================
// MmDk Page / ResourceManager / EventRegistrar / Menu
// =========================================================================

class MmDkTimelineManager {
public:
    void *FindTimeline(const char *timelineName);
};

class MenuScreen {
public:
    void DispatchPageEvent(uint32_t eventArgA, uint32_t eventArgB, uint32_t eventKind);
};

// 0x00504370 passes the page unchanged to MenuPage::SetElementVisible.
class MenuPage {
public:
    const char *m_name; // +0x00

    void SetElementVisible(const char *elementName, int32_t visible);
};

class MmDkPage {
public:
    MenuPage             m_page;        // +0x00
    uint8_t              _pad_04[0xC0];
    MmDkTimelineManager *m_timelineMgr; // +0xC4

    MmDkTimelineManager *GetField0xC4();
    void *FindObject(const char *objectName, int32_t flags);
    MenuScreen *GetUserData();
};
DSF_LAYOUT_ASSERT(sizeof(MenuPage) == 4, menu_page_prefix_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkPage, m_page) == 0, menu_page_prefix_offset);
DSF_LAYOUT_ASSERT(offsetof(MmDkPage, m_timelineMgr) == 0xC4, menu_page_timeline);

struct MmDkResourceEntry {
    uint8_t       _pad_00[0x1C];
    MmDkIResBase *m_resource; // +0x1C

    MmDkIResBase *GetResourceOrdered() const {
        return *static_cast<MmDkIResBase * const volatile *>(&m_resource);
    }
};

class MmDkResourceManager {
public:
    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual void VSlot03(); // +0x0C
    virtual void VSlot04(); // +0x10
    virtual MmDkResourceEntry *FindResource(const char *name, int32_t resType, int32_t flags); // +0x14 (slot 5)
};

class MmDkEventRegistrar {
public:
    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void RegisterTables(
        const void *table0, int32_t count0,
        const void *table1, int32_t count1,
        const void *table2, int32_t count2,
        const void *table3, int32_t count3,
        const void *screenCallbacks, int32_t screenCount,
        const void *table5, int32_t count5); // +0x08 (slot 2)
};

class MmDkMenu {
public:
    uint8_t              _pad_00[0x48];
    MmDkEventRegistrar  *m_eventRegistrar;  // +0x48
    uint8_t              _pad_4C[0x16C];
    MmDkPage            *m_activePage;      // +0x1B8
    MmDkPage            *m_nextPage;        // +0x1BC
    uint8_t              _pad_1C0[0x90];
    int32_t              m_transitionState; // +0x250
    uint8_t              _pad_254[0x2C];
    MmDkResourceManager *m_resourceManager; // +0x280

    MmDkPage *FindPage(const char *pageName);
    void JumpToScreen(const char *screenName);
    void PushScreen(const char *screenName, int32_t a, int32_t b, int32_t c);
    void PopScreen(int32_t a, int32_t b, int32_t c);
    void RegisterDefaultCallbacks();
    void UnregisterDefaultCallbacks();
};

// =========================================================================
// MenuScreenDescriptor / MenuDescriptor / MenuController
// =========================================================================

class MenuController;

class MenuScreenDescriptor {
public:
    virtual void VSlot00();        // +0x00
    virtual void VSlot01();        // +0x04
    virtual void VSlot02();        // +0x08
    virtual MenuScreen *GetScreen(); // +0x0C (slot 3)
    virtual const char *GetName();   // +0x10 (slot 4)

    MenuScreenDescriptor *GetNext();
};

class MenuScreenListProvider {
public:
    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual void VSlot03(); // +0x0C
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

class MenuDescriptor {
public:
    uint32_t m_menuId;      // +0x04
    char     m_menuName[32]; // +0x08..+0x27

    MenuDescriptor(uint32_t menuId, const char *menuName);

    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual MenuController *GetController(); // +0x0C (slot 3)
};

class MenuController {
public:
    void                   *m_binaryDataPtr;      // +0x04
    MmDkMenu               *m_mmdkMenu;           // +0x08
    int32_t                 m_menuId;             // +0x0C
    MenuScreenListProvider *m_screenListProvider; // +0x10
    void                   *m_callbackTable;      // +0x14
    uint32_t                m_field18;            // +0x18
    bool8_t                 m_isLoaded;           // +0x1C
    bool8_t                 m_isActive;           // +0x1D
    uint8_t                 m_pad1E;              // +0x1E
    bool8_t                 m_wantsInputEnabled;  // +0x1F
    int32_t                 m_screenCount;        // +0x20

    virtual void VSlot00();                                  // +0x00
    virtual void UpdateImpl(uint32_t timeMs, int32_t flags); // +0x04 (slot 1)
    virtual void VSlot02(); // +0x08
    virtual void VSlot03(); // +0x0C
    virtual void VSlot04(); // +0x10
    virtual void VSlot05(); // +0x14
    virtual void VSlot06(); // +0x18
    virtual void VSlot07(); // +0x1C
    virtual void VSlot08(); // +0x20
    virtual void VSlot09(); // +0x24
    virtual void VSlot10(); // +0x28
    virtual void VSlot11(); // +0x2C
    virtual void VSlot12(); // +0x30
    virtual void VSlot13(); // +0x34
    virtual void VSlot14(); // +0x38
    virtual void VSlot15(); // +0x3C
    virtual void VSlot16(); // +0x40
    virtual void VSlot17(); // +0x44
    virtual void VSlot18(); // +0x48
    virtual void VSlot19(); // +0x4C
    virtual void OnRegisterCallbacks();   // +0x50 (slot 20)
    virtual void OnUnregisterCallbacks(); // +0x54 (slot 21)

    MenuScreen *FindScreen(const char *name);
    MmDkPage *FindPage(const char *pageName);
    void Update(uint32_t timeMs);
    void RegisterCallbacks();
    void UnregisterCallbacks();
    MmDkPage *GetCurrentPage() const;
    void *FindObject(const char *objectName, MmDkPage *page);
    void *FindTimeline(const char *timelineName, MmDkPage *page);
    int32_t GetTextLength(const char *textResName) const;
    MmDkCResText *FindTextResource(const char *textResName) const;
    MmDkCResFont *FindFontResource(const char *fontResName) const;
    void SetTextWideString(const char *textResName, const uint16_t *wideText);
    void SetTextString(const char *textResName, const char *text);
    uint32_t GetTextResourceValueA(const char *textResName) const;
};

// =========================================================================
// Menu Registry & Event Queue Globals
// =========================================================================

extern MenuDescriptor *g_MenuDescriptorRegistry[13];
extern void           *g_MenuGuiArchiveHandle;

extern volatile bool8_t       g_MenuDeferPageCallbacksFlag;
extern MenuScreen * volatile  g_MenuDeferredEventTargets[32];
extern volatile uint32_t      g_MenuDeferredEventParamA[32];
extern volatile uint32_t      g_MenuDeferredEventKind[32];
extern volatile uint32_t      g_MenuDeferredEventParamB[32];
extern volatile int32_t       g_MenuDeferredEventCount;

extern const void     *g_MenuCallbackTable0;
extern const void     *g_MenuCallbackTable1;
extern const void     *g_MenuCallbackTable2;
extern const void     *g_MenuCallbackTable3;

MenuDescriptor * __cdecl MenuRegistry_GetDescriptorById(uint32_t menuId);
MenuDescriptor * __cdecl MenuRegistry_FindDescriptorByName(const char *menuName);
MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
MenuController * __cdecl MenuRegistry_GetControllerByName(const char *menuName);
void __cdecl MenuRegistry_SetGuiArchiveHandle(void *archiveHandle);
void __cdecl MenuController_OnMmDkPageEvent(
    void *param1, MmDkPage *page, uint32_t eventArgA, uint32_t eventArgB, uint32_t eventKind);

#endif // DSF_SPIKE_MMDK_MENU_CONTROLLER_H
