#ifndef DSF_TRACKED_NEARBY_VEHICLE_SET_H
#define DSF_TRACKED_NEARBY_VEHICLE_SET_H
#include "common/dsf_base.h"
#include "common/PoolListLink.h"
#include "common/VehicleDeletionListener.h"
#include <stddef.h>
class GameVehicle;
// TrackedNearbyVehicleSet: deletion listener + 64-slot pooled list of GameVehicle*
struct TrackedVehiclePool64 {
    dsf::PoolListNode<GameVehicle *> *m_freeHead;
    uint32_t                          m_freeCount;
    uint32_t                          m_activeCount;
    dsf::PoolListNode<GameVehicle *>  m_nodes[64];
    dsf::PoolListLink<GameVehicle *>  m_sentinel;
};

class TrackedNearbyVehicleSet : public IVehicleDeletionListener {
public:
    Vec4f                  m_centerPos;    // +0x004
    float                  m_queryRadius;  // +0x014
    uint8_t                m_pad_018[0x0C];// +0x018..+0x023
    bool8_t                m_needsRefresh; // +0x024
    uint8_t                m_pad_025[0x03];// +0x025..+0x027
    TrackedVehiclePool64   m_vehicles;     // +0x028..+0x33B

    virtual ~TrackedNearbyVehicleSet();
    TrackedVehiclePool64 *MarkDirtyAndGetList();
    void RegisterDeletionListeners();
    void UnregisterDeletionListeners();
};

typedef dsf::PoolListLink<GameVehicle *> TrackedVehicleLink;
typedef dsf::PoolListNode<GameVehicle *> TrackedVehicleNode;
DSF_LAYOUT_ASSERT(sizeof(TrackedVehicleLink) == 0x8, tracked_link_size);
DSF_LAYOUT_ASSERT(sizeof(TrackedVehicleNode) == 0xC, tracked_node_size);
DSF_LAYOUT_ASSERT(sizeof(TrackedVehiclePool64) == 0x314, tracked_pool_size);
DSF_LAYOUT_ASSERT(offsetof(TrackedVehiclePool64, m_nodes) == 0xC, tracked_pool_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrackedVehiclePool64, m_sentinel) == 0x30C, tracked_pool_sentinel);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) == 0x28, tracked_set_pool);
DSF_LAYOUT_ASSERT(sizeof(TrackedNearbyVehicleSet) == 0x33C, tracked_set_size);

DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_needsRefresh) == 0x24, TrackedNearbyVehicleSet_m_needsRefresh);

#endif
