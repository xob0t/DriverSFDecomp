#ifndef DSF_SPIKE_UI_FONT_DIALOG_H
#define DSF_SPIKE_UI_FONT_DIALOG_H

#include "ui/UiTextCopy.h"
#include "common/HashCrc32.h"
#include "common/dsf_base.h"
#include "common/PoolListLink.h"
#include <stddef.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <intrin.h>

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

static inline void ClearPendingOrdered(volatile uint32_t &first, uint32_t &second) {
    first = 0;
    second = 0;
}

extern void __cdecl GameAllocator_Free(void *ptr);

// =========================================================================
// Fixed-capacity vector template used by FontManager & FontManager::LoadFontsChunk
// =========================================================================

template <typename T, int Capacity>
struct FixedVector {
    T        m_data[Capacity];
    uint32_t m_count;

    struct Iterator {
        T *m_ptr;
    };

    T *Begin() { return m_data; }
    T *End() { return m_data + m_count; }

    Iterator BeginIter() { Iterator it; it.m_ptr = m_data; return it; }
    Iterator EndIter() { Iterator it; it.m_ptr = m_data + m_count; return it; }

    void PushBack(const T &val) {
        T *slot = m_data + m_count;
        if (slot != 0) {
            new (slot) T(val);
        }
        ++m_count;
    }

    Iterator Erase(Iterator pos) {
        T *it = pos.m_ptr;
        T *src = it + 1;
        T *end = End();
        if (src != end) {
            T *dst = it;
            do {
                *dst = *src;
                ++src;
                ++dst;
            } while (src != end);
        }
        --m_count;
        return pos;
    }
};

// =========================================================================
// FixedPoolList extended with EmplaceBack / PushFront
// =========================================================================

template <typename T, int Capacity>
struct FixedPoolListEx {
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    Node                    *pool_free_head;
    uint32_t                 free_count;
    uint32_t                 active_count;
    Node                     nodes[Capacity];
    Link                     sentinel;

    void Init() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        Link *end = &sentinel;
        sentinel.next = end;
        sentinel.prev = end;
    }

    void Reset() {
        Link *end = &sentinel;
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        sentinel.next = end;
        sentinel.prev = end;
    }

    void EmplaceBack(const T &src);
    void PushFront(const T &src);
};

// =========================================================================
// UiSpriteDrawCmd & UiTextDrawCmd
// =========================================================================

struct UiSpriteDrawCmd {
    uint64_t m_alignForce;
    uint8_t  m_data[0xB0];

    UiSpriteDrawCmd(const UiSpriteDrawCmd &other);
};

struct UiTextDrawCmd {
    uint32_t m_data[0x38]; // 0xE0 bytes

    UiTextDrawCmd(const UiTextDrawCmd &other);
};

typedef FixedPoolListEx<UiSpriteDrawCmd, 180> UiSpriteDrawCmdPool;
typedef FixedPoolListEx<UiTextDrawCmd, 120>   UiTextDrawCmdPool;

// =========================================================================
// UiTextureAtlasCache & supporting types
// =========================================================================

struct AtlasUid {
    uint32_t low;
    uint32_t high;
};

struct AtlasPageDesc {
    uint64_t m_alignAndData0; // +0x00..+0x07
    uint32_t m_data08[3];     // +0x08..+0x13
    int32_t  m_refCount;      // +0x14 (node +0x1C)
    uint8_t  m_pad18;         // +0x18 (node +0x20)
    uint8_t  m_dirtyFlag;     // +0x19 (node +0x21)
    uint8_t  m_pad1A[6];      // +0x1A..+0x1F
};

struct IAtlasTexture {
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void Release() = 0; // +0x08
};

struct AtlasEntry {
    AtlasPageDesc *m_pages[35]; // +0x00..+0x8B (0x23 pointers)
    int32_t        m_pageCount; // +0x8C (dword 0x23)
    IAtlasTexture *m_texture;   // +0x90 (node +0xA0)
    uint32_t       m_field94;   // +0x94
    uint32_t       m_field98;   // +0x98
    uint32_t       m_age;       // +0x9C (dword 0x27, node +0xAC)
    uint32_t       m_fieldA0;   // +0xA0
};

struct AtlasKeyValue {
    AtlasUid   key;   // +0x00..+0x07
    AtlasEntry value; // +0x08..+0xAB (total 0xAC = 0x2B dwords)
};

struct AtlasHashNode {
    AtlasHashNode *nextBucket; // +0x00
    AtlasHashNode *nextAll;    // +0x04
    AtlasKeyValue  kv;         // +0x08..+0xB3 (total 0xB4)
};

