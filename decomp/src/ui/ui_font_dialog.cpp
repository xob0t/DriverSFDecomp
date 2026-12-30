#include "ui/DebugFontManager.h"
#include "ui/UiFontDialog.h"
#include "ui/MmDkMenuController.h"

// =========================================================================
// UiSpriteDrawCmdPool & UiTextDrawCmdPool
// =========================================================================

// FUNCTION: DRIVER 0x00728720
template <>
void UiSpriteDrawCmdPool::EmplaceBack(const UiSpriteDrawCmd &src) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) UiSpriteDrawCmd(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) UiSpriteDrawCmd(src);
        ++pool_free_head;
    }
    ++active_count;
    Link *end = &sentinel;
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00728870
template <>
void UiTextDrawCmdPool::EmplaceBack(const UiTextDrawCmd &src) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) UiTextDrawCmd(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) UiTextDrawCmd(src);
        ++pool_free_head;
    }
    ++active_count;
    Link *end = &sentinel;
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// =========================================================================
// UiTextureAtlasCache & UiTextureAtlasHashMap & UiTextureAtlasPageList
// =========================================================================

// FUNCTION: DRIVER 0x007288D0
void UiTextureAtlasCache::SetRenderContext(void *renderCtx) {
    m_renderContext = renderCtx;
}

// FUNCTION: DRIVER 0x007288E0
void UiTextureAtlasCache::NoOpStub() {
}

