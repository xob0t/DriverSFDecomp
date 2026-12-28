#ifndef DSF_ZAP_VEHICLE_POOL_H
#define DSF_ZAP_VEHICLE_POOL_H

#include "dsf_decomp.h"

class GameVehicle;

// The vehicle pools use typed free links and clear their sentinel on construction.
template <int Capacity>
struct FixedPoolList<GameVehicle *, Capacity> {
    IntrusiveNode<GameVehicle *>         *pool_free_head;
    uint32_t                             free_count;
    uint32_t                             active_count;
    IntrusiveNode<GameVehicle *>          nodes[Capacity];
    IntrusiveListSentinel<GameVehicle *>  sentinel;

    FixedPoolList() {
        Clear();
    }

    void Clear() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }

    bool Contains(GameVehicle *const &val) const {
        const IntrusiveNode<GameVehicle *> *end = reinterpret_cast<const IntrusiveNode<GameVehicle *> *>(&sentinel);
        const IntrusiveNode<GameVehicle *> *it = sentinel.next;
        while (it != end && !(it->value == val)) {
            it = it->next;
        }
        return it != end;
    }

    uint32_t Size() const {
        return active_count;
    }

    IntrusiveNode<GameVehicle *> *Begin() {
        return sentinel.next;
    }

    IntrusiveNode<GameVehicle *> *End() {
        return reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    }

    void Remove(GameVehicle *const &val);
    void PushBack(GameVehicle *const &val);
};

template <>
void FixedPoolList<GameVehicle *, 15>::Remove(GameVehicle *const &val);

template <>
void FixedPoolList<GameVehicle *, 16>::Remove(GameVehicle *const &val);

#endif
