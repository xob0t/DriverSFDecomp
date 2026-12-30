#ifndef DSF_SPIKE_MENU_CONTROLLER_OPS_H
#define DSF_SPIKE_MENU_CONTROLLER_OPS_H

#include "render/ResourcePendingRefCount.h"
#include "common/dsf_base.h"
#include "ui/MenuScreen.h"
#include "ui/MmDkVarTable.h"
#include "ui/TextureSlot.h"
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <intrin.h>

// =========================================================================
// Forward Declarations
// =========================================================================

class Engine;
class TextureManager;
class PlatformHost;
class UplayManager;
class FrontendOverlayManager;
class ResourceManager;

class MmDkIResBase;
class MmDkCResText;
class MmDkObject;
class MmDkPage;
class MmDkMenu;
class MenuController;
class MenuScreenDescriptor;
class MenuScreenListProvider;

// =========================================================================
// Basic Math & Pending Resource Types
// =========================================================================

#include "common/Vec3f.h"

struct MmDkPropMode {
    int32_t m_mode;
    int32_t m_axis;
};

struct TextureInfo {
    uint32_t m_width;
    uint32_t m_height;
    uint32_t m_unk08;
    uint32_t m_unk0C;
    uint32_t m_unk10;
    uint32_t m_unk14;
}; // size = 0x18

#include "common/PendingUidPair.h"

// =========================================================================
// External Globals & Free Functions
// =========================================================================

extern Engine          *g_Engine;
extern ResourceManager  g_ResourceManager;
extern PendingUidPair   g_ResourceManager_PendingUids[];
extern void            *g_ResourceManager_PendingPtrs[];

extern Engine * __cdecl Engine_GetSingleton();
extern void __cdecl GameAllocator_Free(void *ptr);
#include "ui/UiTextFormat.h"
extern void __cdecl MmDkScript_RegisterCustomFunctions(MmDkMenu *menu);

struct MmDkLoadResult {
    MmDkMenu *m_menu;  // +0x00
    int32_t   m_error; // +0x04
};

extern void __cdecl MmDk_LoadMenuFromMemory(void *data, MmDkLoadResult **outResult, int32_t flags, int32_t unk);

// =========================================================================
// Engine Services
// =========================================================================

#define DSF_VSLOT_PAD_4(p) \
    virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3()
