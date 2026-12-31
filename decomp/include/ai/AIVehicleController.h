#ifndef DSF_AI_VEHICLE_CONTROLLER_H
#define DSF_AI_VEHICLE_CONTROLLER_H

#include "common/IActiveLifeBehaviour.h"
// The pathfinder defines its full nav state and agent before including this
// header. The stuck and assistance callers use the smaller set of fields.
#ifndef DSF_DECOMP_AI_VEHICLE_PATHFINDER_H
#include "ai/AIPathVehicleState.h"
#endif
#include "ai/AIDrivingParams.h"
#include "ai/AITrackedTarget.h"
#include "ai/AIVec4.h"
#include <stddef.h>

class AIRoute;
struct AIRouteGoal;
struct TrackedRoadIdArray;

#define DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(cond, name) typedef char dsf_ai_vehicle_controller_assert_##name[(cond) ? 1 : -1]

// ---------------------------------------------------------------------------
// AILowLodDriveState
// ---------------------------------------------------------------------------
struct AILowLodDriveState {
    AIVec4       m_direction;       // +0x00
    AIVec4       m_position;        // +0x10
    AIRoadHandle m_roadHandle;      // +0x20
    uint16_t     m_pad_22;          // +0x22
    float        m_lateralOffset;   // +0x24 (Controller +0xF80)
    float        m_field_28;        // +0x28 (Controller +0xF84)
    float        m_distAlong;       // +0x2C (Controller +0xF88)
    float        m_field_30;        // +0x30 (Controller +0xF8C)
    float        m_field_34;        // +0x34 (Controller +0xF90)
    bool8_t      m_isValid;         // +0x38 (Controller +0xF94)
    uint8_t      m_pad_39[3];

    __declspec(noinline) void Reset();
    void SetLateralOffsetAndReset(float offset) {
        m_lateralOffset = offset;
        m_field_28 = 0.0f;
        Reset();
    }
};
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AILowLodDriveState, m_isValid) == 0x38, lowlod_valid);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(sizeof(AILowLodDriveState) == 0x3C, lowlod_size);

class ActiveLifeBehaviourSub {
public:
    uint8_t m_data[0x1C];
    ~ActiveLifeBehaviourSub();
};
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(sizeof(ActiveLifeBehaviourSub) == 0x1C, alb_sub_size);

// ---------------------------------------------------------------------------
// AIVehicleController
// ---------------------------------------------------------------------------
class AIVehicleController : public IActiveLifeBehaviour {
public:
    AIVehicleAgent          m_agent;                   // +0x0004..+0x0BBF
    AITrackedTargetArray    m_trackedTargets;          // +0x0BC0..+0x0C8B
    ActiveLifeBehaviourSub  m_behaviourSubcontroller;  // +0x0C8C..+0x0CA7
    AIDrivingParams         m_drivingParams;           // +0x0CA8..+0x0D7B
    AIVehicleNavState       m_navState;                // +0x0D7C..+0x0F5B
    AILowLodDriveState      m_lowLodDriveState;        // +0x0F5C..+0x0F97
    GameVehicle            *m_gameVehicle;             // +0x0F98
    uint8_t                 m_pad_F9C[0x148];          // +0x0F9C..+0x10E3
    int32_t                 m_aiLodLevel;              // +0x10E4

    uint8_t                 m_pad_10E8[0x10];
    bool8_t                 m_fakeDamageContactFlag;       // +0x10F8

    virtual ~AIVehicleController();
    AIVehicleController *ScalarDeletingDtor(uint8_t flags);

    void    Shutdown(bool8_t arg);
    void    ApplyDrivingParams(const AIDrivingParams *params);
    void    ApplyDrivingParamsThunk(int32_t presetIdx);
    void    SetIndicators(uint32_t a, uint32_t b);
    void    SetBehaviourAndGoal(int32_t behaviour, AIRouteGoal goal);
    void    SetTacticalAction(float duration);

    void    CollectTrackedTargetRoads(TrackedRoadIdArray *outRoads);
    int32_t HasContactOrFlagCD7() const;
    void    SetLodLevel(int32_t lodLevel);
    bool    DetachTrailerIfRoadLocked();
    bool    HasTrackedTarget(const GameVehicle *target) const;
    bool    PollTrackedTargetRoadChanged();
    int32_t FindPredefinedRouteJoinNode(const AIRoute *route) const;

    GameVehicle *ReadGameVehicle() const {
        return *const_cast<GameVehicle * const volatile *>(&m_gameVehicle);
    }
};
#if defined(_MSC_VER) && !defined(__clang__)
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_agent) == 0x004, ctrl_agent);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_trackedTargets) == 0xBC0, ctrl_targets);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_behaviourSubcontroller) == 0xC8C, ctrl_behav);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_drivingParams) == 0xCA8, ctrl_params);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_navState) == 0xD7C, ctrl_nav);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_lowLodDriveState) == 0xF5C, ctrl_lowlod);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_gameVehicle) == 0xF98, ctrl_veh);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_fakeDamageContactFlag) == 0x10F8, ctrl_contact);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(offsetof(AIVehicleController, m_aiLodLevel) == 0x10E4, ctrl_lod);
#endif

// End of the represented fields. The allocation extends beyond this view.
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(sizeof(AIVehicleController) == 0x10FC, ctrl_view_size);
DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT(__alignof(AIVehicleController) == 4, ctrl_align);

#undef DSF_AI_VEHICLE_CONTROLLER_STATIC_ASSERT

#endif
