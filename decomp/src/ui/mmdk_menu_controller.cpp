#include "ui/MmDkMenuController.h"

// =========================================================================
// MmDkPage / MmDkIResBase / MmDkCResFont
// =========================================================================

// FUNCTION: DRIVER 0x006C9260
MmDkTimelineManager *MmDkPage::GetField0xC4() {
    return m_timelineMgr;
}

// FUNCTION: DRIVER 0x006C9270
MmDkCResFont::MmDkCResFont(void *owner)
    : MmDkIResBase(owner)
    , m_fontData()
{
}

// FUNCTION: DRIVER 0x006C92A0
bool MmDkIResBase::ReadFromStream(MmDkStreamWrapper *stream, uint32_t a2, uint32_t a3) {
    void *raw = stream->GetRawStream();
    bool res = ReadFromStreamImpl(raw, a2, a3);
    _ReadWriteBarrier();
    return res;
}

// FUNCTION: DRIVER 0x006C92C0
bool MmDkIResBase::WriteToStream(MmDkStreamWrapper *stream, uint32_t a2, uint32_t a3) {
    void *raw = stream->GetRawStream();
    bool res = WriteToStreamImpl(raw, a2, a3);
    _ReadWriteBarrier();
    return res;
}

// FUNCTION: DRIVER 0x006C92E0
bool MmDkIResBase::CheckVersion(int32_t version) {
    return version == -2;
}

// FUNCTION: DRIVER 0x006C92F0
MmDkCResFont::~MmDkCResFont() {
}

// FUNCTION: DRIVER 0x006C9320
float MmDkCResFont::ReturnZeroFloat(uint32_t) {
    return 0.0f;
}

// FUNCTION: DRIVER 0x006C9340
MmDkCResFont *MmDkCResFont::ScalarDeletingDtor(uint8_t flags) {
    this->MmDkCResFont::~MmDkCResFont();
    if ((flags & 1) != 0) {
        ::operator delete(this);
    }
    return this;
}

// =========================================================================
// MmDkResourceFactory
// =========================================================================

// FUNCTION: DRIVER 0x006C9370
MmDkIResBase *MmDkResourceFactory::CreateCResFont(void *owner) {
    return new MmDkCResFont(owner);
}

// FUNCTION: DRIVER 0x006C93B0
MmDkIResBase *MmDkResourceFactory::CreateCResSprite(void *owner) {
    return new MmDkCResSprite(owner);
}

// FUNCTION: DRIVER 0x006C93D0
MmDkIResBase *MmDkResourceFactory::CreateCResText(void *owner) {
    return new MmDkCResText(owner);
}

// FUNCTION: DRIVER 0x006C93F0
MmDkIResBase *MmDkResourceFactory::CreateCLocalize(void *owner) {
    return new MmDkCLocalize(owner);
}

// FUNCTION: DRIVER 0x006C9410
MmDkIResBase *MmDkResourceFactory::CreateCResMesh3D(void *owner) {
    return new MmDkCResMesh3D(owner);
}

// FUNCTION: DRIVER 0x006C9430
MmDkIResBase *MmDkResourceFactory::CreateCResMesh2D(void *owner) {
    return new MmDkCResMesh2D(owner);
}

// FUNCTION: DRIVER 0x006C9450
MmDkIResBase *MmDkResourceFactory::CreateCResSound(void *owner) {
    return new MmDkCResSound(owner);
}

// FUNCTION: DRIVER 0x006C9470
MmDkIResBase *MmDkResourceFactory::CreateCResLines(void *owner) {
    return new MmDkCResLines(owner);
}

// FUNCTION: DRIVER 0x006C9490
MmDkIResBase *MmDkResourceFactory::CreateCResStillImage(void *owner) {
    return new MmDkCResStillImage(owner);
}

// FUNCTION: DRIVER 0x006C94B0
MmDkIResBase *MmDkResourceFactory::CreateCResSpecialTexture(void *owner) {
    return new MmDkCResSpecialTexture(owner);
}

// FUNCTION: DRIVER 0x006C94D0
MmDkIResBase *MmDkResourceFactory::CreateCResVideo(void *owner) {
    return new MmDkCResVideo(owner);
}

