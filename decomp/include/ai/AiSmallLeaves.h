#ifndef DSF_AISMALLLEAVES_H
#define DSF_AISMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "ai/AIRoute.h"
#include "ai/AiGridPathLeaves.h"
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

struct AIVehicleGroup;
class GameVehicle;

class AIVehicleController {
public:
    uint8_t                    m_pad_0000[0x0CA8]; // +0x0000..+0x0CA7
    AIVehicleDrivingParamsView m_drivingParams;    // +0x0CA8..+0x0D7B
    AIVehicleNavStateView      m_navState;         // +0x0D7C..+0x0F5B

    uint8_t m_pad_F5C[0x3C];
    GameVehicle *m_gameVehicle;
    AIVehicleGroup *m_vehicleGroup;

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

struct AIGroupFollowParams {
    float m_baseFollowDistance;
    float m_resortTimer;
};

struct AIGroupFollowController {
    AIVehicleGroup *m_owner;
    AIGroupFollowParams m_params;

    void Init(AIVehicleGroup *group);
    __declspec(noinline) AIGroupFollowParams *GetParams();
    void OnMemberRemoved(AIVehicleController *);
    void OnMemberAdded(AIVehicleController *);
    void SetParams(const AIGroupFollowParams *params, bool8_t includeTimer);
};

struct AIGroupTakedownController {
    AIVehicleGroup *m_owner;
    AIGroupTakedownParams m_params;
    float m_evalTimer;
    float m_attackCooldownTimer;
    bool8_t m_exclusiveSlotActive[3];
    uint8_t m_pad2F;
    __declspec(noinline) AIGroupTakedownParams *GetParams();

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

struct AIDynamicPathStep {
    uint8_t m_pad_00[7];
    uint8_t m_packedSliceLane; // +0x07 (low 4 bits = slice, high 4 bits = lane)
};
DSF_LAYOUT_ASSERT(sizeof(AIDynamicPathStep) == 0x08, dyn_step_size);
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathStep, m_packedSliceLane) == 0x07, dyn_step_packed);

struct AIDynamicPathSlice {
    uint8_t                     m_pad_00[0x80];       // +0x00..+0x7F
    float                       m_candidates[20][2];     // +0x80..+0x11F
    uint32_t                    m_candidateCount;     // +0x120
    float                       m_centerlineOffset;   // +0x124
    float                       m_speedLimit;         // +0x128
    uint16_t                    m_spatialId;          // +0x12C
    bool8_t                     m_centerBlocked;      // +0x12E
    uint8_t                     m_pad_12F;            // +0x12F
};
DSF_LAYOUT_ASSERT(sizeof(AIDynamicPathSlice) == 0x130, dyn_slice_size);
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathSlice, m_candidates) == 0x80, dyn_slice_cands);

struct AIDynamicPathCandidate {
    AIDynamicPathStep m_steps[8];    // +0x00..+0x3F
    uint32_t          m_stepCount;   // +0x40
    float             m_totalCost;   // +0x44
};
DSF_LAYOUT_ASSERT(sizeof(AIDynamicPathCandidate) == 0x48, dyn_cand_size);


// Planner prefix through the two 40-sample tables, spaced 50 ms apart.
struct AIDynamicPathPlanner {
    AIDynamicPathSlice m_slices[8];
    uint32_t m_sliceCount;
    AIDynamicPathCandidate m_topCandidates[10];
    uint32_t m_candidateCount;
    uint8_t m_padC58[0x38];
    float m_speedLut[40];
    float m_distLut[40];

    AIDynamicPathPlanner();
    float GetCandidateLateralOffset(const AIDynamicPathStep *step) const;
    float SampleDistanceAtTime(float time) const;
    float SampleTimeAtDistance(float dist) const;
};
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathPlanner, m_speedLut) == 0xC90, planner_speed_lut);
DSF_LAYOUT_ASSERT(offsetof(AIDynamicPathPlanner, m_distLut) == 0xD30, planner_distance_lut);

DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_gameVehicle) == 0xF98, ai_group_vehicle);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_vehicleGroup) == 0xF9C, ai_group_owner);

struct AIVehicleGroup {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { AIVehicleController *controller; };
    Node *nodePoolHead;
    uint32_t nodePoolFreeCount;
    uint32_t memberCount;
    Node nodes[20];
    Link memberListSentinel;
    AIGroupTakedownController m_takedownController;
    AIGroupFollowController m_followController;

    AIGroupFollowParams *GetFollowParams();
    AIGroupTakedownParams *GetTakedownParams();
    bool ContainsGameVehicle(const GameVehicle *vehicle) const;
    void Clear();
};

DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownController, m_params) == 0x4, AIGroupTakedownController_m_params);
DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownController, m_evalTimer) == 0x24, AIGroupTakedownController_m_evalTimer);
DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownController, m_attackCooldownTimer) == 0x28, AIGroupTakedownController_m_attackCooldownTimer);
DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownController, m_exclusiveSlotActive) == 0x2C, AIGroupTakedownController_m_exclusiveSlotActive);
DSF_LAYOUT_ASSERT(sizeof(AIGroupTakedownController) == 0x30, ai_takedown_controller_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleGroup, m_takedownController) == 0x104, AIVehicleGroup_m_takedownController);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleGroup, m_followController) == 0x134, AIVehicleGroup_m_followController);
DSF_LAYOUT_ASSERT(sizeof(AIVehicleGroup::Link) == 8, ai_group_link);
DSF_LAYOUT_ASSERT(sizeof(AIVehicleGroup::Node) == 12, ai_group_node);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleGroup, nodes) == 0x0C, ai_group_pool);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleGroup, memberListSentinel) == 0xFC, ai_group_sentinel);

struct SortRecord12 {
    uint32_t words[3];
};

template<class T> struct SortRecordIterator {
    T *ptr;
    T &operator*() const { return *ptr; }
    SortRecordIterator &operator--() { --ptr; return *this; }
    bool operator!=(const SortRecordIterator &other) const { return ptr != other.ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(SortRecord12) == 12, sort_record_stride);
DSF_LAYOUT_ASSERT(sizeof(SortRecordIterator<SortRecord12>) == 4, sort_iter_size);

#endif // DSF_AISMALLLEAVES_H