struct UiTextureAtlasHashMap {
    struct Index {
        AtlasHashNode *m_buckets[307]; // +0x000..+0x4CB
        AtlasHashNode *m_headAll;      // +0x4CC..+0x4CF
    };

    AtlasHashNode *m_poolFreeHead; // +0x0000
    uint32_t       m_poolFreeCount;// +0x0004
    uint32_t       m_activeCount;  // +0x0008
    AtlasHashNode  m_nodes[300];   // +0x000C..+0xD2FB
    Index          m_index;        // +0xD2FC..+0xD7CB

    void Init() {
        m_poolFreeHead = &m_nodes[0];
        m_poolFreeCount = 0;
        m_activeCount = 0;
        memset(&m_index, 0, sizeof(m_index));
    }

    void Clear() {
        for (AtlasHashNode *it = m_index.m_headAll; it != 0; it = it->nextAll) {
        }
        m_poolFreeHead = &m_nodes[0];
        m_poolFreeCount = 0;
        m_activeCount = 0;
        Index *index = &m_index;
        if (index != 0) {
            memset(index, 0, sizeof(*index));
        }
    }

    struct Iterator {
        AtlasHashNode *m_node;
        bool operator!=(const Iterator &rhs) const { return m_node != rhs.m_node; }
        Iterator &operator++() { m_node = m_node->nextAll; return *this; }
    };

    Iterator Begin() {
        Iterator it;
        it.m_node = m_index.m_headAll;
        return it;
    }

    Iterator End() {
        Iterator it;
        it.m_node = 0;
        return it;
    }

    Iterator EraseNode(Iterator it);
    Iterator Find(const AtlasUid &uid);
    AtlasHashNode *AllocNode(const AtlasKeyValue *src);
};

typedef FixedPoolListEx<AtlasPageDesc, 100> UiTextureAtlasPageList;

class UiTextureAtlasCache {
public:
    UiTextureAtlasHashMap  m_hashMap;              // +0x0008..+0xD7D3
    uint32_t               m_padD7D4;              // +0xD7D4
    AtlasEntry            *m_pendingEntries[300];  // +0xD7D8..+0xDC87
    uint32_t               m_pendingStart;         // +0xDC88
    uint32_t               m_pendingCount;         // +0xDC8C
    UiTextureAtlasPageList m_pageList;             // +0xDC90..+0xEC47
    void                  *m_renderContext;        // +0xEC48
    bool8_t                m_enabled;              // +0xEC4C

    UiTextureAtlasCache();
    virtual ~UiTextureAtlasCache();

    void *ScalarDeletingDtor(uint8_t flags);
    void SetRenderContext(void *renderCtx);
    void NoOpStub();
    bool8_t TouchAndEnqueueEntry(AtlasEntry *entry);
    AtlasEntry *FindEntryByUid(const AtlasUid *uid);
    void ClearAll();
    void AgeAndPurgeFrame();

    void EvictEntryTransitive(AtlasEntry *entry);
};

#define UI_ATLAS_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
UI_ATLAS_STATIC_ASSERT(offsetof(UiTextureAtlasHashMap::Index, m_headAll) == 0x4CC, assert_atlas_index_head);
UI_ATLAS_STATIC_ASSERT(sizeof(UiTextureAtlasHashMap::Index) == 0x4D0, assert_atlas_index_size);
UI_ATLAS_STATIC_ASSERT(offsetof(UiTextureAtlasHashMap, m_index) == 0xD2FC, assert_atlas_map_index);
UI_ATLAS_STATIC_ASSERT(sizeof(UiTextureAtlasHashMap) == 0xD7CC, assert_atlas_map_size);
UI_ATLAS_STATIC_ASSERT(sizeof(UiTextureAtlasCache) == 0xEC50, assert_atlas_cache_size);
#undef UI_ATLAS_STATIC_ASSERT

// =========================================================================
// Font, FontPageTexture, FontManager, FontChunkResource
// =========================================================================

struct FontGlyph {
    uint16_t m_code;      // +0x00
    uint8_t  m_pad[0x12]; // +0x02..+0x13 (size 0x14)
};

struct FontKerningPair {
    int16_t m_secondChar; // +0x00
    int16_t m_firstChar;  // +0x02
    int16_t m_amount;     // +0x04
};

class MmDk_ITexture {
public:
    virtual ~MmDk_ITexture();
    void *ScalarDeletingDtor(uint8_t flags);
};

