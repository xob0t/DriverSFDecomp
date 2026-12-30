#ifndef DSF_VEHICLE_PHYSICS_PARTS_CORE_H
#define DSF_VEHICLE_PHYSICS_PARTS_CORE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

class PhysicsVehicle;

// Layout-compatible with DashGaugesSlot (decomp/include/vehicle/VehicleSpecVsct.h, sizeof == 0x98).
struct DashGaugeState {
    float           m_needleValues[7];        // +0x00..+0x1B
    float           m_digitalUvOffsets[7][4]; // +0x1C..+0x8B
    PhysicsVehicle *m_attachedVehicle;        // +0x8C
    float           m_smoothedRpm;            // +0x90
    bool8_t         m_lightsOrDimFlag;        // +0x94
    uint8_t         m_pad_95[3];              // +0x95..+0x97
};

struct DashGaugeStateArray {
    DashGaugeState m_slots[2]; // +0x000..+0x12F

    void UnbindVehicle(int32_t viewportIdx, PhysicsVehicle *vehicle);
};

int32_t __cdecl VehiclePart_IsProtectedExplosionPart(int32_t partType, int32_t partId);
bool8_t __cdecl VehiclePart_IsSideDoorOrWindow(int32_t partId);
int32_t __cdecl VehiclePart_CanHingeOpen(int32_t partId, uint32_t partFlags);
bool8_t __cdecl VehiclePart_CanBreakLoose(int32_t partType, int32_t partId, uint32_t partFlags);
int32_t __cdecl VehiclePart_MapWheelPartIdToIndex(int32_t partId);

DSF_LAYOUT_ASSERT(sizeof(DashGaugeState) == 0x98, DashGaugeState_size);
DSF_LAYOUT_ASSERT(offsetof(DashGaugeState, m_attachedVehicle) == 0x8C, DashGaugeState_attachedVehicle);
DSF_LAYOUT_ASSERT(sizeof(DashGaugeStateArray) == 0x130, DashGaugeStateArray_size);

#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_VEHICLE_PHYSICS_PARTS_CORE_H
