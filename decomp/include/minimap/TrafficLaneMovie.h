#ifndef DSF_SPIKE_TRAFFIC_LANE_MOVIE_H
#define DSF_SPIKE_TRAFFIC_LANE_MOVIE_H

#define _HAS_EXCEPTIONS 0
#include "common/HashCrc32.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include "common/dsf_base.h"
#include "common/RoadSegment.h"
#include "common/PoolListLink.h"
#include "minimap/TrafficSplineLaneTrack.h"
#include "minimap/MoviePlayer.h"
#include "render/GraphicsManagerService.h"

#include "common/ReadWriteBarrier.h"

template <typename T>
static __forceinline T ReadVolatile(const T &v) {
    return *reinterpret_cast<const volatile T *>(&v);
}

template <typename T>
static __forceinline void WriteVolatile(T &dst, T val) {
    *reinterpret_cast<volatile T *>(&dst) = val;
}

extern "C" {
    void __cdecl GameAllocator_Free(void *ptr);
    int __cdecl Game_Snprintf(char *buf, size_t size, const char *fmt, ...);
}

// =========================================================================
// Engine & External Services
// =========================================================================

#include "common/ServiceSlotRef.h"

class BinkManager {
public:
    void DestroyPlayer(BinkPlayer **playerPtr);
};

class UidlManager {
public:
    uint64_t LookupUidByHash(const uint32_t *hash);
};

class SubtitleManager {
public:
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
};

class MinimapMarkerManager {
public:
    void SetPlayerMarkerColour(uint32_t markerHandle, const uint32_t *colour);
};

template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
    T *operator->() { return ptr; }
};

class Engine {
public:
    uint8_t                         m_pad_000[0x00C];
    ServiceSlotRef<GraphicsManager> m_graphicsManager;      // +0x00C
    uint8_t                         m_pad_010[0x050];
    BinkManager                    *m_binkManager;          // +0x060
    uint8_t                         m_pad_064[0x134];
    UidlManager                    *m_uidlManager;          // +0x198
    uint8_t                         m_pad_19C[0x04C];
    SubtitleManager                *m_subtitleManager;      // +0x1E8
    uint8_t                         m_pad_1EC[0x578];
    MinimapMarkerManager           *m_minimapMarkerManager; // +0x764

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    static ServiceSlotRef<GraphicsManager> GetGraphicsManager() {
        return Get()->m_graphicsManager;
    }

    void DebugNoop() {}
};

// =========================================================================
// Global UID Table (0x00FEE178)
// =========================================================================

class UidTable {
public:
    uint64_t m_entries[1];

    int32_t Insert(uint64_t uid);
};

extern UidTable g_UidTable;

// =========================================================================
// Fixed Containers
// =========================================================================

template <typename T, int Capacity>
struct FixedVector {
    T        data[Capacity];
    uint32_t count;

    void PushBack(const T &val) {
        T *slot = &data[count];
        if (slot != 0) {
            *slot = val;
        }
        count++;
    }

    __declspec(noinline) void Clear() {
        T *end = data + count;
        for (T *it = data; it != end; ++it) {
            it->~T();
        }
        count = 0;
    }
};

template <typename T, int Capacity>
struct FixedVectorPOD {
    T        data[Capacity];
    uint32_t count;

    void Clear() {
        count = 0;
    }

    void PushBack(const T &val) {
        T *slot = &data[count];
        if (slot != 0) {
            *slot = val;
        }
        count++;
    }
};

// =========================================================================
// MinimapPlayerMarker
// =========================================================================

class MinimapPlayerMarker {
public:
    uint8_t  m_pad_00[0x24];
    uint32_t m_colour;       // +0x24
    uint32_t m_markerHandle; // +0x28

    void SetColour(const uint32_t *colour);
};

// =========================================================================
// RoadSegment, RoadOffsetCurve, RoadJunctionEndpoint, RoadJunctionCluster
// =========================================================================

class RoadOffsetCurve {
public:
    uint8_t m_pad_00[0x24];

    RoadSegment *GetRoadSegment() const;
    float GetRoadLength() const;
};

struct RoadJunctionEndpoint {
    RoadSegment *m_segment;     // +0x00
    uint32_t     m_endpointIdx; // +0x04
    uint32_t     m_pos[4];      // +0x08 .. +0x18
    float        m_angle;       // +0x18

    RoadJunctionEndpoint() {}
    RoadJunctionEndpoint(RoadSegment *seg, uint32_t endpointIdx);
};

template <typename T, int Capacity>
struct FixedPoolListEx;

struct RoadEndpointPoolNodes {
    typedef dsf::PoolListNode<RoadJunctionEndpoint> Node;
    Node     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    Node      nodes[8];

    RoadEndpointPoolNodes()
        : pool_free_head(&nodes[0]), free_count(0), active_count(0) {}
};

