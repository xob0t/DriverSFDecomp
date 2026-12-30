#ifndef DSF_UI_TEXT_AND_ATLAS_H
#define DSF_UI_TEXT_AND_ATLAS_H

#include "ui/MmDkMath.h"
#include "ui/MmDkUiHelpers.h"
#include "ui/UiFontDialog.h"
#include "ui/UiTextFormat.h"
#include "common/HashCrc32.h"
#include <float.h>

struct UiPositionedGlyph {
    uint32_t m_word0; // +0x00
    uint32_t m_word1; // +0x04
};

struct UiTextLine {
    uint32_t m_words[5]; // +0x00..+0x13 (0x14 bytes)
};

template <typename T, int Capacity>
struct InitFixedVector {
    T        m_data[Capacity];
    uint32_t m_count;

    InitFixedVector() : m_count(0) {}

    T *Begin() { return m_data; }
    T *End() { return m_data + m_count; }

    void PushBack(const T &val) {
        T *slot = m_data + m_count;
        if (slot != 0) {
            new (slot) T(val);
        }
        ++m_count;
    }
};

struct UiTextMetricsPod {
    float    m_width;     // +0x00
    float    m_height;    // +0x04
    float    m_minX;      // +0x08
    float    m_minY;      // +0x0C
    float    m_maxY;      // +0x10
    uint32_t m_lineCount; // +0x14
    uint32_t m_charCount; // +0x18
    uint32_t m_field1C;   // +0x1C
    uint32_t m_field20;   // +0x20

    UiTextMetricsPod()
        : m_width(0.0f)
        , m_height(0.0f)
        , m_minX(0.0f)
        , m_minY(0.0f)
        , m_maxY(0.0f)
        , m_lineCount(0)
        , m_charCount(0)
        , m_field1C(0)
        , m_field20(0)
    {}
};

struct UiTextCacheEntry {
    uint32_t                                m_textHash;      // +0x000
    uint32_t                                m_key1;          // +0x004
    uint32_t                                m_key2;          // +0x008
    float                                   m_wrapWidth;     // +0x00C
    float                                   m_wrapHeight;    // +0x010
    InitFixedVector<UiTextLine, 10>         m_lineVec;       // +0x014..+0x0DF
    InitFixedVector<UiPositionedGlyph, 128> m_glyphVec;      // +0x0E0..+0x4E3
    UiTextMetricsPod                        m_layoutMetrics; // +0x4E4..+0x507
    int32_t                                 m_lastUsedFrame; // +0x508
    uint32_t                                m_overflowed;    // +0x50C
    uint32_t                                m_fontHash;      // +0x510

    UiTextCacheEntry() {}
    UiTextCacheEntry(
        uint32_t textHash,
        uint32_t fontHash,
        uint32_t key1,
        uint32_t key2,
        float wrapWidth,
        float wrapHeight,
        int32_t frameNum);

    void ResetBuffers();
    bool PushGlyph(const UiPositionedGlyph &glyph);
    bool PushLine(const UiTextLine &line);
};

struct UiTextLayoutCache {
    FixedVector<UiTextCacheEntry, 128> m_entryVec; // +0x00000..+0x28A03

    void Clear();
    UiTextCacheEntry *FindEntry(
        uint32_t textHash,
        uint32_t fontHash,
        uint32_t key1,
        uint32_t key2,
        float wrapWidth,
        float wrapHeight);
};

struct UiTextDrawParams {
    uint8_t  m_pad00[0x88];
    MmDkVec2 m_wrapBounds;      // +0x88..+0x8F
    uint8_t  m_pad90[0x08];
    uint32_t m_horizontalAlign; // +0x98
    uint8_t  m_pad9C[0x08];
    float    m_boxScaleX;       // +0xA4
    float    m_boxScaleY;       // +0xA8
    uint32_t m_scaleWidthFlag;  // +0xAC
    uint32_t m_scaleHeightFlag; // +0xB0
    uint8_t  m_padB4[0x08];
    bool8_t  m_hasWrapBox;      // +0xBC

    void GetEffectiveWrapBox(float *outMaxW, float *outMaxH) const;
};

