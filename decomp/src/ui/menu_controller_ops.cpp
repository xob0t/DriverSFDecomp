#include "ui/MenuControllerOps.h"

// =========================================================================
// MenuController Text, Sprite, Visibility, List, Animation & Format Ops
// =========================================================================

// FUNCTION: DRIVER 0x006CA6A0
const uint16_t *MenuController::GetTextWideString(const char *resName) {
    MmDkResourceEntry *entry = m_mmdkMenu->m_resourceManager->FindResource(resName, 2, -1);
    if (entry != 0) {
        MmDkCResText *textRes = static_cast<MmDkCResText *>(entry->m_resource);
        if (textRes != 0) {
            return textRes->GetWideString();
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CA960
void MenuController::AttachSpriteTextureOwner(MmDkObject *spriteObj, void *owner) {
    if (spriteObj != 0) {
        MmDkResourceEntry *entry = spriteObj->GetResourceSlot(4);
        if (entry != 0) {
            MmDkIResBase *res = entry->m_resource;
            if (res != 0) {
                res->m_textureOwner = owner;
                res->m_ownerFlag = 1;
            }
        }
    }
}

// FUNCTION: DRIVER 0x006CA990
void MenuController::SetObjectVisible(const char *objectName, bool8_t visible, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    if (obj != 0) {
        if (visible != 0) {
            obj->SetVisibility(1, 0, 0);
        } else {
            obj->SetVisibility(0, 1, 0);
        }
    }
}

// FUNCTION: DRIVER 0x006CAA20
void *MenuController::FindList(const char *listName, MmDkPage *page) {
    if (page == 0) {
        page = GetCurrentPageInline();
    }
    return page->FindList(listName, 0x10);
}

// FUNCTION: DRIVER 0x006CAE90
int32_t MenuController::CheckPageTreeAnimationStopped(MmDkObject *node, const char *animName) {
    if (node == 0) {
        return 3;
    }

    int32_t selfStatus = 0;
    MmDkTimelineController *ctrl = node->m_timelineCtrl;
    if (ctrl->HasTimeline(animName) != 0) {
        int16_t state;
        ctrl->GetTimelineState(&state, animName, 0, 0, 0);
        if (state != 0) {
            selfStatus = 4;
        }
    } else {
        selfStatus = 4;
    }

    int32_t childStatus = CheckPageTreeAnimationStopped(node->GetFirstChild(), animName);
    int32_t siblingStatus = CheckPageTreeAnimationStopped(node->GetNextSibling(), animName);

    if (selfStatus == 4 &&
        (childStatus == 4 || childStatus == 3) &&
        (siblingStatus == 4 || siblingStatus == 3)) {
        return 4;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CB0B0
int32_t MenuController::FormatTextByName(const char *resName, const char *fmt, va_list args) {
    MmDkMenu *menu = m_mmdkMenu;
    if (menu != 0) {
        MmDkResourceEntry *entry = menu->m_resourceManager->FindResource(resName, 2, -1);
        if (entry != 0) {
            MmDkCResText *textRes = static_cast<MmDkCResText *>(entry->m_resource);
            if (textRes != 0 && textRes->IsLocalized() == 0 && textRes->CanEdit() != 0) {
                uint16_t *buf = textRes->GetWideString();
                int32_t maxLen = textRes->GetMaxLength();
                UiText_FormatLocalized(buf, maxLen + 1, fmt, args);
                textRes->MarkDirty(-1, 1);
                return 0;
            }
            return 7;
        }
        return 2;
    }
    return 1;
}

// FUNCTION: DRIVER 0x006CB160
int32_t __cdecl MenuController::FormatTextResource(MmDkCResText *textRes, const char *fmt, ...) {
    if (textRes != 0 && textRes->IsLocalized() == 0 && textRes->CanEdit() != 0) {
        uint16_t *buf = textRes->GetWideString();
        int32_t maxLen = textRes->GetMaxLength();
        va_list args;
        va_start(args, fmt);
        UiText_FormatLocalized(buf, maxLen + 1, fmt, args);
        va_end(args);
        textRes->MarkDirty(-1, 1);
        return 0;
    }
    return 7;
}

// =========================================================================
// MenuController Button State, Lifecycle & Variables
// =========================================================================

// FUNCTION: DRIVER 0x006CB220
bool MenuController::IsButtonHeld(int32_t buttonIdx, int32_t playerIdx) {
    if (buttonIdx < 13 && playerIdx < 2) {
        return (m_buttonStates[playerIdx][m_inputBufferIndex] & (1 << buttonIdx)) != 0;
    }
    return false;
}

// FUNCTION: DRIVER 0x006CB260
bool MenuController::IsButtonJustPressed(int32_t buttonIdx, int32_t playerIdx) {
    if (buttonIdx < 13 && playerIdx < 2) {
        uint16_t mask = static_cast<uint16_t>(1 << buttonIdx);
        uint16_t *states = m_buttonStates[playerIdx];
        uint32_t cur = m_inputBufferIndex;
        return (states[cur] & mask) != 0 && (states[cur ^ 1] & mask) == 0;
    }
    return false;
}

// FUNCTION: DRIVER 0x006CB2B0
void MenuController::ResetButtonState() {
    memset(m_buttonStates, 0, sizeof(m_buttonStates));
    m_inputFlag1 = 0;
    m_inputBufferIndex = 0;
}

// FUNCTION: DRIVER 0x006CB3F0
MenuController::MenuController(MenuScreenListProvider *provider, int32_t menuId)
    : m_binaryDataPtr(0)
    , m_mmdkMenu(0)
    , m_menuId(menuId)
    , m_screenListProvider(provider)
    , m_callbackTable(0)
    , m_field18(0)
    , m_isLoaded(0)
    , m_isActive(1)
    , m_wantsInputEnabled(1)
    , m_screenCount(0)
    , m_inputEnabled(0)
    , m_inputFlag1(0)
{
    ResetInputStateInline();
}

// FUNCTION: DRIVER 0x006CB440
void MenuController::ResetBinding(MenuScreenListProvider *provider, int32_t menuId) {
    m_screenListProvider = provider;
    m_menuId = menuId;
    ResetInputStateInline();
}

// FUNCTION: DRIVER 0x006CB4C0
void MenuController::Unload() {
    if (m_isLoaded != 0) {
        OnPreUnload();
        ResetInputStateInline();
        m_binaryDataPtr = 0;
        DestroyMenu();
        UnregisterCallbacks();
        MenuScreenDescriptor *desc = m_screenListProvider->GetFirst();
        while (desc != 0) {
            desc->Detach();
            desc = desc->GetNext();
        }
        m_mmdkMenu = 0;
        m_isLoaded = 0;
        m_isActive = 0;
    }
}

// FUNCTION: DRIVER 0x006CB5D0
void MenuController::SetVariable(MmDkObject *obj, int32_t propId, const void *val, const void *mode) {
    void *slot = m_mmdkMenu->m_varTable->GetSlotInline(propId);
    obj->SetProperty(slot, val, mode, 0, 0);
}

// FUNCTION: DRIVER 0x006CB620
void MenuController::GetVariable(MmDkObject *obj, int32_t propId, void *outVal, const void *mode) {
    void *slot = m_mmdkMenu->m_varTable->GetSlotInline(propId);
    obj->GetProperty(slot, outVal, mode);
}

// FUNCTION: DRIVER 0x006CB6E0
int32_t MenuController::IsPageAnimationStopped(const char *pageName, const char *animName) {
    if (m_mmdkMenu == 0) {
        return 1;
    }
    MmDkPage *page = m_mmdkMenu->FindPage(pageName);
    if (page == 0) {
        return 3;
    }
    return CheckPageTreeAnimationStopped(page, animName);
}

// FUNCTION: DRIVER 0x006CB720
MenuController::~MenuController() {
    Unload();
}

// =========================================================================
// MenuController Object Position, Color, Alpha & Tint Ops
// =========================================================================

// FUNCTION: DRIVER 0x006CB730
void MenuController::SetVariableSlot0(MmDkObject *obj, float val) {
    MmDkPropMode mode;
    mode.m_mode = 1;
    mode.m_axis = 2;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0], &val, &mode, 0, 0);
}

// FUNCTION: DRIVER 0x006CB770
void MenuController::SetObjectPosX(MmDkObject *obj, float val) {
    MmDkPropMode mode;
    mode.m_mode = 0;
    mode.m_axis = 2;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0], &val, &mode, 0, 0);
}

// FUNCTION: DRIVER 0x006CB7B0
void MenuController::SetObjectPosYRelative(MmDkObject *obj, float val) {
    MmDkPropMode mode;
    mode.m_mode = 1;
    mode.m_axis = 3;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[1], &val, &mode, 0, 0);
}

