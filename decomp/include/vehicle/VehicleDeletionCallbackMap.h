#ifndef DSF_VEHICLE_DELETION_CALLBACK_MAP_H
#define DSF_VEHICLE_DELETION_CALLBACK_MAP_H

#include "common/dsf_base.h"
#include <stddef.h>

class GameVehicle;
struct VehicleDeletionCallbackNode;

struct ListenerMapLink {
    ListenerMapLink *prev;
    ListenerMapLink *next;
};

struct ListenerMapNode : ListenerMapLink {
    GameVehicle                 *key;
    VehicleDeletionCallbackNode *value;
};

struct ListenerRange {
    ListenerMapLink *first;
    ListenerMapLink *last;
};

struct ListenerMapConstIter {
    const ListenerMapLink *node;
    ListenerMapConstIter(const ListenerMapLink *n) : node(n) {}
    bool operator!=(const ListenerMapConstIter &rhs) const { return node != rhs.node; }
    const ListenerMapNode *operator->() const { return static_cast<const ListenerMapNode *>(node); }
};

class VehicleDeletionCallbackMap {
public:
    ListenerMapNode *freeHead;       // +0x0000
    uint32_t         freeCount;      // +0x0004
    uint32_t         activeCount;    // +0x0008
    ListenerMapNode  entries[700];   // +0x000C..+0x2BCB
    ListenerMapLink  sentinel;       // +0x2BCC..+0x2BD3
    uint8_t          m_pad_2BD4[4];  // +0x2BD4..+0x2BD7
    bool8_t          m_isDispatching;// +0x2BD8
    uint8_t          m_pad_2BD9[3];  // +0x2BD9..+0x2BDB

    __declspec(noinline) ListenerRange *EqualRange(ListenerRange *range, GameVehicle *const *key) const;
    __declspec(noinline) bool HasListeners(GameVehicle *vehicle) const;
    void RemoveMatching(GameVehicle *vehicle, const VehicleDeletionCallbackNode *keyNode);
    __forceinline ListenerMapConstIter End() const {
        return ListenerMapConstIter(&sentinel);
    }

    __forceinline ListenerMapConstIter Find(GameVehicle *const &vehicle) const {
        ListenerRange range;
        EqualRange(&range, &vehicle);
        if (range.first != range.last) {
            return ListenerMapConstIter(range.first);
        }
        return End();
    }

    int32_t CountForVehicle(GameVehicle *vehicle) const;
    void InitPool();
    void DispatchAndClear(GameVehicle *vehicle);
};

DSF_LAYOUT_ASSERT(sizeof(ListenerRange) == 8, deletion_range_size);
DSF_LAYOUT_ASSERT(sizeof(ListenerMapLink) == 8, deletion_link_size);
DSF_LAYOUT_ASSERT(offsetof(ListenerMapLink, prev) == 0, deletion_link_prev);
DSF_LAYOUT_ASSERT(offsetof(ListenerMapLink, next) == 4, deletion_link_next);
DSF_LAYOUT_ASSERT(sizeof(ListenerMapNode) == 0x10, deletion_node_size);
DSF_LAYOUT_ASSERT(offsetof(ListenerMapNode, key) == 8, deletion_node_key);
DSF_LAYOUT_ASSERT(offsetof(ListenerMapNode, value) == 0xC, deletion_node_value);
DSF_LAYOUT_ASSERT(sizeof(VehicleDeletionCallbackMap) == 0x2BDC, deletion_map_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, freeHead) == 0, deletion_free_head);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, freeCount) == 4, deletion_free_count);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, activeCount) == 8, deletion_active_count);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, entries) == 0xC, deletion_entries);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, sentinel) == 0x2BCC, deletion_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleDeletionCallbackMap, m_isDispatching) == 0x2BD8, deletion_dispatching);

#endif // DSF_VEHICLE_DELETION_CALLBACK_MAP_H
