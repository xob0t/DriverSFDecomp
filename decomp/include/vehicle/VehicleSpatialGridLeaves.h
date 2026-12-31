#ifndef DSF_VEHICLESPATIALGRIDLEAVES_H
#define DSF_VEHICLESPATIALGRIDLEAVES_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "common/OBB.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Minimal layout-compatible view of GameVehicle matching decomp/include/vehicle/GameVehicleKinematics.h (sizeof == 0x5F4)
class GameVehicle {
public:
    uint8_t      m_pad_000[0x598];
    GameVehicle *m_spatialNextVehicle; // +0x598
    GameVehicle *m_spatialPrevVehicle; // +0x59C
    int32_t      m_spatialCellId;      // +0x5A0
    uint8_t      m_pad_5A4[0x50];      // +0x5A4..+0x5F3

    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
};

#include "vehicle/VehicleSpatialGrid.h"

#include "vehicle/TrackedNearbyVehicleSet.h"

DSF_LAYOUT_ASSERT(sizeof(OBB) == 0x40, OBB_size);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, GameVehicle_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialNextVehicle) == 0x598, GV_spatialNext);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialPrevVehicle) == 0x59C, GV_spatialPrev);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialCellId) == 0x5A0, GV_spatialCellId);
DSF_LAYOUT_ASSERT(sizeof(VehicleCellList) == 0x0C, VehicleCellList_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleCellIterator) == 0x04, VehicleCellIterator_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid::CellNode) == 0x18, VSG_CellNode_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid::CellNode, m_vehicles) == 0x0C, VSG_CellNode_vehicles);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_cellHashBuckets) == 0x41AC, VSG_buckets);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_activeCellsHead) == 0x4CA0, VSG_activeHead);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_originX) == 0x6D90, VSG_originX);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialGrid, m_originZ) == 0x6D94, VSG_originZ);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialGrid) == 0x6DA8, VSG_size);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) == 0x28, TNVS_vehicles);
DSF_LAYOUT_ASSERT(offsetof(TrackedNearbyVehicleSet, m_vehicles) + offsetof(TrackedVehiclePool64, m_sentinel) == 0x334, TNVS_sentinel);

#endif // DSF_VEHICLESPATIALGRIDLEAVES_H
