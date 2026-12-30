#ifndef DSF_MISCHIGHFANINLEAVES_H
#define DSF_MISCHIGHFANINLEAVES_H

#include "dsf_decomp.h"
#include "common/KeyedMapPair.h"
#include "profile/InputControlSlot.h"
#include "common/InteractiveIconsManager.h"
#include "camera/CameraRegistry.h"
#include "network/NetBitStream.h"
#include "zap/ZapAutoPilot.h"
#include "replay/ReplayVehicle.h"
#include <stddef.h>
#include <algorithm>
#include <new>
#include <utility>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif


// ============================================================================
// 0x00859640 - ByteSwap_StructByFormat
// ============================================================================
extern void __cdecl ByteSwap_StructByFormat(void *data, uint32_t count, const char *fmt, uint32_t repeat);

// ============================================================================
// 0x0086A400 - ClassFactory_GetClassInfo
// ============================================================================
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);

// ============================================================================
// 0x00773220 - GridCellPair_MedianOf3ByDistSq
// ============================================================================
struct GridCellPair {
    int32_t x;
    int32_t y;

    GridCellPair &operator=(const GridCellPair &rhs) {
        x = rhs.x;
        y = rhs.y;
        return *this;
    }
};

struct GridCellPairIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef GridCellPair value_type;
    typedef ptrdiff_t difference_type;
    typedef GridCellPair *pointer;
    typedef GridCellPair &reference;

    GridCellPair *m_ptr;

    GridCellPair &operator*() const { return *m_ptr; }
    GridCellPair *operator->() const { return m_ptr; }
    GridCellPair &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    GridCellPairIter &operator++() { ++m_ptr; return *this; }
    GridCellPairIter &operator--() { --m_ptr; return *this; }
    GridCellPairIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    GridCellPairIter operator+(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp += n);
    }
    GridCellPairIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    GridCellPairIter operator-(ptrdiff_t n) const {
        GridCellPairIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const GridCellPairIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const GridCellPairIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const GridCellPairIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const GridCellPairIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct GridCellDistSqPred {
    int32_t cx;
    int32_t cy;

    int32_t DistSq(const GridCellPair &p) const {
        int32_t dx = p.x - cx;
        int32_t dy = p.y - cy;
        return dy * dy + dx * dx;
    }

    bool operator()(const GridCellPair &a, const GridCellPair &b) const {
        return DistSq(a) < DistSq(b);
    }
};

extern void __cdecl GridCellPair_MedianOf3ByDistSq(
    GridCellPairIter first,
    GridCellPairIter mid,
    GridCellPairIter last,
    GridCellDistSqPred pred);

// ============================================================================
// 0x008CCAA0 - UidHashPool::Alloc
// ============================================================================
struct UidHashKeyVal {
    uint64_t key;
    uint32_t value;
    uint32_t pad_0c;
};

struct UidHashNode {
    UidHashNode *bucket_next; // +0x00
    UidHashNode *iter_next;   // +0x04
    uint64_t     key;         // +0x08
    uint32_t     value;       // +0x10
    uint32_t     pad_14;      // +0x14
};

struct UidHashPool {
    UidHashNode *free_head;    // +0x00
    uint32_t     free_count;   // +0x04
    uint32_t     active_count; // +0x08
    uint32_t     pad_0c;       // +0x0C

    UidHashNode *Alloc(const UidHashKeyVal *kv);
};

DSF_LAYOUT_ASSERT(sizeof(UidHashKeyVal) == 0x10, uid_kv_size);
DSF_LAYOUT_ASSERT(sizeof(UidHashNode) == 0x18, uid_node_size);
DSF_LAYOUT_ASSERT(offsetof(UidHashNode, key) == 0x08, uid_node_key);
DSF_LAYOUT_ASSERT(sizeof(UidHashPool) == 0x10, uid_pool_size);

// ============================================================================
// 0x008EF260 - LaneTrackData::~LaneTrackData
// ============================================================================
struct LaneTrackDataEntry {
    uint8_t m_pad_00[0x34];         // +0x00..+0x33
    void   *m_laneTrack;            // +0x34
    uint8_t m_pad_38[0x10];         // +0x38..+0x47
    float   m_laneDistance;         // +0x48
    uint8_t m_pad_4C[0x10];         // +0x4C..+0x5B
    float   m_laneDirectionSign;    // +0x5C
    float   m_signedSpeedAlongLane; // +0x60
    uint8_t m_pad_64[0x12];         // +0x64..+0x75
    bool8_t m_isDominantBlocker;    // +0x76
    uint8_t m_pad_77;               // +0x77

    ~LaneTrackDataEntry();
};

DSF_LAYOUT_ASSERT(sizeof(LaneTrackDataEntry) == 0x78, ltde_size);

struct LaneTrackDataEntryArray {
    uint8_t  m_storage[26 * sizeof(LaneTrackDataEntry)]; // +0x000..+0xC2F
    uint32_t m_count;                                    // +0xC30

    __forceinline LaneTrackDataEntry *Data() {
        return reinterpret_cast<LaneTrackDataEntry *>(m_storage);
    }

    __forceinline ~LaneTrackDataEntryArray() {
        LaneTrackDataEntry *first = Data();
        LaneTrackDataEntry *last = first + m_count;
        while (first != last) {
            (first++)->~LaneTrackDataEntry();
        }
    }
};

DSF_LAYOUT_ASSERT(sizeof(LaneTrackDataEntryArray) == 0xC34, ltdea_size);

class LaneTrackData {
public:
    float                   m_lastUpdateTime;     // +0x000
    Vec4f                   m_lastVelocity;       // +0x004
    LaneTrackDataEntryArray m_entries;            // +0x014..+0xC47
    bool8_t                 m_isValid;            // +0xC48
    bool8_t                 m_asyncJobPending;    // +0xC49
    bool8_t                 m_isPriorityOrOnline; // +0xC4A
    uint8_t                 m_pad_C4B;            // +0xC4B

    ~LaneTrackData();
};

DSF_LAYOUT_ASSERT(offsetof(LaneTrackData, m_entries) == 0x14, ltd_entries_off);
DSF_LAYOUT_ASSERT(sizeof(LaneTrackData) == 0xC4C, ltd_size);

// ============================================================================
// 0x00844DE0 - InteractiveIconsManager & InteractiveIcons helpers
// ============================================================================
struct InteractiveIconEntryIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef InteractiveIconEntry value_type;
    typedef ptrdiff_t difference_type;
    typedef InteractiveIconEntry *pointer;
    typedef InteractiveIconEntry &reference;

    InteractiveIconEntry *m_ptr;

    InteractiveIconEntry &operator*() const { return *m_ptr; }
    InteractiveIconEntry &operator[](ptrdiff_t n) const { return m_ptr[n]; }
    InteractiveIconEntryIter &operator++() { ++m_ptr; return *this; }
    InteractiveIconEntryIter &operator--() { --m_ptr; return *this; }
    InteractiveIconEntryIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    InteractiveIconEntryIter operator+(ptrdiff_t n) const {
        InteractiveIconEntryIter tmp = *this;
        return (tmp += n);
    }
    InteractiveIconEntryIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    InteractiveIconEntryIter operator-(ptrdiff_t n) const {
        InteractiveIconEntryIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const InteractiveIconEntryIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }
    bool operator==(const InteractiveIconEntryIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const InteractiveIconEntryIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const InteractiveIconEntryIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct ActiveInteractiveIconIter {
    ActiveInteractiveIcon *m_ptr;

    ActiveInteractiveIcon &operator*() const { return *m_ptr; }
    ActiveInteractiveIconIter &operator++() { ++m_ptr; return *this; }
    bool operator!=(const ActiveInteractiveIconIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

struct InteractiveIconEntryIterRet {
    InteractiveIconEntry *m_ptr;

    InteractiveIconEntryIterRet() {}
    InteractiveIconEntryIterRet(InteractiveIconEntry *ptr) : m_ptr(ptr) {}
    InteractiveIconEntryIterRet(const InteractiveIconEntryIterRet &other) : m_ptr(other.m_ptr) {}
    bool operator==(const InteractiveIconEntryIterRet &rhs) const { return m_ptr == rhs.m_ptr; }
};

class InteractiveIconEntryArray {
public:
    InteractiveIconEntry m_entries[310]; // +0x0000..+0x26BF
    int32_t              m_count;        // +0x26C0

    InteractiveIconEntryIterRet End() { return InteractiveIconEntryIterRet(m_entries + m_count); }
    void PushBackInline(const InteractiveIconEntry &val) {
        InteractiveIconEntry *slot = m_entries + m_count;
        if (slot != 0) {
            new (slot) InteractiveIconEntry(val);
        }
        ++m_count;
    }
    InteractiveIconEntryIterRet InsertAt(InteractiveIconEntryIterRet pos, const InteractiveIconEntry &val);
};

struct IconProximityValue {
    float   m_radii[3]; // +0x00..+0x0B
    int32_t m_count;    // +0x0C
};

template <typename T>
struct IconKeyedMapLink {
    IconKeyedMapLink<T> *prev;
    IconKeyedMapLink<T> *next;
};

template <typename T>
struct IconKeyedMapNode : public IconKeyedMapLink<T> {
    T value;
};

template <typename T>
struct IconKeyedMapSentinelBase {
    IconKeyedMapLink<T> sentinel;
};

template <typename T, int Capacity>
struct IconPoolNodeStorage {
    void     *m_freeHead;
    uint32_t  m_freeCount;
    uint32_t  m_count;
    uint32_t  m_nodesStorage[(Capacity * sizeof(IconKeyedMapNode<T>)) / sizeof(uint32_t)];

    IconPoolNodeStorage()
        : m_freeHead(m_nodesStorage)
        , m_freeCount(0)
        , m_count(0) {
    }
};

template <typename K, typename V>
struct IconKeyedMapIterator {
    IconKeyedMapLink< KeyedMapPair<K, V> > *m_node;

    IconKeyedMapIterator() {}
    explicit IconKeyedMapIterator(IconKeyedMapLink< KeyedMapPair<K, V> > *n) : m_node(n) {}

    KeyedMapPair<K, V> &operator*() const {
        return static_cast<IconKeyedMapNode< KeyedMapPair<K, V> > *>(m_node)->value;
    }
};

template <typename K, typename V>
struct IconKeyedMapIterPair {
    IconKeyedMapIterator<K, V> first;
    IconKeyedMapIterator<K, V> second;
};

template <typename K, typename V, int Capacity>
class IconFixedKeyedMap
    : public IconPoolNodeStorage< KeyedMapPair<K, V>, Capacity >
    , public IconKeyedMapSentinelBase< KeyedMapPair<K, V> > {
public:
    typedef KeyedMapPair<K, V> Pair;
    typedef IconKeyedMapLink<Pair> Link;
    typedef IconKeyedMapNode<Pair> Node;
    typedef IconKeyedMapIterator<K, V> Iterator;
    typedef IconKeyedMapIterPair<K, V> IterPair;

    uint32_t m_pad;

    IconFixedKeyedMap() {
        Link *end = &this->sentinel;
        this->sentinel.next = end;
        this->sentinel.prev = end;
    }

    IconFixedKeyedMap(const IconFixedKeyedMap<K, V, Capacity> &rhs);

    IterPair EqualRange(const K &key);
};

typedef IconFixedKeyedMap<int32_t, IconProximityValue, 5> IconProximityMap;
typedef IconFixedKeyedMap<int32_t, bool8_t, 5>            IconTypeEnabledMap;

ActiveInteractiveIconIter __cdecl ActiveIconArray_FindByCellIndex(
    ActiveInteractiveIconIter first, ActiveInteractiveIconIter last, int32_t cellIndex);
void __cdecl IconEntry_PushHeap(
    InteractiveIconEntryIter first, ptrdiff_t holeIdx, ptrdiff_t topIdx, InteractiveIconEntry val);
void __cdecl IconEntry_MedianOfThree(
    InteractiveIconEntryIter first, InteractiveIconEntryIter mid, InteractiveIconEntryIter last);
InteractiveIconEntryIter __cdecl IconEntry_LowerBoundByCell(
    InteractiveIconEntryIter first, InteractiveIconEntryIter last, const int32_t &cellIndex);

DSF_LAYOUT_ASSERT(sizeof(InteractiveIconEntryIter) == 0x04, InteractiveIconEntryIter_size);
DSF_LAYOUT_ASSERT(sizeof(ActiveInteractiveIconIter) == 0x04, ActiveInteractiveIconIter_size);
DSF_LAYOUT_ASSERT(sizeof(InteractiveIconEntryIterRet) == 0x04, InteractiveIconEntryIterRet_size);
DSF_LAYOUT_ASSERT(sizeof(InteractiveIconEntryArray) == 0x26C4, InteractiveIconEntryArray_size);
DSF_LAYOUT_ASSERT(sizeof(IconProximityValue) == 0x10, IconProximityValue_size);
DSF_LAYOUT_ASSERT((sizeof(IconKeyedMapLink< KeyedMapPair<int32_t, bool8_t> >) == 0x08), IconKeyedMapLink_size);
DSF_LAYOUT_ASSERT((sizeof(IconKeyedMapNode< KeyedMapPair<int32_t, bool8_t> >) == 0x10), IconKeyedMapNode_size);
DSF_LAYOUT_ASSERT((sizeof(IconKeyedMapSentinelBase< KeyedMapPair<int32_t, bool8_t> >) == 0x08), IconKeyedMapSentinelBase_size);
DSF_LAYOUT_ASSERT((sizeof(IconPoolNodeStorage< KeyedMapPair<int32_t, bool8_t>, 5 >) == 0x5C), IconPoolNodeStorage_size);
DSF_LAYOUT_ASSERT((sizeof(IconKeyedMapIterator<int32_t, bool8_t>) == 0x04), IconKeyedMapIterator_size);
DSF_LAYOUT_ASSERT((sizeof(IconKeyedMapIterPair<int32_t, bool8_t>) == 0x08), IconKeyedMapIterPair_size);
DSF_LAYOUT_ASSERT((sizeof(IconFixedKeyedMap<int32_t, IconProximityValue, 5>) == 0xA4), IconProximityMap_size);
DSF_LAYOUT_ASSERT((sizeof(IconFixedKeyedMap<int32_t, bool8_t, 5>) == 0x68), IconTypeEnabledMap_size);

// ============================================================================
// 0x004601F0 - AIRouteGoal::~AIRouteGoal
// ============================================================================
struct AIRouteGoal {
    uint8_t m_payload[0x90]; // +0x04..+0x93
    int32_t m_goalType;      // +0x94

    virtual void *ScalarDeletingDtor(uint32_t) { return this; }
    ~AIRouteGoal();
};

DSF_LAYOUT_ASSERT(sizeof(AIRouteGoal) == 0x98, airg_size);
DSF_LAYOUT_ASSERT(offsetof(AIRouteGoal, m_goalType) == 0x94, airg_type);


#endif // DSF_MISCHIGHFANINLEAVES_H
