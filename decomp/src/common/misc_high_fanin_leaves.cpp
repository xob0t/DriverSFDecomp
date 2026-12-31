#include "common/MiscHighFaninLeaves.h"

#pragma comment(linker, "/alternatename:?ClassFactory_GetClassInfo@@YAPAXH@Z=?ClassFactory_GetClassInfo@@YAPBDI@Z")
#pragma comment(linker, "/alternatename:?ClassFactory_GetClassInfo@@YAPAXI@Z=?ClassFactory_GetClassInfo@@YAPBDI@Z")
#pragma comment(linker, "/alternatename:?ClassFactory_GetClassInfo@@YAPBDH@Z=?ClassFactory_GetClassInfo@@YAPBDI@Z")
#pragma comment(linker, "/alternatename:?Pool24_Alloc@PropModelLookupMap@@QAEPAUPropModelLookupNode@@ABUPropModelLookupEntry@@@Z=?Alloc@UidHashPool@@QAEPAUUidHashNode@@PBUUidHashKeyVal@@@Z")
#pragma comment(linker, "/alternatename:?AllocNode@CutsceneResourcePool32@@QAEPAUCutsceneResourceNode@@ABUCutsceneResourcePair@@@Z=?AllocNode@?$ReplayFixedHashMap@II$0DAA@$0DAB@@@QAEPAU?$FixedHashNode@II@@ABU?$FixedHashPair@II@@@Z")
#pragma comment(linker, "/alternatename:?AllocPairNode16@FelonySpawnModelAttrSet@@QAEPAUAttrHashNode@@PBUAttrPair@@@Z=?AllocNode@?$ReplayFixedHashMap@II$0DAA@$0DAB@@@QAEPAU?$FixedHashNode@II@@ABU?$FixedHashPair@II@@@Z")
#pragma comment(linker, "/alternatename:?AllocPairNode16@PinnedRoadMap@@QAEPAUPinnedRoadNode@@PBUPinnedRoadPair@@@Z=?AllocNode@?$ReplayFixedHashMap@II$0DAA@$0DAB@@@QAEPAU?$FixedHashNode@II@@ABU?$FixedHashPair@II@@@Z")

// ============================================================================
// GridCellPair_MedianOf3ByDistSq (0x00773220)
// ============================================================================
static __forceinline void SwapGridCellPair(GridCellPair &a, GridCellPair &b) {
    std::pair<int32_t, int32_t> &pa = reinterpret_cast<std::pair<int32_t, int32_t> &>(a);
    std::pair<int32_t, int32_t> &pb = reinterpret_cast<std::pair<int32_t, int32_t> &>(b);
    std::swap(pa, pb);
}

// FUNCTION: DRIVER 0x00773220
void __cdecl GridCellPair_MedianOf3ByDistSq(
    GridCellPairIter first,
    GridCellPairIter mid,
    GridCellPairIter last,
    GridCellDistSqPred pred)
{
    if (pred(*mid, *first)) {
        SwapGridCellPair(*mid, *first);
    }
    if (pred(*last, *mid)) {
        SwapGridCellPair(*last, *mid);
    }
    if (pred(*mid, *first)) {
        SwapGridCellPair(*mid, *first);
    }
}

// ============================================================================
// UidHashPool::Alloc (0x008CCAA0)
// ============================================================================
// FUNCTION: DRIVER 0x008CCAA0
UidHashNode *UidHashPool::Alloc(const UidHashKeyVal *kv) {
    UidHashNode *node = free_head;
    if (free_count != 0) {
        UidHashNode *nextFree = node->bucket_next;
        void *payload = &node->key;
        if (payload != 0) {
            new (payload) UidHashKeyVal(*kv);
        }
        --free_count;
        ++active_count;
        free_head = nextFree;
        return node;
    }
    void *payload = &node->key;
    if (payload != 0) {
        new (payload) UidHashKeyVal(*kv);
    }
    ++free_head;
    ++active_count;
    return node;
}

// ============================================================================
// CameraRegistry::Remove (0x005A8C70)
// ============================================================================
// FUNCTION: DRIVER 0x005A8C70
bool8_t CameraRegistry::Remove(ICameraRenderListener *listener) {
    ICameraRenderListener **it = std::find(m_entries, m_entries + m_count, listener);
    if (it != m_entries + m_count) {
        ICameraRenderListener **end = m_entries + m_count;
        ICameraRenderListener **dst = it;
        ICameraRenderListener **src = it + 1;
        for (; src != end; ++src, ++dst) {
            *dst = *src;
        }
        --m_count;
        return 1;
    }
    return 0;
}

