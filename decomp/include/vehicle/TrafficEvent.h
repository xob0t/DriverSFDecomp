#ifndef DSF_DECOMP_VEHICLE_TRAFFIC_EVENT_H
#define DSF_DECOMP_VEHICLE_TRAFFIC_EVENT_H

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"

class GameVehicle;
class TrafficEventSpawnerBase;

// ---------------------------------------------------------------------------
// Intrusive fixed-pool list with placement-new allocation & base-class sentinel
// ---------------------------------------------------------------------------
#include "common/PoolListBase.h"

#include "common/FixedPoolContainer.h"

#include "common/IActiveLifeBehaviour.h"

class IActiveLifeSlot0 : public IActiveLifeBehaviour {};
class IActiveLifeSlot1 : public IActiveLifeBehaviour {};
class IActiveLifeSlot2 : public IActiveLifeBehaviour {};

class TrafficEvent : public IActiveLifeSlot0,
                     public IActiveLifeSlot1,
                     public IActiveLifeSlot2 {
public:
    LaggedFibRng                         m_rng;                 // +0x0C (0x48)
    FixedPoolContainer<GameVehicle *, 10> m_vehicles;           // +0x54 (0x8C)
    uint8_t                              m_vehicleAiStateMap[0xB8]; // +0xE0..+0x197
    Vec4f                                m_centroidPos;         // +0x198
    TrafficEventSpawnerBase             *m_ownerSpawner;        // +0x1A8
    float                                m_farDespawnTimer;     // +0x1AC
    float                                m_farDespawnTimeout;   // +0x1B0
    int32_t                              m_eventState;          // +0x1B4

    TrafficEvent();
    virtual ~TrafficEvent();
    virtual void RemoveVehicle(GameVehicle *veh) {}
    virtual void SetOwnerSpawner(TrafficEventSpawnerBase *spawner);
    virtual bool StartEvent(uint32_t param);

    void SetTrailsEnabled(bool enabled);
};

class TrafficEventPlayerTargeted : public TrafficEvent {
public:
    GameVehicle *m_primaryVehicle; // +0x1B8

    TrafficEventPlayerTargeted();
    virtual ~TrafficEventPlayerTargeted();
    virtual void RemoveVehicle(GameVehicle *veh) {}
    virtual bool StartEvent(uint32_t param) { return false; }
};

class TrafficFelony : public TrafficEvent {
public:
    GameVehicle *m_evaderVehicle; // +0x1B8

    TrafficFelony();
    virtual ~TrafficFelony();
    virtual void RemoveVehicle(GameVehicle *veh) {}
    virtual bool StartEvent(uint32_t param) { return false; }

    void UpdateCentroidFromEvader();
    static uint32_t __cdecl PickRandomChaserModelUID();
    bool ShouldAbort();
    void AbortInternal();
    void CheckAbort();
    static bool __cdecl IsExcludedModelId(int32_t modelId);
};

#define TRAFFIC_EVENT_STATIC_ASSERT(cond, name) typedef char assert_traffic_event_##name[(cond) ? 1 : -1]
TRAFFIC_EVENT_STATIC_ASSERT(sizeof(TrafficEvent) == 0x1B8, base_size);
TRAFFIC_EVENT_STATIC_ASSERT(sizeof(TrafficFelony) == 0x1BC, felony_size);
#undef TRAFFIC_EVENT_STATIC_ASSERT

#define DSF_TRAFFIC_EVENT_STATIC_ASSERT(cond, name) typedef char dsf_traffic_event_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_EVENT_STATIC_ASSERT(sizeof(TrafficEventPlayerTargeted) == 0x1BC, TrafficEventPlayerTargeted_size);
#undef DSF_TRAFFIC_EVENT_STATIC_ASSERT

#endif // DSF_DECOMP_VEHICLE_TRAFFIC_EVENT_H