// FUNCTION: DRIVER 0x007288F0
bool8_t UiTextureAtlasCache::TouchAndEnqueueEntry(AtlasEntry *entry) {
    if (entry->m_age != 0) {
        int32_t count = entry->m_pageCount;
        AtlasPageDesc **end = entry->m_pages + count;
        for (AtlasPageDesc **it = entry->m_pages; it != end; ++it) {
            ++(*it)->m_refCount;
        }
        entry->m_age = 0;
        m_pendingEntries[m_pendingCount] = entry;
        ++m_pendingCount;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00728950
AtlasEntry *UiTextureAtlasCache::FindEntryByUid(const AtlasUid *uid) {
    UiTextureAtlasHashMap::Iterator found = m_hashMap.Find(*uid);
    if (found.m_node != 0) {
        return &found.m_node->kv.value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00728DA0
UiTextureAtlasCache::UiTextureAtlasCache() {
    m_hashMap.Init();
    m_pageList.Init();
    m_hashMap.Clear();
    m_pendingStart = 0;
    m_pendingCount = 0;
    m_pageList.Reset();
    m_renderContext = 0;
    m_enabled = 1;
}

// FUNCTION: DRIVER 0x00728E70
void UiTextureAtlasCache::ClearAll() {
    for (AtlasHashNode *it = m_hashMap.m_index.m_headAll; it != 0; it = it->nextAll) {
        AtlasEntry *entry = &it->kv.value;
        EvictEntryTransitive(entry);
        entry->m_texture->Release();
        entry->m_texture = 0;
    }
    m_hashMap.Clear();
    ClearPendingOrdered(m_pendingCount, m_pendingStart);
}

// FUNCTION: DRIVER 0x00728EF0
void UiTextureAtlasCache::AgeAndPurgeFrame() {
    m_pendingStart = 0;
    m_pendingCount = 0;
    for (UiTextureAtlasHashMap::Iterator it = m_hashMap.Begin(); it != m_hashMap.End(); ) {
        AtlasEntry *entry = &it.m_node->kv.value;
        ++entry->m_age;
        if (entry->m_age >= 2) {
            EvictEntryTransitive(entry);
            entry->m_texture->Release();
            entry->m_texture = 0;
            it = m_hashMap.EraseNode(it);
        } else {
            ++it;
        }
    }
    for (UiTextureAtlasPageList::Link *p = m_pageList.sentinel.next;
         p != &m_pageList.sentinel;
         p = p->next) {
        AtlasPageDesc &page = static_cast<UiTextureAtlasPageList::Node *>(p)->value;
        if (page.m_dirtyFlag == 1) {
            page.m_dirtyFlag = 0;
        }
        page.m_refCount = 0;
    }
}

// FUNCTION: DRIVER 0x00729120
UiTextureAtlasCache::~UiTextureAtlasCache() {
    ClearAll();
}

static inline uint32_t HashAtlasUid(AtlasUid uid) {
    uint32_t h = (uid.low << 4) | uid.high;
    return h;
}

// FUNCTION: DRIVER 0x00729130 SIZE 0xB8
UiTextureAtlasHashMap::Iterator UiTextureAtlasHashMap::EraseNode(UiTextureAtlasHashMap::Iterator it) {
    uint32_t hash = HashAtlasUid(it.m_node->kv.key);
    uint32_t bucket = hash % 307u;
    AtlasHashNode *cur = m_index.m_buckets[bucket];
    if (it.m_node == cur) {
        AtlasHashNode *prevAll = m_index.m_headAll;
        if (it.m_node != prevAll) {
            for (cur = prevAll->nextAll; cur != it.m_node; cur = cur->nextAll) {
                prevAll = cur;
            }
            prevAll->nextAll = cur->nextAll;
        } else {
            m_index.m_headAll = cur->nextAll;
        }
        m_index.m_buckets[bucket] = cur->nextBucket;
    } else {
        AtlasHashNode *prev = cur;
        for (cur = cur->nextBucket; cur != it.m_node; cur = cur->nextBucket) {
            prev = cur;
        }
        prev->nextBucket = cur->nextBucket;
        prev->nextAll = cur->nextAll;
    }
    it.m_node = it.m_node->nextAll;
    cur->nextBucket = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x007291F0
UiTextureAtlasHashMap::Iterator UiTextureAtlasHashMap::Find(const AtlasUid &uid) {
    uint32_t hash = HashAtlasUid(uid);
    AtlasHashNode *cur = m_index.m_buckets[hash % 307u];
    if (cur != 0) {
        do {
            if (cur->kv.key.high == uid.high && cur->kv.key.low == uid.low) {
                break;
            }
            cur = cur->nextBucket;
        } while (cur != 0);
    }
    Iterator res;
    res.m_node = cur;
    return res;
}

// FUNCTION: DRIVER 0x00729240
AtlasHashNode *UiTextureAtlasHashMap::AllocNode(const AtlasKeyValue *src) {
    AtlasHashNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        AtlasHashNode *nextFree = node->nextBucket;
        new (&node->kv) AtlasKeyValue(*src);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    new (&node->kv) AtlasKeyValue(*src);
    ++m_poolFreeHead;
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x007293B0
template <>
void UiTextureAtlasPageList::PushFront(const AtlasPageDesc &src) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) AtlasPageDesc(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) AtlasPageDesc(src);
        ++pool_free_head;
    }
    ++active_count;
    Link *end = &sentinel;
    node->prev = end->prev;
    node->next = end;
    end->prev->next = node;
    end->prev = node;
}

// FUNCTION: DRIVER 0x00729410
void *UiTextureAtlasCache::ScalarDeletingDtor(uint8_t flags) {
    this->UiTextureAtlasCache::~UiTextureAtlasCache();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// Font, FontPageTexture, FontManager, FontChunkResource
// =========================================================================

// FUNCTION: DRIVER 0x00729440
FontGlyph *Font::LookupGlyph(uint16_t code) {
    if (m_glyphCount != 0) {
        int32_t lo = 0;
        int32_t hi = m_glyphCount;
        int32_t mid = hi >> 1;
        while (lo < hi) {
            if (mid < 0 || mid >= m_glyphCount) {
                break;
            }
            int32_t diff = static_cast<int32_t>(m_glyphTable[mid].m_code) - static_cast<int32_t>(code);
            if (diff == 0) {
                return &m_glyphTable[mid];
            }
            if (diff < 0) {
                lo = mid + 1;
            } else {
                hi = mid - 1;
            }
            mid = (hi + lo) >> 1;
        }
        if (mid >= 0 && mid < m_glyphCount && m_glyphTable[mid].m_code == code) {
            return &m_glyphTable[mid];
        }
    }
    return m_fallbackGlyph;
}

// FUNCTION: DRIVER 0x007294C0
float Font::GetKerning(int16_t charA, int16_t charB) {
    FontKerningPair *pair = m_kerningTable;
    for (int32_t i = 0; i < m_kerningCount; ++i, ++pair) {
        if (pair->m_firstChar == charA && pair->m_secondChar == charB) {
            return static_cast<float>(pair->m_amount);
        }
    }
    return 0.0f;
}

// FUNCTION: DRIVER 0x00729510
void Font::Unload() {
    m_pageTextures.Clear();
    m_fontHashId = 0;
    m_glyphTable = 0;
    m_glyphCount = 0;
    m_kerningTable = 0;
    m_kerningCount = 0;
}

// FUNCTION: DRIVER 0x00729530
const FontPageTexture *Font::GetPageDimensions(uint16_t pageIndex, uint32_t *outWidth, uint32_t *outHeight) const {
    const FontPageTexture &page = m_pageTextures.m_data[pageIndex];
    *outWidth = page.m_width;
    *outHeight = page.m_height;
    return &page;
}

// FUNCTION: DRIVER 0x00729780
void *MmDk_ITexture::ScalarDeletingDtor(uint8_t flags) {
    this->MmDk_ITexture::~MmDk_ITexture();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

inline FontPageTexture::~FontPageTexture() {
    if (m_resRef != 0xFFFFFFFFFFFFFFFFULL && ((m_resRef >> 63) == 1ULL)) {
        g_ResourceManager.UnregisterRef(&m_resRef);
    }
}

// FUNCTION: DRIVER 0x007297A0
__declspec(noinline) void FontTextureArray::Clear() {
    FontPageTexture *it = m_data;
    FontPageTexture *end = it + m_size;
    for (; it != end; ++it) {
        it->FontPageTexture::~FontPageTexture();
    }
    m_size = 0;
}

// FUNCTION: DRIVER 0x00729810
uint32_t FontManager::HashFontName(const char *fontName) {
    return Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(fontName), static_cast<uint32_t>(strlen(fontName)), 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00729840
Font *FontManager::FindFontByHash(uint32_t fontHash) {
    Font **it = m_fonts.Begin();
    Font **end = m_fonts.End();
    while (it != end) {
        if ((*it)->m_fontHashId == fontHash) {
            return *it;
        }
        ++it;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00729880
void FontManager::RegisterFont(Font *font) {
    m_fonts.PushBack(font);
}

// FUNCTION: DRIVER 0x007298A0
Font *FontManager::FindFontByName(const char *fontName) {
    uint32_t hash = Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(fontName), static_cast<uint32_t>(strlen(fontName)), 0xFFFFFFFFu);
    Font **it = m_fonts.m_data;
    Font **end = it + m_fonts.m_count;
    while (it != end) {
        if ((*it)->m_fontHashId == hash) {
            return *it;
        }
        ++it;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00729920
void FontManager::UnregisterFont(Font *font) {
    Font **end = m_fonts.End();
    Font **it = m_fonts.Begin();
    while (it != end && *it != font) {
        ++it;
    }
    if (it != m_fonts.End()) {
        FixedVector<Font *, 10>::Iterator pos;
        pos.m_ptr = it;
        m_fonts.Erase(pos);
    }
}

// FUNCTION: DRIVER 0x00729980
void FontManager::LoadFontsChunk() {
    FixedVector<void *, 8> deps;
    deps.m_count = 0;

    m_fontsChunkHandle = LoadVolatilePtr(GetUiEngine()->m_asyncFChunkLoader)->CreateRequest(FChunkRequestFlags()).ptr;

    deps.PushBack(GetUiEngine()->m_graphicsManager);
    deps.PushBack(this);

    m_fontsChunkHandle->Init(deps.BeginIter(), deps.EndIter(), 1, "Media\\fonts.fchunk", "GUI", 0);
    GetAsyncFChunkLoader()->SubmitRequest(static_cast<ChunkBatchLoader *>(m_fontsChunkHandle));
}

// FUNCTION: DRIVER 0x00729A50
void FontManager::UnloadFontsChunk() {
    GetUiEngine()->m_asyncFChunkLoader->ReleaseRequest(&m_fontsChunkHandle);
}

// FUNCTION: DRIVER 0x00729B10
void *FontChunkResource::ScalarDeletingDtor(uint8_t flags) {
    free(m_buffer);
    this->ResourceWrapperBase::~ResourceWrapperBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// =========================================================================
// UiText formatting
// =========================================================================

// FUNCTION: DRIVER 0x00729C20
void __cdecl UiText_CopyAsciiToWide(uint16_t *dstWide, int32_t maxChars, const char *srcAscii) {
    uint16_t *out = dstWide;
    while (*srcAscii != '\0') {
        if (out - dstWide < maxChars - 2) {
            *out = static_cast<uint16_t>(static_cast<int16_t>(*srcAscii));
            ++out;
        }
        ++srcAscii;
    }
    *out = 0;
}

struct VaListHelper {
    void ConsumeThis();
};

extern void __cdecl VaListHelper_ConsumeArgs(uint16_t *dstWide, int32_t maxChars, const void *fmt);

// Temporary static stubs to model MSVC LTCG custom-register-arg calling convention (va_list in ECX, 3 stack args)
static __declspec(noinline) void __cdecl UiText_VFormatWide_Impl(va_list args, uint16_t *dstWide, int32_t maxChars, const uint16_t *fmtWide) {
    reinterpret_cast<VaListHelper *>(args)->ConsumeThis();
    VaListHelper_ConsumeArgs(dstWide, maxChars, fmtWide);
}

static __declspec(noinline) void __cdecl UiText_VFormatAsciiToWide_Impl(va_list args, uint16_t *dstWide, int32_t maxChars, const char *fmtAscii) {
    reinterpret_cast<VaListHelper *>(args)->ConsumeThis();
    VaListHelper_ConsumeArgs(dstWide, maxChars, fmtAscii);
}

// FUNCTION: DRIVER 0x0072A390
void __cdecl UiText_FormatLocalized(uint16_t *dstWide, int32_t maxChars, const char *keyOrFmt, va_list args) {
    const uint16_t *localized = GetUiEngine()->m_stringManager->LookupByStr(keyOrFmt);
    if (localized != 0) {
        UiText_VFormatWide_Impl(args, dstWide, maxChars, localized);
    } else {
        UiText_VFormatAsciiToWide_Impl(args, dstWide, maxChars, keyOrFmt);
    }
}

// FUNCTION: DRIVER 0x0072A3F0
void __cdecl UiText_FormatWide(uint16_t *dstWide, int32_t maxChars, const uint16_t *fmtWide, va_list args) {
    UiText_VFormatWide_Impl(args, dstWide, maxChars, fmtWide);
}

// =========================================================================
// SystemDialogClient, SystemMessageDialog, ErrorMessageDialog, ErrorMessageManager
// =========================================================================

// FUNCTION: DRIVER 0x0072A490
SystemDialogClient::SystemDialogClient() {
    m_callbackTracker.Init();
    m_priority = 11;
    m_dialogId = 0;
    m_response = -1;
    m_flag50 = 0;
}

// FUNCTION: DRIVER 0x0072A4F0
bool8_t SystemDialogClient::ShowSimpleDialog(int32_t priority, const char *title, const char *body, const char *confirmBtn) {
    if (m_priority == 11 || m_dialogId == 0) {
        FrontendOverlayManager *overlay = GetUiEngine()->m_frontendOverlayManager;
        if (overlay != 0) {
            ErrorMessageManager *errMgr = overlay->GetErrorMessageManager();
            if (errMgr != 0) {
                uint32_t id = errMgr->OpenSimpleAscii(priority, &m_callbackTracker, this, &SystemDialogClient_DefaultCallback, title, body, confirmBtn);
                m_priority = priority;
                m_dialogId = id;
                m_response = -1;
                return (priority != 11 && id != 0) ? 1 : 0;
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072A570
bool8_t SystemDialogClient::ShowSelectionDialog(int32_t priority, const char *title, const char *body, const char *opt1, const char *opt2, const char *confirmBtn, const char *cancelBtn, int32_t defaultHighlight) {
    if (m_priority == 11 || m_dialogId == 0) {
        FrontendOverlayManager *overlay = GetUiEngine()->m_frontendOverlayManager;
        if (overlay != 0) {
            ErrorMessageManager *errMgr = overlay->GetErrorMessageManager();
            if (errMgr != 0) {
                uint32_t id = errMgr->OpenSelectionAscii(priority, &m_callbackTracker, this, &SystemDialogClient_DefaultCallback, title, body, opt1, opt2, confirmBtn, cancelBtn, defaultHighlight);
                m_priority = priority;
                m_dialogId = id;
                m_response = -1;
                return (priority != 11 && id != 0) ? 1 : 0;
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072A610
bool8_t SystemDialogClient::ShowConnectingDialog(int32_t priority, const char *title, const char *body, uint32_t allowCancel) {
    if (m_priority == 11 || m_dialogId == 0) {
        FrontendOverlayManager *overlay = GetUiEngine()->m_frontendOverlayManager;
        if (overlay != 0) {
            ErrorMessageManager *errMgr = overlay->GetErrorMessageManager();
            if (errMgr != 0) {
                uint32_t id = errMgr->OpenConnectingAscii(priority, &m_callbackTracker, this, &SystemDialogClient_DefaultCallback, title, body, allowCancel);
                m_priority = priority;
                m_dialogId = id;
                m_response = -1;
                return (priority != 11 && id != 0) ? 1 : 0;
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072A690
void SystemDialogClient::Dismiss() {
    if (m_priority != 11 && m_dialogId != 0) {
        FrontendOverlayManager *overlay = GetUiEngine()->m_frontendOverlayManager;
        if (overlay != 0) {
            ErrorMessageManager *errMgr = overlay->GetErrorMessageManager();
            if (errMgr != 0) {
                errMgr->RequestCloseDialog(m_priority, m_dialogId);
            }
        }
    }
}

// FUNCTION: DRIVER 0x0072A6E0
uint32_t SystemMessageDialog::SetBody(const uint16_t *bodyWide) {
    if (bodyWide != 0) {
        WStr_CopySafe(m_bodyWide, 0x400, bodyWide);
        m_textDirty = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072A720
uint32_t SystemMessageDialog::SetTitle(const uint16_t *titleWide) {
    if (titleWide != 0) {
        WStr_CopySafe(m_titleWide, 0x400, titleWide);
        m_textDirty = 1;
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0072A760
void SystemMessageDialog::SetResponseAndDismiss(int32_t responseCode) {
    m_cbDismissFlag = 1;
    m_responseCode = responseCode;
}

// FUNCTION: DRIVER 0x0072A780
void ConnectingDialog::PushOrJumpScreen(MenuController *menuHost, const char *screenName, bool8_t replaceTop) {
    if (replaceTop != 0) {
        if (menuHost->m_mmdkMenu != 0) {
            menuHost->m_mmdkMenu->JumpToScreen(screenName);
        }
    } else {
        if (menuHost->m_mmdkMenu != 0) {
            menuHost->m_mmdkMenu->PushScreen(screenName, 0, 1, 0);
        }
    }
}

// FUNCTION: DRIVER 0x0072A890
void ErrorMessageSlot::RequestCloseById(uint32_t dialogId) {
    if (m_connectingDialog.m_state != 5 && m_connectingDialog.m_dialogId == dialogId) {
        m_connectingDialog.m_state = 2;
        return;
    }
    if (m_errorDialog.m_dialogType != -1 && m_errorDialog.m_state != 5 && m_errorDialog.m_dialogId == dialogId) {
        m_errorDialog.m_state = 2;
    }
}

// FUNCTION: DRIVER 0x0072A8E0
void ErrorMessageManager::RequestCloseDialog(int32_t priority, uint32_t dialogId) {
    ErrorMessageSlot &slot = m_prioritySlots[priority];
    if ((slot.m_errorDialog.m_dialogType != -1 && slot.m_errorDialog.m_state != 5) ||
        slot.m_connectingDialog.m_state != 5) {
        slot.RequestCloseById(dialogId);
    }
}

// FUNCTION: DRIVER 0x0072A920
void SystemMessageDialog::Init(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *titleWide, const uint16_t *bodyWide) {
    m_callback = *cbDesc;
    WStr_CopySafe(m_titleWide, 0x100, titleWide);
    WStr_CopySafe(m_bodyWide, 0x400, bodyWide);
    m_responseCode = -1;
    m_dialogId = dialogId;
    m_textDirty = 0;
    m_cbDismissFlag = 0;
}

// FUNCTION: DRIVER 0x0072A990
uint32_t SystemMessageDialog::InvokeCallback(int32_t eventCode) {
    m_cbDismissFlag = 0;
    _ReadWriteBarrier();
    if (m_callback.m_fn != 0) {
        m_callback.m_fn(m_callback.m_target, &m_callback.m_context, eventCode, this);
    }
    return m_cbDismissFlag;
}

// FUNCTION: DRIVER 0x0072A9D0
void ErrorMessageDialog::InitSimple(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn, const uint16_t *cancelBtn) {
    SystemMessageDialog::Init(cbDesc, dialogId, title, body);
    WStr_CopySafe(m_confirmBtnWide, 0x40, confirmBtn);
    WStr_CopySafe(m_cancelBtnWide, 0x40, cancelBtn);
    WStr_CopySafe(m_opt2Wide, 0x100, &k_EmptyWideString);
    WStr_CopySafe(m_opt1Wide, 0x100, &k_EmptyWideString);
    m_mmdkResponseVar = 0;
    m_dialogType = 0;
    m_state = 0;
}

// FUNCTION: DRIVER 0x0072AA60
void ErrorMessageDialog::InitSelection(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, int32_t defaultHighlight, const uint16_t *cancelBtn) {
    InitSimple(cbDesc, dialogId, title, body, confirmBtn, cancelBtn);
    m_dialogType = 1;
    WStr_CopySafe(m_opt2Wide, 0x100, opt2);
    WStr_CopySafe(m_opt1Wide, 0x100, opt1);
    m_defaultHighlight = defaultHighlight;
}

// FUNCTION: DRIVER 0x0072ACF0
int32_t ErrorMessageDialog::Close(MenuController *menuCtrl) {
    int32_t nextState = 4;
    if (m_state == 3) {
        InvokeCallback(nextState);
    }
    const char *pageName = "Error_Message";
    if (m_dialogType != 0) {
        pageName = "Error_Message_With_Selection";
    }
    MmDkPage *page = menuCtrl->GetCurrentPage();
    if (_stricmp(page->m_page.m_name, pageName) == 0) {
        menuCtrl->m_mmdkMenu->PopScreen(1, 0, 0);
        m_dialogType = -1;
        nextState = 5;
    }
    return nextState;
}

// FUNCTION: DRIVER 0x0085C110
void DebugFontManager::SetGlobalScale(float value) {
    global_scale = value;
}

// FUNCTION: DRIVER 0x0085C0B0
void DebugFontManager::SetScale(float sx, float sy) {
    scale[0] = global_scale * sx;
    scale[1] = global_scale * sy;
}

// FUNCTION: DRIVER 0x0085C0E0
void DebugFontManager::SetPositionAndWidth(float x, float y, float width) {
    cursor_pos[0] = x;
    cursor_pos[1] = y;
    box_width = width;
}

// FUNCTION: DRIVER 0x0085C040
void DebugFontManager::SetAlignment(int32_t value) {
    alignment = value;
    switch (value) {
    case 1: cursor_pos[0] += box_width; break;
    case 2: cursor_pos[0] += box_width * 0.5f; break;
    }
}

// FUNCTION: DRIVER 0x0085BFF0
void DebugFontManager::SetColorRGBAf(float r, float g, float b, float a) {
    color_rgba[0] = static_cast<uint8_t>(r * 255.0f);
    color_rgba[1] = static_cast<uint8_t>(g * 255.0f);
    color_rgba[2] = static_cast<uint8_t>(b * 255.0f);
    color_rgba[3] = static_cast<uint8_t>(a * 255.0f);
}

// PC 1.04 zero-filled storage.
FontManager *g_FontManager = 0; // 0x0124A790

// FUNCTION: DRIVER 0x007215D0
FontManager *UiTextRenderer_GetFontManager() {
    return g_FontManager;
}

// FUNCTION: DRIVER 0x0083FD70
template <>
void EvidenceBoardAnimPool::EmplaceBack(const EvidenceBoardAnimEvent &src) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) EvidenceBoardAnimEvent(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) EvidenceBoardAnimEvent(src);
        ++pool_free_head;
    }
    ++active_count;
    Link *end = &sentinel;
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}

// FUNCTION: DRIVER 0x0085C470
template <>
void DebugFontEntryPool::EmplaceBack(const DebugFontEntry &src) {
    Node *node = pool_free_head;
    if (free_count != 0) {
        Node *nextFree = node->nextFree;
        new (&node->value) DebugFontEntry(src);
        --free_count;
        pool_free_head = nextFree;
    } else {
        new (&node->value) DebugFontEntry(src);
        ++pool_free_head;
    }
    ++active_count;
    Link *end = &sentinel;
    node->prev = sentinel.prev;
    node->next = end;
    sentinel.prev->next = node;
    sentinel.prev = node;
}
