#include "network/SlrrTable.h"
#include "ui/UiTextAndAtlas.h"

// FUNCTION: DRIVER 0x00723170
UiTextCacheEntry::UiTextCacheEntry(
    uint32_t textHash,
    uint32_t fontHash,
    uint32_t key1,
    uint32_t key2,
    float wrapWidth,
    float wrapHeight,
    int32_t frameNum)
    : m_textHash(textHash)
    , m_key1(key1)
    , m_key2(key2)
    , m_wrapWidth(wrapWidth)
    , m_wrapHeight(wrapHeight)
    , m_lineVec()
    , m_glyphVec()
    , m_layoutMetrics()
    , m_lastUsedFrame(frameNum)
    , m_overflowed(0)
    , m_fontHash(fontHash)
{
}

// FUNCTION: DRIVER 0x00724700
void UiTextDrawParams::GetEffectiveWrapBox(float *outMaxW, float *outMaxH) const {
    if (m_hasWrapBox != 0) {
        *outMaxW = m_wrapBounds.x;
        *outMaxH = m_wrapBounds.y;
        if (m_horizontalAlign == 3 && m_scaleWidthFlag != 0 && m_boxScaleX > 0.0f) {
            *outMaxW /= m_boxScaleX;
        }
        if (m_scaleHeightFlag != 0 && m_boxScaleY > 0.0f) {
            *outMaxH /= m_boxScaleY;
        }
    } else {
        *outMaxW = FLT_MAX;
        *outMaxH = FLT_MAX;
    }
}

