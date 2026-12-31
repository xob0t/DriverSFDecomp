#include "ui/MmDkUiHelpers.h"

// FUNCTION: DRIVER 0x0071D350
int32_t UiDrawCmdBase::RenderKeyEquals(const UiDrawCmdBase *other) const {
    if (m_key0 == other->m_key0 &&
        m_key1 == other->m_key1 &&
        m_key2 == other->m_key2 &&
        m_key3 == other->m_key3) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0071E010
void MmDkScriptParam::Init(uint32_t typeOrId, const uint32_t *optValue) {
    m_type = typeOrId;
    m_value = (optValue != 0) ? *optValue : 0;
}

// FUNCTION: DRIVER 0x0071E070
const char * __cdecl MmDkAssetCache_GetNameOrNull(const MmDkAssetCache *cache) {
    const char *name = "* null";
    if (cache != 0 && cache->m_name != 0) {
        name = cache->m_name;
    }
    return name;
}

// FUNCTION: DRIVER 0x0071E8B0
uint32_t __cdecl MmDkScript_ConstantEOF(MmDkScriptCallCtx *ctx) {
    uint32_t raw = 0;
    uint8_t eofChar = 0x1A;
    memcpy(&raw, &eofChar, 1);
    ctx->m_result.m_type = 5;
    ctx->m_result.m_value = raw;
    return raw;
}

// FUNCTION: DRIVER 0x00720960
MmDkAssetCache::MmDkAssetCache() {
    m_id = -1;
    m_field04 = 0;
    m_field08 = 0;
    m_name = 0;
}

// FUNCTION: DRIVER 0x00720AF0
int32_t MmDkFontBinding::MatchesFontId(uint32_t fontId) const {
    if (m_fontResource != 0 && m_fontResource->m_loadedFlag != 0) {
        return (m_fontResource->m_fontId == fontId) ? 1 : 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00720B20 SIZE 0x4F
int32_t __cdecl Utf16_CopyBounded(uint16_t *dst, int32_t dstCap, const uint16_t *src) {
    if (dst == 0 || dstCap == 0) {
        return -1;
    }
    if (src == 0) {
        *dst = 0;
        return -1;
    }
    uint16_t ch = *src;
    while (ch != 0) {
        --dstCap;
        if (dstCap == 0) {
            break;
        }
        ++src;
        *dst = ch;
        ch = *src;
        ++dst;
    }
    *dst = 0;
    return 0;
}

// FUNCTION: DRIVER 0x00720B70
UiTextMetrics::UiTextMetrics() {
    m_width = 0.0f;
    m_height = 0.0f;
    m_minX = 0.0f;
    m_minY = 0.0f;
    m_maxY = 0.0f;
    m_lineCount = 0;
    m_charCount = 0;
    m_field1C = 0;
    m_field20 = 0;
}

// FUNCTION: DRIVER 0x00714410
uint64_t MmDkDisplay::ResolveTextureUid(const MmDkTexture *mmDkTexture) const {
    uint64_t uid = m_defaultTextureUid;
    if (mmDkTexture != 0) {
        uint64_t texUid = mmDkTexture->m_resourceUid;
        if (texUid != ~0ULL) {
            uid = texUid;
        }
    }
    return uid;
}

// FUNCTION: DRIVER 0x007192A0
void MenuInput::SetPlayerEnabled(int32_t playerIdx, uint32_t enabled) {
    if (playerIdx < 2) {
        m_playerEnabled[playerIdx] = enabled;
    }
}

// FUNCTION: DRIVER 0x0071A240
uint32_t MmDkDualButtonEval::IsPressed() {
    if (m_primarySlot->IsPressed() || m_secondarySlot->IsPressed()) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0071AEF0
int32_t GameResFont::FindGlyphIndex(uint16_t charCode) const {
    int32_t low = 0;
    int32_t high = m_fontHeader->m_glyphCount;
    int32_t prevMid = -1;
    int32_t mid;
    do {
        mid = low + (high - low) / 2;
        if (high == low || prevMid == mid) {
            return -1;
        }
        prevMid = mid;
        if (m_fontHeader->m_glyphs[mid].m_charCode < charCode) {
            low = mid;
        } else if (m_fontHeader->m_glyphs[mid].m_charCode > charCode) {
            high = mid;
        }
    } while (m_fontHeader->m_glyphs[mid].m_charCode != charCode);
    return mid;
}

// FUNCTION: DRIVER 0x0071AF90
int32_t GameResFont::FindKerningIndex(int32_t glyphIndex, uint16_t nextChar) const {
    int32_t low = 0;
    int32_t high = m_fontHeader->m_glyphs[glyphIndex].m_kerningCount;
    int32_t prevMid = -1;
    int32_t mid;
    do {
        mid = low + (high - low) / 2;
        if (high == low || prevMid == mid) {
            return -1;
        }
        prevMid = mid;
        if (m_fontHeader->m_glyphs[glyphIndex].m_kerningPairs[mid].m_nextChar < nextChar) {
            low = mid;
        } else if (m_fontHeader->m_glyphs[glyphIndex].m_kerningPairs[mid].m_nextChar > nextChar) {
            high = mid;
        }
    } while (m_fontHeader->m_glyphs[glyphIndex].m_kerningPairs[mid].m_nextChar != nextChar);
    return mid;
}

// FUNCTION: DRIVER 0x0071A360
uint32_t MmDkAxisThresholdEval::IsPressed() {
    if (m_button->IsPressed() || m_axis->GetValue() > m_threshold) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00714480
void MmDkDisplay::SaveActiveTextureUid() {
    m_savedTextureUid = m_activeTextureUid;
}

// FUNCTION: DRIVER 0x00714A60
void MmDkDisplay::SetCustomFlag90(bool8_t value) {
    m_customFlag90 = value;
}

// FUNCTION: DRIVER 0x00714A70
void MmDkDisplay::SetCustomParam94(uint32_t value) {
    m_customParam94 = value;
}

// PC 1.04 zero-filled storage.
// Registration at 0x00B24757 packs a hierarchy depth and class path here.
uint32_t g_MmDk_RuntimeContext = 0; // 0x016E51D0
uint32_t g_MmDkClassId_016E51E0 = 0; // 0x016E51E0
uint32_t g_MmDkClassId_016E51E8 = 0; // 0x016E51E8
uint32_t g_MmDkClassId_016E51F0 = 0; // 0x016E51F0
uint32_t g_MmDkClassId_016E5218 = 0; // 0x016E5218
void *g_MmDkMathInstance = 0; // 0x016E5314
int32_t g_MmDkDisplayWidth = 0; // 0x016E5378
int32_t g_MmDkDisplayHeight = 0; // 0x016E537C

// FUNCTION: DRIVER 0x00714150
int32_t MmDkDisplay_GetScreenWidth() {
    return g_MmDkDisplayWidth;
}

// FUNCTION: DRIVER 0x00714160
int32_t MmDkDisplay_GetScreenHeight() {
    return g_MmDkDisplayHeight;
}

// FUNCTION: DRIVER 0x0071D340
uint32_t MmDk_GetClassId_016E51E0() {
    return g_MmDkClassId_016E51E0;
}

// FUNCTION: DRIVER 0x0071E000
uint32_t MmDk_GetClassId_016E5218() {
    return g_MmDkClassId_016E5218;
}

// FUNCTION: DRIVER 0x0071E050
uint32_t MmDk_GetClassId_016E51F0() {
    return g_MmDkClassId_016E51F0;
}

// FUNCTION: DRIVER 0x00720C90
uint32_t MmDk_GetClassId_016E51E8() {
    return g_MmDkClassId_016E51E8;
}

// FUNCTION: DRIVER 0x0071DF20
void *MmDk_GetMathInstance() {
    return g_MmDkMathInstance;
}

// FUNCTION: DRIVER 0x0071A330
uint32_t MmDkIInput::GetRepeatIntervalMs() const {
    return 120;
}

// FUNCTION: DRIVER 0x0071A340
uint32_t MmDkIInput::GetRepeatDelayMs() const {
    return 500;
}

// FUNCTION: DRIVER 0x0071A350
uint32_t MmDkIInput::GetLongPressDelayMs() const {
    return 2000;
}

// FUNCTION: DRIVER 0x0071D330
void MmDkHandle::Assign(const MmDkHandle *other) {
    m_value = other->m_value;
}

// FUNCTION: DRIVER 0x007194C0
uint32_t MenuInput::GetActionState(const MenuInputContext *context, uint32_t action, int32_t player) const {
    if (context && context->m_active && player < 2 && action < 43)
        return m_actions[static_cast<uint32_t>(player) * 43 + action].m_state;
    return 0;
}

// FUNCTION: DRIVER 0x007150F0 SIZE 146
void MmDkDisplay::GetViewportResolution(int32_t *out) {
    out[0] = 1280;
    out[1] = 720;
    out[2] = 32;
    if (active_viewport) {
        MmDkViewportResult result;
        out[0] = int(out[0] * active_viewport->vtable->GetScale(active_viewport, &result, 0)->scale->x);
        out[1] = int(out[1] * active_viewport->vtable->GetScale(active_viewport, &result, 0)->scale->y);
    }
    inverse_width = 1.0f / out[0];
    inverse_base_height = 1.0f / 720.0f;
}

// FUNCTION: DRIVER 0x0071AD20 SIZE 7
uint32_t GameResFont::GetHeaderWord08() const {
    return m_fontHeader->m_words08[0];
}

// FUNCTION: DRIVER 0x0071AD50 SIZE 7
uint32_t GameResFont::GetHeaderWord0C() const {
    return m_fontHeader->m_words08[1];
}

// FUNCTION: DRIVER 0x0071AD80 SIZE 9
uint32_t GameResFont::GetHeaderWord10(uint32_t) const {
    return m_fontHeader->m_words08[2];
}

// FUNCTION: DRIVER 0x0071ADB0 SIZE 7
uint32_t GameResFont::GetHeaderWord14() const {
    return m_fontHeader->m_words08[3];
}

// FUNCTION: DRIVER 0x0071ADE0 SIZE 7
uint32_t GameResFont::GetHeaderWord18() const {
    return m_fontHeader->m_words08[4];
}

// FUNCTION: DRIVER 0x0071AE10 SIZE 7
uint32_t GameResFont::GetHeaderWord1C() const {
    return m_fontHeader->m_words08[5];
}

// FUNCTION: DRIVER 0x0071AE40 SIZE 7
uint32_t GameResFont::GetHeaderWord20() const {
    return m_fontHeader->m_words08[6];
}

// FUNCTION: DRIVER 0x0071AE70 SIZE 7
uint32_t GameResFont::GetHeaderWord24() const {
    return m_fontHeader->m_words08[7];
}

// FUNCTION: DRIVER 0x0071AEA0 SIZE 6
uint32_t GameResFont::GetHeaderWord00() const {
    return m_fontHeader->m_word00;
}

// FUNCTION: DRIVER 0x0071B020 SIZE 7
int32_t GameResFont::GetGlyphCount() const {
    return m_fontHeader->m_glyphCount;
}

// FUNCTION: DRIVER 0x00714100
uint32_t MmDkColor32::GetA() const {
    return m_a;
}

// FUNCTION: DRIVER 0x00714110
uint32_t MmDkColor32::GetR() const {
    return m_r;
}

// FUNCTION: DRIVER 0x00714120
uint32_t MmDkColor32::GetG() const {
    return m_g;
}

// FUNCTION: DRIVER 0x00714130
uint32_t MmDkColor32::GetB() const {
    return m_b;
}

// FUNCTION: DRIVER 0x00495700
MmDkColor32::MmDkColor32(uint8_t a, uint8_t r, uint8_t g, uint8_t b) {
    m_a = a;
    m_r = r;
    m_g = g;
    m_b = b;
}

// FUNCTION: DRIVER 0x006D6D20
void * __cdecl MmDk_DynamicCast_ObjectType(MmDkRttiObject *mmdkObj) {
    if (mmdkObj != 0 && mmdkObj->IsAInline(g_MmDk_RuntimeContext)) {
        return mmdkObj;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007143B0
MmDkViewportHandle MmDkDisplay::GetViewport2D() const {
    return MmDkViewportHandle(m_viewport2D);
}

// FUNCTION: DRIVER 0x0071D310
int32_t MmDkHandle::Equals(const MmDkHandle *other) const {
    return (m_value == other->m_value) ? 1 : 0;
}

// FUNCTION: DRIVER 0x00720980
void * __cdecl MmDk_DynamicCast_016E5218(MmDkRttiObject *obj) {
    if (obj != 0 && obj->IsAInline(g_MmDkClassId_016E5218)) {
        return obj;
    }
    return 0;
}

// FUNCTION: DRIVER 0x007209D0
void * __cdecl MmDk_DynamicCast_016E51F0(MmDkRttiObject *obj) {
    if (obj != 0 && obj->IsAInline(g_MmDkClassId_016E51F0)) {
        return obj;
    }
    return 0;
}
