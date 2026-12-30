#ifndef DSF_SPIKE_MMDK_MENU_CONTROLLER_H
#define DSF_SPIKE_MMDK_MENU_CONTROLLER_H

#include "common/dsf_base.h"
#include "ui/MenuScreen.h"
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

class __declspec(novtable) MmDkIResourceFactory {
public:
    void *m_owner; // +0x04

    MmDkIResourceFactory(void *owner) : m_owner(owner) {}

    virtual ~MmDkIResourceFactory(); // +0x00 (slot 0)
    virtual MmDkIResBase *CreateCResFontNamed(void *owner, const char *name) = 0;           // +0x04
    virtual MmDkIResBase *CreateGameCResFont(void *owner) = 0;                              // +0x08
    virtual MmDkIResBase *CreateCResSpriteNamed(void *owner, const char *name) = 0;         // +0x0C
    virtual MmDkIResBase *CreateGameCResSprite(void *owner) = 0;                            // +0x10
    virtual MmDkIResBase *CreateCResTextNamed(void *owner, const char *name) = 0;           // +0x14
    virtual MmDkIResBase *CreateCResText(void *owner) = 0;                                  // +0x18
    virtual MmDkIResBase *CreateCLocalizeNamed(void *owner, const char *name) = 0;          // +0x1C
    virtual MmDkIResBase *CreateCLocalize(void *owner) = 0;                                 // +0x20
    virtual MmDkIResBase *CreateCResMesh3DNamed(void *owner, const char *name) = 0;         // +0x24
    virtual MmDkIResBase *CreateGameCResMesh3D(void *owner) = 0;                            // +0x28
    virtual MmDkIResBase *CreateCResMesh2DNamed(void *owner, const char *name) = 0;         // +0x2C
    virtual MmDkIResBase *CreateGameCResMesh2D(void *owner) = 0;                            // +0x30
    virtual MmDkIResBase *CreateCResSoundNamed(void *owner, const char *name) = 0;          // +0x34
    virtual MmDkIResBase *CreateCResSound(void *owner) = 0;                                 // +0x38
    virtual MmDkIResBase *CreateCResLinesNamed(void *owner, const char *name) = 0;          // +0x3C
    virtual MmDkIResBase *CreateCResLines(void *owner) = 0;                                 // +0x40
    virtual MmDkIResBase *CreateCResStillImageNamed(void *owner, const char *name) = 0;     // +0x44
    virtual MmDkIResBase *CreateCResStillImage(void *owner) = 0;                            // +0x48
    virtual MmDkIResBase *CreateCResSpecialTextureNamed(void *owner, const char *name) = 0; // +0x4C
    virtual MmDkIResBase *CreateCResSpecialTexture(void *owner) = 0;                        // +0x50
    virtual MmDkIResBase *CreateCResVideoNamed(void *owner, const char *name) = 0;          // +0x54
    virtual MmDkIResBase *CreateCResVideo(void *owner) = 0;                                 // +0x58
    virtual MmDkIResBase *CreateCResCameraNamed(void *owner, const char *name) = 0;         // +0x5C
    virtual MmDkIResBase *CreateCResCamera(void *owner) = 0;                                // +0x60
    virtual MmDkIResBase *CreateCResRenderTargetNamed(void *owner, const char *name) = 0;   // +0x64
    virtual MmDkIResBase *CreateCResRenderTarget(void *owner) = 0;                          // +0x68
    virtual MmDkIResBase *CreateCResLight3DNamed(void *owner, const char *name) = 0;        // +0x6C
    virtual MmDkIResBase *CreateCResLight3D(void *owner) = 0;                               // +0x70
    virtual MmDkIResBase *CreateCResCamera3DNamed(void *owner, const char *name) = 0;       // +0x74
    virtual MmDkIResBase *CreateCResCamera3D(void *owner) = 0;                              // +0x78
    virtual MmDkIResBase *CreateCResMaterialNamed(void *owner, const char *name) = 0;       // +0x7C
    virtual MmDkIResBase *CreateCResMaterial(void *owner) = 0;                              // +0x80
    virtual MmDkIResBase *CreateCResDataNamed(void *owner, const char *name) = 0;           // +0x84
    virtual MmDkIResBase *CreateCResData(void *owner) = 0;                                  // +0x88
    virtual MmDkIResBase *CreateResourceByType(void *owner, int32_t typeIndex, int32_t flags) = 0; // +0x8C (slot 35)
};

class MmDkResourceFactory : public MmDkIResourceFactory {
public:
    uint32_t m_typeIds[17]; // +0x08..+0x4B

    MmDkResourceFactory(void *owner);

    virtual MmDkIResBase *CreateCResFontNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateGameCResFont(void *owner) { return 0; }
    virtual MmDkIResBase *CreateCResSpriteNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateGameCResSprite(void *owner) { return 0; }
    virtual MmDkIResBase *CreateCResTextNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCLocalizeNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResMesh3DNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateGameCResMesh3D(void *owner) { return 0; }
    virtual MmDkIResBase *CreateCResMesh2DNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateGameCResMesh2D(void *owner) { return 0; }
    virtual MmDkIResBase *CreateCResSoundNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResLinesNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResStillImageNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResSpecialTextureNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResVideoNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResCameraNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResRenderTargetNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResLight3DNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResCamera3DNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResMaterialNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateCResDataNamed(void *owner, const char *name) { return 0; }
    virtual MmDkIResBase *CreateResourceByType(void *owner, int32_t typeIndex, int32_t flags);

