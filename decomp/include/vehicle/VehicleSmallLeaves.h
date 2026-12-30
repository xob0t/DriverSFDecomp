#ifndef DSF_VEHICLESMALLLEAVES_H
#define DSF_VEHICLESMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#include "vehicle/CharacterOccupantModelMgr.h"

#include "vehicle/VehiclePulseOverlayComponent.h"

class VehicleSpatialRoadProxy {
public:
    uint8_t m_pad_00[0xB9];    // +0x00..+0xB8
    uint8_t m_updateCountdown; // +0xB9
    uint8_t m_pad_BA[2];       // +0xBA..+0xBB

    void SetUpdateCountdown(uint32_t countdown);
    bool TickUpdateCountdown();
};

#include "vehicle/DrivingTrackers.h"

#include "vehicle/VehicleTrailComponent.h"

DSF_LAYOUT_ASSERT(sizeof(OccupantModelEntry) == 0x48, OccupantModelEntry_size);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_entries) == 0x0C, OccupantModelTable_entries);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelTable, m_count) == 0x12, OccupantModelTable_count);
DSF_LAYOUT_ASSERT(offsetof(CharacterOccupantModelMgr, m_table) == 0x0C, CharacterOccupantModelMgr_table);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialRoadProxy) == 0xBC, VehicleSpatialRoadProxy_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpatialRoadProxy, m_updateCountdown) == 0xB9, VehicleSpatialRoadProxy_countdown);
DSF_LAYOUT_ASSERT(sizeof(DrivingInAnAlleyTracker) == 0x04, DrivingInAnAlleyTracker_size);
DSF_LAYOUT_ASSERT(sizeof(HighSpeedDrivingTracker) == 0x04, HighSpeedDrivingTracker_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleTrailComponent, m_activeTrailCount) == 0x08, VehicleTrailComponent_count);

#endif // DSF_VEHICLESMALLLEAVES_H
