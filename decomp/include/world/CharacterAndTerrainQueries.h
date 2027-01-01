#ifndef DSF_WORLD_CHARACTERANDTERRAINQUERIES_H
#define DSF_WORLD_CHARACTERANDTERRAINQUERIES_H

#include "common/dsf_base.h"

#include "world/StreamingJobs.h"
#include "world/ShiftTerrainManager.h"
#include "ai/AIVec4.h"

struct OccupantModelExclusions {
    int16_t dynamicModels[100];
    uint16_t count;
    int16_t fixedModels[5];
    void RecordRecentVoiceId(int16_t model);
    bool IsModelExcluded(int16_t model) const;
};

struct PedestrianVoiceList {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { void *pedestrian; int32_t handle; };
    uint8_t pad_00[0x22418];
    Link sentinel;
    bool IsPlaying(const void *pedestrian) const;
};

struct PedPendingEdge {
    const void *road;
    const void *opposite;
    const void *a;
    const void *b;
    uint32_t ends[2];
};

struct PedestrianGridCounters {
    uint32_t pending_count;
    uint32_t jaywalk_cooldown;
    uint32_t spawn_cursor;
    uint32_t refresh_gen;
    float active_area_sqm;
    float despawn_radius_sq;
};

DSF_LAYOUT_ASSERT(sizeof(PedestrianGridCounters) == 0x18, pedestrian_counts_size);

struct PedCurbOffset {
    float sideSign;
    float curbOffset;
};

struct PedChainLinks {
    uint16_t previousChain;
    uint16_t nextChain;
    uint16_t firstSegment;
    uint16_t lastSegment;
    uint16_t totalLanes;
    bool8_t allowJaywalk;
    uint8_t pad;
};

struct PedestrianZoneGrid;

struct PedSidewalkChain {
    PedPendingEdge road_edge_bindings;
    PedCurbOffset side_sign_and_curb_offset;
    int32_t playerIndex;
    PedChainLinks graph_links_and_road_meta;

    void UnlinkNeighbors(PedestrianZoneGrid *grid);
    PedSidewalkChain();
    void Reset();
};

DSF_LAYOUT_ASSERT(offsetof(PedPendingEdge, road) == 0x0, PedPendingEdge_road);
DSF_LAYOUT_ASSERT(offsetof(PedPendingEdge, a) == 0x8, PedPendingEdge_a);
DSF_LAYOUT_ASSERT(offsetof(PedPendingEdge, b) == 0xC, PedPendingEdge_b);
DSF_LAYOUT_ASSERT(offsetof(PedPendingEdge, ends) == 0x10, PedPendingEdge_ends);
DSF_LAYOUT_ASSERT(offsetof(PedCurbOffset, curbOffset) == 0x4, PedCurbOffset_curbOffset);
DSF_LAYOUT_ASSERT(offsetof(PedChainLinks, previousChain) == 0x0, PedChainLinks_previousChain);
DSF_LAYOUT_ASSERT(offsetof(PedChainLinks, nextChain) == 0x2, PedChainLinks_nextChain);
DSF_LAYOUT_ASSERT(offsetof(PedChainLinks, firstSegment) == 0x4, PedChainLinks_firstSegment);
DSF_LAYOUT_ASSERT(offsetof(PedChainLinks, lastSegment) == 0x6, PedChainLinks_lastSegment);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkChain, road_edge_bindings) == 0x0, PedSidewalkChain_road_edge_bindings);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkChain, side_sign_and_curb_offset) == 0x18, PedSidewalkChain_side_sign_and_curb_offset);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkChain, playerIndex) == 0x20, PedSidewalkChain_playerIndex);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkChain, graph_links_and_road_meta) == 0x24, PedSidewalkChain_graph_links_and_road_meta);
DSF_LAYOUT_ASSERT(sizeof(PedSidewalkChain) == 0x30, sidewalk_chain_stride);

struct PedestrianZoneGrid {
    uint8_t pad_00[0xF204];
    PedPendingEdge pending_road_edges[48];
    PedSidewalkChain sidewalk_chains[48];
    uint32_t sidewalk_chain_liveness[48];
    uint8_t pad_10044[0xC4];
    PedestrianGridCounters grid_counters_and_area;
    void RefreshPropFragmentHazards();
    void RefreshVehicleHazards();
    void RefreshHazards();
    uint16_t SelectEvictionChainSlot() const;
    uint16_t FindRoadChainByEdge(const void *roadEdge) const;
    uint16_t FindCornerChain(const void *a, const void *b) const;
    PedPendingEdge *QueuePendingRoadEdge(const void *road, const void *opposite);
    void TickJaywalkCooldown();
    bool HasPendingCornerEdge(const void *a, const void *b) const;
};

DSF_LAYOUT_ASSERT(sizeof(PedestrianVoiceList::Link) == 8, ped_voice_link);
DSF_LAYOUT_ASSERT(offsetof(PedestrianVoiceList::Node, handle) == 12, ped_voice_handle);
DSF_LAYOUT_ASSERT(sizeof(PedPendingEdge) == 24, corner_edge_size);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelExclusions, count) == 0xC8, OccupantModelExclusions_count);
DSF_LAYOUT_ASSERT(offsetof(OccupantModelExclusions, fixedModels) == 0xCA, OccupantModelExclusions_fixedModels);
DSF_LAYOUT_ASSERT(offsetof(PedestrianVoiceList, sentinel) == 0x22418, PedestrianVoiceList_sentinel);
DSF_LAYOUT_ASSERT(offsetof(PedestrianZoneGrid, sidewalk_chain_liveness) == 0xFF84, ped_grid_liveness);
DSF_LAYOUT_ASSERT(offsetof(PedestrianZoneGrid, pending_road_edges) == 0xF204, PedestrianZoneGrid_pending);
DSF_LAYOUT_ASSERT(offsetof(PedestrianZoneGrid, grid_counters_and_area) == 0x10108, PedestrianZoneGrid_count);

DSF_LAYOUT_ASSERT(offsetof(PedestrianZoneGrid, sidewalk_chains) == 0xF684, PedestrianZoneGrid_sidewalk_chains);
DSF_LAYOUT_ASSERT(offsetof(PedestrianGridCounters, jaywalk_cooldown) == 0x4, PedestrianGridCounters_jaywalk_cooldown);

struct PedSidewalkSegment {
    struct Geometry {
        AIVec4 startAndDirection;
        float startY;
        float deltaY;
        float lengthXZ;
        float slopeY;
    } geometry;
    struct Links {
        uint16_t nextSegment;
        uint16_t previousSegment;
        uint16_t ownerChain;
        uint16_t flags;
    } links_and_flags;
    uint16_t poolPrevious;
    uint16_t poolNext;

    PedSidewalkSegment();
    Vec4f GetDirectionXZ() const;
    Vec4f GetStartPosXZ() const;
};

DSF_LAYOUT_ASSERT(sizeof(PedSidewalkSegment) == 0x2C, sidewalk_segment_stride);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment::Geometry, startY) == 0x10, sidewalk_segment_start_y);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment::Geometry, slopeY) == 0x1C, sidewalk_segment_slope);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment::Links, flags) == 6, sidewalk_segment_flags);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment, geometry) == 0x0, PedSidewalkSegment_geometry);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment, links_and_flags) == 0x20, PedSidewalkSegment_links_and_flags);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment, poolPrevious) == 0x28, PedSidewalkSegment_poolPrevious);
DSF_LAYOUT_ASSERT(offsetof(PedSidewalkSegment, poolNext) == 0x2A, PedSidewalkSegment_poolNext);

#endif
