#ifndef DSF_DECOMP_FELONY_AND_VEHICLE_H
#define DSF_DECOMP_FELONY_AND_VEHICLE_H

#include "dsf_decomp.h"
#include "vehicle/TrafficEvent.h"

#include <stddef.h>

#include "vehicle/VehicleTrailLeaves.h"

struct EngineDirectory {
    uint8_t              m_pad_00[0x308];
    VehicleTrailManager *m_vehicleTrailManager; // +0x308
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();
extern float __cdecl GameVehicleResource_ComputeDisplayedSpeed(float speed);

// VehicleTrailManager is defined canonically in vehicle/VehicleTrailLeaves.h
// (replaces the former 1-byte stub with the full 0x10DF4-byte layout while
// preserving GetInterceptingTrailCount and exact line numbers below).
//

class GameVehicle {
public:
    void *m_vftable; // +0x00
    float GetSpeed();
    float GetDisplayedSpeed();
    int32_t GetInterceptingTrailCount();
};

class SelfRightVehicleList : public IActiveLifeBehaviour {
public:
    void UnregisterAndClearLists();
    virtual ~SelfRightVehicleList();
};

class DamageFakerVehicleList : public IActiveLifeBehaviour {
public:
    void UnregisterAndClear();
    virtual ~DamageFakerVehicleList();
};

#define DSF_FELONY_AND_VEHICLE_STATIC_ASSERT(cond, name) typedef char dsf_felony_and_vehicle_sa_##name[(cond) ? 1 : -1]
DSF_FELONY_AND_VEHICLE_STATIC_ASSERT(offsetof(EngineDirectory, m_vehicleTrailManager) == 0x308, EngineDirectory_m_vehicleTrailManager);
#undef DSF_FELONY_AND_VEHICLE_STATIC_ASSERT

#endif // DSF_DECOMP_FELONY_AND_VEHICLE_H