template <>
struct FixedPoolListEx<RoadJunctionEndpoint, 8>
    : RoadEndpointPoolNodes
    , dsf::PoolListLink<RoadJunctionEndpoint> {
    typedef RoadJunctionEndpoint T;
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    Node *AllocAndCopy(const T &val) {
        Node *node = pool_free_head;
        if (free_count != 0) {
            Node *nextFree = node->nextFree;
            T *dst = &node->value;
            if (dst != 0) {
                *dst = val;
            }
            free_count--;
            pool_free_head = nextFree;
        } else {
            T *dst = &node->value;
            if (dst != 0) {
                *dst = val;
            }
            ++pool_free_head;
        }
        active_count++;
        return node;
    }

    FixedPoolListEx(const FixedPoolListEx &other);
};

typedef FixedPoolListEx<RoadJunctionEndpoint, 8> RoadEndpointList;
#define ROAD_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
ROAD_STATIC_ASSERT(sizeof(RoadEndpointList) == 0x134, assert_road_endpoints_size);
ROAD_STATIC_ASSERT(offsetof(RoadEndpointList, nodes) == 0x0C, assert_road_endpoints_nodes);
ROAD_STATIC_ASSERT(sizeof(RoadEndpointPoolNodes) == 0x12C, assert_road_endpoints_sentinel);
#undef ROAD_STATIC_ASSERT

class RoadJunctionCluster {
public:
    RoadEndpointList m_endpoints; // +0x00 .. +0x134

    int32_t FindSegmentIndex(const RoadSegment *seg) const;
};

// =========================================================================
// MinimapRoadMeshBuilder & MinimapRoadTile & MinimapRoadTileGrid
// =========================================================================

struct MinimapRoadVertex {
    Vec4f    pos;
    uint32_t colour;
};

class MinimapRoadMeshBuilder : public IActiveLifeBehaviour {
public:
    FixedVectorPOD<MinimapRoadVertex, 16384> m_vertices; // +0x00004 .. +0x50008
    FixedVectorPOD<uint16_t, 49152>          m_indices;  // +0x50008 .. +0x6800C

    virtual ~MinimapRoadMeshBuilder() {
        m_vertices.Clear();
        m_indices.Clear();
    }

    void PushVertex(const Vec4f *pos, uint32_t colour);
    void *ScalarDeletingDtor(uint8_t flags);
};

class MinimapRoadTile {
public:
    uint8_t  m_pad_08[0x08]; // +0x08 .. +0x10 (4B pad after vptr due to 8B align)
    uint64_t m_meshUids[2];  // +0x10 .. +0x20 (total 0x20)

    virtual ~MinimapRoadTile() {
        ReleaseMeshes();
    }

    __declspec(noinline) void ReleaseMeshes();
    void *ScalarDeletingDtor(uint8_t flags);
};

struct MinimapRoadTileList {
    uint8_t  m_storage[1024 * 0x20]; // +0x0000 .. +0x8000
    uint32_t m_count;                // +0x8000

    MinimapRoadTile *Data() {
        return reinterpret_cast<MinimapRoadTile *>(m_storage);
    }

    MinimapRoadTileList() : m_count(0) {}
    __forceinline ~MinimapRoadTileList() {
        MinimapRoadTile *it = Data();
        MinimapRoadTile *end = it + m_count;
        while (it != end) {
            (it++)->~MinimapRoadTile();
        }
    }

    __declspec(noinline) void Clear();
};

struct TileUidHandle {
    int32_t m_index;

    void Set(uint64_t uid) {
        m_index = g_UidTable.Insert(uid);
    }

    uint64_t Get() const {
        return g_UidTable.m_entries[m_index];
    }
};

class MinimapRoadTileGrid {
public:
    enum { kGridSide = 29 };

    uint32_t            m_pad_04;                // +0x0004
    MinimapRoadTileList m_tiles;                 // +0x0008 .. +0x800C
    uint32_t            m_pad_800C;              // +0x800C
    TileUidHandle       m_tileUidIndices[kGridSide * kGridSide]; // +0x8010 .. +0x8D34
    uint32_t            m_pad_8D34;              // +0x8D34

    MinimapRoadTileGrid();
    virtual ~MinimapRoadTileGrid();

    __declspec(noinline) void Reset();
    void LoadTileHashes(void *trafficTable, float width, bool flag1, uint32_t colour,
                        bool flag2, uint32_t outlineColour, float outlineWidth);
};

// =========================================================================
// TrafficLaneTrack, TrafficSplineIter, TrafficSplineEvalCache, TrafficRoadOverlay
// =========================================================================

// GetSegmentEndDist (0x00769AF0) reads the connector length at +0x10.
// GetSourceLane (0x0090E330) indexes a different table, with 0x24-byte
// lane entries. This file uses RoadOffsetCurve for the whole lane when
// computing the index in TrafficLaneTrack_GetLaneMeta. In PipCivilianTraffic
// the same address points to the 0x0C curve at the start of RoadLane.
// Keep the connector shared and the two lane views local to their callers.
#include "minimap/TrafficLaneConnector.h"

