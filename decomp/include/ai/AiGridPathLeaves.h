#ifndef DSF_AI_GRID_PATH_LEAVES_H
#define DSF_AI_GRID_PATH_LEAVES_H

#include "common/dsf_base.h"
#include "ai/AIVec4.h"
#include "vehicle/LaneTrackDataService.h"
#include <stddef.h>

struct AIGroupTakedownParams {
    uint8_t  m_pad_00[0x1C]; // +0x00..+0x1B
    uint32_t m_takedownMode; // +0x1C

    int32_t HasActiveRole() const;
};

DSF_LAYOUT_ASSERT(sizeof(AIGroupTakedownParams) == 0x20, ai_group_takedown_size);
DSF_LAYOUT_ASSERT(offsetof(AIGroupTakedownParams, m_takedownMode) == 0x1C, ai_group_takedown_role);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIGroupTakedownParams) == 4, ai_group_takedown_align);
#endif

struct LowLevelAIPathContextView {
    uint8_t m_pad_0000[0x142DC]; // +0x00000..+0x142DB
    float   m_parentHitchOffset; // +0x142DC
    uint32_t m_pad_142E0;        // +0x142E0
    float   m_trailerHitchOffset;// +0x142E4

    AIVec4 ComputeTrailerPivotPos(const AIVec4 &parentPos, const AIVec4 &parentFwd, const AIVec4 &trailerFwd) const;
};

DSF_LAYOUT_ASSERT(offsetof(LowLevelAIPathContextView, m_parentHitchOffset) == 0x142DC, path_ctx_parent_hitch);
DSF_LAYOUT_ASSERT(offsetof(LowLevelAIPathContextView, m_trailerHitchOffset) == 0x142E4, path_ctx_trailer_hitch);
DSF_LAYOUT_ASSERT(sizeof(LowLevelAIPathContextView) == 0x142E8, path_ctx_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(LowLevelAIPathContextView) == 4, path_ctx_align);
#endif

struct AITrajectoryCandidateSet {
    uint8_t m_pad_0000[0x16B8];    // +0x0000..+0x16B7
    Vec4f   m_targetWaypoints[52]; // +0x16B8..+0x19F7
};

DSF_LAYOUT_ASSERT(offsetof(AITrajectoryCandidateSet, m_targetWaypoints) == 0x16B8, cand_set_waypoints);
DSF_LAYOUT_ASSERT(sizeof(AITrajectoryCandidateSet) == 0x19F8, cand_set_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AITrajectoryCandidateSet) == 4, cand_set_align);
#endif

AIVec4 __stdcall AITrajectoryCandidate_GetWaypointDelta_Impl(
    int32_t stepIdx,
    const AIVec4 &pos,
    const AITrajectoryCandidateSet *candSet);

struct AIManoeuvreCommandData {
    Vec4ZeroInit m_vec0;     // +0x00
    Vec4ZeroInit m_vec1;     // +0x10
    float        m_f20;      // +0x20
    float   m_f24;      // +0x24
    float   m_f28;      // +0x28
    bool8_t m_b2C;      // +0x2C
    uint8_t m_pad_2D[3];// +0x2D..+0x2F
    float   m_f30;      // +0x30
    float   m_f34;      // +0x34
    bool8_t m_b38;      // +0x38
    bool8_t m_b39;      // +0x39
    bool8_t m_b3A;      // +0x3A
    bool8_t m_b3B;      // +0x3B
    float   m_f3C;      // +0x3C

    AIManoeuvreCommandData();
};

DSF_LAYOUT_ASSERT(sizeof(AIManoeuvreCommandData) == 0x40, manoeuvre_cmd_data_size);
DSF_LAYOUT_ASSERT(offsetof(AIManoeuvreCommandData, m_f20) == 0x20, manoeuvre_cmd_data_f20);
DSF_LAYOUT_ASSERT(offsetof(AIManoeuvreCommandData, m_b2C) == 0x2C, manoeuvre_cmd_data_b2c);
DSF_LAYOUT_ASSERT(offsetof(AIManoeuvreCommandData, m_f30) == 0x30, manoeuvre_cmd_data_f30);
DSF_LAYOUT_ASSERT(offsetof(AIManoeuvreCommandData, m_b38) == 0x38, manoeuvre_cmd_data_b38);
DSF_LAYOUT_ASSERT(offsetof(AIManoeuvreCommandData, m_f3C) == 0x3C, manoeuvre_cmd_data_f3c);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIManoeuvreCommandData) == 4, manoeuvre_cmd_data_align);
#endif

struct AIGridHeapEntry {
    uint16_t m_cellIdx; // +0x00
    uint16_t m_flags;   // +0x02
};

