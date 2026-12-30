#ifndef DSF_DECOMP_MINIMAP_TRAFFIC_VEHICLE_POOL_H
#define DSF_DECOMP_MINIMAP_TRAFFIC_VEHICLE_POOL_H

#include <stddef.h>
#include "dsf_decomp.h"

// The selector already declares TrafficVehicle as a class. Keep its VC9 pointer mangling.
#ifndef DSF_SPIKE_TRAFFIC_ROAD_SELECTOR_H
struct TrafficVehicle;
#endif

struct TrafficDirtDamageRange {
    float m_maxDirt;
    float m_maxDamage;

    TrafficDirtDamageRange() {}
    TrafficDirtDamageRange(float maxDirt, float maxDamage)
        : m_maxDirt(maxDirt), m_maxDamage(maxDamage) {}
};

class TrafficVehiclePool {
public:
    uint8_t                               m_pad_00[0x5D43C];
    IntrusiveListSentinel<TrafficVehicle> m_activeSentinel;      // +0x5D43C
    uint8_t                               m_pad_5D444[0x18];     // +0x5D444 .. +0x5D45B
    TrafficDirtDamageRange                m_dirtDamageTable[25]; // +0x5D45C .. +0x5D524

    ~TrafficVehiclePool();
    void InitDirtDamageTable();
    void Reset();
    bool DestroyVehicle(TrafficVehicle *veh);
    void ReleaseVehicleKeepGameVehicle(TrafficVehicle *veh);
};

#define TVP_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
TVP_STATIC_ASSERT(sizeof(TrafficDirtDamageRange) == 0x8, assert_tddr_size);
TVP_STATIC_ASSERT(offsetof(TrafficDirtDamageRange, m_maxDirt) == 0x0, assert_tddr_dirt);
TVP_STATIC_ASSERT(offsetof(TrafficDirtDamageRange, m_maxDamage) == 0x4, assert_tddr_damage);
TVP_STATIC_ASSERT(offsetof(TrafficVehiclePool, m_activeSentinel) == 0x5D43C, assert_tvp_sentinel);
TVP_STATIC_ASSERT(offsetof(TrafficVehiclePool, m_dirtDamageTable) == 0x5D45C, assert_tvp_ddt);
TVP_STATIC_ASSERT(sizeof(TrafficVehiclePool) == 0x5D524, assert_tvp_size);
TVP_STATIC_ASSERT(__alignof(TrafficVehiclePool) == 4, assert_tvp_alignment);
#undef TVP_STATIC_ASSERT

#endif
