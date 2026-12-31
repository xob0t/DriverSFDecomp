#ifndef DSF_UI_MMDK_UI_HELPERS_H
#define DSF_UI_MMDK_UI_HELPERS_H

#include "common/dsf_base.h"
#include "profile/InputControlSlot.h"
#include <string.h>

struct UiDrawCmdBase {
    void    *m_vftable; // +0x00
    uint32_t m_key0;    // +0x04
    uint32_t m_key1;    // +0x08
    uint32_t m_key2;    // +0x0C
    uint32_t m_key3;    // +0x10

    int32_t RenderKeyEquals(const UiDrawCmdBase *other) const;
};

struct MmDkScriptParam {
    uint32_t m_type;  // +0x00
    uint32_t m_value; // +0x04

    void Init(uint32_t typeOrId, const uint32_t *optValue);
};

struct MmDkScriptCallCtx {
    uint8_t         m_pad00[0x24];
    MmDkScriptParam m_result; // +0x24
};

struct MmDkAssetCache {
    int32_t     m_id;      // +0x00
    uint32_t    m_field04; // +0x04
    uint32_t    m_field08; // +0x08
    const char *m_name;    // +0x0C

    MmDkAssetCache();
};

struct MmDkFontResource {
    uint8_t  m_pad00[0x0C];
    uint32_t m_loadedFlag; // +0x0C
    uint8_t  m_pad10[0x18];
    uint32_t m_fontId;     // +0x28
};

struct MmDkFontBinding {
    uint8_t           m_pad00[0x1C];
    MmDkFontResource *m_fontResource; // +0x1C

    int32_t MatchesFontId(uint32_t fontId) const;
};

struct UiTextMetrics {
    float    m_width;     // +0x00
    float    m_height;    // +0x04
    float    m_minX;      // +0x08
    float    m_minY;      // +0x0C
    float    m_maxY;      // +0x10
    uint32_t m_lineCount; // +0x14
    uint32_t m_charCount; // +0x18
    uint32_t m_field1C;   // +0x1C
    uint32_t m_field20;   // +0x20

    UiTextMetrics();
};

const char * __cdecl MmDkAssetCache_GetNameOrNull(const MmDkAssetCache *cache);
uint32_t __cdecl MmDkScript_ConstantEOF(MmDkScriptCallCtx *ctx);
int32_t __cdecl Utf16_CopyBounded(uint16_t *dst, int32_t dstCap, const uint16_t *src);

DSF_LAYOUT_ASSERT(sizeof(UiDrawCmdBase) == 0x14, UiDrawCmdBase_size);
DSF_LAYOUT_ASSERT(offsetof(UiDrawCmdBase, m_key0) == 0x04, UiDrawCmdBase_key0);
DSF_LAYOUT_ASSERT(offsetof(UiDrawCmdBase, m_key3) == 0x10, UiDrawCmdBase_key3);

DSF_LAYOUT_ASSERT(sizeof(MmDkScriptParam) == 0x08, MmDkScriptParam_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkScriptCallCtx, m_result) == 0x24, MmDkScriptCallCtx_result);

DSF_LAYOUT_ASSERT(sizeof(MmDkAssetCache) == 0x10, MmDkAssetCache_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkAssetCache, m_name) == 0x0C, MmDkAssetCache_name);

DSF_LAYOUT_ASSERT(offsetof(MmDkFontResource, m_loadedFlag) == 0x0C, MmDkFontResource_loadedFlag);
DSF_LAYOUT_ASSERT(offsetof(MmDkFontResource, m_fontId) == 0x28, MmDkFontResource_fontId);
DSF_LAYOUT_ASSERT(offsetof(MmDkFontBinding, m_fontResource) == 0x1C, MmDkFontBinding_fontResource);

DSF_LAYOUT_ASSERT(sizeof(UiTextMetrics) == 0x24, UiTextMetrics_size);
DSF_LAYOUT_ASSERT(offsetof(UiTextMetrics, m_lineCount) == 0x14, UiTextMetrics_lineCount);
DSF_LAYOUT_ASSERT(offsetof(UiTextMetrics, m_field20) == 0x20, UiTextMetrics_field20);