// FUNCTION: DRIVER 0x006C94F0
MmDkIResBase *MmDkResourceFactory::CreateCResCamera(void *owner) {
    return new MmDkCResCamera(owner);
}

// FUNCTION: DRIVER 0x006C9510
MmDkIResBase *MmDkResourceFactory::CreateCResRenderTarget(void *owner) {
    return new MmDkCResRenderTarget(owner);
}

// FUNCTION: DRIVER 0x006C9530
MmDkIResBase *MmDkResourceFactory::CreateCResLight3D(void *owner) {
    return new MmDkCResLight3D(owner);
}

// FUNCTION: DRIVER 0x006C9550
MmDkIResBase *MmDkResourceFactory::CreateCResCamera3D(void *owner) {
    return new MmDkCResCamera3D(owner);
}

// FUNCTION: DRIVER 0x006C9570
MmDkIResBase *MmDkResourceFactory::CreateCResMaterial(void *owner) {
    return new MmDkCResMaterial(owner);
}

// FUNCTION: DRIVER 0x006C9590
MmDkIResBase *MmDkResourceFactory::CreateCResData(void *owner) {
    return new MmDkCResData(owner);
}

// FUNCTION: DRIVER 0x006C9A70
void MmDkResourceFactory::DestroyResource(MmDkIResBase *res) {
    delete res;
}

// FUNCTION: DRIVER 0x006C9C50
MmDkResourceFactory::MmDkResourceFactory(void *owner)
    : MmDkIResourceFactory(owner)
{
    for (int32_t i = 0; i < 17; ++i) {
        MmDkIResBase *res = CreateRes(m_owner, i, -1);
        if (res != 0) {
            m_typeIds[i] = res->GetTypeId();
            delete res;
        }
    }
}

// =========================================================================
// MenuRegistry & MenuDescriptor
// =========================================================================

