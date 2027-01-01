#include "minimap/TrafficRoadSelector.h"
#include "common/RoadLane.h"

// =========================================================================
// FixedPoolIntrusiveList Copy Constructors
// =========================================================================

// FUNCTION: DRIVER 0x00771150
template <>
FixedPoolIntrusiveList<TrafficSlot *, 100>::FixedPoolIntrusiveList(
    const FixedPoolIntrusiveList<TrafficSlot *, 100> &other)
    : TrafficPoolStorage<TrafficSlot *, 100>()
    , dsf::PoolListLink<TrafficSlot *>(other)
{
    Link *end = this;
    this->next = end;
    this->prev = end;
    Link *prev = end;
    const Link *it = other.next;
    if (it == &other) {
        return;
    }
    do {
        Node *node = m_poolFreeHead;
        if (m_freeCount != 0) {
            Node *nextFree = node->nextFree;
            new (&node->value) TrafficSlot *(static_cast<const Node *>(it)->value);
            --m_freeCount;
            m_poolFreeHead = nextFree;
        } else {
            new (&node->value) TrafficSlot *(static_cast<const Node *>(it)->value);
            ++m_poolFreeHead;
        }
        ++m_activeCount;
        node->prev = prev;
        node->next = end;
        prev->next = node;
        this->prev = node;
        prev = node;
        it = it->next;
    } while (it != &other);
}

// FUNCTION: DRIVER 0x00771200
template <>
FixedPoolIntrusiveList<TrafficVehicle *, 50>::FixedPoolIntrusiveList(
    const FixedPoolIntrusiveList<TrafficVehicle *, 50> &other)
    : TrafficPoolStorage<TrafficVehicle *, 50>()
    , dsf::PoolListLink<TrafficVehicle *>(other)
{
    Link *end = this;
    this->next = end;
    this->prev = end;
    Link *prev = end;
    const Link *it = other.next;
    if (it == &other) {
        return;
    }
    do {
        Node *node = m_poolFreeHead;
        if (m_freeCount != 0) {
            Node *nextFree = node->nextFree;
            new (&node->value) TrafficVehicle *(static_cast<const Node *>(it)->value);
            --m_freeCount;
            m_poolFreeHead = nextFree;
        } else {
            new (&node->value) TrafficVehicle *(static_cast<const Node *>(it)->value);
            ++m_poolFreeHead;
        }
        ++m_activeCount;
        node->prev = prev;
        node->next = end;
        prev->next = node;
        this->prev = node;
        prev = node;
        it = it->next;
    } while (it != &other);
}

// =========================================================================
// KeyedMap16 & CivilianTrafficManager & TrafficRoadPool
// =========================================================================

// FUNCTION: DRIVER 0x007712B0
KeyedMap16Val &KeyedMap16::OperatorIndex(const int32_t &key) {
    union {
        KeyedMap16Range range;
        uint8_t         entryStorage[sizeof(KeyedMap16Entry)];
    } u;
    EqualRange(&u.range, key);
    KeyedMap16Node *it = u.range.first;
    if (it == u.range.second) {
        KeyedMap16Val v;
        KeyedMap16Entry *entry = new (&u.entryStorage) KeyedMap16Entry(key, v);
        it = Insert(it, *entry).node;
    }
    return it->entry.m_value;
}

