#ifndef DSF_MINIMAP_TRAFFIC_SLOT_POOL_H
#define DSF_MINIMAP_TRAFFIC_SLOT_POOL_H

#include "dsf_decomp.h"

class TrafficSlotPool {
public:
    uint8_t m_pad_00[0x69794];

    ~TrafficSlotPool();
    void ResetOnInit();
    void ResetOnShutdown();
};

#define DSF_TRAFFIC_SLOT_POOL_STATIC_ASSERT(cond, name) typedef char dsf_traffic_slot_pool_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_SLOT_POOL_STATIC_ASSERT(sizeof(TrafficSlotPool) == 0x69794, TrafficSlotPool_size);
#undef DSF_TRAFFIC_SLOT_POOL_STATIC_ASSERT

#endif // DSF_MINIMAP_TRAFFIC_SLOT_POOL_H