// FUNCTION: DRIVER 0x006CB7F0
void MenuController::SetObjectPosY(MmDkObject *obj, float val) {
    MmDkPropMode mode;
    mode.m_mode = 0;
    mode.m_axis = 3;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[1], &val, &mode, 0, 0);
}

// FUNCTION: DRIVER 0x006CB830
void MenuController::SetObjectPosition3D(MmDkObject *obj, const Vec3f *pos) {
    float x = pos->x;
    float y = pos->y;
    float z = pos->z;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[14], &x, 0, 0, 0);
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[15], &y, 0, 0, 0);
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[16], &z, 0, 0, 0);
}

// FUNCTION: DRIVER 0x006CB8D0
void MenuController::SetObjectColorRGB(MmDkObject *obj, float r, float g, float b) {
    r /= 255.0f;
    g /= 255.0f;
    b /= 255.0f;
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[54], &r, 0, 0, 0);
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[55], &g, 0, 0, 0);
    obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[56], &b, 0, 0, 0);
}

// FUNCTION: DRIVER 0x006CB980
void MenuController::GetObjectColorRGBA(MmDkObject *obj, float *r, float *g, float *b, float *a) {
    obj->GetProperty(m_mmdkMenu->m_varTable->m_slots[59], r, 0);
    obj->GetProperty(m_mmdkMenu->m_varTable->m_slots[60], g, 0);
    obj->GetProperty(m_mmdkMenu->m_varTable->m_slots[61], b, 0);
    obj->GetProperty(m_mmdkMenu->m_varTable->m_slots[58], a, 0);
}