// FUNCTION: DRIVER 0x00771530
void *CivilianTrafficManager::ScalarDeletingDtor(uint8_t flags) {
    this->CivilianTrafficManager::~CivilianTrafficManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

extern void TrafficLaneTrack_CopyCtorAddr();

struct TrafficLaneTrackRaw {
    uint8_t m_raw[0x7FC];
};

struct TrafficRoadCopyAnchor {
    TrafficLaneTrackRaw m_lanes[5];
    RoadSegment        *m_roadSegment;
    uint32_t            m_direction;
    bool8_t             m_isOneWayOrDivided;
    uint8_t             m_laneCount;
    uint8_t             m_pad_27F6[2];
    float               m_roadLength;
    float               m_maxLaneSpeed;
    float               m_oppositeDirectionMaxSpeed;

    __declspec(noinline) TrafficRoadCopyAnchor(const TrafficRoadCopyAnchor &other);
};

// FUNCTION: DRIVER 0x00771570
TrafficRoadCopyAnchor::TrafficRoadCopyAnchor(const TrafficRoadCopyAnchor &other) {
    Array_CopyConstructRange(m_lanes, other.m_lanes, sizeof(TrafficLaneTrackRaw), 5, (void *)&TrafficLaneTrack_CopyCtorAddr);
    m_roadSegment = other.m_roadSegment;
    m_direction = other.m_direction;
    m_isOneWayOrDivided = other.m_isOneWayOrDivided;
    m_laneCount = other.m_laneCount;
    m_roadLength = other.m_roadLength;
    m_maxLaneSpeed = other.m_maxLaneSpeed;
    m_oppositeDirectionMaxSpeed = other.m_oppositeDirectionMaxSpeed;
}

// FUNCTION: DRIVER 0x00771620
TrafficRoadIter TrafficRoadPool::InsertBefore(TrafficRoadIter pos, const TrafficRoad &val) {
    IntrusiveNode<TrafficRoad> *node = reinterpret_cast<IntrusiveNode<TrafficRoad> *>(m_poolFreeHead);
    const TrafficRoadCopyAnchor &anchorVal = reinterpret_cast<const TrafficRoadCopyAnchor &>(val);
    if (m_freeCount != 0) {
        void *nextFree = node->prev;
        new (&node->value) TrafficRoadCopyAnchor(anchorVal);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) TrafficRoadCopyAnchor(anchorVal);
        m_poolFreeHead = reinterpret_cast<uint8_t *>(m_poolFreeHead) + sizeof(IntrusiveNode<TrafficRoad>);
    }
    ++m_activeCount;
    IntrusiveNode<TrafficRoad> *prev = pos.m_node->prev;
    node->prev = prev;
    node->next = pos.m_node;
    pos.m_node->prev = node;
    prev->next = node;
    return TrafficRoadIter(node);
}

// =========================================================================
// TrafficRoadKey & TrafficRoadSelector
// =========================================================================

// FUNCTION: DRIVER 0x00771690
int32_t __cdecl TrafficRoadKey_Encode(const RoadDirPair *pair) {
    return static_cast<int32_t>(pair->second + static_cast<uint32_t>(pair->first - g_TrafficSettingsTable->m_roads) * 2u);
}

// FUNCTION: DRIVER 0x00771720
void TrafficRoadSelector::DeharcodeSimulationArea() {
    m_simulationAreaHardcoded = 0;
}

// FUNCTION: DRIVER 0x00771740
RoadDirPair __cdecl TrafficRoadKey_Decode(uint32_t key) {
    return RoadDirPair(g_TrafficSettingsTable->m_roads + (key >> 1), key & 1);
}

// FUNCTION: DRIVER 0x00771760
void TrafficRoadSelector::Init() {
    m_refreshTimerFrames = 0;
    m_zapLevel.AssignValue(g_ZapLevel_Four);
    m_zapLevelChanged = 0;
    m_simulationAreaHardcoded = 0;
}

// FUNCTION: DRIVER 0x007717B0
void TrafficRoadSelector::NotifyOfZapLevelChange(ZapLevel level) {
    if (level != m_zapLevel) {
        m_zapLevelChanged = 1;
    }
    m_zapLevel = level;
}

// FUNCTION: DRIVER 0x00771800
void TrafficRoadSelector::HardcodeSimulationArea(const HardcodeRoadList *roads) {
    m_simulationAreaHardcoded = 1;
    m_wantedRoads.m_count = 0;
    for (RoadSegment * const *it = roads->m_roads; it != roads->m_roads + roads->m_count; ++it) {
        if ((*it)->m_laneCount[0] > 0) {
            m_wantedRoads.PushBack(RoadDirPair(*it, 0));
        }
        if ((*it)->m_laneCount[1] > 0) {
            m_wantedRoads.PushBack(RoadDirPair(*it, 1));
        }
    }
}