#define DSF_VSLOT_PAD_16(p) \
    DSF_VSLOT_PAD_4(p##_a); DSF_VSLOT_PAD_4(p##_b); DSF_VSLOT_PAD_4(p##_c); DSF_VSLOT_PAD_4(p##_d)

class TextureManager {
public:
    bool8_t Find(uint64_t uid, TextureInfo *outInfo);
};

#include "common/PlatformHost.h"

class UplayManager {
public:
    void ResetRewardsSyncState();
    bool8_t IsUplayEnabledForRegion();
};

class FrontendOverlayManager {
public:
    uint8_t  _pad_04[0x1277C];
    uint32_t m_inputBlockLayerMask; // +0x12780
    uint8_t  _pad_12784[0x13C];     // +0x12784..+0x128BF (PC 1.04 0x006C9160: new(0x128C0))

    DSF_VSLOT_PAD_16(f0);
    DSF_VSLOT_PAD_4(f1);
    DSF_VSLOT_PAD_4(f2);
    virtual void f3_0(); // +0x60 (slot 24)
    virtual void UpdateMenu(MmDkMenu *menu, uint32_t timeMs); // +0x64 (slot 25)

    __forceinline bool IsHigherLayerBlocked(int32_t layer) const {
        uint32_t bit = 1u << layer;
        return (m_inputBlockLayerMask & ((0u - bit) ^ bit)) != 0;
    }
};

class ResourceManager {
public:
    void UnregisterRef(void *uidPtr);
};

#include "common/ServiceSlotRef.h"

class Engine {
public:
    uint8_t                 _pad_000[0x00C];
    TextureManager         *m_textureManager;         // +0x00C
    uint8_t                 _pad_010[0x00C];
    PlatformHost           *m_platformHost;           // +0x01C
    uint8_t                 _pad_020[0x5BC];
    UplayManager           *m_uplayManager;           // +0x5DC
    uint8_t                 _pad_5E0[0x13C];
    FrontendOverlayManager *m_frontendOverlayManager; // +0x71C

    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    __forceinline ServiceSlotRef<TextureManager> GetTextureManagerRef() {
        ServiceSlotRef<TextureManager> ref;
        ref.ptr = m_textureManager;
        return ref;
    }
};

// =========================================================================
// MmDk Types
// =========================================================================

class MmDkIResBase {
public:
    uint8_t _pad_04[0x3C];
    void   *m_textureOwner; // +0x40
    uint8_t _pad_44[0x08];
    int32_t m_ownerFlag;    // +0x4C

    virtual ~MmDkIResBase();
};

class MmDkCResText : public MmDkIResBase {
public:
    // slots 1..41 (+0x04..+0xA4)
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    DSF_VSLOT_PAD_4(t0);
    DSF_VSLOT_PAD_16(t1);
    DSF_VSLOT_PAD_16(t2);
    virtual void VSlot40(); // +0xA0
    virtual void VSlot41(); // +0xA4
    virtual int32_t CanEdit();            // +0xA8 (slot 42)
    virtual int32_t IsLocalized();        // +0xAC (slot 43)
    virtual uint32_t GetValueA();         // +0xB0 (slot 44)
    virtual uint16_t *GetWideString();    // +0xB4 (slot 45)
    virtual void SetWideString(const uint16_t *wideText); // +0xB8 (slot 46)
    virtual void SetString(const char *text);             // +0xBC (slot 47)

    int32_t GetMaxLength();
    void MarkDirty(int32_t a1, int32_t a2);
};

struct MmDkResourceEntry {
    uint8_t       _pad_00[0x1C];
    MmDkIResBase *m_resource; // +0x1C
};

#include "ui/MmDkResourceManager.h"

class MmDkScriptContext {
public:
    uint8_t  m_pad_000[0x7C8];
    uint32_t m_activeFlag; // +0x7C8

    void SetActiveFlag(uint32_t flag);
};

class MmDkTimelineController {
public:
    int32_t HasTimeline(const char *animName);
    void GetTimelineState(int16_t *outState, const char *animName, int32_t a3, int32_t a4, int32_t a5);
};

struct MmDkScriptHolder {
    uint8_t _pad_00[0x10];
    void   *m_scriptData; // +0x10
};

class MmDkObject {
public:
    uint8_t                 _pad_04[0xA4];
    MmDkScriptHolder       *m_scriptHolder; // +0xA8
    uint8_t                 _pad_AC[0x04];
    MmDkTimelineController *m_timelineCtrl; // +0xB0

    // VSlot 36 (+0x90)
    DSF_VSLOT_PAD_16(o0);
    DSF_VSLOT_PAD_16(o1);
    DSF_VSLOT_PAD_4(o2);
    virtual MmDkResourceEntry *GetResourceSlot(int32_t slotIdx); // +0x90 (slot 36)

    void SetVisibility(int32_t show, int32_t hide, int32_t a3);
    void SetProperty(void *propSlot, const void *valuePtr, const void *modePtr, int32_t a4, int32_t a5);
    void GetProperty(void *propSlot, void *outValuePtr, const void *modePtr);
    MmDkObject *GetFirstChild();
    MmDkObject *GetNextSibling();

    void *GetScriptData();
};

class MmDkSubWidget {
public:
    uint8_t     _pad_00[0xC0];
    MmDkObject *m_object; // +0xC0

    void *GetScriptData();
};

class MmDkPage : public MmDkObject {
public:
    MmDkObject *FindObject(const char *objectName, int32_t flags);
    void *FindList(const char *listName, int32_t flags);
};

class MmDkMenu {
public:
    uint8_t              _pad_000[0x1B8];
    MmDkPage            *m_activePage;      // +0x1B8
    MmDkPage            *m_nextPage;        // +0x1BC
    uint8_t              _pad_1C0[0x090];
    int32_t              m_transitionState; // +0x250
    uint8_t              _pad_254[0x02C];
    MmDkResourceManager *m_resourceManager; // +0x280
    uint8_t              _pad_284[0x018];
    MmDkVarTable        *m_varTable;        // +0x29C
    uint8_t              _pad_2A0[0x004];
    MmDkScriptContext   *m_scriptContext;   // +0x2A4

    MmDkPage *GetActivePage() const;
    MmDkPage *FindPage(const char *pageName);
    void SetInputState(int32_t enabled);
    void Update(uint32_t timeMs);
    void Prepare();
};

// =========================================================================
// MenuScreenDescriptor, MenuScreenListProvider
// =========================================================================

class MenuScreenDescriptor {
public:
    MenuScreenDescriptor *m_next; // +0x04

    virtual void VSlot00();                      // +0x00
    virtual void Attach(MenuController *ctrl);   // +0x04 (slot 1)
    virtual void Detach();                       // +0x08 (slot 2)
    virtual MenuScreen *GetScreen();             // +0x0C (slot 3)
    virtual const char *GetName();               // +0x10 (slot 4)

    __declspec(noinline) MenuScreenDescriptor *GetNext();
};

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

// =========================================================================
// MenuController
// =========================================================================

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
    uint16_t                m_buttonStates[2][2]; // +0x24
    uint8_t                 m_inputBufferIndex;   // +0x2C
    uint8_t                 m_inputEnabled : 1;   // +0x2D bit 0
    uint8_t                 m_inputFlag1   : 1;   // +0x2D bit 1

    MenuController(MenuScreenListProvider *provider, int32_t menuId);

    virtual void VSlot00() {}                                       // +0x00 (slot 0)
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr);// +0x04 (slot 1)
    virtual void VSlot02();                                         // +0x08 (slot 2)
    virtual void OnLoaded();                                        // +0x0C (slot 3)
    virtual void OnPreUnload();                                     // +0x10 (slot 4)
    virtual ~MenuController();                                      // +0x14 (slot 5)
    virtual void SetMasterVar(const char *name, int32_t value);     // +0x18 (slot 6)
    virtual int32_t SetVarFloat(const char *name, float value) { return 0; }               // +0x1C (slot 7)
    virtual int32_t GetVarInt(const char *name, int32_t *outValue) { return 0; }           // +0x20 (slot 8)
    virtual int32_t GetVarFloat(const char *name, float *outValue) { return 0; }           // +0x24 (slot 9)
    virtual int32_t SetTextWidgetWideText(const char *name, const uint16_t *s) { return 0; } // +0x28 (slot 10)
    virtual void SetTextWidgetText(const char *name, const char *s) {}                       // +0x2C (slot 11)
    virtual int32_t CheckImageWidget(const char *name, void *arg) { return 0; }            // +0x30 (slot 12)
    virtual int32_t PlayAnimation(const char *name, bool8_t play) { return 0; }            // +0x34 (slot 13)
    virtual int32_t IsPageAnimationStopped(const char *pageName, const char *animName);    // +0x38 (slot 14)
    virtual int32_t IsCurrentPageAnimationStopped(const char *animName) { return 0; }      // +0x3C (slot 15)
    virtual void InitMenu() {}                                      // +0x40 (slot 16)
    virtual void DestroyMenu() {}                                   // +0x44 (slot 17)
    virtual void RegisterCallbacks();                               // +0x48 (slot 18)
    virtual void UnregisterCallbacks();                             // +0x4C (slot 19)
    virtual void OnRegisterCallbacks();                             // +0x50 (slot 20)
    virtual void OnUnregisterCallbacks();                           // +0x54 (slot 21)

    // External methods in sibling TU
    void *FindObject(const char *objectName, MmDkPage *page);
    void PollButtonStates();

    // Inline helpers
    __forceinline MmDkPage *GetCurrentPageInline() const {
        if (m_isLoaded) {
            MmDkMenu *menu = m_mmdkMenu;
            if (menu->m_transitionState == 1 || menu->m_transitionState == 4) {
                return menu->m_nextPage;
            }
            return menu->m_activePage;
        }
        return 0;
    }

    __forceinline MmDkObject *FindObjectInline(const char *objectName, MmDkPage *page) const {
        if (page == 0) {
            page = GetCurrentPageInline();
        }
        if (page != 0) {
            return page->FindObject(objectName, -1);
        }
        return 0;
    }

    __forceinline void ResetInputStateInline() {
        memset(m_buttonStates, 0, sizeof(m_buttonStates));
        m_inputEnabled = 0;
        m_inputFlag1 = 0;
        m_inputBufferIndex = 0;
    }

    // Target methods in this TU
    const uint16_t *GetTextWideString(const char *resName);
    void AttachSpriteTextureOwner(MmDkObject *spriteObj, void *owner);
    void SetObjectVisible(const char *objectName, bool8_t visible, MmDkPage *page);
    void *FindList(const char *listName, MmDkPage *page);
    __declspec(noinline) int32_t CheckPageTreeAnimationStopped(MmDkObject *node, const char *animName);
    int32_t FormatTextByName(const char *resName, const char *fmt, va_list args);
    int32_t __cdecl FormatTextResource(MmDkCResText *textRes, const char *fmt, ...);
    bool IsButtonHeld(int32_t buttonIdx, int32_t playerIdx);
    bool IsButtonJustPressed(int32_t buttonIdx, int32_t playerIdx);
    void ResetButtonState();
    void ResetBinding(MenuScreenListProvider *provider, int32_t menuId);
    __declspec(noinline) void Unload();
    void SetVariable(MmDkObject *obj, int32_t propId, const void *val, const void *mode);
    void GetVariable(MmDkObject *obj, int32_t propId, void *outVal, const void *mode);
    void SetVariableSlot0(MmDkObject *obj, float val);
    void SetObjectPosX(MmDkObject *obj, float val);
    void SetObjectPosYRelative(MmDkObject *obj, float val);
    void SetObjectPosY(MmDkObject *obj, float val);
    void SetObjectPosition3D(MmDkObject *obj, const Vec3f *pos);
    __declspec(noinline) void SetObjectColorRGB(MmDkObject *obj, float r, float g, float b);
    __declspec(noinline) void GetObjectColorRGBA(MmDkObject *obj, float *r, float *g, float *b, float *a);
    __declspec(noinline) void SetObjectColorRGBA(MmDkObject *obj, float r, float g, float b, float a);
    __declspec(noinline) void SetObjectVertexAlpha(MmDkObject *obj, float alpha);
    __declspec(noinline) void SetObjectTintRGB(MmDkObject *obj, float r, float g, float b);
    void SetNamedObjectPosX(const char *objectName, float x, MmDkPage *page);
    void SetNamedObjectPosY(const char *objectName, float y, MmDkPage *page);
    void SetNamedObjectColorRGB(const char *objectName, float r, float g, float b, MmDkPage *page);
    int32_t GetNamedObjectColorRGBA(const char *objectName, float *r, float *g, float *b, float *a);
    int32_t SetNamedObjectColorRGBA(const char *objectName, float r, float g, float b, float a);
    void SetNamedObjectVertexAlpha(const char *objectName, float alpha, MmDkPage *page);
    void SetNamedObjectTintRGB(const char *objectName, float r, float g, float b, MmDkPage *page);
    __declspec(noinline) void SetInputEnabled(bool8_t enabled);
    __declspec(noinline) void SetPlatformAndRegionVars();
    bool8_t LoadFromChunk(void *chunkPtr, uint32_t chunkSize);
    MenuController *ScalarDeletingDtor(uint8_t flags);
};