struct TrafficLaneMeta {
    uint32_t m_pad_00;     // +0x00
    float    m_startDist;  // +0x04
    float    m_endDist;    // +0x08
    uint8_t  m_pad_0C[0x30]; // total 0x3C (60B)
};

struct TrafficSettingsTable {
    uint32_t               m_pad_00;
    const RoadSegment     *m_segments; // +0x04
    uint8_t                m_pad_08[0x84];
    const RoadOffsetCurve *m_lanes;    // +0x8C
};

extern TrafficSettingsTable *g_TrafficSettingsTable;
extern TrafficLaneMeta       g_TrafficLaneMetaTable[1];
extern uint32_t              g_TrafficLaneMetaCount;

struct TrafficLaneTrackPool {
    TrafficLaneTrack m_tracks[400]; // +0x00000 .. +0x238C0
    uint32_t         m_count;       // +0x238C0
};

extern TrafficLaneTrackPool g_TrafficLaneTrackPool;

__declspec(noinline) TrafficLaneMeta * __cdecl TrafficLaneTrack_GetLaneMeta(const RoadOffsetCurve *lane);
__declspec(noinline) TrafficLaneTrackPool * __cdecl TrafficLaneTrackPool_Get();
extern TrafficLaneTrackPool * __cdecl TrafficLaneTrackPool_Get_Extern();
TrafficLaneTrack * __cdecl TrafficLaneTrackPool_GetTrack(int32_t index);
void __cdecl TrafficLaneTrack_ResetAll();

struct TrafficRoadOverlay {
    bool8_t  m_isInitialized;      // +0x00
    uint8_t  m_pad_01[3];          // +0x01
    void    *m_directionNodes[2];  // +0x04
    uint32_t m_overlayState[2];    // +0x0C
    float    m_directionParams[2]; // +0x14 (total 0x1C)

    void *GetDirectionNode(int32_t dir) const;
};

extern TrafficRoadOverlay g_TrafficRoadOverlayTable[1];
extern uint32_t           g_TrafficRoadOverlayCount;

TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntry(const RoadSegment *seg);
const TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntryConst(const RoadSegment *seg);
void __cdecl TrafficRoadOverlay_ResetAll();

// =========================================================================
// MoviePlayer & BinkPlayer
// =========================================================================

class BinkPlayer {
public:
    uint8_t  m_pad_000[0x4FC];
    uint32_t m_playbackState; // +0x4FC
    uint8_t  m_pad_500[0x00F];
    bool8_t  m_isPaused;      // +0x50F

    bool IsFinished() const {
        return m_playbackState == 8;
    }

    void SetPaused(bool paused);
    void SetVideoEnabled(bool8_t enabled);
    void SetEndFrame(uint32_t endFrame);
    void RequestSeek(int32_t frame, bool8_t keyframe);
    bool OpenFromMemory(void *handle);
    void CloseAsync();
    bool Update();
    bool8_t StartPlayback(bool8_t loopFlag);
    void StopAndClearFlag512();
};

void __cdecl MoviePlayer_InitStub();

#define DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(cond, name) typedef char dsf_traffic_lane_movie_sa_##name[(cond) ? 1 : -1]
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(RoadJunctionEndpoint) == 0x1C, RoadJunctionEndpoint_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(RoadJunctionEndpoint, m_segment) == 0, RoadJunctionEndpoint_m_segment);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(RoadJunctionEndpoint, m_pos) == 8, RoadJunctionEndpoint_m_pos);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(RoadJunctionEndpoint, m_angle) == 0x18, RoadJunctionEndpoint_m_angle);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(MinimapRoadVertex) == 0x14, MinimapRoadVertex_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapRoadVertex, pos) == 0, MinimapRoadVertex_pos);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapRoadVertex, colour) == 0x10, MinimapRoadVertex_colour);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(MinimapRoadTile) == 0x20, MinimapRoadTile_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(MinimapRoadTileList) == 0x8004, MinimapRoadTileList_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapRoadTileList, m_storage) == 0, MinimapRoadTileList_m_storage);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapRoadTileList, m_count) == 0x8000, MinimapRoadTileList_m_count);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(TrafficLaneTrackPool) == 0x238C4, TrafficLaneTrackPool_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficLaneTrackPool, m_tracks) == 0, TrafficLaneTrackPool_m_tracks);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficLaneTrackPool, m_count) == 0x238C0, TrafficLaneTrackPool_m_count);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(TrafficRoadOverlay) == 0x1C, TrafficRoadOverlay_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_isInitialized) == 0, TrafficRoadOverlay_m_isInitialized);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_directionNodes) == 4, TrafficRoadOverlay_m_directionNodes);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficRoadOverlay, m_directionParams) == 0x14, TrafficRoadOverlay_m_directionParams);
#undef DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT

#endif // DSF_SPIKE_TRAFFIC_LANE_MOVIE_H