// FUNCTION: DRIVER 0x006CBA10
void MenuController::SetObjectColorRGBA(MmDkObject *obj, float r, float g, float b, float a) {
    if (r >= 0.0f) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[59], &r, 0, 0, 0);
    }
    if (g >= 0.0f) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[60], &g, 0, 0, 0);
    }
    if (b >= 0.0f) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[61], &b, 0, 0, 0);
    }
    if (a >= 0.0f) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[58], &a, 0, 0, 0);
    }
}

// FUNCTION: DRIVER 0x006CBAF0
void MenuController::SetObjectVertexAlpha(MmDkObject *obj, float alpha) {
    if (obj != 0) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0x8C], &alpha, 0, 0, 0);
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0x90], &alpha, 0, 0, 0);
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0x94], &alpha, 0, 0, 0);
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[0x98], &alpha, 0, 0, 0);
    }
}

// FUNCTION: DRIVER 0x006CBB90
void MenuController::SetObjectTintRGB(MmDkObject *obj, float r, float g, float b) {
    if (obj != 0) {
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[59], &r, 0, 0, 0);
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[60], &g, 0, 0, 0);
        obj->SetProperty(m_mmdkMenu->m_varTable->m_slots[61], &b, 0, 0, 0);
    }
}

// FUNCTION: DRIVER 0x006CBCB0
void MenuController::SetNamedObjectPosX(const char *objectName, float x, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    SetVariableSlot0(obj, x);
}

// FUNCTION: DRIVER 0x006CBD40
void MenuController::SetNamedObjectPosY(const char *objectName, float y, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    SetObjectPosYRelative(obj, y);
}

// FUNCTION: DRIVER 0x006CBDD0
void MenuController::SetNamedObjectColorRGB(const char *objectName, float r, float g, float b, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    if (obj != 0) {
        SetObjectColorRGB(obj, r, g, b);
    }
}

// FUNCTION: DRIVER 0x006CBE40
int32_t MenuController::GetNamedObjectColorRGBA(const char *objectName, float *r, float *g, float *b, float *a) {
    if (m_mmdkMenu == 0) {
        return 1;
    }
    MmDkPage *page = GetCurrentPageInline();
    if (page == 0) {
        return 3;
    }
    MmDkObject *obj = static_cast<MmDkObject *>(FindObject(objectName, page));
    if (obj == 0) {
        return 5;
    }
    GetObjectColorRGBA(obj, r, g, b, a);
    return 0;
}

// FUNCTION: DRIVER 0x006CBEC0
int32_t MenuController::SetNamedObjectColorRGBA(const char *objectName, float r, float g, float b, float a) {
    if (m_mmdkMenu == 0) {
        return 1;
    }
    MmDkPage *page = GetCurrentPageInline();
    if (page == 0) {
        return 3;
    }
    MmDkObject *obj = static_cast<MmDkObject *>(FindObject(objectName, page));
    if (obj == 0) {
        return 5;
    }
    SetObjectColorRGBA(obj, r, g, b, a);
    return 0;
}

