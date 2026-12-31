#ifndef DSF_CHUNKSTRMATHLEAVES_H
#define DSF_CHUNKSTRMATHLEAVES_H

#include "common/RoadAtlas.h"
#include "common/RoadSegment.h"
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

#include "vehicle/TrafficAvoidanceMaps.h"

struct LaneTrackDataEntry;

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

#include "world/ChunkReader.h"

// 0x008FB0E0
uint32_t __cdecl ChunkReader_HeaderVersion(const ChunkFileHeader *hdr);

typedef ChunkFixedArray<uint8_t, 0x4800> ChunkByteArray;
DSF_LAYOUT_ASSERT(offsetof(ChunkByteArray, m_count) == 0x4800, chunk_byte_array_count);
DSF_LAYOUT_ASSERT(sizeof(ChunkByteArray) == 0x4804, chunk_byte_array_size);

// ChunkReader imported from world/ChunkReader.h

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
__declspec(noinline) void __cdecl Vec4_NormalizeWithMetrics(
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
    uint16_t m_roadCount;      // +0x00
    uint16_t m_firstRoadIndex; // +0x02

    RoadSegment * GetRoad(uint32_t index) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadGridCell) == 4, road_grid_cell_size);
DSF_LAYOUT_ASSERT(offsetof(RoadGridCell, m_roadCount) == 0, road_grid_cell_road_count);
DSF_LAYOUT_ASSERT(offsetof(RoadGridCell, m_firstRoadIndex) == 2, road_grid_cell_first_road_index);

DSF_LAYOUT_ASSERT(sizeof(RoadSegment) == 0x34, road_segment_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_adjLinkCount) == 0x1E, road_segment_adj_count);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_juncLinkCount) == 0x20, road_segment_junc_count);

uint32_t __cdecl SpoolBuffer_GetDefaultCapacity();
float __cdecl Math_RadiansToRightAngles(float radians);

void __cdecl Box3_GetFaceCornerIndices(uint32_t *out, int32_t face);

#endif // DSF_CHUNKSTRMATHLEAVES_H
