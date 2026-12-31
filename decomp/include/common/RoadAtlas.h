#ifndef DSF_COMMON_ROAD_ATLAS_H
#define DSF_COMMON_ROAD_ATLAS_H

#include "common/dsf_base.h"
#include "common/RoadSegment.h"

struct LuaVec4f;
struct RoadGridCell;
struct RoadAtlasTrafficSetEntry;

typedef bool (__cdecl *RoadAtlasFilterFn)(const RoadSegment *seg);
typedef int32_t (__cdecl *RoadAtlasFilterIntFn)(const RoadSegment *seg);
extern bool __cdecl RoadAtlas_IsRoadAllowedForSpawn(const RoadSegment *seg);

class RoadAtlas {
public:
    uint32_t      m_roadCount;     // +0x00
    RoadSegment  *m_roads;         // +0x04
    int32_t       m_gridMinX;      // +0x08
    int32_t       m_gridMinZ;      // +0x0C
    int32_t       m_gridWidth;     // +0x10
    int32_t       m_gridHeight;    // +0x14
    uint32_t      m_gridCellCount; // +0x18
    RoadGridCell *m_gridCells;     // +0x1C

    const RoadSegment *FindClosestRoad(
        const LuaVec4f *pos,
        RoadAtlasFilterFn filter,
        float *outDistAlong,
        float *outDistAcross,
        RoadSampleHint *outHint,
        float maxDist) const;

    // 0x00905E80
    int32_t GetGridCellIndex(int32_t cellX, int32_t cellZ) const;
    // 0x00905EA0
    bool8_t IsGridCellInBounds(int32_t cellX, int32_t cellZ) const;
    const RoadSegment *FindClosestConnectedRoad(
        const LuaVec4f *pos,
        float *outDistAlong,
        float *outDistAcross,
        RoadSampleHint *outHint,
        float maxDist) const;
};

DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_roadCount) == 0x00, road_atlas_road_count);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_roads) == 0x04, road_atlas_roads);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridMinX) == 0x08, road_atlas_grid_min_x);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridMinZ) == 0x0C, road_atlas_grid_min_z);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridWidth) == 0x10, road_atlas_grid_width);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridHeight) == 0x14, road_atlas_grid_height);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridCellCount) == 0x18, road_atlas_grid_cell_count);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlas, m_gridCells) == 0x1C, road_atlas_grid_cells);
DSF_LAYOUT_ASSERT(sizeof(RoadAtlas) == 0x20, road_atlas_size);

// 0x00905FB0
int32_t __cdecl RoadSegment_HasAnyEndpointLinks(const RoadSegment *road);

struct RoadAtlasTrafficSetEntry {
    uint32_t m_hash;       // +0x00
    uint16_t m_starts[5];  // +0x04
    uint16_t m_counts[5];  // +0x0E
    uint8_t  m_zoneIndex;  // +0x18
    uint8_t  m_pad_19[3];  // +0x19..+0x1B
};

struct TrafficZoneSettings {
    uint8_t m_raw[0x14];
};

// The road array and grid form the prefix of the table bound at 0x00FE7AC0.
struct TrafficSettingsTable : RoadAtlas {
    uint8_t              m_pad_20[0x34];
    RoadSegment         *m_spatialRoads;
    uint8_t              m_pad_58[0x2C];
    const int8_t        *m_laneSpeedLimits;
    uint8_t              m_pad_88[0x04];
    const RoadLane      *m_lanes;
    uint8_t              m_pad_90[0x6C];
    RoadJunction        *m_spatialJunctions;
    uint8_t              m_pad_100[0x24];
    uint16_t            *m_trafficModelIds;
    uint32_t             m_zoneSettingsCount;
    TrafficZoneSettings *m_zoneSettings;

    RoadAtlasTrafficSetEntry *FindTrafficSet(uint32_t setHash);
};

struct TrafficZoneProfile {
    uint8_t  m_pad_00[8];
    uint16_t m_zoneSettingsBaseIndex;
    uint16_t m_pad_0A;

    TrafficZoneSettings *GetSettingsForZone(uint32_t zoneHash) const;
};

struct TrafficRngRange {
    float    m_probability;
    uint8_t  m_pad_04[8];
    float    m_minVal;
    float    m_maxVal;
    uint32_t m_pad_14;
    uint32_t m_itemCount;

    float SampleFloat(uint32_t seed) const;
    bool RollProbability(uint32_t seed) const;
};

DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_roads) == 4, atlas_segments);
DSF_LAYOUT_ASSERT(offsetof(RoadAtlasTrafficSetEntry, m_zoneIndex) == 0x18, set_entry_zone_idx);
DSF_LAYOUT_ASSERT(sizeof(TrafficZoneSettings) == 0x14, traffic_zone_settings_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_laneSpeedLimits) == 0x84, atlas_speed_limits);
DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_lanes) == 0x8C, atlas_lanes);
DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_zoneSettings) == 0x12C, atlas_zone_settings);
DSF_LAYOUT_ASSERT(sizeof(TrafficZoneProfile) == 0x0C, tzp_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficZoneProfile, m_zoneSettingsBaseIndex) == 0x08, tzp_base_idx);
DSF_LAYOUT_ASSERT(sizeof(TrafficRngRange) == 0x1C, trr_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficRngRange, m_itemCount) == 0x18, trr_count);
DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_trafficModelIds) == 0x124, atlas_model_ids);

DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_spatialRoads) == 0x54, atlas_spatial_roads);
DSF_LAYOUT_ASSERT(offsetof(TrafficSettingsTable, m_spatialJunctions) == 0xFC, atlas_spatial_junctions);
DSF_LAYOUT_ASSERT(sizeof(RoadJunction) == 8, atlas_junction_stride);

extern TrafficSettingsTable *g_TrafficSettingsTable;

#endif