// FUNCTION: DRIVER 0x006C9D20
MenuDescriptor * __cdecl MenuRegistry_GetDescriptorById(uint32_t menuId) {
    if (menuId <= 12) {
        return g_MenuDescriptorRegistry[menuId];
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C9D40 SIZE 0x5E
__declspec(noinline) MenuDescriptor * __cdecl MenuRegistry_FindDescriptorByName(const char *menuName) {
    for (int32_t i = 0; i < 13; ++i) {
        if (g_MenuDescriptorRegistry[i] != 0) {
            if (strcmp(menuName, g_MenuDescriptorRegistry[i]->m_menuName) == 0) {
                return g_MenuDescriptorRegistry[i];
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C9DA0
MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId) {
    if (menuId <= 12 && g_MenuDescriptorRegistry[menuId] != 0) {
        return g_MenuDescriptorRegistry[menuId]->GetController();
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C9DC0
MenuController * __cdecl MenuRegistry_GetControllerByName(const char *menuName) {
    MenuDescriptor *desc = MenuRegistry_FindDescriptorByName(menuName);
    if (desc != 0) {
        return desc->GetController();
    }
    return 0;
}

uint32_t g_GuiMenuId = 2; // 0x00F117D8

// FUNCTION: DRIVER 0x006C9DE0
void __cdecl MenuRegistry_SetGuiMenuId(uint32_t menuId) {
    g_GuiMenuId = menuId;
}

// FUNCTION: DRIVER 0x006C9DF0
MenuDescriptor::MenuDescriptor(uint32_t menuId, const char *menuName)
    : m_menuId(menuId)
{
    StrCopySafe(m_menuName, 32, menuName, 32);
    m_menuName[31] = '\0';
    g_MenuDescriptorRegistry[m_menuId] = this;
}

// =========================================================================
// MenuController
// =========================================================================

// FUNCTION: DRIVER 0x006C9E30
MenuScreen *MenuController::FindScreen(const char *name) {
    MenuScreenDescriptor *desc = m_screenListProvider->GetFirst();
    while (desc != 0) {
        if (strcmp(name, desc->GetName()) == 0) {
            return desc->GetScreen();
        }
        desc = desc->GetNext();
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C9EA0
MmDkPage *MenuController::FindPage(const char *pageName) {
    if (m_mmdkMenu != 0) {
        return m_mmdkMenu->FindPage(pageName);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006C9EC0
void MenuController::Update(uint32_t timeMs) {
    UpdateImpl(timeMs, 0);
}

// FUNCTION: DRIVER 0x006CA060
void __cdecl MenuController_OnMmDkPageEvent(
    void *, MmDkPage *page, uint32_t eventArgA, uint32_t eventArgB, uint32_t eventKind)
{
    MenuScreen *screen = page->GetUserData();
    if (screen != 0) {
        if (g_MenuDeferPageCallbacksFlag != 0) {
            g_MenuDeferredEventTargets[g_MenuDeferredEventCount] = screen;
            g_MenuDeferredEventParamA[g_MenuDeferredEventCount] = eventArgA;
            g_MenuDeferredEventKind[g_MenuDeferredEventCount] = eventKind;
            g_MenuDeferredEventParamB[g_MenuDeferredEventCount] = eventArgB;
            ++g_MenuDeferredEventCount;
            return;
        }
        screen->DispatchPageEvent(eventArgA, eventArgB, eventKind);
    }
}

// FUNCTION: DRIVER 0x006CA230
void MenuController::RegisterCallbacks() {
    if (m_mmdkMenu != 0) {
        m_mmdkMenu->RegisterDefaultCallbacks();
        OnRegisterCallbacks();
        m_mmdkMenu->m_eventRegistrar->RegisterTables(
            &g_MenuController_PageEventCallbacks, 4,
            &g_MenuController_WidgetDefaultCallbacks, 1,
            &g_MenuController_MenuHandleCallbacks, 6,
            &g_MenuController_ObjectHandleCallbacks, 1,
            m_callbackTable, m_screenCount,
            0, 0);
    }
}

// FUNCTION: DRIVER 0x006CA280
void MenuController::UnregisterCallbacks() {
    OnUnregisterCallbacks();
    if (m_mmdkMenu != 0) {
        m_mmdkMenu->UnregisterDefaultCallbacks();
    }
}

// FUNCTION: DRIVER 0x006CA340
MmDkPage *MenuController::GetCurrentPage() const {
    if (m_isLoaded) {
        MmDkMenu *menu = m_mmdkMenu;
        if (menu->m_transitionState == 1 || menu->m_transitionState == 4) {
            return menu->m_nextPage;
        }
        return menu->m_activePage;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA370
void *MenuController::FindObject(const char *objectName, MmDkPage *page) {
    if (page == 0) {
        page = GetCurrentPage();
    }
    if (page != 0) {
        return page->FindObject(objectName, -1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA3C0
void *MenuController::FindTimeline(const char *timelineName, MmDkPage *page) {
    if (page == 0) {
        page = GetCurrentPage();
    }
    if (page != 0) {
        MmDkTimelineManager *mgr = page->GetField0xC4();
        return mgr->FindTimeline(timelineName);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA410
int32_t MenuController::GetTextLength(const char *textResName) const {
    MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(textResName, 2, -1);
    if (entry != 0) {
        MmDkCResText *textRes = static_cast<MmDkCResText *>(entry->GetResourceOrdered());
        return static_cast<int32_t>(wcslen(reinterpret_cast<const wchar_t *>(textRes->GetWideString())));
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA4A0
MmDkCResText *MenuController::FindTextResource(const char *textResName) const {
    MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(textResName, 2, -1);
    if (entry != 0) {
        MmDkCResText *textRes = static_cast<MmDkCResText *>(entry->m_resource);
        if (textRes != 0 && textRes->IsLocalized() == 0) {
            return textRes;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA4F0
MmDkCResFont *MenuController::FindFontResource(const char *fontResName) const {
    MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(fontResName, 0, -1);
    if (entry != 0 && entry->m_resource != 0) {
        return static_cast<MmDkCResFont *>(entry->m_resource);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA520
void MenuController::SetTextWideString(const char *textResName, const uint16_t *wideText) {
    MmDkCResText *textRes = FindTextResource(textResName);
    if (textRes != 0) {
        textRes->SetWideString(wideText);
    }
}

// FUNCTION: DRIVER 0x006CA570
void MenuController::SetTextString(const char *textResName, const char *text) {
    MmDkCResText *textRes = FindTextResource(textResName);
    if (textRes != 0) {
        textRes->SetString(text);
    }
}

// FUNCTION: DRIVER 0x006CA660
uint32_t MenuController::GetTextResourceValueA(const char *textResName) const {
    MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(textResName, 2, -1);
    if (entry != 0) {
        MmDkCResText *textRes = static_cast<MmDkCResText *>(entry->m_resource);
        if (textRes != 0) {
            return textRes->GetValueA();
        }
    }
    return 0;
}

// Zero-filled .data in PC 1.04.
volatile bool8_t g_MenuDeferPageCallbacksFlag = 0; // 0x01245438
volatile int32_t g_MenuDeferredEventCount = 0; // 0x012456E8

// PC 1.04 zero-filled storage.
MenuScreen * volatile g_MenuDeferredEventTargets[32] = {}; // 0x012454E8
volatile uint32_t g_MenuDeferredEventParamA[32] = {}; // 0x01245568
volatile uint32_t g_MenuDeferredEventKind[32] = {}; // 0x012455E8
volatile uint32_t g_MenuDeferredEventParamB[32] = {}; // 0x01245668
MenuDescriptor *g_MenuDescriptorRegistry[13] = {}; // 0x01245AF0

// FUNCTION: DRIVER 0x006C95D0 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResTextNamed(void *owner, const char *name) {
    return CreateCResText(owner);
}

// FUNCTION: DRIVER 0x006C95E0 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCLocalizeNamed(void *owner, const char *name) {
    return CreateCLocalize(owner);
}

// FUNCTION: DRIVER 0x006C9610 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResSoundNamed(void *owner, const char *name) {
    return CreateCResSound(owner);
}

// FUNCTION: DRIVER 0x006C9620 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResLinesNamed(void *owner, const char *name) {
    return CreateCResLines(owner);
}

// FUNCTION: DRIVER 0x006C9630 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResStillImageNamed(void *owner, const char *name) {
    return CreateCResStillImage(owner);
}

// FUNCTION: DRIVER 0x006C9640 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResSpecialTextureNamed(void *owner, const char *name) {
    return CreateCResSpecialTexture(owner);
}

// FUNCTION: DRIVER 0x006C9650 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResVideoNamed(void *owner, const char *name) {
    return CreateCResVideo(owner);
}

// FUNCTION: DRIVER 0x006C9660 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResCameraNamed(void *owner, const char *name) {
    return CreateCResCamera(owner);
}

// FUNCTION: DRIVER 0x006C9670 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResRenderTargetNamed(void *owner, const char *name) {
    return CreateCResRenderTarget(owner);
}

// FUNCTION: DRIVER 0x006C9680 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResLight3DNamed(void *owner, const char *name) {
    return CreateCResLight3D(owner);
}

// FUNCTION: DRIVER 0x006C9690 SIZE 15
MmDkIResBase *MmDkResourceFactory::CreateCResCamera3DNamed(void *owner, const char *name) {
    return CreateCResCamera3D(owner);
}

// FUNCTION: DRIVER 0x006C96A0 SIZE 18
MmDkIResBase *MmDkResourceFactory::CreateCResMaterialNamed(void *owner, const char *name) {
    return CreateCResMaterial(owner);
}

// FUNCTION: DRIVER 0x006C96C0 SIZE 18
MmDkIResBase *MmDkResourceFactory::CreateCResDataNamed(void *owner, const char *name) {
    return CreateCResData(owner);
}

// FUNCTION: DRIVER 0x006CA0E0 SIZE 31
void __cdecl MenuController_OnPageOpen(void *context, MmDkPage *page, uint32_t eventArgA, uint32_t eventArgB) {
    MenuController_OnMmDkPageEvent(context, page, eventArgA, eventArgB, 1);
}

// FUNCTION: DRIVER 0x006CA100 SIZE 31
void __cdecl MenuController_OnPagePrePreOpen(void *context, MmDkPage *page, uint32_t eventArgA, uint32_t eventArgB) {
    MenuController_OnMmDkPageEvent(context, page, eventArgA, eventArgB, 0);
}

// FUNCTION: DRIVER 0x0071A850 SIZE 27
int32_t MmDkCResMesh2D::SupportsType(int32_t type) const {
    if (type == 5 || type == -2) return 1;
    return 0;
}