// =========================================================================
// MmDkTexture & MmDkDisplay
// =========================================================================

struct MmDkTexture {
    uint8_t  m_pad00[0x30]; // +0x00..+0x2F
    uint64_t m_resourceUid; // +0x30..+0x37
};

struct MmDkViewportHandle {
    void *m_ptr;

    MmDkViewportHandle(void *ptr) : m_ptr(ptr) {}
    MmDkViewportHandle(const MmDkViewportHandle &other) : m_ptr(other.m_ptr) {}
};
DSF_LAYOUT_ASSERT(sizeof(MmDkViewportHandle) == 4, MmDkViewportHandle_size);

struct MmDkViewportScale { float x, y; };
struct MmDkViewportResult { MmDkViewportScale *scale; };
struct MmDkViewport {
    struct Vtable {
        void *reserved[8];
        MmDkViewportResult *(__thiscall *GetScale)(MmDkViewport *, MmDkViewportResult *, int);
    };
    Vtable *vtable;
};

class MmDkDisplay {
public:
    uint8_t  m_pad00[0x28];
    uint64_t m_activeTextureUid;  // +0x28
    uint64_t m_defaultTextureUid; // +0x30
    MmDkViewport *active_viewport;
    uint8_t  m_pad3C[4];
    void    *m_viewport2D;        // +0x40
    uint8_t  m_pad44[0x90 - 0x44];
    bool8_t  m_customFlag90;      // +0x90
    uint8_t  m_pad91[3];
    uint32_t m_customParam94;     // +0x94
    uint8_t  m_pad98[0x38A8 - 0x98];
    float inverse_width;
    float inverse_base_height;
    uint8_t m_pad38B0[0x81E0 - 0x38B0];
    void GetViewportResolution(int32_t *out);
    uint64_t m_savedTextureUid;   // +0x81E0

    void SaveActiveTextureUid();
    void SetCustomFlag90(bool8_t value);
    void SetCustomParam94(uint32_t value);

    uint64_t ResolveTextureUid(const MmDkTexture *mmDkTexture) const;
    MmDkViewportHandle GetViewport2D() const;
};

// =========================================================================
// MenuInput & MmDkDualButtonEval
// =========================================================================

struct MenuInputContext {
    uint8_t m_pad[0x288];
    void *m_active;
};

struct MenuActionState {
    float m_value;
    uint32_t m_state;
};

DSF_LAYOUT_ASSERT(offsetof(MenuInputContext, m_active) == 0x288, MenuInputContext_active);
DSF_LAYOUT_ASSERT(sizeof(MenuActionState) == 8, MenuActionState_size);

class MenuInput {
public:
    uint8_t m_pad000[0x10];
    MenuActionState m_actions[86];
    uint32_t m_playerEnabled[2]; // +0x2C0..+0x2C7

    uint32_t GetActionState(const MenuInputContext *context, uint32_t action, int32_t player) const;
    void SetPlayerEnabled(int32_t playerIdx, uint32_t enabled);
};

class MmDkAxisThresholdEval {
public:
    void             *m_vftable;
    InputControlSlot *m_button;
    InputControlSlot *m_axis;
    float             m_threshold;

    uint32_t IsPressed();
};

DSF_LAYOUT_ASSERT(sizeof(MmDkAxisThresholdEval) == 0x10, threshold_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkAxisThresholdEval, m_button) == 4, threshold_button);
DSF_LAYOUT_ASSERT(offsetof(MmDkAxisThresholdEval, m_axis) == 8, threshold_axis);
DSF_LAYOUT_ASSERT(offsetof(MmDkAxisThresholdEval, m_threshold) == 12, threshold_value);

class MmDkDualButtonEval {
public:
    void             *m_vftable;       // +0x00
    InputControlSlot *m_primarySlot;   // +0x04
    InputControlSlot *m_secondarySlot; // +0x08

    uint32_t IsPressed();
};

// =========================================================================
// GameResFont
// =========================================================================