// FUNCTION: DRIVER 0x006CBF50
void MenuController::SetNamedObjectVertexAlpha(const char *objectName, float alpha, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    if (obj != 0) {
        SetObjectVertexAlpha(obj, alpha);
    }
}

// FUNCTION: DRIVER 0x006CBFB0
void MenuController::SetNamedObjectTintRGB(const char *objectName, float r, float g, float b, MmDkPage *page) {
    MmDkObject *obj = FindObjectInline(objectName, page);
    if (obj != 0) {
        SetObjectTintRGB(obj, r, g, b);
    }
}

// =========================================================================
// MenuController Update, Input, Platform/Region, LoadFromChunk & Dtor
// =========================================================================

// FUNCTION: DRIVER 0x006CC020
void MenuController::UpdateImpl(uint32_t timeMs, bool8_t useOverlayMgr) {
    PollButtonStates();
    if (m_mmdkMenu != 0) {
        if (useOverlayMgr != 0) {
            Engine::Get()->m_frontendOverlayManager->UpdateMenu(m_mmdkMenu, timeMs);
        } else {
            m_mmdkMenu->Update(timeMs);
        }
    }
}

// FUNCTION: DRIVER 0x006CC080
void MenuController::SetInputEnabled(bool8_t enabled) {
    Engine *eng = Engine::Get();
    if (m_mmdkMenu != 0) {
        uint8_t actualEnabled;
        if (enabled != 0 && !eng->m_frontendOverlayManager->IsHigherLayerBlocked(m_menuId)) {
            actualEnabled = 1;
        } else {
            actualEnabled = 0;
            ResetInputStateInline();
        }
        m_inputEnabled = actualEnabled;
        m_mmdkMenu->SetInputState(actualEnabled);
    }
    m_wantsInputEnabled = enabled;
}

// FUNCTION: DRIVER 0x006CC1B0
void MenuController::SetPlatformAndRegionVars() {
    SetMasterVar("platform", 2);
    int32_t region = Engine::Get()->m_platformHost->GetRegionCode();
    int32_t regionSku;
    if (region != 0) {
        regionSku = (region == 3) ? 3 : 2;
    } else {
        regionSku = 1;
    }
    if (Engine::Get()->m_uplayManager->IsUplayEnabledForRegion() == 0) {
        regionSku = 3;
    }
    SetMasterVar("regionSKU", regionSku);
}

// FUNCTION: DRIVER 0x006CC4F0 SIZE 0xD2
bool8_t MenuController::LoadFromChunk(void *chunkPtr, uint32_t chunkSize) {
    (void)chunkSize;
    m_binaryDataPtr = chunkPtr;
    MmDkLoadResult *loadRes;
    MmDk_LoadMenuFromMemory(chunkPtr, &loadRes, 0, -1);
    if (loadRes->m_error != 0) {
        return 0;
    }
    m_mmdkMenu = loadRes->m_menu;
    m_isLoaded = 1;
    MenuScreenDescriptor *desc = m_screenListProvider->GetFirst();
    while (desc != 0) {
        m_screenCount += 1;
        desc->Attach(this);
        desc = desc->GetNext();
    }
    ResetInputStateInline();
    OnLoaded();
    SetInputEnabled(m_wantsInputEnabled);
    InitMenu();
    RegisterCallbacks();
    m_mmdkMenu->Prepare();
    m_mmdkMenu->m_scriptContext->m_activeFlag = 1;
    MmDkScript_RegisterCustomFunctions(m_mmdkMenu);
    SetPlatformAndRegionVars();
    return 1;
}