struct UiTextStringRef {
    const char     *m_ascii;  // +0x00
    const uint16_t *m_utf16;  // +0x04
    uint32_t        m_length; // +0x08
    uint32_t        m_hash;   // +0x0C

    explicit UiTextStringRef(const char *asciiStr);
    explicit UiTextStringRef(const uint16_t *utf16Str);
};

struct UiQuadFloat4 {
    float x;
    float y;
    float z;
    float w;

    UiQuadFloat4() {}
    UiQuadFloat4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}

    static inline UiQuadFloat4 Splat(float s) {
        return UiQuadFloat4(s, s, s, s);
    }

    static inline UiQuadFloat4 Mul(const UiQuadFloat4 &a, const UiQuadFloat4 &b) {
        return UiQuadFloat4(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
    }

    static inline UiQuadFloat4 Add(const UiQuadFloat4 &a, const UiQuadFloat4 &b) {
        return UiQuadFloat4(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
    }
};

void __cdecl UiQuad_Transform2DVertices(
    UiQuadFloat4 *outX,
    UiQuadFloat4 *outY,
    UiQuadFloat4 x,
    UiQuadFloat4 y,
    const MmDkMatrix2D *xform);

typedef FixedVector<AtlasUid, 128> AtlasUidArray;

struct AtlasPageHeader {
    uint32_t m_uidLo;  // +0x00
    uint32_t m_uidHi;  // +0x04
    uint32_t m_param3; // +0x08
    uint32_t m_param4; // +0x0C
};
DSF_LAYOUT_ASSERT(sizeof(AtlasPageHeader) == 0x10, AtlasPageHeader_size);

class UiTextureAtlasCacheOps : public UiTextureAtlasCache {
public:
    bool8_t RegisterAtlasPage(
        AtlasPageHeader header,
        const AtlasUidArray *uidArray);
};

struct UiTextureAtlasHashMapOps : public UiTextureAtlasHashMap {
    AtlasEntry *FindOrInsert(const AtlasUid *uid);
};

DSF_LAYOUT_ASSERT(sizeof(UiTextMetricsPod) == sizeof(UiTextMetrics), UiTextMetricsPod_size);
DSF_LAYOUT_ASSERT(sizeof(UiPositionedGlyph) == 0x08, UiPositionedGlyph_size);
DSF_LAYOUT_ASSERT(sizeof(UiTextLine) == 0x14, UiTextLine_size);
DSF_LAYOUT_ASSERT(sizeof(UiTextCacheEntry) == 0x514, UiTextCacheEntry_size);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_lineVec) == 0x014, UiTextCacheEntry_lineVec);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_glyphVec) == 0x0E0, UiTextCacheEntry_glyphVec);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_layoutMetrics) == 0x4E4, UiTextCacheEntry_layoutMetrics);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_lastUsedFrame) == 0x508, UiTextCacheEntry_frame);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_overflowed) == 0x50C, UiTextCacheEntry_overflowed);
DSF_LAYOUT_ASSERT(offsetof(UiTextCacheEntry, m_fontHash) == 0x510, UiTextCacheEntry_fontHash);

DSF_LAYOUT_ASSERT(sizeof(UiTextLayoutCache) == 0x28A04, UiTextLayoutCache_size);
DSF_LAYOUT_ASSERT(offsetof(UiTextLayoutCache, m_entryVec) == 0x00, UiTextLayoutCache_entryVec);

DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_wrapBounds) == 0x88, UiTextDrawParams_wrapBounds);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_horizontalAlign) == 0x98, UiTextDrawParams_hAlign);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_boxScaleX) == 0xA4, UiTextDrawParams_boxScaleX);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_boxScaleY) == 0xA8, UiTextDrawParams_boxScaleY);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_scaleWidthFlag) == 0xAC, UiTextDrawParams_scaleWFlag);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_scaleHeightFlag) == 0xB0, UiTextDrawParams_scaleHFlag);
DSF_LAYOUT_ASSERT(offsetof(UiTextDrawParams, m_hasWrapBox) == 0xBC, UiTextDrawParams_hasWrapBox);

