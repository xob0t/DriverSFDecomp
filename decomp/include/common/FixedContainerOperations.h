#ifndef DSF_COMMON_FIXED_CONTAINER_OPERATIONS_H
#define DSF_COMMON_FIXED_CONTAINER_OPERATIONS_H

#include "common/dsf_base.h"
#include <new>

// The 16-bit links follow each task or character payload. The same links
// serve the free list and the active list, both terminated by 0xFFFF.
template <unsigned Stride, unsigned Capacity>
struct CharacterSlotPool {
    struct Slot {
        uint8_t payload[Stride - 4];
        uint16_t prev;
        uint16_t next;
    };

    DSF_LAYOUT_ASSERT(sizeof(Slot) == Stride, slot_size);
    DSF_LAYOUT_ASSERT(offsetof(Slot, prev) == Stride - 4, slot_prev);
    DSF_LAYOUT_ASSERT(offsetof(Slot, next) == Stride - 2, slot_next);

    uint16_t activeCount;
    uint16_t freeHead;
    uint16_t activeHead;
    uint16_t reserved;
    Slot slots[Capacity];

    __forceinline Slot *TakeFreeSlot() {
        if (freeHead == 0xFFFF) return 0;
        uint16_t index = freeHead;
        Slot *slot = &slots[freeHead];
        freeHead = slot->next;
        if (freeHead != 0xFFFF) slots[freeHead].prev = 0xFFFF;
        slot->prev = 0xFFFF;
        if (activeHead == 0xFFFF) {
            slot->next = 0xFFFF;
        } else {
            slots[activeHead].prev = index;
            slot->next = activeHead;
        }
        ++activeCount;
        activeHead = index;
        return slot;
    }
};

// A sentinel stores links only. Each real node extends that prefix with
// its value. The first link doubles as the free list link for unused nodes.
template <unsigned Words, unsigned Capacity>
struct FixedRecordList {
    struct Value { uint32_t words[Words]; };
    struct Link { Link *prev; Link *next; };
    struct Node : Link { Value value; };
    DSF_LAYOUT_ASSERT(sizeof(Value) == 4 * Words, value_size);
    DSF_LAYOUT_ASSERT(sizeof(Link) == 8, link_size);
    DSF_LAYOUT_ASSERT(sizeof(Node) == 8 + 4 * Words, node_size);

    Node *freeHead;
    uint32_t freeCount;
    uint32_t activeCount;
    Node nodes[Capacity];
    Link sentinel;

    __forceinline void Append(const Value *source) {
        Node *node = freeHead;
        if (freeCount) {
            Node *next = static_cast<Node *>(node->prev);
            new (&node->value) Value(*source);
            --freeCount;
            freeHead = next;
        } else {
            new (&node->value) Value(*source);
            ++freeHead;
        }
        ++activeCount;
        node->prev = sentinel.prev;
        node->next = &sentinel;
        sentinel.prev->next = node;
        sentinel.prev = node;
    }
};

// Only the sentinel and the link/key prefix of each sorted node are read.
template <typename Key, unsigned SentinelOffset>
struct SortedRecordIndex {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { Key key; };
    struct Range { Link *first; Link *last; };
    DSF_LAYOUT_ASSERT(sizeof(Link) == 8, link_size);
    DSF_LAYOUT_ASSERT(sizeof(Node) == sizeof(Link) + sizeof(Key), node_size);
    DSF_LAYOUT_ASSERT(sizeof(Range) == 8, range_size);

    Node *poolHead;
    uint32_t freeCount;
    uint32_t activeCount;
    uint8_t nodes[SentinelOffset - 0x0C];
    Link sentinel;

    __forceinline Range *FindRange(Range *out, const Key *key) {
        Link *first = sentinel.next;
        while (first != &sentinel && static_cast<Node *>(first)->key < *key)
            first = first->next;
        Link *last = first;
        while (last != &sentinel && *key >= static_cast<Node *>(last)->key)
            last = last->next;
        out->first = first;
        out->last = last;
        return out;
    }
};

