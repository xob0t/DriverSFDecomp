#include "vehicle/FelonyAndVehicle.h"
#include "vehicle/VehicleTrailComponent.h"
#include "vehicle/VehicleHandle.h"
#include "common/ServiceSlotRef.h"

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) g_Engine = Engine_GetSingleton();
    return g_Engine;
}

static inline ServiceSlotRef<VehicleTrailManager> GetVehicleTrailManagerRef() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    ServiceSlotRef<VehicleTrailManager> ref;
    ref.ptr = g_Engine->m_vehicleTrailManager;
    return ref;
}

// FUNCTION: DRIVER 0x008E92D0
void VehicleTrailComponent::SetInterceptedTrailsColor(VehicleHandle veh, const Vec4f *color) {
    GetVehicleTrailManagerRef()->SetInterceptedTrailsColor(veh.ptr, color);
}

// FUNCTION: DRIVER 0x008E9300
void VehicleTrailComponent::SnapTransform(Mat44f worldMatrix) {
    int8_t *it = m_slotIndices;
    int8_t *end = m_slotIndices + m_activeTrailCount;
    for (; it != end; ++it) {
        VehicleTrailManager *mgr = GetEngine()->m_vehicleTrailManager;
        if (mgr->IsSlotActive(*it)) {
            mgr->SnapSlotTransform(*it, &worldMatrix);
        }
    }
}
