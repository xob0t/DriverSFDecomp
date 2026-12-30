#ifndef DSF_DECOMP_ZAP_FIXED_LIST_H
#define DSF_DECOMP_ZAP_FIXED_LIST_H

#include "common/dsf_base.h"
#include "common/PoolListLink.h"

class GameVehicle;

template <typename T, int Capacity>
struct FixedList {
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    Node                     *m_nextFreeOrBump; // +0x00
    uint32_t                  m_freeCount;      // +0x04
    uint32_t                  m_count;          // +0x08
    Node                      m_pool[Capacity]; // +0x0C
    Link                      m_sentinel;       // +0x0C + Capacity*sizeof(Node)

    void PopBack();
    void PushBack(const T &value);
};

typedef FixedList<GameVehicle *, 10> FixedVehicleList10;
typedef FixedList<float, 10>         FixedFloatList10;

DSF_LAYOUT_ASSERT(sizeof(FixedVehicleList10::Link) == 8, zap_list_link);
DSF_LAYOUT_ASSERT(sizeof(FixedVehicleList10::Node) == 12, zap_vehicle_node);
DSF_LAYOUT_ASSERT(offsetof(FixedVehicleList10::Node, value) == 8, zap_vehicle_value);
DSF_LAYOUT_ASSERT(offsetof(FixedVehicleList10, m_sentinel) == 0x84, zap_vehicle_sentinel);
DSF_LAYOUT_ASSERT(offsetof(FixedFloatList10, m_sentinel) == 0x84, zap_float_sentinel);
DSF_LAYOUT_ASSERT(sizeof(FixedVehicleList10) == 0x8C, zap_vehicle_list);
DSF_LAYOUT_ASSERT(sizeof(FixedFloatList10) == 0x8C, zap_float_list);

DSF_LAYOUT_ASSERT(sizeof(FixedList<GameVehicle *, 10>) == 0x8C, fixed_list_veh10_size);
DSF_LAYOUT_ASSERT(sizeof(FixedList<float, 10>) == 0x8C, fixed_list_flt10_size);

#endif