struct PedestrianSlots : CharacterSlotPool<0x3B4, 600> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x3B4, 600> PedestrianSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(PedestrianSlotsLayout, freeHead) == 0x2, PedestrianSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(PedestrianSlotsLayout, activeHead) == 0x4, PedestrianSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(PedestrianSlotsLayout, slots) == 0x8, PedestrianSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(PedestrianSlots::Slot) == 0x3B4, PedestrianSlots_stride);

struct VehicleOccupantSlots : CharacterSlotPool<0x39C, 144> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x39C, 144> VehicleOccupantSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(VehicleOccupantSlotsLayout, freeHead) == 0x2, VehicleOccupantSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(VehicleOccupantSlotsLayout, activeHead) == 0x4, VehicleOccupantSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(VehicleOccupantSlotsLayout, slots) == 0x8, VehicleOccupantSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(VehicleOccupantSlots::Slot) == 0x39C, VehicleOccupantSlots_stride);

struct CutsceneCharacterSlots : CharacterSlotPool<0x358, 48> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x358, 48> CutsceneCharacterSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacterSlotsLayout, freeHead) == 0x2, CutsceneCharacterSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacterSlotsLayout, activeHead) == 0x4, CutsceneCharacterSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(CutsceneCharacterSlotsLayout, slots) == 0x8, CutsceneCharacterSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(CutsceneCharacterSlots::Slot) == 0x358, CutsceneCharacterSlots_stride);

struct PedSidewalkSlots : CharacterSlotPool<0x2C, 1024> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x2C, 1024> PedSidewalkSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSlotsLayout, freeHead) == 0x2, PedSidewalkSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSlotsLayout, activeHead) == 0x4, PedSidewalkSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSlotsLayout, slots) == 0x8, PedSidewalkSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(PedSidewalkSlots::Slot) == 0x2C, PedSidewalkSlots_stride);

struct InCarArmsTaskSlots : CharacterSlotPool<0xD8, 2> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0xD8, 2> InCarArmsTaskSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(InCarArmsTaskSlotsLayout, freeHead) == 0x2, InCarArmsTaskSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(InCarArmsTaskSlotsLayout, activeHead) == 0x4, InCarArmsTaskSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(InCarArmsTaskSlotsLayout, slots) == 0x8, InCarArmsTaskSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(InCarArmsTaskSlots::Slot) == 0xD8, InCarArmsTaskSlots_stride);

struct PedestrianTaskSlots : CharacterSlotPool<0xA8, 100> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0xA8, 100> PedestrianTaskSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(PedestrianTaskSlotsLayout, freeHead) == 0x2, PedestrianTaskSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(PedestrianTaskSlotsLayout, activeHead) == 0x4, PedestrianTaskSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(PedestrianTaskSlotsLayout, slots) == 0x8, PedestrianTaskSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(PedestrianTaskSlots::Slot) == 0xA8, PedestrianTaskSlots_stride);

struct OccupantTaskSlots : CharacterSlotPool<0x9C, 24> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x9C, 24> OccupantTaskSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(OccupantTaskSlotsLayout, freeHead) == 0x2, OccupantTaskSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(OccupantTaskSlotsLayout, activeHead) == 0x4, OccupantTaskSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(OccupantTaskSlotsLayout, slots) == 0x8, OccupantTaskSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(OccupantTaskSlots::Slot) == 0x9C, OccupantTaskSlots_stride);

struct CirclingBirdTaskSlots : CharacterSlotPool<0x68, 32> {
    Slot* Allocate();
};
typedef CharacterSlotPool<0x68, 32> CirclingBirdTaskSlotsLayout;
DSF_LAYOUT_ASSERT(offsetof(CirclingBirdTaskSlotsLayout, freeHead) == 0x2, CirclingBirdTaskSlotsLayout_freeHead);
DSF_LAYOUT_ASSERT(offsetof(CirclingBirdTaskSlotsLayout, activeHead) == 0x4, CirclingBirdTaskSlotsLayout_activeHead);
DSF_LAYOUT_ASSERT(offsetof(CirclingBirdTaskSlotsLayout, slots) == 0x8, CirclingBirdTaskSlotsLayout_slots);
DSF_LAYOUT_ASSERT(sizeof(CirclingBirdTaskSlots::Slot) == 0x68, CirclingBirdTaskSlots_stride);

