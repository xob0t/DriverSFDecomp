#ifndef DSF_VEHICLE_AUDIO_MANAGER_H
#define DSF_VEHICLE_AUDIO_MANAGER_H

#include "common/dsf_base.h"

class VehicleEngineSound;
class GameVehicle;
struct GameVehicleCopyHandle;

struct VehiclePriorityLink {
    VehiclePriorityLink *prev, *next;
};

struct VehiclePriorityNode : VehiclePriorityLink {
    GameVehicle *vehicle;
    int32_t value;
};

struct VehiclePriorityPool {
    VehiclePriorityNode *freeHead;
    int32_t freeCount, activeCount;
    VehiclePriorityNode nodes[3];
    VehiclePriorityLink sentinel;
};

class VehicleAudioManager {
public:
    int32_t rescan_countdown;
    uint8_t pad04[0x141C];
    int32_t challenger_vehicle_count;
    uint8_t pad1424[0x0C];
    VehiclePriorityPool priority_override_pool;
    float active_ramp_timer;

    VehicleEngineSound *FindPlayerEngineSound(int32_t playerIdx);
    void SetChallengers();
    void RemovePriorityOverride(GameVehicleCopyHandle vehicle, bool8_t clearAll);
};

DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityNode, vehicle) == 8, vehicle_priority_handle);
DSF_LAYOUT_ASSERT(sizeof(VehiclePriorityNode) == 16, vehicle_priority_stride);
DSF_LAYOUT_ASSERT(sizeof(VehiclePriorityPool) == 0x44, vehicle_priority_pool_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPool, freeHead) == 0x0, VehiclePriorityPool_freeHead);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPool, freeCount) == 0x4, VehiclePriorityPool_freeCount);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPool, activeCount) == 0x8, VehiclePriorityPool_activeCount);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPool, nodes) == 0xC, VehiclePriorityPool_nodes);
DSF_LAYOUT_ASSERT(offsetof(VehiclePriorityPool, sentinel) == 0x3C, VehiclePriorityPool_sentinel);
DSF_LAYOUT_ASSERT(offsetof(VehicleAudioManager, priority_override_pool) == 0x1430, VehicleAudioManager_priority_override_pool);
DSF_LAYOUT_ASSERT(offsetof(VehicleAudioManager, active_ramp_timer) == 0x1474, VehicleAudioManager_active_ramp_timer);

DSF_LAYOUT_ASSERT(offsetof(VehicleAudioManager, challenger_vehicle_count) == 0x1420, VehicleAudioManager_challenger_vehicle_count);

#endif