class ResourceManager {
public:
    void UnregisterRef(uint64_t *refSlot);
};

extern ResourceManager g_ResourceManager;

class FontPageTexture : public MmDk_ITexture {
public:
    uint8_t  m_pad04[0x2C]; // +0x04..+0x2F
    uint64_t m_resRef;      // +0x30..+0x37
    uint32_t m_width;       // +0x38
    uint32_t m_height;      // +0x3C

    virtual ~FontPageTexture();
};

struct FontTextureArray {
    FontPageTexture *m_data;     // +0x00
    uint32_t         m_capacity; // +0x04
    uint32_t         m_size;     // +0x08

    __declspec(noinline) void Clear();
};

class Font {
public:
    uint32_t         m_fontHashId;    // +0x00
    int32_t          m_glyphCount;    // +0x04
    int32_t          m_kerningCount;  // +0x08
    float            m_lineHeight;    // +0x0C
    float            m_charSpacing;   // +0x10
    float            m_lineSpacing;   // +0x14
    float            m_spaceWidth;    // +0x18
    float            m_tabWidth;      // +0x1C
    FontGlyph       *m_glyphTable;    // +0x20
    FontKerningPair *m_kerningTable;  // +0x24
    FontGlyph       *m_fallbackGlyph; // +0x28
    FontTextureArray m_pageTextures;  // +0x2C..+0x37

    FontGlyph *LookupGlyph(uint16_t code);
    float GetKerning(int16_t charA, int16_t charB);
    void Unload();
    const FontPageTexture *GetPageDimensions(uint16_t pageIndex, uint32_t *outWidth, uint32_t *outHeight) const;
};

class FChunkRequest {
public:
    virtual void VSlot00() = 0;
    virtual void Init(FixedVector<void *, 8>::Iterator begin, FixedVector<void *, 8>::Iterator end, int32_t mode, const char *path, const void *tag, int32_t flags) = 0; // +0x04
};

#include "world/FChunkRequestFlags.h"

class ChunkBatchLoader : public FChunkRequest {
};

template <typename T>
struct ObjectHandle {
    T *ptr;
    ObjectHandle() : ptr(0) {}
    explicit ObjectHandle(T *p) : ptr(p) {}
    ObjectHandle(const ObjectHandle &rhs) : ptr(rhs.ptr) {}
};

class AsyncFChunkLoader {
public:
    void **m_vftable; // +0x00
    ObjectHandle<ChunkBatchLoader> CreateRequest(FChunkRequestFlags flags);
    void SubmitRequest(ChunkBatchLoader *request);
    void ReleaseRequest(FChunkRequest **requestInOut);
};

class FontManager {
public:
    uint32_t              m_pad00;            // +0x00
    FChunkRequest        *m_fontsChunkHandle; // +0x04
    FixedVector<Font *, 10> m_fonts;          // +0x08..+0x33

    uint32_t HashFontName(const char *fontName);
    Font *FindFontByHash(uint32_t fontHash);
    void RegisterFont(Font *font);
    Font *FindFontByName(const char *fontName);
    void UnregisterFont(Font *font);
    void LoadFontsChunk();
    void UnloadFontsChunk();
};

class ResourceWrapperBase {
public:
    virtual ~ResourceWrapperBase() {}
};

class FontChunkResource : public ResourceWrapperBase {
public:
    uint8_t m_pad04[0x2C]; // +0x04..+0x2F
    void   *m_buffer;      // +0x30
    uint8_t m_pad34[0x08]; // +0x34..+0x3B (PC 1.04 0x00729BC0: new(0x3C))

    void *ScalarDeletingDtor(uint8_t flags);
};


// =========================================================================
// Engine Directory & Services
// =========================================================================

class StringManager {
public:
    const uint16_t *LookupByStr(const char *str);
};

class FrontendOverlayManager;

template <typename T>
struct ServiceHandle {
    T *m_ptr;
    T *operator->() const { return m_ptr; }
};

struct UiEngineDirectory {
    uint8_t                  m_pad000[0x00C];          // +0x000..+0x00B
    void                    *m_graphicsManager;        // +0x00C
    uint8_t                  m_pad010[0x10C];          // +0x010..+0x11B
    StringManager * volatile m_stringManager;          // +0x11C
    uint8_t                  m_pad120[0x0D4];          // +0x120..+0x1F3
    AsyncFChunkLoader       *m_asyncFChunkLoader;      // +0x1F4
    uint8_t                  m_pad1F8[0x524];          // +0x1F8..+0x71B
    FrontendOverlayManager  *m_frontendOverlayManager; // +0x71C
};