// FUNCTION: DRIVER 0x00772190
bool TrafficRoadSelector::AddBlockedLane(const BlockedLaneEntry &entry) {
    if (m_blockedLanes.m_activeCount < 144) {
        m_blockedLanes.PushBack(entry);
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00772D60
__declspec(noinline)
BlockedLaneIter __cdecl BlockedLaneList_Find(
    BlockedLaneIter first,
    BlockedLaneIter last,
    const BlockedLaneEntry &val)
{
    for (; first != last; ++first) {
        if (*first == val) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x007721E0
bool TrafficRoadSelector::RemoveBlockedLane(const BlockedLaneEntry &entry) {
    BlockedLaneIter end = MakeBlockedLaneIter(m_blockedLanes.End());
    BlockedLaneIter it = BlockedLaneList_Find(MakeBlockedLaneIter(m_blockedLanes.m_sentinel.next), end, entry);
    if (end != it) {
        IntrusiveNode<BlockedLaneEntry> *node = it.m_node;
        IntrusiveNode<BlockedLaneEntry> *prev = node->prev;
        IntrusiveNode<BlockedLaneEntry> *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = reinterpret_cast<IntrusiveNode<BlockedLaneEntry> *>(m_blockedLanes.m_poolFreeHead);
        m_blockedLanes.m_poolFreeHead = node;
        ++m_blockedLanes.m_freeCount;
        --m_blockedLanes.m_activeCount;
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00772240
bool TrafficRoadSelector::IsLaneBlocked(const BlockedLaneEntry &entry) {
    BlockedLaneIter end = MakeBlockedLaneIter(m_blockedLanes.End());
    return end != BlockedLaneList_Find(MakeBlockedLaneIter(m_blockedLanes.m_sentinel.next), end, entry);
}

static __forceinline PinnedRoadNode *FindInBucket(PinnedRoadNode *cur, uint32_t key) {
    while (cur != 0) {
        if (cur->m_key == key) {
            break;
        }
        cur = cur->m_bucketNext;
    }
    return cur;
}

// FUNCTION: DRIVER 0x00772270
bool TrafficRoadSelector::PinRoad(const RoadDirPair *pair) {
    uint32_t key = pair->second + static_cast<uint32_t>(pair->first - g_TrafficSettingsTable->m_roads) * 2u;
    PinnedRoadNode *node = FindInBucket(m_pinnedRoads.m_index.m_buckets[key % 37u], key);
    if (node != 0) {
        ++node->m_value;
        return true;
    }
    if (!m_pinnedRoads.IsFull()) {
        *m_pinnedRoads.FindOrInsert(&key) = 1;
        return true;
    }
    __debugbreak();
    __assume(0);
}

// FUNCTION: DRIVER 0x00772310
TrafficRoadSelector::TrafficRoadSelector()
    : m_wantedRoads()
    , m_blockedLanes()
    , m_pinnedRoads()
    , m_refreshTimerFrames(0)
    , m_zapLevel(ZapLevel::Four)
    , m_zapLevelChanged(0)
    , m_simulationAreaHardcoded(0)
{
}

// FUNCTION: DRIVER 0x00772AA0
bool TrafficRoadSelector::Update(bool8_t force, void *context) {
    if (m_refreshTimerFrames != 0 && m_zapLevelChanged == 0 && force == 0) {
        --m_refreshTimerFrames;
        return false;
    }
    if (m_simulationAreaHardcoded == 0) {
        BuildWantedRoadSet(context);
    }
    m_refreshTimerFrames = 30;
    m_zapLevelChanged = 0;
    return true;
}

// =========================================================================
// PinnedRoadMap::FindOrInsert
// =========================================================================

// FUNCTION: DRIVER 0x00772E80
uint32_t *PinnedRoadMap::FindOrInsert(const uint32_t *key) {
    uint32_t k = *key;
    uint32_t bucket = k - (k / 37u) * 37u;
    PinnedRoadNode **slot = &m_index.m_buckets[bucket];
    for (PinnedRoadNode *cur = *slot; cur != 0; cur = cur->m_bucketNext) {
        if (cur->m_key == k) {
            return &cur->m_value;
        }
    }
    PinnedRoadPair pair;
    pair.m_key = k;
    pair.m_value = 0;
    PinnedRoadNode *node = AllocPairNode16(&pair);
    if (*slot != 0) {
        node->m_listNext = (*slot)->m_listNext;
        node->m_bucketNext = (*slot)->m_bucketNext;
        (*slot)->m_listNext = node;
        (*slot)->m_bucketNext = node;
        return &node->m_value;
    }
    node->m_listNext = m_index.m_listHead;
    node->m_bucketNext = 0;
    *slot = node;
    m_index.m_listHead = node;
    return &node->m_value;
}

// =========================================================================
// STL <algorithm> Helpers (Pair8 / RoadDirPair & GridCellPair)
// =========================================================================

// FUNCTION: DRIVER 0x00772B00
__declspec(noinline)
void __cdecl Pair8_PushHeapPred(Pair8AssignIter first, ptrdiff_t hole, ptrdiff_t top, Pair8Assign val, Pair8AssignPred pred) {
    for (ptrdiff_t idx = (hole - 1) / 2; top < hole; idx = (hole - 1) / 2) {
        Pair8Assign *p = first.m_ptr;
        const Pair8Assign *vp = &val;
        if (!pred(p[idx], *vp)) {
            break;
        }
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    *(first + hole) = val;
}

// FUNCTION: DRIVER 0x00772B80 SIZE 0xA7
__declspec(noinline)
void __cdecl GridCellPair_PushHeapByDistSq(GridCellStdPairIter first, ptrdiff_t hole, ptrdiff_t top, GridCellStdPair val, GridCellStdDistSqPred pred) {
    for (ptrdiff_t idx = (hole - 1) / 2; top < hole && pred(*(first + idx), val); idx = (hole - 1) / 2) {
        *(first + hole) = *(first + idx);
        hole = idx;
    }
    *(first + hole) = val;
}

// FUNCTION: DRIVER 0x00772CF0
RoadDirPairIter __cdecl RoadDirPair_Unique(RoadDirPairIter first, RoadDirPairIter last) {
    for (RoadDirPairIter firstb; (firstb = first) != last && ++first != last; ) {
        if (*firstb == *first) {
            for (; ++first != last; ) {
                if (!(*firstb == *first)) {
                    *++firstb = *first;
                }
            }
            return ++firstb;
        }
    }
    return last;
}

// VC9 <algorithm> predicate overload used by std::pop_heap below.
namespace std {
    template<class RanIt, class Diff, class Value, class Pred>
    inline void __cdecl _Adjust_heap(RanIt, Diff, Diff, Value, Pred);
}

// FUNCTION: DRIVER 0x00772DA0 SIZE 0xD1
template <>
__declspec(noinline)
void __cdecl std::_Adjust_heap(GridCellStdPairIter first, ptrdiff_t hole, ptrdiff_t bottom, GridCellStdPair val, GridCellStdDistSqPred pred) {
    ptrdiff_t top = hole;
    ptrdiff_t idx = 2 * hole + 2;
    for (; idx < bottom; idx = 2 * idx + 2) {
        if (pred(*(first + idx), *(first + (idx - 1)))) {
            --idx;
        }
        const GridCellStdPair &child = *(first + idx);
        GridCellStdPair &parent = *(first + hole);
        parent.first = child.first;
        parent.second = child.second;
        hole = idx;
    }
    if (idx == bottom) {
        const GridCellStdPair &child = *(first + (bottom - 1));
        GridCellStdPair &parent = *(first + hole);
        parent.first = child.first;
        parent.second = child.second;
        hole = bottom - 1;
    }
    GridCellPair_PushHeapByDistSq(first, hole, top, val, pred);
}

// FUNCTION: DRIVER 0x00772F30 SIZE 0x4B
__declspec(noinline)
void __cdecl GridCellPair_MakeHeapByDistSq(GridCellStdPairIter first, GridCellStdPairIter last, GridCellStdDistSqPred pred, ptrdiff_t *, GridCellStdPair *) {
    ptrdiff_t bottom = last - first;
    for (ptrdiff_t hole = bottom / 2; 0 < hole; ) {
        --hole;
        std::_Adjust_heap(first, hole, bottom, *(first + hole), pred);
    }
}

// FUNCTION: DRIVER 0x007730F0
__declspec(noinline)
void __cdecl GridCellPair_SortHeapByDistSq(GridCellStdPairIter first, GridCellStdPairIter last, GridCellStdDistSqPred pred) {
    for (; 1 < last - first; --last) {
        std::pop_heap(first, last, pred);
    }
}

// FUNCTION: DRIVER 0x00773160
__declspec(noinline)
void __cdecl Pair8_MedianOf3Pred(RoadDirPairIter first, RoadDirPairIter mid, RoadDirPairIter last, RoadDirPairPred pred) {
    if (pred(*mid, *first)) {
        std::iter_swap(mid, first);
    }
    if (pred(*last, *mid)) {
        std::iter_swap(last, mid);
    }
    if (pred(*mid, *first)) {
        std::iter_swap(mid, first);
    }
}

// FUNCTION: DRIVER 0x00773350
__declspec(noinline)
void __cdecl Pair8_MedianOf9Pred(RoadDirPairIter first, RoadDirPairIter mid, RoadDirPairIter last, RoadDirPairPred pred) {
    if (40 < last - first) {
        ptrdiff_t step = (last - first + 1) / 8;
        Pair8_MedianOf3Pred(first, first + step, first + 2 * step, pred);
        Pair8_MedianOf3Pred(mid - step, mid, mid + step, pred);
        Pair8_MedianOf3Pred(last - 2 * step, last - step, last, pred);
        Pair8_MedianOf3Pred(first + step, mid, last - step, pred);
    } else {
        Pair8_MedianOf3Pred(first, mid, last, pred);
    }
}

extern void __cdecl GridCellPair_MedianOf3ByDistSq(GridCellPairIter first, GridCellPairIter mid, GridCellPairIter last, GridCellDistSqPred pred);

// FUNCTION: DRIVER 0x007733F0
__declspec(noinline)
void __cdecl GridCellPair_MedianOf9ByDistSq(GridCellPairIter first, GridCellPairIter mid, GridCellPairIter last, GridCellDistSqPred pred) {
    if (40 < last - first) {
        ptrdiff_t step = (last - first + 1) / 8;
        GridCellPair_MedianOf3ByDistSq(first, first + step, first + 2 * step, pred);
        GridCellPair_MedianOf3ByDistSq(mid - step, mid, mid + step, pred);
        GridCellPair_MedianOf3ByDistSq(last - 2 * step, last - step, last, pred);
        GridCellPair_MedianOf3ByDistSq(first + step, mid, last - step, pred);
    } else {
        GridCellPair_MedianOf3ByDistSq(first, mid, last, pred);
    }
}

// Same-TU non-inlined partition helper matching VC9 intra-TU register-usage analysis for 0x00773B80
__declspec(noinline)
static std::pair<RoadDirPairIter, RoadDirPairIter> __cdecl Local_UnguardedPartitionPred(RoadDirPairIter first, RoadDirPairIter last, RoadDirPairPred pred) {
    RoadDirPairIter mid = first + (last - first) / 2;
    Pair8_MedianOf9Pred(first, mid, last - 1, pred);
    RoadDirPairIter pfirst = mid;
    RoadDirPairIter plast = pfirst + 1;
    while (first < pfirst && !pred(*(pfirst - 1), *pfirst) && !pred(*pfirst, *(pfirst - 1))) --pfirst;
    while (plast < last && !pred(*plast, *pfirst) && !pred(*pfirst, *plast)) ++plast;
    RoadDirPairIter gfirst = plast;
    RoadDirPairIter glast = pfirst;
    for (;;) {
        for (; gfirst < last; ++gfirst) {
            if (pred(*pfirst, *gfirst)) ;
            else if (pred(*gfirst, *pfirst)) break;
            else std::iter_swap(plast++, gfirst);
        }
        for (; first < glast; --glast) {
            RoadDirPairIter prev = glast - 1;
            if (pred(*prev, *pfirst)) ;
            else if (pred(*pfirst, *prev)) break;
            else std::iter_swap(--pfirst, prev);
        }
        if (glast == first && gfirst == last) return std::pair<RoadDirPairIter, RoadDirPairIter>(pfirst, plast);
        if (glast == first) {
            if (plast != gfirst) std::iter_swap(pfirst, plast);
            ++plast;
            std::iter_swap(pfirst++, gfirst++);
        } else if (gfirst == last) {
            if (--glast != --pfirst) std::iter_swap(glast, pfirst);
            std::iter_swap(pfirst, --plast);
        } else {
            std::iter_swap(gfirst++, --glast);
        }
    }
}

extern void __cdecl Pair8_InsertionSortPred(RoadDirPairIter first, RoadDirPairIter last, RoadDirPairPred pred, RoadDirPair *);
extern void __cdecl Pair8_MakeHeapPred(RoadDirPairIter first, RoadDirPairIter last, RoadDirPairPred pred, ptrdiff_t *, RoadDirPair *);
extern void __cdecl Pair8_SortHeapPred(RoadDirPairIter first, RoadDirPairIter last, RoadDirPairPred pred);

// FUNCTION: DRIVER 0x00773B80
__declspec(noinline)
void __cdecl RoadDirPair_IntroSort(RoadDirPairIter first, RoadDirPairIter last, ptrdiff_t ideal, RoadDirPairPred pred) {
    ptrdiff_t count;
    for (; 32 < (count = last - first) && 0 < ideal; ) {
        std::pair<RoadDirPairIter, RoadDirPairIter> mid = Local_UnguardedPartitionPred(first, last, pred);
        ideal /= 2;
        ideal += ideal / 2;
        if (mid.first - first < last - mid.second) {
            RoadDirPair_IntroSort(first, mid.first, ideal, pred);
            first = mid.second;
        } else {
            RoadDirPair_IntroSort(mid.second, last, ideal, pred);
            last = mid.first;
        }
    }
    if (32 < count) {
        if (1 < last - first) {
            Pair8_MakeHeapPred(first, last, pred, 0, 0);
        }
        Pair8_SortHeapPred(first, last, pred);
    } else if (1 < count) {
        Pair8_InsertionSortPred(first, last, pred, 0);
    }
}

// =========================================================================
// TrafficRoad
// =========================================================================

// FUNCTION: DRIVER 0x00773DC0
TrafficRoad::TrafficRoad() {
    TrafficLaneTrack *lane = m_lanes;
    for (int32_t i = 4; i >= 0; --i) {
        lane->Ctor();
        ++lane;
    }
}

// FUNCTION: DRIVER 0x00773DF0
void TrafficRoad::PopulateLaneSlots(const TrafficRoadPopulateDesc *desc, void *slotPool) {
    m_maxLaneSpeed = 0.0f;
    for (uint8_t i = 0; i < m_laneCount; ++i) {
        m_lanes[i].PopulateSlots(&desc->m_lanes[i], slotPool);
        float s = m_lanes[i].m_baseFlowSpeed;
        if (s > m_maxLaneSpeed) {
            m_maxLaneSpeed = s;
        }
    }
    m_oppositeDirectionMaxSpeed = m_maxLaneSpeed;
}

// FUNCTION: DRIVER 0x00773E70
void TrafficRoad::InitFlowWave(float simTime, bool8_t stopped, float stopTime) {
    for (uint8_t i = 0; i < m_laneCount; ++i) {
        m_lanes[i].InitFlowWaveToTime(simTime, stopped, stopTime);
    }
}

// FUNCTION: DRIVER 0x00773EC0 SIZE 0x48
void TrafficRoad::SpawnInitialVehicles(void *p1, void *p2, void *p3) {
    for (uint8_t i = 0; i < m_laneCount; ++i) {
        m_lanes[i].SpawnInitialVehicles(p1, p2, p3);
    }
}

// FUNCTION: DRIVER 0x00773F10
void TrafficRoad::UpdateLanes(
    float p1, bool8_t p2, float p3, int32_t p4, void *p5, int32_t p6,
    void *p7, void *p8, float p9, void *p10,
    void *p12, void *p13, void *p14)
{
    for (uint8_t i = 0; i < m_laneCount; ++i) {
        m_lanes[i].UpdateLane(
            p1, p2, p3, p4, p5, p6, p7, p8, p9, p10,
            m_maxLaneSpeed, m_oppositeDirectionMaxSpeed, m_isOneWayOrDivided,
            p12, p13, p14);
    }
}

// FUNCTION: DRIVER 0x00773FC0 SIZE 0x6D
void TrafficRoad::TeardownLanes(
    TrafficSlotPool *slotPool,
    TrafficVehiclePool *vehPool,
    KeyedMap16 *cbMap,
    TrafficReservationMap *resMap)
{
    for (int32_t i = 0; i < static_cast<int32_t>(m_laneCount); ++i) {
        m_lanes[i].Teardown(slotPool, vehPool, cbMap, resMap);
    }
    uint32_t dir = m_direction;
    TrafficRoadOverlay_GetEntryConst(m_roadSegment)->m_overlayState[dir] = 0;
}

// FUNCTION: DRIVER 0x00774030
bool8_t TrafficRoad::IsOneWayOrDivided(const RoadSegment *seg) {
    bool8_t result = 0;
    if (seg->m_laneCount[0] == 0 || seg->m_laneCount[1] == 0) {
        result = 1;
    } else {
        for (uint8_t secIdx = 0; secIdx < seg->m_splineSectionCount; ++secIdx) {
            RoadSplineSpan span = *seg->GetSplineSection(secIdx);
            bool8_t seenRoad = 0;
            bool8_t seenMedian = 0;
            for (uint32_t stripIdx = 0; stripIdx < g_RoadCrossSectionTable[span.m_crossSectionProfileIds[0]].m_stripCount; ++stripIdx) {
                const RoadCrossSectionStrip *strip = span.GetCrossSectionStrip(stripIdx, 0);
                int32_t surf = strip->m_surfaceType;
                if (!seenRoad && (surf == 1 || surf == 2)) {
                    seenRoad = 1;
                }
                if (seenRoad && surf != 2 && surf != 1) {
                    seenMedian = 1;
                }
                if (seenMedian && (surf == 1 || surf == 2)) {
                    result = 1;
                }
            }
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x00774130
TrafficSlotHandle TrafficRoad::FindNearestSlot(float sPos, const TrafficSlotSearchFilter *filter, float *outDist) {
    TrafficSlotHandle best;
    *outDist = FLT_MAX;
    for (uint8_t i = 0; i != m_laneCount; ++i) {
        if (filter->m_laneEnabled[i] != 0) {
            float dist;
            TrafficSlotHandle cand = m_lanes[i].FindNearestSlot(sPos, filter, 0, &dist);
            if (dist < *outDist) {
                *outDist = dist;
                best = cand;
            }
        }
    }
    return best;
}

// FUNCTION: DRIVER 0x00774200
TrafficSlotHandle TrafficRoad::FindSlotByLaneAndVehicleId(int32_t laneTrackId, int32_t vehicleIdx) {
    TrafficSlotHandle result;
    for (uint8_t i = 0; i != m_laneCount; ++i) {
        result = m_lanes[i].FindSlotByLaneAndVehicleId(laneTrackId, vehicleIdx);
        if (result.m_slot != 0) {
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x007742A0
TrafficSlotHandle TrafficRoad::FindSlotByTrafficVehicle(TrafficVehicle *veh) {
    TrafficSlotHandle result;
    for (uint8_t i = 0; i != m_laneCount; ++i) {
        result = m_lanes[i].FindSlotByTrafficVehicle(veh);
        if (result.m_slot != 0) {
            break;
        }
    }
    return result;
}

// FUNCTION: DRIVER 0x007744B0
void TrafficRoad::CollectSpawnCandidates(TrafficSpawnCandidateList *outList, float param3) {
    for (uint8_t i = 0; i != m_laneCount; ++i) {
        if (outList->IsFull()) {
            return;
        }
        m_lanes[i].CollectSpawnCandidates(outList, param3);
    }
}

// =========================================================================
// TrafficLaneTrack & TrafficVehicle & Helpers
// =========================================================================

// FUNCTION: DRIVER 0x00774500
float TrafficLaneTrack::SignedWrapDelta(float a, float b) const {
    float wb = WrapDistance(b);
    float wa = WrapDistance(a);
    float delta = wb - wa;
    if (delta > m_halfLength) {
        return delta - m_totalLength;
    }
    if (delta < -m_halfLength) {
        return delta + m_totalLength;
    }
    return delta;
}

// FUNCTION: DRIVER 0x00774560
TrafficByteHelper::TrafficByteHelper() : m_flag(0) {
}

// FUNCTION: DRIVER 0x00774570
int32_t __cdecl TrafficVehicle_ComputeSeed(int32_t a, int32_t b) {
    return static_cast<int32_t>((static_cast<uint32_t>(a) + 1u) * (static_cast<uint32_t>(b) + 1u) * 0x3067u);
}

// FUNCTION: DRIVER 0x007750E0
void TrafficVehicle::SetSlotPtr(TrafficSlot *slot) {
    m_slot = slot;
}

// FUNCTION: DRIVER 0x00775970
TrafficVehicle::TrafficVehicle()
    : m_slot(0)
    , m_gameVehicle(0)
    , m_lateralSwayHarmonics()
    , m_lastPlanTime(-FLT_MAX)
    , m_isFirstPlan(1)
    , m_indicatorOverride(0)
    , m_longitudinalCount(0)
    , m_trajectorySamples()
    , m_managePhysicsPriority(1)
    , m_hasAvoidanceAlert(0)
{
}

// FUNCTION: DRIVER 0x00775D10
void TrafficVehicle::EvaluateLateralSway(float phaseTime, float speed, float *outOffset, float *outRate) {
    *outOffset = 0.0f;
    *outRate = 0.0f;
    for (int32_t i = 0; i < 2; ++i) {
        *outOffset += Math_FastSin(m_lateralSwayHarmonics.m_values[i * 2 + 1] * phaseTime * 6.2831854820251465f)
            * m_lateralSwayHarmonics.m_values[i * 2];
        *outRate += Math_FastSin(m_lateralSwayHarmonics.m_values[i * 2 + 1] * phaseTime * 6.2831854820251465f + 1.5707963705062866f)
            * m_lateralSwayHarmonics.m_values[i * 2 + 1]
            * m_lateralSwayHarmonics.m_values[i * 2]
            * 6.2831854820251465f;
    }
    float t = (speed - g_LateralSwayMinSpeed) / (g_LateralSwayMaxSpeed - g_LateralSwayMinSpeed);
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < 0.0f) {
        t = 0.0f;
    }
    *outOffset *= t;
    *outRate *= t;
}

// FUNCTION: DRIVER 0x00776030
void TrafficVehicle::SetHiddenState(bool8_t hidden) {
    m_gameVehicle->SetHideFlagBit1(hidden);
    if (hidden != 0) {
        m_gameVehicle->RequestSimMode(1, 1);
    } else if (m_gameVehicle->m_hideReasonMask == 0) {
        m_gameVehicle->ClearTrailerSyncFlags(1);
    }
}

#define DSF_TRAFFIC_ROAD_SEL_CPP_STATIC_ASSERT(cond, name) typedef char dsf_traffic_road_sel_cpp_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_ROAD_SEL_CPP_STATIC_ASSERT(sizeof(TrafficRoadCopyAnchor) == 0x2804, TrafficRoadCopyAnchor_size);
#undef DSF_TRAFFIC_ROAD_SEL_CPP_STATIC_ASSERT

// PC 1.04 zero-filled storage.
RoadCrossSectionProfile *g_RoadCrossSectionTable = 0; // 0x016DA880

RoadSegment *g_RoadOffsetCurveRoadTable = 0;                 // 0x016DA840

// FUNCTION: DRIVER 0x0090B7B0
RoadSegment *RoadOffsetCurve::GetRoadSegment() const {
    return &g_RoadOffsetCurveRoadTable[m_roadSegmentIndex];
}

// FUNCTION: DRIVER 0x0090B7C0
float RoadOffsetCurve::GetRoadLength() const {
    return g_RoadOffsetCurveRoadTable[m_roadSegmentIndex].m_totalLength;
}

float g_LateralSwayMinSpeed = 20.0f;  // 0x00F2A6DC
float g_LateralSwayMaxSpeed = 100.0f; // 0x00F2A6D8

// FUNCTION: DRIVER 0x0077B760 SIZE 0x24
void TrafficSlot::SetKinematics(float baseS, float sPos, float speed) {
    m_baseSPos = baseS;
    m_sPos = sPos;
    m_speed = speed;
}

// FUNCTION: DRIVER 0x0077BA80 SIZE 0x9
void TrafficSlot::SetType(int32_t type) {
    m_slotType = type;
}

// FUNCTION: DRIVER 0x0077B730 SIZE 42
TrafficSlot::TrafficSlot()
    : m_slotType(3), m_vehicleId(-1), m_sPos(0), m_baseSPos(0), m_speed(0),
      m_trafficVehicle(0), m_reservationId(0) {
}
