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

    __forceinline IntrusiveNode<GameVehicle *> *EraseNode(IntrusiveNode<GameVehicle *> *node) {
        IntrusiveNode<GameVehicle *> *prev = node->prev;
        IntrusiveNode<GameVehicle *> *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = pool_free_head;
        ++free_count;
        --active_count;
        pool_free_head = node;
        return next;
    }

    void Remove(GameVehicle *const &val);
    void PushBack(GameVehicle *const &val);
};

template <>
void FixedPoolList<GameVehicle *, 15>::Remove(GameVehicle *const &val);

template <>
void FixedPoolList<GameVehicle *, 16>::Remove(GameVehicle *const &val);

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList<GameVehicle *, 15>) == 0xC8, zap_vehicle_pool_15_size);
DSF_LAYOUT_ASSERT(sizeof(FixedPoolList<GameVehicle *, 16>) == 0xD4, zap_vehicle_pool_16_size);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
