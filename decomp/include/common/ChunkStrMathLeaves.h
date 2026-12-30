#ifndef DSF_CHUNKSTRMATHLEAVES_H
#define DSF_CHUNKSTRMATHLEAVES_H

#include "common/dsf_base.h"
#include "common/dsf_math.h"
#include <new>

// =========================================================================
// External Callees (already declared in decomp/include/)
// =========================================================================

// 0x0040B110: ?Math_FastSin@@YAMM@Z
extern float __cdecl Math_FastSin(float angle);

// 0x00903CF0: ?WStr_CopySafe@@YAHPAGIPBG@Z (matched in 000F07C2)
extern int32_t __cdecl WStr_CopySafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src);

// =========================================================================
// TrafficAvoidanceManager Containers (TU-28)
// =========================================================================

class GameVehicle;
struct LaneTrackData;
struct LaneTrackDataEntry;

struct TrafficAvoidanceOnlineMapEntry {
    int32_t        m_playerId;     // +0x00
    LaneTrackData *m_trackData[2]; // +0x04
};

struct TrafficAvoidanceOnlineMapNode {
    TrafficAvoidanceOnlineMapNode *m_prev;  // +0x00
    TrafficAvoidanceOnlineMapNode *m_next;  // +0x04
    TrafficAvoidanceOnlineMapEntry m_entry; // +0x08
};

struct TrafficAvoidanceOnlineMapSentinel {
    TrafficAvoidanceOnlineMapNode *m_prev; // +0x00
    TrafficAvoidanceOnlineMapNode *m_next; // +0x04
};

struct TrafficAvoidanceOnlineMapRange {
    TrafficAvoidanceOnlineMapNode *first;  // +0x00
    TrafficAvoidanceOnlineMapNode *second; // +0x04
};

struct TrafficAvoidanceOnlineMap {
    TrafficAvoidanceOnlineMapNode    *m_poolFreeHead;  // +0x00
    uint32_t                          m_poolFreeCount; // +0x04
    uint32_t                          m_activeCount;   // +0x08
    TrafficAvoidanceOnlineMapNode     m_nodes[8];      // +0x0C..+0xAB
    TrafficAvoidanceOnlineMapSentinel m_sentinel;      // +0xAC..+0xB3

    // 0x008FAD10 (SIZE 0x49)
    TrafficAvoidanceOnlineMapRange *EqualRange(
        TrafficAvoidanceOnlineMapRange *out,
        const int32_t &playerId) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMapEntry) == 0x0C, ta_online_entry_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMapNode) == 0x14, ta_online_node_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMapNode, m_entry) == 0x08, ta_online_node_entry);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMap, m_nodes) == 0x0C, ta_online_map_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceOnlineMap, m_sentinel) == 0xAC, ta_online_map_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceOnlineMap) == 0xB4, ta_online_map_size);

struct TrafficAvoidanceVehicleMapEntry {
    GameVehicle   *m_vehicle;   // +0x00
    LaneTrackData *m_trackData; // +0x04
};

struct TrafficAvoidanceVehicleMapNode {
    TrafficAvoidanceVehicleMapNode *m_prev;  // +0x00
    TrafficAvoidanceVehicleMapNode *m_next;  // +0x04
    TrafficAvoidanceVehicleMapEntry m_entry; // +0x08
};

struct TrafficAvoidanceVehicleMapSentinel {
    TrafficAvoidanceVehicleMapNode *m_prev; // +0x00
    TrafficAvoidanceVehicleMapNode *m_next; // +0x04
};

struct TrafficAvoidanceVehicleMapRange {
    TrafficAvoidanceVehicleMapNode *first;  // +0x00
    TrafficAvoidanceVehicleMapNode *second; // +0x04
};