extern UiEngineDirectory *g_EngineSingleton;
extern UiEngineDirectory * __cdecl Engine_GetSingleton();

static inline UiEngineDirectory *GetUiEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

static inline AsyncFChunkLoader *LoadVolatilePtr(AsyncFChunkLoader *const volatile &p) {
    return p;
}

static inline ServiceHandle<AsyncFChunkLoader> GetAsyncFChunkLoader() {
    ServiceHandle<AsyncFChunkLoader> h;
    h.m_ptr = GetUiEngine()->m_asyncFChunkLoader;
    return h;
}

// =========================================================================
// UiText helpers
// =========================================================================

struct VaListArg {
    va_list args;
};

#include "ui/UiTextFormat.h"
extern void __cdecl UiText_FormatWide(uint16_t *dstWide, int32_t maxChars, const uint16_t *fmtWide, va_list args);

// =========================================================================
// SystemDialogClient, SystemMessageDialog, ErrorMessageDialog, ErrorMessageManager
// =========================================================================

struct DialogCallbackNode {
    uint32_t m_data[1]; // 4B -> node size 0x0C, 4 nodes = 0x30
};

class SystemMessageDialog;

typedef void (__cdecl *SystemDialogCallbackFn)(void *targetObj, void *context, int32_t eventCode, SystemMessageDialog *dialog);

struct CallbackHandle {
    void                  *m_target;     // +0x00 (dialog +0x04)
    uint32_t               m_context[2]; // +0x04..+0x0B (dialog +0x08..+0x0F)
    SystemDialogCallbackFn m_fn;         // +0x0C (dialog +0x10)
    uint32_t               m_field10;    // +0x10 (dialog +0x14)

    CallbackHandle &operator=(const CallbackHandle &other);
};

class SystemDialogClient {
public:
    FixedPoolListEx<DialogCallbackNode, 4> m_callbackTracker; // +0x00..+0x43
    int32_t                                m_priority;        // +0x44
    uint32_t                               m_dialogId;        // +0x48
    int32_t                                m_response;        // +0x4C
    bool8_t                                m_flag50;          // +0x50

    SystemDialogClient();
    bool8_t ShowSimpleDialog(int32_t priority, const char *title, const char *body, const char *confirmBtn);
    bool8_t ShowSelectionDialog(int32_t priority, const char *title, const char *body, const char *opt1, const char *opt2, const char *confirmBtn, const char *cancelBtn, int32_t defaultHighlight);
    bool8_t ShowConnectingDialog(int32_t priority, const char *title, const char *body, uint32_t allowCancel);
    void Dismiss();
};

extern void __cdecl SystemDialogClient_DefaultCallback(void *, void *, int32_t, SystemMessageDialog *);
extern int32_t __cdecl WStr_CopySafe(uint16_t *dst, size_t dstCount, const uint16_t *src);
extern const uint16_t k_EmptyWideString;

class SystemMessageDialog {
public:
    CallbackHandle m_callback;      // +0x004..+0x017
    uint16_t       m_titleWide[256];// +0x018..+0x217
    uint16_t       m_bodyWide[1024];// +0x218..+0xA17
    int32_t        m_responseCode;  // +0xA18
    uint32_t       m_dialogId;      // +0xA1C
    uint32_t       m_textDirty;     // +0xA20
    uint32_t       m_cbDismissFlag; // +0xA24

    SystemMessageDialog();
    virtual int32_t SetConfirmButtonText(const uint16_t *text) { return 0; }

    uint32_t SetBody(const uint16_t *bodyWide);
    uint32_t SetTitle(const uint16_t *titleWide);
    void SetResponseAndDismiss(int32_t responseCode);
    void Init(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *titleWide, const uint16_t *bodyWide);
    uint32_t InvokeCallback(int32_t eventCode);
    uint32_t InvokeCallbackInline(int32_t eventCode);
};

class MenuController;

// 0x0072A780 is ConnectingDialog::PushOrJumpScreen (__thiscall)

class ErrorMessageDialog : public SystemMessageDialog {
public:
    uint16_t m_confirmBtnWide[64];  // +0xA28..+0xAA7
    uint16_t m_cancelBtnWide[64];   // +0xAA8..+0xB27
    uint16_t m_opt2Wide[256];       // +0xB28..+0xD27
    uint16_t m_opt1Wide[256];       // +0xD28..+0xF27
    int32_t *m_mmdkResponseVar;     // +0xF28
    int32_t  m_defaultHighlight;    // +0xF2C
    int32_t  m_dialogType;          // +0xF30
    int32_t  m_state;               // +0xF34