struct GameResFontKerning {
    uint16_t m_nextChar; // +0x00
    int16_t  m_amount;   // +0x02
};

struct GameResFontGlyph {
    uint32_t            m_charCode;     // +0x00
    uint32_t            m_pad04[5];     // +0x04..+0x17
    int32_t             m_kerningCount; // +0x18
    GameResFontKerning *m_kerningPairs; // +0x1C
};

struct GameResFontHeader {
    uint32_t          m_word00;     // +0x00
    int32_t           m_glyphCount; // +0x04
    uint32_t          m_words08[8]; // +0x08..+0x27
    GameResFontGlyph *m_glyphs;     // +0x28
};

class GameResFont {
public:
    uint8_t            m_pad00[0x38]; // +0x00..+0x37
    GameResFontHeader *m_fontHeader;  // +0x38

    int32_t FindGlyphIndex(uint16_t charCode) const;
    int32_t FindKerningIndex(int32_t glyphIndex, uint16_t nextChar) const;
    uint32_t GetHeaderWord08() const;
    uint32_t GetHeaderWord0C() const;
    uint32_t GetHeaderWord10(uint32_t) const;
    uint32_t GetHeaderWord14() const;
    uint32_t GetHeaderWord18() const;
    uint32_t GetHeaderWord1C() const;
    uint32_t GetHeaderWord20() const;
    uint32_t GetHeaderWord24() const;
    uint32_t GetHeaderWord00() const;
    int32_t GetGlyphCount() const;
};

DSF_LAYOUT_ASSERT(sizeof(MmDkTexture) == 0x38, MmDkTexture_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkTexture, m_resourceUid) == 0x30, MmDkTexture_uid);

DSF_LAYOUT_ASSERT(sizeof(MmDkDisplay) == 0x81E8, MmDkDisplay_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_activeTextureUid) == 0x28, MmDkDisplay_activeUid);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_customFlag90) == 0x90, MmDkDisplay_customFlag);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_customParam94) == 0x94, MmDkDisplay_customParam);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_savedTextureUid) == 0x81E0, MmDkDisplay_savedUid);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_defaultTextureUid) == 0x30, MmDkDisplay_defaultUid);

DSF_LAYOUT_ASSERT(sizeof(MenuInput) == 0x2C8, MenuInput_size);
DSF_LAYOUT_ASSERT(offsetof(MenuInput, m_playerEnabled) == 0x2C0, MenuInput_playerEnabled);

DSF_LAYOUT_ASSERT(sizeof(MmDkDualButtonEval) == 0x0C, MmDkDualButtonEval_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkDualButtonEval, m_primarySlot) == 0x04, MmDkDualButtonEval_primary);
DSF_LAYOUT_ASSERT(offsetof(MmDkDualButtonEval, m_secondarySlot) == 0x08, MmDkDualButtonEval_secondary);

DSF_LAYOUT_ASSERT(sizeof(GameResFontKerning) == 0x04, GameResFontKerning_size);
DSF_LAYOUT_ASSERT(sizeof(GameResFontGlyph) == 0x20, GameResFontGlyph_size);
DSF_LAYOUT_ASSERT(offsetof(GameResFontGlyph, m_kerningCount) == 0x18, GameResFontGlyph_kerningCount);
DSF_LAYOUT_ASSERT(offsetof(GameResFontGlyph, m_kerningPairs) == 0x1C, GameResFontGlyph_kerningPairs);
DSF_LAYOUT_ASSERT(sizeof(GameResFontHeader) == 0x2C, GameResFontHeader_size);
DSF_LAYOUT_ASSERT(offsetof(GameResFontHeader, m_glyphCount) == 0x04, GameResFontHeader_glyphCount);
DSF_LAYOUT_ASSERT(offsetof(GameResFontHeader, m_glyphs) == 0x28, GameResFontHeader_glyphs);
DSF_LAYOUT_ASSERT(sizeof(GameResFont) == 0x3C, GameResFont_size);
DSF_LAYOUT_ASSERT(offsetof(GameResFont, m_fontHeader) == 0x38, GameResFont_fontHeader);

