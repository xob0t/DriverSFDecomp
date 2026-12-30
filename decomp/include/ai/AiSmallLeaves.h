#ifndef DSF_AISMALLLEAVES_H
#define DSF_AISMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "ai/AIRoute.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Mirror of AIVehicleController (decomp/include/ai/AIVehicleController.h)
// exposing AIDrivingParams::m_accidentProbability (+0xCA8 + 0xBC = +0xD64)
// and AIVehicleNavState::m_tacticalActionTimer (+0xD7C + 0xC4 = +0xE40).
struct AIVehicleDrivingParamsView {
    uint8_t m_pad_00[0xBC];          // +0x00..+0xBB
    float   m_accidentProbability;   // +0xBC (Controller +0xD64)
    uint8_t m_pad_C0[0x14];          // +0xC0..+0xD3
};

struct AIVehicleNavStateView {
    uint8_t m_pad_00[0xC4];          // +0x00..+0xC3
    float   m_tacticalActionTimer;   // +0xC4 (Controller +0xE40)
    uint8_t m_pad_C8[0x118];         // +0xC8..+0x1DF
};

class AIVehicleController {
public:
    uint8_t                    m_pad_0000[0x0CA8]; // +0x0000..+0x0CA7
    AIVehicleDrivingParamsView m_drivingParams;    // +0x0CA8..+0x0D7B
    AIVehicleNavStateView      m_navState;         // +0x0D7C..+0x0F5B

    void SetTacticalAction(float duration);
};

DSF_LAYOUT_ASSERT(sizeof(AIVehicleDrivingParamsView) == 0xD4, AIVehicleDrivingParamsView_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleDrivingParamsView, m_accidentProbability) == 0xBC, AIVehicleDrivingParamsView_accidentProb);
DSF_LAYOUT_ASSERT(sizeof(AIVehicleNavStateView) == 0x1E0, AIVehicleNavStateView_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleNavStateView, m_tacticalActionTimer) == 0xC4, AIVehicleNavStateView_tacticalTimer);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_drivingParams) == 0xCA8, AIVehicleController_drivingParams);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_navState) == 0xD7C, AIVehicleController_navState);

struct AIRouteBezierSeg {
    uint8_t m_encoded[16];
};

struct AIRouteTransition {
    AIRouteBezierSeg m_bezierSegments[5];
    uint32_t m_segmentCount;

    void Reset();
};

struct AIVehicleGroup;

struct AIGroupFollowParams {
    float m_baseFollowDistance;
    float m_resortTimer;
};

struct AIGroupFollowController {
    AIVehicleGroup *m_owner;
    AIGroupFollowParams m_params;

    void Init(AIVehicleGroup *group);
    void SetParams(const AIGroupFollowParams *params, bool8_t includeTimer);
};

struct AIGroupTakedownController {
    AIVehicleGroup *m_owner;

    void Init(AIVehicleGroup *group);
};

struct AIVehiclePredictionTask {
    uint8_t m_pad_00[0xDED];
    bool8_t m_active;

    void Deactivate();
    ~AIVehiclePredictionTask();
};

uint32_t __cdecl AIManoeuvre_AlwaysTrue();

DSF_LAYOUT_ASSERT(sizeof(AIRouteBezierSeg) == 16, route_bezier_size);
DSF_LAYOUT_ASSERT(offsetof(AIRouteTransition, m_bezierSegments) == 0, route_transition_segments);
DSF_LAYOUT_ASSERT(offsetof(AIRouteTransition, m_segmentCount) == 0x50, route_transition_count);
DSF_LAYOUT_ASSERT(offsetof(AIGroupFollowController, m_owner) == 0, follow_owner);
DSF_LAYOUT_ASSERT(offsetof(AIGroupFollowController, m_params) == 4, follow_params);
DSF_LAYOUT_ASSERT(offsetof(AIGroupFollowParams, m_baseFollowDistance) == 0, follow_spacing);
DSF_LAYOUT_ASSERT(offsetof(AIGroupFollowParams, m_resortTimer) == 4, follow_timer);
DSF_LAYOUT_ASSERT(sizeof(AIGroupFollowController) == 12, follow_controller_size);
DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownController, m_owner) == 0, takedown_owner);
DSF_LAYOUT_ASSERT(offsetof(AIVehiclePredictionTask, m_active) == 0xDED, prediction_active);

// Planner prefix through the two 40-sample tables, spaced 50 ms apart.
struct AIDynamicPathPlanner {
    uint8_t m_pad00[0xC90];
    float m_speedLut[40];
    float m_distLut[40];

    float SampleDistanceAtTime(float time) const;
    float SampleTimeAtDistance(float dist) const;
};
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathPlanner, m_speedLut) == 0xC90, planner_speed_lut);
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathPlanner, m_distLut) == 0xD30, planner_distance_lut);

#endif // DSF_AISMALLLEAVES_H