struct TrafficAvoidanceVehicleMap {
    TrafficAvoidanceVehicleMapNode    *m_poolFreeHead;  // +0x00
    uint32_t                           m_poolFreeCount; // +0x04
    uint32_t                           m_activeCount;   // +0x08
    TrafficAvoidanceVehicleMapNode     m_nodes[11];     // +0x0C..+0xBB
    TrafficAvoidanceVehicleMapSentinel m_sentinel;      // +0xBC..+0xC3

    // 0x008FAE80 (SIZE 0x49)
    TrafficAvoidanceVehicleMapRange *EqualRange(
        TrafficAvoidanceVehicleMapRange *out,
        GameVehicle * const &vehicle) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMapEntry) == 0x08, ta_veh_entry_size);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMapNode) == 0x10, ta_veh_node_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMapNode, m_entry) == 0x08, ta_veh_node_entry);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMap, m_nodes) == 0x0C, ta_veh_map_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficAvoidanceVehicleMap, m_sentinel) == 0xBC, ta_veh_map_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficAvoidanceVehicleMap) == 0xC4, ta_veh_map_size);

struct LaneObstacleBucketPayload {
    uint32_t            m_laneId;      // +0x00
    LaneTrackDataEntry *m_entries[44]; // +0x04..+0xB3
    uint32_t            m_entryCount;  // +0xB4
};

struct LaneObstacleBucket {
    LaneObstacleBucket       *m_nextHash;   // +0x00 (or free-list next when free)
    LaneObstacleBucket       *m_nextActive; // +0x04
    LaneObstacleBucketPayload m_payload;    // +0x08..+0xBF
};

struct LaneObstacleTable {
    LaneObstacleBucket *m_poolFreeHead;      // +0x0000
    uint32_t            m_poolFreeCount;     // +0x0004
    uint32_t            m_activeCount;       // +0x0008
    LaneObstacleBucket  m_nodes[160];        // +0x000C..+0x780B
    LaneObstacleBucket *m_hashBuckets[163];  // +0x780C..+0x7A97
    LaneObstacleBucket *m_activeLaneHead;    // +0x7A98
    uint32_t            m_pad7A9C;           // +0x7A9C

    // 0x008FAD60
    LaneObstacleBucket *AllocNode(const LaneObstacleBucketPayload &initPayload);
};

DSF_LAYOUT_ASSERT(sizeof(LaneObstacleBucketPayload) == 0xB8, lane_obstacle_payload_size);
DSF_LAYOUT_ASSERT(offsetof(LaneObstacleBucket, m_payload) == 0x08, lane_obstacle_bucket_payload);
DSF_LAYOUT_ASSERT(sizeof(LaneObstacleBucket) == 0xC0, lane_obstacle_bucket_size);
DSF_LAYOUT_ASSERT(offsetof(LaneObstacleTable, m_hashBuckets) == 0x780C, lane_obstacle_table_buckets);
DSF_LAYOUT_ASSERT(offsetof(LaneObstacleTable, m_activeLaneHead) == 0x7A98, lane_obstacle_table_active);
DSF_LAYOUT_ASSERT(sizeof(LaneObstacleTable) == 0x7AA0, lane_obstacle_table_size);

// =========================================================================
// ChunkReader & ChunkWriter (TU-28)
// =========================================================================

struct ChunkFileHeader {
    uint32_t m_magic;       // +0x00 ('CHNK' = 0x4B4E4843)
    uint32_t m_reserved04;  // +0x04
    uint32_t m_reserved08;  // +0x08
    uint32_t m_version;     // +0x0C
};

DSF_LAYOUT_ASSERT(offsetof(ChunkFileHeader, m_magic) == 0x00, chunk_hdr_magic);
DSF_LAYOUT_ASSERT(offsetof(ChunkFileHeader, m_version) == 0x0C, chunk_hdr_version);
DSF_LAYOUT_ASSERT(sizeof(ChunkFileHeader) == 0x10, chunk_hdr_size);

// 0x008FB0E0
uint32_t __cdecl ChunkReader_HeaderVersion(const ChunkFileHeader *hdr);