#define DSF_MENU_CTRL_OPS_STATIC_ASSERT(cond, name) typedef char dsf_menu_ctrl_ops_sa_##name[(cond) ? 1 : -1]
DSF_MENU_CTRL_OPS_STATIC_ASSERT(sizeof(TextureInfo) == 0x18, TextureInfo_size);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(TextureInfo, m_width) == 0, TextureInfo_m_width);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(TextureInfo, m_height) == 0x4, TextureInfo_m_height);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(Engine, m_textureManager) == 0xC, Engine_m_textureManager);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(Engine, m_uplayManager) == 0x5DC, Engine_m_uplayManager);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkResourceEntry, m_resource) == 0x1C, MmDkResourceEntry_m_resource);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkScriptContext, m_activeFlag) == 0x7C8, MmDkScriptContext_m_activeFlag);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkScriptHolder, m_scriptData) == 0x10, MmDkScriptHolder_m_scriptData);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkSubWidget, m_object) == 0xC0, MmDkSubWidget_m_object);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_activePage) == 0x1B8, MmDkMenu_m_activePage);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_nextPage) == 0x1BC, MmDkMenu_m_nextPage);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_transitionState) == 0x250, MmDkMenu_m_transitionState);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_resourceManager) == 0x280, MmDkMenu_m_resourceManager);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_varTable) == 0x29C, MmDkMenu_m_varTable);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(offsetof(MmDkMenu, m_scriptContext) == 0x2A4, MmDkMenu_m_scriptContext);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_MENU_CTRL_OPS_STATIC_ASSERT(sizeof(FrontendOverlayManager) == 0x128C0, FrontendOverlayManager_size);
#undef DSF_MENU_CTRL_OPS_STATIC_ASSERT

#endif // DSF_SPIKE_MENU_CONTROLLER_OPS_H
