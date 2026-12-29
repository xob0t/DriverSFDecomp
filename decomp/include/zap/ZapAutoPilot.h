#ifndef DSF_ZAP_AUTO_PILOT_H
#define DSF_ZAP_AUTO_PILOT_H

#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
#include <stddef.h>

class GameVehicle;
class RoadSegment;

struct RouteStep {
    RoadSegment *m_roadSegment;
    uint32_t     m_direction;
};

struct ZapAutoPilotRoute {
    RouteStep m_steps[8]; // +0x00
    uint32_t  m_count;    // +0x40

    ZapAutoPilotRoute() : m_count(0) {}
    ZapAutoPilotRoute &operator=(const ZapAutoPilotRoute &src);
};

class ZapAutoPilot {
public:
    LaggedFibRng      m_rng;                      // +0x00
    int32_t           m_autopilotMode;            // +0x48
    ZapAutoPilotRoute m_plannedRoute;             // +0x4C (+0x8C = m_count)
    Vec4f             m_destinationPos;           // +0x90
    Vec4f             m_currentPos;               // +0xA0
    Mat44f            m_lookaheadNear;            // +0xB0
    Mat44f            m_lookaheadFar;             // +0xF0
    RoadSegment      *m_destinationRoadSegment;   // +0x130
    RoadSegment      *m_currentRoadSegment;       // +0x134
    uint32_t          m_roadDirection;            // +0x138
    float             m_distanceAlongRoad;        // +0x13C
    uint16_t         *m_activeJunctionTurn;       // +0x140
    uint8_t           m_pad_144[0x10];            // +0x144
    float             m_lateralOffset;            // +0x154
    float             m_targetLateralOffset;      // +0x158
    float             m_lateralSmoother[3];       // +0x15C
    int32_t           m_vehicleFollowTimerTicks;  // +0x168
    GameVehicle      *m_followedVehicle;          // +0x16C
    float             m_followedVehicleZapTimer;  // +0x170
    GameVehicle      *m_targetVehicle;            // +0x174
    uint32_t          m_filterModelId;            // +0x178
    void             *m_trafficSettingsTable;     // +0x17C

    ~ZapAutoPilot();
    void Reset();
    void AcquireInitialRoadSegment();
    void ResolveInitialDirection();
    void ResolveDirectionToTargetVehicle();
    void PickRandomDestinationRoad();
    void SyncDestinationFromTargetVehicle();
    void ReplanRouteIfNeeded();
    void UpdateFollowedVehicleLookAhead();
    void UpdateLaneOffset();
    void UpdateRoadSegmentFollow();
    void UpdateJunctionTurn();
    void CheckTargetVehicleProximityCapture();
    void ComputeAndInjectSteeringInput();
    void AcquireNearbyVehicleToFollow();
    void UpdateFollowedVehicleZapTimer();
    void UpdateFreeRoamMode();
    void UpdateTargetChaseMode();
    void Update();
};

#define ZAP_AUTOPILOT_STATIC_ASSERT(cond, name) typedef char dsf_sa_##name[(cond) ? 1 : -1]
ZAP_AUTOPILOT_STATIC_ASSERT(sizeof(RouteStep) == 8, size_ap_step);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilotRoute, m_count) == 0x40, off_ap_count);
ZAP_AUTOPILOT_STATIC_ASSERT(sizeof(ZapAutoPilotRoute) == 0x44, size_ap_route);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_plannedRoute) == 0x4C, off_ap_route);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_autopilotMode) == 0x48, off_ap_mode);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_currentPos) == 0xA0, off_ap_pos);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_currentRoadSegment) == 0x134, off_ap_seg);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_vehicleFollowTimerTicks) == 0x168, off_ap_ticks);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_targetVehicle) == 0x174, off_ap_target);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_activeJunctionTurn) == 0x140, off_ap_turn);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_lateralOffset) == 0x154, off_ap_lateral);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_filterModelId) == 0x178, off_ap_model);
ZAP_AUTOPILOT_STATIC_ASSERT(offsetof(ZapAutoPilot, m_trafficSettingsTable) == 0x17C, off_ap_traffic);
ZAP_AUTOPILOT_STATIC_ASSERT(sizeof(ZapAutoPilot) == 0x180, size_ap);
#undef ZAP_AUTOPILOT_STATIC_ASSERT

#endif