DSF_LAYOUT_ASSERT(sizeof(AIGridHeapEntry) == 0x04, grid_heap_entry_size);
DSF_LAYOUT_ASSERT(offsetof(AIGridHeapEntry, m_cellIdx) == 0x00, grid_heap_entry_idx);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIGridHeapEntry) == 2, grid_heap_entry_align);
#endif

struct AIGridNodeMeta {
    uint16_t m_field_00; // +0x00
    uint16_t m_heapPos;  // +0x02
};

DSF_LAYOUT_ASSERT(sizeof(AIGridNodeMeta) == 0x04, grid_node_meta_size);
DSF_LAYOUT_ASSERT(offsetof(AIGridNodeMeta, m_heapPos) == 0x02, grid_node_meta_pos);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIGridNodeMeta) == 2, grid_node_meta_align);
#endif

struct AIGridHeapTracker {
    uint8_t         m_pad_0000[0x1FDC]; // +0x0000..+0x1FDB
    AIGridNodeMeta *m_nodeMeta;         // +0x1FDC
};

DSF_LAYOUT_ASSERT(offsetof(AIGridHeapTracker, m_nodeMeta) == 0x1FDC, grid_tracker_meta);
DSF_LAYOUT_ASSERT(sizeof(AIGridHeapTracker) == 0x1FE0, grid_tracker_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIGridHeapTracker) == 4, grid_tracker_align);
#endif

struct AIGridMinHeap {
    AIGridHeapEntry    m_entries[1476]; // +0x0000..+0x170F
    uint32_t           m_size;          // +0x1710
    uint16_t          *m_priorities;    // +0x1714
    AIGridHeapTracker *m_tracker;       // +0x1718

    uint32_t SiftDown(uint32_t heapIdx);
};

DSF_LAYOUT_ASSERT(offsetof(AIGridMinHeap, m_size) == 0x1710, grid_heap_size_off);
DSF_LAYOUT_ASSERT(offsetof(AIGridMinHeap, m_priorities) == 0x1714, grid_heap_prio_off);
DSF_LAYOUT_ASSERT(offsetof(AIGridMinHeap, m_tracker) == 0x1718, grid_heap_tracker_off);
DSF_LAYOUT_ASSERT(sizeof(AIGridMinHeap) == 0x171C, grid_heap_total_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIGridMinHeap) == 4, grid_heap_align);
#endif

struct AIRoadCorridorBoundaryTemp {
    AIVec4   m_vecs[5]; // +0x00..+0x4F
    uint32_t m_count;   // +0x50

    AIRoadCorridorBoundaryTemp();
};

DSF_LAYOUT_ASSERT(offsetof(AIRoadCorridorBoundaryTemp, m_count) == 0x50, corridor_temp_count);
DSF_LAYOUT_ASSERT(sizeof(AIRoadCorridorBoundaryTemp) == 0x54, corridor_temp_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(AIRoadCorridorBoundaryTemp) == 4, corridor_temp_align);
#endif

uint32_t __stdcall AIRoadCorridor_ClassifyLaneZone_Impl(
    int32_t laneKind,
    uint8_t laneFlags,
    bool8_t isLeftSide,
    bool8_t isReversedDir,
    bool8_t hasDrivableLane,
    bool8_t isMedianBetweenDrivable);

struct GroundProbeResult {
    AIVec4   m_normal;   // +0x00..+0x0F
    float    m_f10;      // +0x10
    float    m_f14;      // +0x14
    float    m_f18;      // +0x18
    uint32_t m_u1C;      // +0x1C
    uint32_t m_u20;      // +0x20

    GroundProbeResult();
};

DSF_LAYOUT_ASSERT(offsetof(GroundProbeResult, m_f10) == 0x10, probe_res_f10);
DSF_LAYOUT_ASSERT(offsetof(GroundProbeResult, m_f14) == 0x14, probe_res_f14);
DSF_LAYOUT_ASSERT(offsetof(GroundProbeResult, m_f18) == 0x18, probe_res_f18);
DSF_LAYOUT_ASSERT(offsetof(GroundProbeResult, m_u1C) == 0x1C, probe_res_u1c);
DSF_LAYOUT_ASSERT(offsetof(GroundProbeResult, m_u20) == 0x20, probe_res_u20);
DSF_LAYOUT_ASSERT(sizeof(GroundProbeResult) == 0x24, probe_res_size);
#if defined(_MSC_VER) || defined(__clang__)
DSF_LAYOUT_ASSERT(__alignof(GroundProbeResult) == 4, probe_res_align);
#endif

#endif // DSF_AI_GRID_PATH_LEAVES_H