// FUNCTION: DRIVER 0x00724850
UiTextStringRef::UiTextStringRef(const char *asciiStr) {
    m_ascii = asciiStr;
    m_utf16 = 0;
    uint32_t len = 0;
    if (asciiStr != 0) {
        uint8_t mask = 0;
        uint8_t ch;
        do {
            ch = static_cast<uint8_t>(asciiStr[len]);
            ++len;
            mask |= ch;
        } while (ch != 0);
        if (mask <= 0x20u) {
            len = 0;
        }
    }
    m_length = len;
    m_hash = Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(asciiStr), len, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x007248A0
UiTextStringRef::UiTextStringRef(const uint16_t *utf16Str) {
    m_ascii = 0;
    m_utf16 = utf16Str;
    uint32_t len = 0;
    if (utf16Str != 0) {
        uint16_t mask = 0;
        uint16_t ch;
        do {
            ch = utf16Str[len];
            ++len;
            mask = static_cast<uint16_t>(mask | ch);
        } while (ch != 0);
        if (mask <= 0x20u) {
            len = 0;
        }
    }
    m_length = len;
    m_hash = Hash_ComputeCrc32(reinterpret_cast<const uint8_t *>(utf16Str), len * 2u, 0xFFFFFFFFu);
}

// FUNCTION: DRIVER 0x00726D80
UiTextCacheEntry *UiTextLayoutCache::FindEntry(
    uint32_t textHash,
    uint32_t fontHash,
    uint32_t key1,
    uint32_t key2,
    float wrapWidth,
    float wrapHeight)
{
    UiTextCacheEntry *end = m_entryVec.End();
    for (UiTextCacheEntry *it = m_entryVec.Begin(); it != end; ++it) {
        if (it->m_textHash == textHash &&
            it->m_fontHash == fontHash &&
            it->m_key1 == key1 &&
            it->m_key2 == key2 &&
            it->m_wrapWidth == wrapWidth &&
            it->m_wrapHeight == wrapHeight) {
            return it;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00726E70
bool UiTextCacheEntry::PushGlyph(const UiPositionedGlyph &glyph) {
    if (m_glyphVec.m_count != 128) {
        m_glyphVec.PushBack(glyph);
        return true;
    }
    m_overflowed = 1;
    return false;
}

// FUNCTION: DRIVER 0x00726EC0
bool UiTextCacheEntry::PushLine(const UiTextLine &line) {
    if (m_lineVec.m_count != 10) {
        m_lineVec.PushBack(line);
        return true;
    }
    m_overflowed = 1;
    return false;
}

// FUNCTION: DRIVER 0x007284F0
void __cdecl UiQuad_Transform2DVertices(
    UiQuadFloat4 *outX,
    UiQuadFloat4 *outY,
    UiQuadFloat4 x,
    UiQuadFloat4 y,
    const MmDkMatrix2D *xform)
{
    UiQuadFloat4 scaledX = UiQuadFloat4::Mul(x, UiQuadFloat4::Splat(xform->sx));
    UiQuadFloat4 scaledY = UiQuadFloat4::Mul(y, UiQuadFloat4::Splat(xform->sy));
    *outX = UiQuadFloat4::Add(
        UiQuadFloat4::Mul(scaledX, UiQuadFloat4::Splat(xform->m00)),
        UiQuadFloat4::Add(
            UiQuadFloat4::Mul(scaledY, UiQuadFloat4::Splat(xform->m01)),
            UiQuadFloat4::Splat(xform->tx)));
    *outY = UiQuadFloat4::Add(
        UiQuadFloat4::Mul(scaledX, UiQuadFloat4::Splat(xform->m10)),
        UiQuadFloat4::Add(
            UiQuadFloat4::Mul(scaledY, UiQuadFloat4::Splat(xform->m11)),
            UiQuadFloat4::Splat(xform->ty)));
}

static inline uint32_t AtlasBucketIndex(AtlasUid uid) {
    uint32_t h = (uid.low << 4) | uid.high;
    return h - (h / 307u) * 307u;
}

static inline UiTextureAtlasHashMap::Iterator FindAtlasIter(const UiTextureAtlasHashMap &map, const AtlasUid &uid) {
    uint32_t bucket = AtlasBucketIndex(uid);
    AtlasHashNode *node = map.m_index.m_buckets[bucket];
    if (node != 0) {
        do {
            if (node->kv.key.high == uid.high && node->kv.key.low == uid.low) {
                break;
            }
            node = node->nextBucket;
        } while (node != 0);
    }
    UiTextureAtlasHashMap::Iterator it;
    it.m_node = node;
    return it;
}

static inline AtlasEntry *FindAtlasEntry(UiTextureAtlasHashMap &map, const AtlasUid &uid) {
    UiTextureAtlasHashMap::Iterator it = FindAtlasIter(map, uid);
    if (it.m_node != 0) {
        return &it.m_node->kv.value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00728980
bool8_t UiTextureAtlasCacheOps::RegisterAtlasPage(
    AtlasPageHeader header,
    const AtlasUidArray *uidArray)
{
    bool8_t linked = 0;
    AtlasPageDesc desc;
    memcpy(&desc.m_alignAndData0, &header.m_uidLo, 8);
    desc.m_data08[0] = header.m_param3;
    desc.m_data08[1] = header.m_param4;
    desc.m_data08[2] = uidArray->m_count;
    desc.m_refCount = 0;
    desc.m_pad18 = 0;
    desc.m_dirtyFlag = 0;
    m_pageList.PushFront(desc);

    AtlasPageDesc *inserted = &static_cast<UiTextureAtlasPageList::Node *>(m_pageList.sentinel.prev)->value;
    const AtlasUid *it = uidArray->m_data;
    const AtlasUid *end = it + uidArray->m_count;
    for (; it != end; ++it) {
        UiTextureAtlasHashMap::Iterator found = FindAtlasIter(m_hashMap, *it);
        if (found.m_node != 0) {
            AtlasEntry *entry = &found.m_node->kv.value;
            AtlasPageDesc **slot = entry->m_pages + entry->m_pageCount;
            if (slot != 0) {
                *slot = inserted;
            }
            ++entry->m_pageCount;
            linked = 1;
        }
    }
    return linked;
}

struct EmptyAtlasEntry : public AtlasEntry {
    EmptyAtlasEntry() {
        m_pageCount = 0;
        m_texture = 0;
        m_field94 = 0;
        m_field98 = 0;
        m_age = 0;
        uint8_t zero = 0;
        memcpy(&m_fieldA0, &zero, 1);
    }
};
DSF_LAYOUT_ASSERT(sizeof(EmptyAtlasEntry) == sizeof(AtlasEntry), EmptyAtlasEntry_size);

struct AtlasKeyValueBox : public AtlasKeyValue {
    AtlasKeyValueBox(const AtlasUid &k, const AtlasEntry &v) {
        key = k;
        value = v;
    }
};
DSF_LAYOUT_ASSERT(sizeof(AtlasKeyValueBox) == sizeof(AtlasKeyValue), AtlasKeyValueBox_size);

static __forceinline AtlasHashNode *InsertAtlasEntry(
    UiTextureAtlasHashMap *map,
    AtlasHashNode **bucketHead,
    const AtlasKeyValue &kv)
{
    AtlasHashNode *newNode = map->AllocNode(&kv);
    if (*bucketHead != 0) {
        newNode->nextAll = (*bucketHead)->nextAll;
        newNode->nextBucket = (*bucketHead)->nextBucket;
        (*bucketHead)->nextAll = newNode;
        (*bucketHead)->nextBucket = newNode;
    } else {
        newNode->nextAll = map->m_index.m_headAll;
        newNode->nextBucket = 0;
        *bucketHead = newNode;
        map->m_index.m_headAll = newNode;
    }
    return newNode;
}

// FUNCTION: DRIVER 0x00729290
AtlasEntry *UiTextureAtlasHashMapOps::FindOrInsert(const AtlasUid *uid) {
    uint32_t bucket = AtlasBucketIndex(*uid);
    AtlasHashNode **bucketHead = &m_index.m_buckets[bucket];
    for (AtlasHashNode *node = *bucketHead; node != 0; node = node->nextBucket) {
        if (node->kv.key.high == uid->high && node->kv.key.low == uid->low) {
            return &node->kv.value;
        }
    }
    AtlasHashNode *newNode = InsertAtlasEntry(this, bucketHead, AtlasKeyValueBox(*uid, EmptyAtlasEntry()));
    return &newNode->kv.value;
}

// FUNCTION: DRIVER 0x007101B0
void __cdecl UiText_FormatLocalizedVariadic(uint16_t *outBuf, int32_t maxChars, const char *oasisId, ...) {
    va_list args;
    va_start(args, oasisId);
    UiText_FormatLocalized(outBuf, maxChars, oasisId, args);
    va_end(args);
}

// FUNCTION: DRIVER 0x007144B0
void MmDkQuadBatch2D::AppendQuad(const MmDkQuadVertex2D *quadVerts) {
    MmDkQuadVertex2D *dst = m_vertices + m_vertexCount;
    float ox = m_offsetX;
    float oy = m_offsetY;
    const MmDkQuadVertex2D *src = quadVerts;

    dst->x = src->x + ox;
    dst->y = src->y + oy;
    dst->z = src->z;
    dst->rhw = src->rhw;
    dst->color = src->color;
    dst->u = src->u;
    dst->v = src->v;
    ++dst;
    ++src;

    dst->x = src->x + ox;
    dst->y = src->y + oy;
    dst->z = src->z;
    dst->rhw = src->rhw;
    dst->color = src->color;
    dst->u = src->u;
    dst->v = src->v;
    ++dst;
    ++src;

    dst->x = src->x + ox;
    dst->y = src->y + oy;
    dst->z = src->z;
    dst->rhw = src->rhw;
    dst->color = src->color;
    dst->u = src->u;
    dst->v = src->v;
    ++dst;
    ++src;

    dst->x = src->x + ox;
    dst->y = src->y + oy;
    dst->z = src->z;
    dst->rhw = src->rhw;
    dst->color = src->color;
    dst->u = src->u;
    dst->v = src->v;

    m_vertexCount += 4;
}

// FUNCTION: DRIVER 0x00715D30
void MmDkQuadBatch2D::TrackAtlasPageUid(MmDkAtlasUid uid) {
    MmDkAtlasUid *end = m_atlasPageUids.End();
    MmDkAtlasUid *it = m_atlasPageUids.Begin();
    while (it != end && *it != uid) {
        ++it;
    }
    if (it == m_atlasPageUids.End()) {
        m_atlasPageUids.PushBack(uid);
    }
}

// FUNCTION: DRIVER 0x00726F20
void UiTextCacheEntry::ResetBuffers() {
    m_glyphVec.m_count = 0;
    m_lineVec.m_count = 0;
}

// FUNCTION: DRIVER 0x00726F30
void UiTextLayoutCache::Clear() {
    m_entryVec.m_count = 0;
}

// FUNCTION: DRIVER 0x008356E0
SlrrTable::SlrrTable() : m_headerPtr(0), m_entriesPtr(0), m_stringDataPtr(0) {}

// FUNCTION: DRIVER 0x008356F0
SlrrTable::~SlrrTable() {}

// FUNCTION: DRIVER 0x008357D0
void SlrrTable::Reset() {
    m_stringDataPtr = 0;
    m_entriesPtr = 0;
    m_headerPtr = 0;
}

// FUNCTION: DRIVER 0x00835890
const uint8_t *SlrrTable::FindById(uint32_t id) const {
    const uint8_t *data;
    if (m_headerPtr && m_entriesPtr && (data = m_stringDataPtr) != 0) {
        SlrrEntry *entry = BinarySearchEntry(id);
        if (entry) return data + entry->m_stringOffset;
    }
    return 0;
}