struct PooledWords50 : FixedRecordList<1, 50> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<1, 50> PooledWords50Layout;
DSF_LAYOUT_ASSERT(offsetof(PooledWords50Layout, nodes) == 0xC, PooledWords50Layout_nodes);
DSF_LAYOUT_ASSERT(offsetof(PooledWords50Layout, sentinel) == 0x264, PooledWords50Layout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PooledWords50::Node) == 0xC, PooledWords50_stride);

struct PidRecordList : FixedRecordList<1, 101> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<1, 101> PidRecordListLayout;
DSF_LAYOUT_ASSERT(offsetof(PidRecordListLayout, nodes) == 0xC, PidRecordListLayout_nodes);
DSF_LAYOUT_ASSERT(offsetof(PidRecordListLayout, sentinel) == 0x4C8, PidRecordListLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PidRecordList::Node) == 0xC, PidRecordList_stride);

struct CharacterPointerList : FixedRecordList<1, 64> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<1, 64> CharacterPointerListLayout;
DSF_LAYOUT_ASSERT(offsetof(CharacterPointerListLayout, nodes) == 0xC, CharacterPointerListLayout_nodes);
DSF_LAYOUT_ASSERT(offsetof(CharacterPointerListLayout, sentinel) == 0x30C, CharacterPointerListLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(CharacterPointerList::Node) == 0xC, CharacterPointerList_stride);

struct PooledPairs30 : FixedRecordList<2, 30> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<2, 30> PooledPairs30Layout;
DSF_LAYOUT_ASSERT(offsetof(PooledPairs30Layout, nodes) == 0xC, PooledPairs30Layout_nodes);
DSF_LAYOUT_ASSERT(offsetof(PooledPairs30Layout, sentinel) == 0x1EC, PooledPairs30Layout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PooledPairs30::Node) == 0x10, PooledPairs30_stride);

struct ProfileSyncRecords : FixedRecordList<2, 304> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<2, 304> ProfileSyncRecordsLayout;
DSF_LAYOUT_ASSERT(offsetof(ProfileSyncRecordsLayout, nodes) == 0xC, ProfileSyncRecordsLayout_nodes);
DSF_LAYOUT_ASSERT(offsetof(ProfileSyncRecordsLayout, sentinel) == 0x130C, ProfileSyncRecordsLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(ProfileSyncRecords::Node) == 0x10, ProfileSyncRecords_stride);

struct TrafficVehicleRecords : FixedRecordList<189, 500> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<189, 500> TrafficVehicleRecordsLayout;
DSF_LAYOUT_ASSERT(offsetof(TrafficVehicleRecordsLayout, nodes) == 0xC, TrafficVehicleRecordsLayout_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficVehicleRecordsLayout, sentinel) == 0x5D43C, TrafficVehicleRecordsLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficVehicleRecords::Node) == 0x2FC, TrafficVehicleRecords_stride);

struct TrafficSlotRecords : FixedRecordList<7, 12000> {
    void PushBack(const Value *source);
};
typedef FixedRecordList<7, 12000> TrafficSlotRecordsLayout;
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotRecordsLayout, nodes) == 0xC, TrafficSlotRecordsLayout_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotRecordsLayout, sentinel) == 0x6978C, TrafficSlotRecordsLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficSlotRecords::Node) == 0x24, TrafficSlotRecords_stride);

struct ModelAudioIndex : SortedRecordIndex<int32_t, 0x2DC> {
    Range* EqualRange(Range *out, const int32_t *key);
};
typedef SortedRecordIndex<int32_t, 0x2DC> ModelAudioIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(ModelAudioIndexLayout, sentinel) == 0x2DC, ModelAudioIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(ModelAudioIndex::Link) == 8, ModelAudioIndex_stride);

struct VehicleModelStatsIndex : SortedRecordIndex<int32_t, 0x1C8C> {
    Range* EqualRange(Range *out, const int32_t *key);
};
typedef SortedRecordIndex<int32_t, 0x1C8C> VehicleModelStatsIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(VehicleModelStatsIndexLayout, sentinel) == 0x1C8C, VehicleModelStatsIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(VehicleModelStatsIndex::Link) == 8, VehicleModelStatsIndex_stride);

