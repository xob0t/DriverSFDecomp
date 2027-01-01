#include "world/CharacterAndTerrainQueries.h"

struct PedVec4Build : Vec4f {
    PedVec4Build(float x0, float y0, float z0, float w0) {
        x = x0;
        y = y0;
        z = z0;
        w = w0;
    }
};

// FUNCTION: DRIVER 0x00569BA0
uint16_t PedestrianZoneGrid::FindCornerChain(const void *edgeA, const void *edgeB) const {
    for (uint16_t i = 0; i < 48; ++i) {
        if (static_cast<bool8_t>((sidewalk_chain_liveness[i] >> 31) & 1)) {
            const void *a = sidewalk_chains[i].road_edge_bindings.a;
            if ((a == edgeA && sidewalk_chains[i].road_edge_bindings.b == edgeB) ||
                (a == edgeB && sidewalk_chains[i].road_edge_bindings.b == edgeA)) return i;
        }
    }
    return 0xFFFF;
}

// FUNCTION: DRIVER 0x00569D30
PedPendingEdge *PedestrianZoneGrid::QueuePendingRoadEdge(const void *road, const void *opposite) {
    uint32_t idx = grid_counters_and_area.pending_count;
    pending_road_edges[idx].road = road;
    pending_road_edges[idx].opposite = opposite;
    pending_road_edges[idx].a = 0;
    pending_road_edges[idx].b = 0;
    pending_road_edges[idx].ends[0] = 0;
    pending_road_edges[idx].ends[1] = 0;
    ++grid_counters_and_area.pending_count;
    return &pending_road_edges[idx];
}

// FUNCTION: DRIVER 0x00569E40
uint16_t PedestrianZoneGrid::SelectEvictionChainSlot() const {
    uint32_t oldestGeneration = ~0u;
    uint16_t bestSlot = 0xFFFF;
    for (uint16_t i = 0; i < 48; ++i) {
        uint32_t liveness = sidewalk_chain_liveness[i];
        if (static_cast<bool8_t>((~(liveness >> 30)) & 1)) {
            uint32_t generation = liveness & 0x3FFFFFFFu;
            if (generation < oldestGeneration) {
                oldestGeneration = generation;
                bestSlot = i;
            }
        }
    }
    return bestSlot;
}

// FUNCTION: DRIVER 0x0056CCF0
void PedestrianZoneGrid::RefreshHazards() {
    RefreshPropFragmentHazards();
    RefreshVehicleHazards();
}

// FUNCTION: DRIVER 0x0056CD30
Vec4f PedSidewalkSegment::GetDirectionXZ() const {
    Vec4f v = geometry.startAndDirection.lanes;
    return PedVec4Build(v.z, 0.0f, v.w, 0.0f);
}

// FUNCTION: DRIVER 0x0056CF70
Vec4f PedSidewalkSegment::GetStartPosXZ() const {
    Vec4f v = geometry.startAndDirection.lanes;
    return PedVec4Build(v.x, 0.0f, v.y, 1.0f);
}

// FUNCTION: DRIVER 0x0056D130
uint16_t PedestrianZoneGrid::FindRoadChainByEdge(const void *roadEdge) const {
    for (uint16_t i = 0; i < 48; ++i) {
        if (static_cast<bool8_t>((sidewalk_chain_liveness[i] >> 31) & 1) && sidewalk_chains[i].road_edge_bindings.road == roadEdge) return i;
    }
    return 0xFFFF;
}