// FUNCTION: DRIVER 0x006CC5D0
void *MmDkObject::GetScriptData() {
    if (m_scriptHolder != 0) {
        return m_scriptHolder->m_scriptData;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CC5F0
void *MmDkSubWidget::GetScriptData() {
    if (m_object != 0 && m_object->m_scriptHolder != 0) {
        return m_object->m_scriptHolder->m_scriptData;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006CC610
MenuController *MenuController::ScalarDeletingDtor(uint8_t flags) {
    this->MenuController::~MenuController();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// TextureSlot
// =========================================================================

// FUNCTION: DRIVER 0x006CC640
void TextureSlot::ResolveAndQueueUid() {
    if (m_textureUid != 0xFFFFFFFFFFFFFFFFULL) {
        uint64_t *slot = &m_textureUid;
        g_ResourceManager_PendingUids[g_ResourceManager_PendingRefCount].lo = static_cast<uint32_t>(*slot);
        _ReadWriteBarrier();
        // VC9 emits a helper for >> 32 here. Copy just the high word on little-endian x86.
        uint32_t high;
        memcpy(&high, reinterpret_cast<const unsigned char *>(slot) + sizeof(high), sizeof(high));
        g_ResourceManager_PendingUids[g_ResourceManager_PendingRefCount].hi = high;
        _ReadWriteBarrier();
        Engine *eng = g_Engine;
        g_ResourceManager_PendingPtrs[g_ResourceManager_PendingRefCount] = slot;
        _ReadWriteBarrier();
        g_ResourceManager_PendingRefCount += 1;
        if (eng == 0) {
            eng = Engine_GetSingleton();
            g_Engine = eng;
        }
        TextureInfo info;
        if (eng->GetTextureManagerRef().ptr->Find(m_textureUid, &info) != 0) {
            SetDimensions(info.m_width, info.m_height);
        } else {
            SetDimensions(0x80, 0x80);
        }
    }
}

// FUNCTION: DRIVER 0x006CC6F0
void TextureSlot::SetUid(uint64_t newUid) {
    if (m_textureUid != 0xFFFFFFFFFFFFFFFFULL) {
        g_ResourceManager.UnregisterRef(static_cast<void *>(&m_textureUid));
        m_textureUid = 0xFFFFFFFFFFFFFFFFULL;
    }
    if (newUid != 0xFFFFFFFFFFFFFFFFULL && newUid != 0) {
        m_textureUid = newUid;
        ResolveAndQueueUid();
    }
}

// =========================================================================
// MenuScreenDescriptor & MenuScreen
// =========================================================================

// FUNCTION: DRIVER 0x006CC750
MenuScreenDescriptor *MenuScreenDescriptor::GetNext() {
    return m_next;
}

// FUNCTION: DRIVER 0x006CC780
MmDkPage *MenuScreen::GetPage() {
    return m_mmdkPage;
}

// FUNCTION: DRIVER 0x006CC7A0
MenuController *MenuScreen::GetController() {
    return m_menuController;
}

// FUNCTION: DRIVER 0x006CC7B0
const char *MenuScreen::GetPageName() {
    return m_pageName;
}

// FUNCTION: DRIVER 0x006CC7C0 SIZE 0x9C
void MenuScreen::DispatchPageEvent(uint32_t argA, uint32_t argB, uint32_t eventKind) {
    switch (eventKind) {
    case 0:
        OnEvent0(argA, argB);
        break;
    case 1:
        OnEvent1(argA, argB);
        break;
    case 2:
        OnEvent2(argA, argB);
        break;
    case 3:
        OnEvent3(argA, argB);
        break;
    case 4:
        OnEvent4();
        break;
    case 5:
        OnEvent5();
        break;
    case 6:
        OnEvent6();
        break;
    }
}

// FUNCTION: DRIVER 0x0071E030
MmDkPage *MmDkMenu::GetActivePage() const {
    return m_activePage;
}

int32_t g_SplitScreenCompRoundWinners[7];
int32_t g_SplitScreenCompRoundMedalsP2[7];
int32_t g_SplitScreenCompRoundMedalsP1[7];

// FUNCTION: DRIVER 0x0070B8E0 SIZE 0x9
void SplitScreenMenuScreen::ResetCursors() {
    m_savedCursorIndices[0] = 0;
    m_savedCursorIndices[1] = 0;
}

// FUNCTION: DRIVER 0x0070CF90 SIZE 0xB
int32_t GarageChallengesScreen::GetChallengeIdAtIndex(int32_t index) const {
    return m_challengeIds[index];
}

// FUNCTION: DRIVER 0x007058B0 SIZE 0x26
void __cdecl SplitScreenCompSeries_SetRoundResult(int32_t round, int32_t p1, int32_t p2, int32_t winner) {
    g_SplitScreenCompRoundMedalsP1[round] = p1;
    g_SplitScreenCompRoundMedalsP2[round] = p2;
    g_SplitScreenCompRoundWinners[round] = winner;
}