// ============================================================================
// ReplayFixedHashMap<uint32_t, uint32_t, 768, 769>::AllocNode (0x0073B4A0)
// ============================================================================
// FUNCTION: DRIVER 0x0073B4A0
template <>
FixedHashNode<uint32_t, uint32_t> *
ReplayFixedHashMap<uint32_t, uint32_t, 768, 769>::AllocNode(const FixedHashPair<uint32_t, uint32_t> &val) {
    Node *node = static_cast<Node *>(m_poolFreeHead);
    if (m_poolFreeCount != 0) {
        Node *nextFree = node->m_bucketNext;
        void *payload = &node->m_entry;
        if (payload != 0) {
            new (payload) ValuePair(val);
        }
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    void *payload = &node->m_entry;
    if (payload != 0) {
        new (payload) ValuePair(val);
    }
    Node *curFree = static_cast<Node *>(m_poolFreeHead);
    ++curFree;
    m_poolFreeHead = curFree;
    ++m_activeCount;
    return node;
}

// ============================================================================
// LaneTrackData::~LaneTrackData (0x008EF260)
// ============================================================================
// FUNCTION: DRIVER 0x008EF260
LaneTrackData::~LaneTrackData() {
}

// ============================================================================
// InputControlSlot::IsPressed (0x00863100)
// ============================================================================
// FUNCTION: DRIVER 0x00863100
bool InputControlSlot::IsPressed() {
    return m_enabled != 0 && m_latched == 0 && 0.0f != m_value;
}

// ============================================================================
// ZapAutoPilot::~ZapAutoPilot (0x007AF380)
// ============================================================================
// FUNCTION: DRIVER 0x007AF380
ZapAutoPilot::~ZapAutoPilot() {
    m_followedVehicle = 0;
    m_targetVehicle = 0;
    m_trafficSettingsTable = 0;
}

// ============================================================================
// InteractiveIconsManager::~InteractiveIconsManager (0x00844DE0)
// ============================================================================
// FUNCTION: DRIVER 0x00844DE0
InteractiveIconsManager::~InteractiveIconsManager() {
    m_totalIconCount = 0;
    m_activeBufferCount = 0;
}

// ============================================================================
// NetBitStream::RewindRead (0x004EC2A0)
// ============================================================================
// FUNCTION: DRIVER 0x004EC2A0
void NetBitStream::RewindRead() {
    m_cursorPtr = reinterpret_cast<uint32_t *>(m_data);
    m_readBitOffset = 0;
}

// ============================================================================
// ClassFactory_GetClassInfo (0x0086A400)
// ============================================================================
// FUNCTION: DRIVER 0x0086A400
const char * __cdecl ClassFactory_GetClassInfo(uint32_t /*classId*/) {
    return "";
}

namespace {

static __forceinline bool CompareEntryCellLess(InteractiveIconEntry a, InteractiveIconEntry b) {
    return a.m_cellIndex < b.m_cellIndex;
}

static __forceinline bool CompareEntryCellLessInt(InteractiveIconEntry a, int32_t cellIndex) {
    return a.m_cellIndex < cellIndex;
}

static __forceinline bool CompareEntryCellEqualInt(InteractiveIconEntry a, int32_t cellIndex) {
    return a.m_cellIndex == cellIndex;
}

} // namespace

static __forceinline int32_t MinInt32(int32_t a, int32_t b) {
    return (a < b) ? a : b;
}

// FUNCTION: DRIVER 0x00844950
int32_t InteractiveIconsManager::GatherNeighborCells(int32_t centerCell, int32_t *outCells) const {
    int32_t row = centerCell / 60;
    int32_t col = centerCell % 60;
    int32_t minDx = -MinInt32(col, m_queryRadiusCellsXZ[0]);
    int32_t maxDx = MinInt32(59 - col, m_queryRadiusCellsXZ[0]);
    int32_t minDz = -MinInt32(row, m_queryRadiusCellsXZ[1]);
    int32_t maxDz = MinInt32(59 - row, m_queryRadiusCellsXZ[1]);

    int32_t count = 0;
    for (int32_t dz = minDz; dz <= maxDz; ++dz) {
        for (int32_t dx = minDx; dx <= maxDx; ++dx) {
            outCells[count++] = centerCell + static_cast<int32_t>(static_cast<uint32_t>(dz) * 60u) + dx;
        }
    }
    return (maxDx - minDx + 1) * (maxDz - minDz + 1);
}

// FUNCTION: DRIVER 0x00845E10 SIZE 0x45
ActiveInteractiveIconIter __cdecl ActiveIconArray_FindByCellIndex(
    ActiveInteractiveIconIter first, ActiveInteractiveIconIter last, int32_t cellIndex)
{
    for (; first != last; ++first) {
        if (CompareEntryCellEqualInt((*first).m_entry, cellIndex)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x00845E60
void __cdecl IconEntry_PushHeap(
    InteractiveIconEntryIter first, ptrdiff_t holeIdx, ptrdiff_t topIdx, InteractiveIconEntry val)
{
    for (ptrdiff_t idx = (holeIdx - 1) / 2;
         topIdx < holeIdx && CompareEntryCellLess(*(first + idx), val);
         idx = (holeIdx - 1) / 2) {
        *(first + holeIdx) = *(first + idx);
        holeIdx = idx;
    }
    *(first + holeIdx) = val;
}

// FUNCTION: DRIVER 0x00845F20 SIZE 0x49
template <>
IconProximityMap::IterPair IconProximityMap::EqualRange(const int32_t &key) {
    Link *first = this->sentinel.next;
    Link *end = &this->sentinel;
    while (first != end && static_cast<Node *>(first)->value.key < key) {
        first = first->next;
    }
    Link *second = first;
    while (second != end && !(key < static_cast<Node *>(second)->value.key)) {
        second = second->next;
    }
    IterPair res;
    res.first.m_node = first;
    res.second.m_node = second;
    return res;
}

// FUNCTION: DRIVER 0x00845FC0
InteractiveIconEntryIterRet InteractiveIconEntryArray::InsertAt(
    InteractiveIconEntryIterRet pos, const InteractiveIconEntry &val)
{
    if (pos == End()) {
        PushBackInline(val);
    } else {
        InteractiveIconEntry *end = m_entries + m_count;
        InteractiveIconEntry *p = pos.m_ptr;
        PushBackInline(*(end - 1));
        InteractiveIconEntry *dst = end - 1;
        InteractiveIconEntry *src = dst - 1;
        InteractiveIconEntry *stop = p - 1;
        while (src != stop) {
            *dst = *src;
            --src;
            --dst;
        }
        *p = val;
    }
    return pos;
}

// FUNCTION: DRIVER 0x008460B0
void __cdecl IconEntry_MedianOfThree(
    InteractiveIconEntryIter first, InteractiveIconEntryIter mid, InteractiveIconEntryIter last)
{
    if (CompareEntryCellLess(*mid, *first)) {
        std::iter_swap(mid, first);
    }
    if (CompareEntryCellLess(*last, *mid)) {
        std::iter_swap(last, mid);
    }
    if (CompareEntryCellLess(*mid, *first)) {
        std::iter_swap(mid, first);
    }
}

// FUNCTION: DRIVER 0x008462B0
template <>
IconTypeEnabledMap::IconFixedKeyedMap(const IconTypeEnabledMap &rhs)
    : IconKeyedMapSentinelBase< KeyedMapPair<int32_t, bool8_t> >(rhs)
{
    Link *end = &this->sentinel;
    this->sentinel.next = end;
    this->sentinel.prev = end;
    Link *tail = end;
    for (const Link *it = rhs.sentinel.next; it != &rhs.sentinel; it = it->next) {
        Node *node = static_cast<Node *>(this->m_freeHead);
        if (this->m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            --this->m_freeCount;
            this->m_freeHead = nextFree;
        } else {
            new (&node->value) Pair(static_cast<const Node *>(it)->value);
            this->m_freeHead = static_cast<uint8_t *>(this->m_freeHead) + sizeof(Node);
        }
        ++this->m_count;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x00846560
InteractiveIconEntryIter __cdecl IconEntry_LowerBoundByCell(
    InteractiveIconEntryIter first, InteractiveIconEntryIter last, const int32_t &cellIndex)
{
    ptrdiff_t count = last - first;
    for (; 0 < count; ) {
        ptrdiff_t count2 = count / 2;
        InteractiveIconEntryIter mid = first + count2;
        if (CompareEntryCellLessInt(*mid, cellIndex)) {
            first = ++mid;
            count -= count2 + 1;
        } else {
            count = count2;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x004EC2B0
void NetBitStream::SkipReadBits(uint32_t bitCount) {
    m_cursorPtr += (bitCount >> 5);
    m_readBitOffset += (bitCount & 0x1F);
    if (m_readBitOffset >= 0x20) {
        m_readBitOffset &= 0x1F;
        ++m_cursorPtr;
    }
}

// FUNCTION: DRIVER 0x008630F0
void InputControlSlot::SetEnabled(bool8_t enabled) {
    m_enabled = enabled;
}

// FUNCTION: DRIVER 0x00863130
float InputControlSlot::GetValue() const {
    float result;
    if (m_enabled && !m_latched)
        result = m_value;
    else
        result = 0.0f;
    return result;
}

// FUNCTION: DRIVER 0x004EC260
bool NetBitStream::HasData() const {
    return m_bitCount > 0;
}

// FUNCTION: DRIVER 0x004EC270
uint32_t NetBitStream::GetByteSize() const {
    uint32_t bytes = m_bitCount >> 3;
    if (m_bitCount & 7) ++bytes;
    return bytes;
}

// FUNCTION: DRIVER 0x004EC280
void NetBitStream::SetTimestamp(uint32_t timestampMs) {
    m_timestampMs = timestampMs;
}

// FUNCTION: DRIVER 0x004EC2E0
uint32_t __cdecl NetBitStream_WrapSeq3Bit(int32_t seq) {
    return (seq + 1U) & 7;
}

// FUNCTION: DRIVER 0x00844CA0
void InteractiveIconsManager::SetZapMode(bool8_t enabled) {
    m_isInZapMode = enabled;
}

// FUNCTION: DRIVER 0x00844DF0 SIZE 0x25
void InteractiveIconsManager::SetEnabled(bool8_t enabled) {
    m_enabled = enabled;
    m_lastPlayerCellIndex = -1;
    if (!enabled) {
        m_activeBufferCount = 0;
    }
}