struct TrafficEventWeightIndex : SortedRecordIndex<int32_t, 0xE4> {
    Range* EqualRange(Range *out, const int32_t *key);
};
typedef SortedRecordIndex<int32_t, 0xE4> TrafficEventWeightIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(TrafficEventWeightIndexLayout, sentinel) == 0xE4, TrafficEventWeightIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficEventWeightIndex::Link) == 8, TrafficEventWeightIndex_stride);

struct VehicleSpecIndex : SortedRecordIndex<int32_t, 0x444> {
    __declspec(noinline) Range* EqualRange(Range *out, const int32_t *key);
};
typedef SortedRecordIndex<int32_t, 0x444> VehicleSpecIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(VehicleSpecIndexLayout, sentinel) == 0x444, VehicleSpecIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpecIndex::Link) == 8, VehicleSpecIndex_stride);

struct PresenceCategoryIndex : SortedRecordIndex<uint32_t, 0x1CC68> {
    Range* EqualRange(Range *out, const uint32_t *key);
};
typedef SortedRecordIndex<uint32_t, 0x1CC68> PresenceCategoryIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(PresenceCategoryIndexLayout, sentinel) == 0x1CC68, PresenceCategoryIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PresenceCategoryIndex::Link) == 8, PresenceCategoryIndex_stride);

struct PresenceStringIndex : SortedRecordIndex<uint32_t, 0x41AC> {
    Range* EqualRange(Range *out, const uint32_t *key);
};
typedef SortedRecordIndex<uint32_t, 0x41AC> PresenceStringIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(PresenceStringIndexLayout, sentinel) == 0x41AC, PresenceStringIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(PresenceStringIndex::Link) == 8, PresenceStringIndex_stride);

struct TrafficEventParamIndex : SortedRecordIndex<uint32_t, 0xAC> {
    Range* EqualRange(Range *out, const uint32_t *key);
};
typedef SortedRecordIndex<uint32_t, 0xAC> TrafficEventParamIndexLayout;
DSF_LAYOUT_ASSERT(offsetof(TrafficEventParamIndexLayout, sentinel) == 0xAC, TrafficEventParamIndexLayout_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficEventParamIndex::Link) == 8, TrafficEventParamIndex_stride);

template<unsigned Words>
struct RecordNodePool {
    struct Value { uint32_t words[Words]; };
    struct Node { Node *prev, *next; Value value; };
    Node *head;
    uint32_t freeCount;
    uint32_t usedCount;


    DSF_LAYOUT_ASSERT(sizeof(Node) == 8 + 4 * Words, node_stride);

    __forceinline Node *Take(const Value *src) {
        Node *node = head;
        if (freeCount) {
            Node *next = node->prev;
            if (&node->value)
                node->value = *src;
            --freeCount;
            ++usedCount;
            head = next;
        } else {
            if (&node->value)
                node->value = *src;
            ++head;
            ++usedCount;
        }
        return node;
    }
};

struct ReflectedLocalPlayerMap : RecordNodePool<10> {
    Node *AllocNode(const Value *src);
};
struct TrafficInterloperPool : RecordNodePool<16> {
    Node *AllocNode(const Value *src);
};
struct RecordPool32 : RecordNodePool<6> {
    Node *AllocNode(const Value *src);
};

DSF_LAYOUT_ASSERT(offsetof(ReflectedLocalPlayerMap::Node, value) == 8, player_node_value);
DSF_LAYOUT_ASSERT(offsetof(TrafficInterloperPool::Node, value) == 8, traffic_node_value);
DSF_LAYOUT_ASSERT(offsetof(RecordPool32::Node, value) == 8, record32_value);
DSF_LAYOUT_ASSERT(sizeof(ReflectedLocalPlayerMap::Node) == 48, local_player_node);
DSF_LAYOUT_ASSERT(sizeof(TrafficInterloperPool::Node) == 72, traffic_interloper_node);
DSF_LAYOUT_ASSERT(sizeof(RecordPool32::Node) == 32, record32_node);

#endif