struct ChunkEntry {
    uint32_t m_tag;        // +0x00
    uint32_t m_offset;     // +0x04
    uint8_t  m_version;    // +0x08
    uint8_t  m_nameLen;    // +0x09
    uint8_t  m_alignShift; // +0x0A
    uint8_t  m_isBorrowed; // +0x0B
    uint32_t m_size;       // +0x0C
};

DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_tag) == 0x00, chunk_entry_tag);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_offset) == 0x04, chunk_entry_offset);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_version) == 0x08, chunk_entry_version);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_nameLen) == 0x09, chunk_entry_name_len);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_alignShift) == 0x0A, chunk_entry_align_shift);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_isBorrowed) == 0x0B, chunk_entry_is_borrowed);
DSF_LAYOUT_ASSERT(offsetof(ChunkEntry, m_size) == 0x0C, chunk_entry_size_field);
DSF_LAYOUT_ASSERT(sizeof(ChunkEntry) == 0x10, chunk_entry_size);

template <typename T, uint32_t Capacity>
struct ChunkFixedArray {
    T        m_data[Capacity];
    uint32_t m_count;

    void Resize(uint32_t newCount, const T &fillValue);
};

typedef ChunkFixedArray<void *, 1100> ChunkPtrArray;
typedef ChunkFixedArray<uint8_t, 0x4800> ChunkByteArray;

DSF_LAYOUT_ASSERT(offsetof(ChunkPtrArray, m_count) == 0x1130, chunk_ptr_array_count);
DSF_LAYOUT_ASSERT(sizeof(ChunkPtrArray) == 0x1134, chunk_ptr_array_size);
DSF_LAYOUT_ASSERT(offsetof(ChunkByteArray, m_count) == 0x4800, chunk_byte_array_count);
DSF_LAYOUT_ASSERT(sizeof(ChunkByteArray) == 0x4804, chunk_byte_array_size);

class ChunkReader {
public:
    void         **m_vftable;          // +0x0000
    int32_t        m_sourceMode;       // +0x0004
    ChunkEntry     m_entries[1100];    // +0x0008..+0x44C7
    uint32_t       m_entryCount;       // +0x44C8
    ChunkPtrArray  m_payloadPtrs;      // +0x44CC..+0x55FF (data +0x44CC, count +0x55FC)
    int32_t        m_fileHandle;       // +0x5600
    ChunkReader   *m_parentReader;     // +0x5604
    int32_t        m_parentEntryIndex; // +0x5608
    int32_t        m_childRefcount;    // +0x560C
    uint32_t       m_asyncState;       // +0x5610
    uint8_t        m_headerReadFlag;   // +0x5614
    bool8_t        m_openSucceeded;    // +0x5615
    uint8_t        m_pad_5616[2];      // +0x5616..+0x5617

    // 0x008FB1C0
    void FillPaddingPattern(void *dst, uint32_t byteCount) const;
    // 0x008FB500
    uint32_t MaxEntryAlignment() const;
    // 0x008FB570
    void SetEntry(uint32_t entryIndex, uint32_t size, uint8_t isBorrowed, int32_t alignment);
    // 0x008FB6F0
    uint32_t AlignedSize(uint32_t entryIndex) const;
};

DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_entries) == 0x0008, chunk_reader_entries);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_entryCount) == 0x44C8, chunk_reader_entry_count);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_payloadPtrs) == 0x44CC, chunk_reader_payload_ptrs);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_fileHandle) == 0x5600, chunk_reader_file_handle);
DSF_LAYOUT_ASSERT(offsetof(ChunkReader, m_openSucceeded) == 0x5615, chunk_reader_open_succeeded);
DSF_LAYOUT_ASSERT(sizeof(ChunkReader) == 0x5618, chunk_reader_size);

// =========================================================================
// Wide String Utilities (TU-28)
// =========================================================================