    ErrorMessageDialog();
    virtual int32_t SetConfirmButtonText(const uint16_t *text) { return 0; }
    void ForceAbort();

    void InitSimple(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn, const uint16_t *cancelBtn);
    void InitSelection(const CallbackHandle *cbDesc, uint32_t dialogId, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, int32_t defaultHighlight, const uint16_t *cancelBtn);
    int32_t Tick(MenuController *menuCtrl, bool replaceTop);
    int32_t Close(MenuController *menuCtrl);

    inline bool IsActive() const {
        return m_dialogType != -1 && m_state != 5;
    }
};

class ConnectingDialog : public SystemMessageDialog {
public:
    int32_t m_state;       // +0xA28 (slot +0x1960)
    bool8_t m_allowCancel; // +0xA2C (slot +0x1964)
    uint8_t m_padA2D[3];   // +0xA2D..+0xA2F

    ConnectingDialog();
    void ForceAbort();
    int32_t Tick(MenuController *menuCtrl, bool replaceTop);
    bool IsActive() const;
    void PushOrJumpScreen(MenuController *menuHost, const char *screenName, bool8_t replaceTop);
};

class ErrorMessageSlot {
public:
    ErrorMessageDialog m_errorDialog;      // +0x0000..+0x0F37
    ConnectingDialog   m_connectingDialog; // +0x0F38..+0x1967

    uint32_t OpenSimple(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *confirmBtn);
    uint32_t OpenSelection(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, const uint16_t *opt1, const uint16_t *opt2, const uint16_t *confirmBtn, const uint16_t *cancelBtn, int32_t defaultHighlight);
    uint32_t OpenConnecting(const CallbackHandle &cbDesc, const uint16_t *title, const uint16_t *body, bool8_t allowCancel);
    int32_t Tick(MenuController *menuCtrl, bool replaceTop);
    void ForceAbortAll();
    int32_t IsActive() const;
    void RequestCloseById(uint32_t dialogId);
};

class ErrorMessageManager {
public:
    ErrorMessageSlot         m_prioritySlots[11];      // +0x00000..+0x11777
    FixedVector<uint32_t, 11> m_activePriorityQueue;   // +0x11778..+0x117A7
    MenuController          *m_menuHost;               // +0x117A8
    uint32_t         m_field117AC;             // +0x117AC

    uint32_t OpenSimpleAscii(int32_t priority, void *trackerList, void *cbTarget, SystemDialogCallbackFn cbFn, const char *title, const char *body, const char *confirmBtn);
    uint32_t OpenSelectionAscii(int32_t priority, void *trackerList, void *cbTarget, SystemDialogCallbackFn cbFn, const char *title, const char *body, const char *opt1, const char *opt2, const char *confirmBtn, const char *cancelBtn, int32_t defaultHighlight);
    uint32_t OpenConnectingAscii(int32_t priority, void *trackerList, void *cbTarget, SystemDialogCallbackFn cbFn, const char *title, const char *body, uint32_t allowCancel);
    void RequestCloseDialog(int32_t priority, uint32_t dialogId);
};

DSF_LAYOUT_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, error_manager_size);

class FrontendOverlayManager {
public:
    void                *m_vftable;     // +0x00
    ErrorMessageManager  m_errorMsgMgr; // +0x04

    ErrorMessageManager *GetErrorMessageManager() { return &m_errorMsgMgr; }
};
DSF_LAYOUT_ASSERT(offsetof(FrontendOverlayManager, m_errorMsgMgr) == 4, overlay_error_manager);

