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