    __forceinline MmDkIResBase *CreateRes(void *owner, int32_t typeIndex, int32_t flags) {
        return CreateResourceByType(owner, typeIndex, flags);
    }

    MmDkIResBase *CreateCResFont(void *owner);
    MmDkIResBase *CreateCResSprite(void *owner);
    virtual MmDkIResBase *CreateCResText(void *owner);
    virtual MmDkIResBase *CreateCLocalize(void *owner);
    MmDkIResBase *CreateCResMesh3D(void *owner);
    MmDkIResBase *CreateCResMesh2D(void *owner);
    virtual MmDkIResBase *CreateCResSound(void *owner);
    virtual MmDkIResBase *CreateCResLines(void *owner);
    virtual MmDkIResBase *CreateCResStillImage(void *owner);
    virtual MmDkIResBase *CreateCResSpecialTexture(void *owner);
    virtual MmDkIResBase *CreateCResVideo(void *owner);
    virtual MmDkIResBase *CreateCResCamera(void *owner);
    virtual MmDkIResBase *CreateCResRenderTarget(void *owner);
    virtual MmDkIResBase *CreateCResLight3D(void *owner);
    virtual MmDkIResBase *CreateCResCamera3D(void *owner);
    virtual MmDkIResBase *CreateCResMaterial(void *owner);
    virtual MmDkIResBase *CreateCResData(void *owner);
    void DestroyResource(MmDkIResBase *res);
};

// =========================================================================
// MmDk Page / ResourceManager / EventRegistrar / Menu
// =========================================================================

class MmDkTimelineManager {
public:
    void *FindTimeline(const char *timelineName);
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

#include "ui/MmDkResourceManager.h"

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
    MenuScreenDescriptor *m_next; // +0x04

    virtual void VSlot00();                      // +0x00
    virtual void Attach(MenuController *ctrl);   // +0x04 (slot 1)
    virtual void Detach();                       // +0x08 (slot 2)
    virtual MenuScreen *GetScreen();             // +0x0C (slot 3)
    virtual const char *GetName();               // +0x10 (slot 4)

    MenuScreenDescriptor *GetNext();
};

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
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
    uint8_t                 m_pad24[0x0C];        // +0x24..+0x2F (PC 1.04 sizeof == 0x30)

    virtual void VSlot00();                                  // +0x00
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr); // +0x04 (slot 1)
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
    virtual void RegisterCallbacks();   // +0x48 (slot 18)
    virtual void UnregisterCallbacks(); // +0x4C (slot 19)
    virtual void OnRegisterCallbacks();   // +0x50 (slot 20)
    virtual void OnUnregisterCallbacks(); // +0x54 (slot 21)

    MenuScreen *FindScreen(const char *name);
    MmDkPage *FindPage(const char *pageName);
    void Update(uint32_t timeMs);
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

#define DSF_MMDK_MENU_CTRL_STATIC_ASSERT(cond, name) typedef char dsf_mmdk_menu_ctrl_sa_##name[(cond) ? 1 : -1]
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkStreamWrapper, m_rawStream) == 0x8, MmDkStreamWrapper_m_rawStream);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkFontData) == 0x8, MmDkFontData_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkIResBase) == 0x2C, MmDkIResBase_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResFont) == 0x34, MmDkCResFont_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResSprite) == 0x6C, MmDkCResSprite_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResText) == 0x38, MmDkCResText_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCLocalize) == 0x30, MmDkCLocalize_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResMesh3D) == 0x34, MmDkCResMesh3D_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResMesh2D) == 0x50, MmDkCResMesh2D_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResSound) == 0x38, MmDkCResSound_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResLines) == 0xA0, MmDkCResLines_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResStillImage) == 0x38, MmDkCResStillImage_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResSpecialTexture) == 0x30, MmDkCResSpecialTexture_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResVideo) == 0x40, MmDkCResVideo_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResCamera) == 0x34, MmDkCResCamera_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResRenderTarget) == 0x30, MmDkCResRenderTarget_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResLight3D) == 0x34, MmDkCResLight3D_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResCamera3D) == 0x34, MmDkCResCamera3D_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MmDkCResMaterial) == 0x34, MmDkCResMaterial_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkPage, m_page) == 0, MmDkPage_m_page);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkPage, m_timelineMgr) == 0xC4, MmDkPage_m_timelineMgr);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkResourceEntry, m_resource) == 0x1C, MmDkResourceEntry_m_resource);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkMenu, m_eventRegistrar) == 0x48, MmDkMenu_m_eventRegistrar);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkMenu, m_activePage) == 0x1B8, MmDkMenu_m_activePage);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkMenu, m_nextPage) == 0x1BC, MmDkMenu_m_nextPage);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkMenu, m_transitionState) == 0x250, MmDkMenu_m_transitionState);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(offsetof(MmDkMenu, m_resourceManager) == 0x280, MmDkMenu_m_resourceManager);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_MMDK_MENU_CTRL_STATIC_ASSERT(sizeof(MenuScreenDescriptor) == 0x08, MenuScreenDescriptor_size);
#undef DSF_MMDK_MENU_CTRL_STATIC_ASSERT

#endif // DSF_SPIKE_MMDK_MENU_CONTROLLER_H
