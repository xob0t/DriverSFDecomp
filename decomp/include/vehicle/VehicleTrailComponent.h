#ifndef DSF_VEHICLE_TRAIL_COMPONENT_H
#define DSF_VEHICLE_TRAIL_COMPONENT_H
#include "dsf_decomp.h"
#include <stddef.h>

class GameVehicle;
struct VehicleHandle;

struct VehicleRefHandle {
    GameVehicle *ptr;
    VehicleRefHandle() : ptr(0) {}
    VehicleRefHandle(GameVehicle *p) : ptr(p) {}
    VehicleRefHandle(const VehicleRefHandle &o) : ptr(o.ptr) {}
};

class VehicleTrailComponent {
public:
    int8_t   m_slotIndices[8]; // +0x00
    uint32_t m_activeTrailCount; // +0x08
    bool8_t  m_hasUpdated; // +0x0C
    uint8_t  m_pad_0D[3];

    void SetTrailColor(VehicleRefHandle veh, int32_t ownerId, const Vec4f *color);
    void SetInterceptedTrailsColor(VehicleHandle veh, const Vec4f *color);
    void SnapTransform(Mat44f worldMatrix);
    void OnAttach(VehicleHandle veh);
    bool HasActiveTrails() const;
    void RemoveTrailType(VehicleHandle veh, uint32_t trailType);
    void RemoveAllTrails(VehicleHandle veh);
    void AddTrailType(VehicleHandle veh, uint32_t trailType, uint32_t param6);
    void SetTrailAppearance(VehicleHandle veh, uint32_t trailType, float p3, uint32_t p4, uint32_t p5, uint32_t p6);
};

#define TRAIL_STATIC_ASSERT(cond, name) typedef char assert_trail_##name[(cond) ? 1 : -1]
TRAIL_STATIC_ASSERT(sizeof(VehicleRefHandle) == 4, ref_size);
TRAIL_STATIC_ASSERT(offsetof(VehicleRefHandle, ptr) == 0, ref_pointer);
TRAIL_STATIC_ASSERT(offsetof(VehicleTrailComponent, m_slotIndices) == 0, slots);
TRAIL_STATIC_ASSERT(offsetof(VehicleTrailComponent, m_activeTrailCount) == 8, active_count);
TRAIL_STATIC_ASSERT(offsetof(VehicleTrailComponent, m_hasUpdated) == 0xC, updated);
TRAIL_STATIC_ASSERT(sizeof(VehicleTrailComponent) == 0x10, component_size);
#undef TRAIL_STATIC_ASSERT

#endif
