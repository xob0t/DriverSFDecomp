#ifndef DSF_DECOMP_FELONY_AND_VEHICLE_H
#define DSF_DECOMP_FELONY_AND_VEHICLE_H

#include "dsf_decomp.h"
#include "vehicle/TrafficEvent.h"

#include <stddef.h>

class VehicleTrailManager;

struct EngineDirectory {
    uint8_t              m_pad_00[0x308];
    VehicleTrailManager *m_vehicleTrailManager; // +0x308
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();
extern float __cdecl GameVehicleResource_ComputeDisplayedSpeed(float speed);

class VehicleTrailManager {
public:
    int32_t GetInterceptingTrailCount(class GameVehicle *veh) const;
};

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

#endif // DSF_DECOMP_FELONY_AND_VEHICLE_H