DSF_LAYOUT_ASSERT(sizeof(UiTextStringRef) == 0x10, UiTextStringRef_size);
DSF_LAYOUT_ASSERT(sizeof(UiQuadFloat4) == 0x10, UiQuadFloat4_size);
DSF_LAYOUT_ASSERT(sizeof(AtlasUidArray) == 0x404, AtlasUidArray_size);
DSF_LAYOUT_ASSERT(sizeof(UiTextureAtlasCacheOps) == sizeof(UiTextureAtlasCache), UiTextureAtlasCacheOps_size);
DSF_LAYOUT_ASSERT(sizeof(UiTextureAtlasHashMapOps) == sizeof(UiTextureAtlasHashMap), UiTextureAtlasHashMapOps_size);


// =========================================================================
// MmDkQuadBatch2D
// =========================================================================

struct MmDkQuadVertex2D {
    float    x;     // +0x00
    float    y;     // +0x04
    float    z;     // +0x08
    float    rhw;   // +0x0C
    uint32_t color; // +0x10
    float    u;     // +0x14
    float    v;     // +0x18
};

struct MmDkAtlasUid {
    uint32_t low;  // +0x00
    uint32_t high; // +0x04

    bool operator==(const MmDkAtlasUid &rhs) const {
        return high == rhs.high && low == rhs.low;
    }
    bool operator!=(const MmDkAtlasUid &rhs) const {
        return !(*this == rhs);
    }
};

struct MmDkAtlasUidList {
    MmDkAtlasUid m_entries[128]; // +0x000..+0x3FF
    uint32_t     m_count;        // +0x400

    MmDkAtlasUidList() : m_count(0) {}

    MmDkAtlasUid *Begin() { return m_entries; }
    MmDkAtlasUid *End() { return m_entries + m_count; }

    void PushBack(const MmDkAtlasUid &uid) {
        MmDkAtlasUid *slot = m_entries + m_count;
        if (slot != 0) {
            new (slot) MmDkAtlasUid(uid);
        }
        ++m_count;
    }
};

class MmDkQuadBatch2D {
public:
    void            *m_vftable;        // +0x0000
    MmDkQuadVertex2D m_vertices[512];  // +0x0004..+0x3803
    uint32_t         m_vertexCount;    // +0x3804
    float            m_scaleX;         // +0x3808
    float            m_scaleY;         // +0x380C
    float            m_offsetX;        // +0x3810
    float            m_offsetY;        // +0x3814
    Mat44f           m_transform;      // +0x3818..+0x3857
    uint32_t         m_field3858;      // +0x3858
    MmDkAtlasUidList m_atlasPageUids;  // +0x385C..+0x3C5F

    void AppendQuad(const MmDkQuadVertex2D *quadVerts);
    void TrackAtlasPageUid(MmDkAtlasUid uid);
};

DSF_LAYOUT_ASSERT(sizeof(MmDkQuadVertex2D) == 0x1C, MmDkQuadVertex2D_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadVertex2D, color) == 0x10, MmDkQuadVertex2D_color);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadVertex2D, v) == 0x18, MmDkQuadVertex2D_v);
DSF_LAYOUT_ASSERT(sizeof(MmDkAtlasUid) == 0x08, MmDkAtlasUid_size);
DSF_LAYOUT_ASSERT(sizeof(MmDkAtlasUidList) == 0x404, MmDkAtlasUidList_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkAtlasUidList, m_count) == 0x400, MmDkAtlasUidList_count);
DSF_LAYOUT_ASSERT(sizeof(MmDkQuadBatch2D) == 0x3C60, MmDkQuadBatch2D_size);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadBatch2D, m_vertices) == 0x0004, MmDkQuadBatch2D_vertices);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadBatch2D, m_vertexCount) == 0x3804, MmDkQuadBatch2D_vertexCount);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadBatch2D, m_offsetX) == 0x3810, MmDkQuadBatch2D_offsetX);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadBatch2D, m_transform) == 0x3818, MmDkQuadBatch2D_transform);
DSF_LAYOUT_ASSERT(offsetof(MmDkQuadBatch2D, m_atlasPageUids) == 0x385C, MmDkQuadBatch2D_atlasPageUids);

#endif // DSF_UI_TEXT_AND_ATLAS_H