#define DSF_UI_FONT_DIALOG_STATIC_ASSERT(cond, name) typedef char dsf_ui_font_dialog_sa_##name[(cond) ? 1 : -1]
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(AtlasPageDesc) == 0x20, AtlasPageDesc_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(AtlasPageDesc, m_refCount) == 0x14, AtlasPageDesc_m_refCount);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(AtlasPageDesc, m_dirtyFlag) == 0x19, AtlasPageDesc_m_dirtyFlag);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(AtlasEntry) == 0xA4, AtlasEntry_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(AtlasEntry, m_pageCount) == 0x8C, AtlasEntry_m_pageCount);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(AtlasEntry, m_texture) == 0x90, AtlasEntry_m_texture);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(AtlasEntry, m_age) == 0x9C, AtlasEntry_m_age);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(FontGlyph) == 0x14, FontGlyph_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(FontGlyph, m_code) == 0, FontGlyph_m_code);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(FontPageTexture) == 0x40, FontPageTexture_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(CallbackHandle) == 0x14, CallbackHandle_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(CallbackHandle, m_fn) == 12, CallbackHandle_m_fn);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(CallbackHandle, m_field10) == 0x10, CallbackHandle_m_field10);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(SystemDialogClient) == 0x54, SystemDialogClient_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemDialogClient, m_priority) == 0x44, SystemDialogClient_m_priority);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemDialogClient, m_dialogId) == 0x48, SystemDialogClient_m_dialogId);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemDialogClient, m_flag50) == 0x50, SystemDialogClient_m_flag50);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(SystemMessageDialog) == 0xA28, SystemMessageDialog_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemMessageDialog, m_callback) == 4, SystemMessageDialog_m_callback);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemMessageDialog, m_titleWide) == 0x18, SystemMessageDialog_m_titleWide);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemMessageDialog, m_bodyWide) == 0x218, SystemMessageDialog_m_bodyWide);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(SystemMessageDialog, m_cbDismissFlag) == 0xA24, SystemMessageDialog_m_cbDismissFlag);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(ErrorMessageDialog) == 0xF38, ErrorMessageDialog_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(ConnectingDialog) == 0xA30, ConnectingDialog_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(ErrorMessageSlot) == 0x1968, ErrorMessageSlot_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(ErrorMessageSlot, m_errorDialog) == 0, ErrorMessageSlot_m_errorDialog);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(ErrorMessageSlot, m_connectingDialog) == 0xF38, ErrorMessageSlot_m_connectingDialog);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(ErrorMessageManager) == 0x117B0, ErrorMessageManager_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(ErrorMessageManager, m_activePriorityQueue) == 0x11778, ErrorMessageManager_m_activePriorityQueue);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(ErrorMessageManager, m_menuHost) == 0x117A8, ErrorMessageManager_m_menuHost);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(Font) == 0x38, Font_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_fontHashId) == 0, Font_m_fontHashId);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_glyphCount) == 4, Font_m_glyphCount);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_kerningCount) == 8, Font_m_kerningCount);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_glyphTable) == 0x20, Font_m_glyphTable);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_kerningTable) == 0x24, Font_m_kerningTable);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_fallbackGlyph) == 0x28, Font_m_fallbackGlyph);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(Font, m_pageTextures) == 0x2C, Font_m_pageTextures);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(FontManager) == 0x34, FontManager_size);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(FontManager, m_fontsChunkHandle) == 4, FontManager_m_fontsChunkHandle);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(FontManager, m_fonts) == 8, FontManager_m_fonts);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(UiEngineDirectory, m_graphicsManager) == 0x0C, UiEngineDirectory_m_graphicsManager);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(UiEngineDirectory, m_stringManager) == 0x11C, UiEngineDirectory_m_stringManager);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(UiEngineDirectory, m_asyncFChunkLoader) == 0x1F4, UiEngineDirectory_m_asyncFChunkLoader);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(offsetof(UiEngineDirectory, m_frontendOverlayManager) == 0x71C, UiEngineDirectory_m_frontendOverlayManager);
DSF_UI_FONT_DIALOG_STATIC_ASSERT(sizeof(FontChunkResource) == 0x3C, FontChunkResource_size);
#undef DSF_UI_FONT_DIALOG_STATIC_ASSERT

FontManager *UiTextRenderer_GetFontManager();

struct EvidenceBoardAnimEvent {
    uint32_t words[8];
};

typedef FixedPoolListEx<EvidenceBoardAnimEvent, 128> EvidenceBoardAnimPool;
DSF_LAYOUT_ASSERT(sizeof(EvidenceBoardAnimEvent) == 0x20, EvidenceBoardAnimEvent_size);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardAnimPool, sentinel) == 0x140C, EvidenceBoardAnimPool_sentinel);

struct DebugFontEntry {
    uint32_t words[7];
};

typedef FixedPoolListEx<DebugFontEntry, 384> DebugFontEntryPool;
DSF_LAYOUT_ASSERT(sizeof(DebugFontEntry) == 0x1C, DebugFontEntry_size);
DSF_LAYOUT_ASSERT(offsetof(DebugFontEntryPool, sentinel) == 0x360C, DebugFontEntryPool_sentinel);

#endif // DSF_SPIKE_UI_FONT_DIALOG_H
