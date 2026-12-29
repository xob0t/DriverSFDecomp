#ifndef DSF_AI_PATH_VEHICLE_STATE_H
#define DSF_AI_PATH_VEHICLE_STATE_H

#include "ai/AIVec4.h"
#include <stddef.h>

class AIRoute;
class AIVehicleController;
class VehicleTrajectoryBuffer;

#define DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(cond, name) typedef char dsf_ai_path_vehicle_state_assert_##name[(cond) ? 1 : -1]

struct AIVehicleNavState {
    uint8_t m_pad_000[0x98];
    AIVec4  m_orientationA; // +0x98
    uint8_t m_pad_0A8[0x138];

    void SetStuckPosition(const AIVec4 &pos);
};
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(offsetof(AIVehicleNavState, m_orientationA) == 0x98, nav_orienta);
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(sizeof(AIVehicleNavState) == 0x1E0, nav_size);

class AIVehicleAgent {
public:
    uint8_t                  m_pad_000[0xB74];
    VehicleTrajectoryBuffer *m_trajectoryBuffer;           // +0xB74
    AIVehicleController     *m_controller;                 // +0xB78
    AIRoute                 *m_activeBehaviour;            // +0xB7C
    float                    m_pathAgeSec;                 // +0xB80
    float                    m_field_B84;                  // +0xB84
    bool8_t                  m_hasValidPath;               // +0xB88
    bool8_t                  m_field_B89;                  // +0xB89
    bool8_t                  m_isInitialised;              // +0xB8A
    bool8_t                  m_field_B8B;                  // +0xB8B
    bool8_t                  m_field_B8C;                  // +0xB8C
    uint8_t                  m_pad_B8D[3];                 // +0xB8D..+0xB8F
    int32_t                  m_pendingPathRequestId;       // +0xB90
    int32_t                  m_pendingRouteRequestId;      // +0xB94
    int32_t                  m_pendingDynamicRequestCount; // +0xB98
    uint8_t                  m_pad_B9C[0x20];              // +0xB9C..+0xBBB

    ~AIVehicleAgent();
    void Shutdown(bool8_t resetPendingHandles);
    void ApplyPlannedTrajectory(VehicleTrajectoryBuffer *traj);
    void CancelDynamicRequest(const int32_t &requestId);
    void RequeuePendingPathOnLodChange();
    void OnPathCompleted(VehicleTrajectoryBuffer *traj, uint32_t unusedFlag);
    void OnDynamicPathCompleted(VehicleTrajectoryBuffer *traj);
};
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(offsetof(AIVehicleAgent, m_trajectoryBuffer) == 0xB74, agent_traj);
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(offsetof(AIVehicleAgent, m_pendingPathRequestId) == 0xB90, agent_pathid);
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(offsetof(AIVehicleAgent, m_pendingDynamicRequestCount) == 0xB98, agent_dyn);
DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT(sizeof(AIVehicleAgent) == 0xBBC, agent_size);

#undef DSF_AI_PATH_VEHICLE_STATE_STATIC_ASSERT

#endif