// 0x00903DA0
int32_t __cdecl WStr_CatSafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src);

// =========================================================================
// Vector & Quaternion Math Utilities (TU-28)
// =========================================================================

struct __declspec(align(8)) Vec2fAligned {
    float x; // +0x00
    float y; // +0x04

    Vec2fAligned() {}
    Vec2fAligned(float vx, float vy) : x(vx), y(vy) {}
};

DSF_LAYOUT_ASSERT(sizeof(Vec2fAligned) == 0x08, vec2f_aligned_size);
DSF_LAYOUT_ASSERT(offsetof(Vec2fAligned, x) == 0x00, vec2f_aligned_x);
DSF_LAYOUT_ASSERT(offsetof(Vec2fAligned, y) == 0x04, vec2f_aligned_y);

// 0x009040D0
void __cdecl Quat_FromEulerHalfAngles(Vec4f *outQuat, float halfX, float halfY, float halfZ);

// 0x00904310
void __cdecl Vec4_NormalizeWithMetrics(
    Vec4f *outUnit,
    const Vec4f *inVec,
    float *outLenSq,
    float *outLen,
    float *outInvLen);

// 0x00904400
Vec2fAligned * __cdecl Vec2_NormalizeWithMetrics(
    Vec2fAligned *outUnit,
    const Vec2fAligned *inVec,
    float *outLenSq,
    float *outLen,
    float *outInvLen);

// 0x00904530
Vec2fAligned __cdecl Vec2_DirectionWithMetrics(
    const Vec2fAligned *from,
    const Vec2fAligned *to,
    Vec2fAligned *outDelta,
    float *outLenSq,
    float *outLen,
    float *outInvLen);

// =========================================================================
// RoadAtlas & RoadSegment (TU-28)
// =========================================================================

struct RoadGridCell {
    uint32_t m_packed; // +0x00
};

class RoadSegment {
public:
    float    m_totalLength;           // +0x00
    uint16_t m_adjLinkStart[2];       // +0x04
    uint16_t m_juncLinkStart[2];      // +0x08
    uint16_t m_laneStart[2];          // +0x0C
    uint16_t m_junctionIdx[2];        // +0x10
    uint16_t m_junctionGeomIdx[2];    // +0x14
    uint16_t m_firstSplineSectionIdx; // +0x18
    uint16_t m_firstSidewalkLaneIdx;  // +0x1A
    uint16_t m_nameOffset;            // +0x1C
    uint8_t  m_adjLinkCount[2];       // +0x1E
    uint8_t  m_juncLinkCount[2];      // +0x20
    uint8_t  m_fwdLaneCount;          // +0x22
    uint8_t  m_revLaneCount;          // +0x23
    uint8_t  m_pad_24[2];             // +0x24
    uint8_t  m_splineSectionCount;    // +0x26
    uint8_t  m_laneStripCount;        // +0x27
    uint8_t  m_pad_28;                // +0x28
    uint8_t  m_drivabilityDirMask;    // +0x29
    uint16_t m_flags;                 // +0x2A
    uint16_t m_firstRampIdx;          // +0x2C
    uint16_t m_pad_2E;                // +0x2E
    uint16_t m_firstOverlapLinkIdx;   // +0x30
    uint16_t m_overlapLinkCount;      // +0x32

    uint8_t GetAdjacentLinkCount(int32_t endIdx) const;
    uint8_t GetJunctionLinkCount(int32_t endIdx) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadSegment) == 0x34, road_segment_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_adjLinkCount) == 0x1E, road_segment_adj_count);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_juncLinkCount) == 0x20, road_segment_junc_count);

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

    // 0x00905E80
    int32_t GetGridCellIndex(int32_t cellX, int32_t cellZ) const;
    // 0x00905EA0
    bool8_t IsGridCellInBounds(int32_t cellX, int32_t cellZ) const;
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

#endif // DSF_CHUNKSTRMATHLEAVES_H