int32_t MmDkDisplay_GetScreenWidth();

int32_t MmDkDisplay_GetScreenHeight();

uint32_t MmDk_GetClassId_016E51E0();

uint32_t MmDk_GetClassId_016E5218();

uint32_t MmDk_GetClassId_016E51F0();

uint32_t MmDk_GetClassId_016E51E8();

void *MmDk_GetMathInstance();

// Only the slot results are confirmed. Timing interpretations are provisional.
class MmDkIInput {
public:
    uint32_t GetRepeatIntervalMs() const;
    uint32_t GetRepeatDelayMs() const;
    uint32_t GetLongPressDelayMs() const;
};

struct MmDkHandle {
    uint32_t m_value;

    void Assign(const MmDkHandle *other);
    int32_t Equals(const MmDkHandle *other) const;
};
DSF_LAYOUT_ASSERT(sizeof(MmDkHandle) == 4, MmDkHandle_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkHandle, m_value) == 0, MmDkHandle_value);

DSF_LAYOUT_ASSERT(offsetof(MenuInput, m_actions) == 0x10, MenuInput_m_actions);

DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, active_viewport) == 0x38, MmDkDisplay_m_viewport);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, inverse_width) == 0x38A8, MmDkDisplay_m_invWidth);
DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, inverse_base_height) == 0x38AC, MmDkDisplay_m_invHeight);
DSF_LAYOUT_ASSERT(offsetof(MmDkViewport::Vtable, GetScale) == 0x20, mmdk_viewport_scale);

DSF_LAYOUT_ASSERT(offsetof(MmDkViewportScale, y) == 4, viewport_scale_y);
DSF_LAYOUT_ASSERT(offsetof(MmDkViewportResult, scale) == 0, viewport_scale_ptr);
DSF_LAYOUT_ASSERT(offsetof(MmDkViewport, vtable) == 0, viewport_vtable);

DSF_LAYOUT_ASSERT(offsetof(GameResFontHeader, m_word00) == 0x0, GameResFontHeader_m_word00);
DSF_LAYOUT_ASSERT(offsetof(GameResFontHeader, m_words08) == 0x8, GameResFontHeader_m_words08);

struct MmDkColor32 {
    uint8_t m_b;
    uint8_t m_g;
    uint8_t m_r;
    uint8_t m_a;

    MmDkColor32(uint8_t a, uint8_t r, uint8_t g, uint8_t b);
    uint32_t GetA() const;
    uint32_t GetR() const;
    uint32_t GetG() const;
    uint32_t GetB() const;
};

DSF_LAYOUT_ASSERT(sizeof(MmDkColor32) == 4, mmdk_color_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkColor32, m_b) == 0x0, MmDkColor32_m_b);
DSF_LAYOUT_ASSERT(offsetof(MmDkColor32, m_g) == 0x1, MmDkColor32_m_g);
DSF_LAYOUT_ASSERT(offsetof(MmDkColor32, m_r) == 0x2, MmDkColor32_m_r);
DSF_LAYOUT_ASSERT(offsetof(MmDkColor32, m_a) == 0x3, MmDkColor32_m_a);

class MmDkRttiObject {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual uint32_t GetTypeId();

    __forceinline bool IsAInline(uint32_t typeId) {
        return (((GetTypeId() & (0xFFFFFFFFu >> ((7u - (typeId >> 28)) * 4u))) ^ typeId) & 0x0FFFFFFFu) == 0;
    }
};

void * __cdecl MmDk_DynamicCast_ObjectType(MmDkRttiObject *mmdkObj);
void * __cdecl MmDk_DynamicCast_016E5218(MmDkRttiObject *obj);
void * __cdecl MmDk_DynamicCast_016E51F0(MmDkRttiObject *obj);

DSF_LAYOUT_ASSERT(offsetof(MmDkDisplay, m_viewport2D) == 0x40, MmDkDisplay_m_viewport2D);

#endif // DSF_UI_MMDK_UI_HELPERS_H
