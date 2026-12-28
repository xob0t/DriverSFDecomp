#ifndef DSF_SPIKE_TRAFFIC_LANE_MOVIE_H
#define DSF_SPIKE_TRAFFIC_LANE_MOVIE_H

#define _HAS_EXCEPTIONS 0
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include "dsf_decomp.h"
#include "common/PoolListLink.h"
#include "minimap/TrafficSplineEvalCache.h"
#include "minimap/QuadBatcher.h"

extern "C" {
    void __cdecl _ReadWriteBarrier(void);
}
#pragma intrinsic(_ReadWriteBarrier)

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

extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t length);

// =========================================================================
// Engine & External Services
// =========================================================================

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
};

class GraphicsManager {
public:
    void ReleaseDynamicMesh(uint64_t meshUid);
};

class BinkPlayer;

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

class RoadSegment {
public:
    float   m_totalLength;  // +0x00
    uint8_t m_pad_04[0x30]; // +0x04 .. +0x34

    Mat44f GetEndpointMatrix(uint32_t endpointIdx) const;
    void RefreshSplineSpanCache(float dist, RoadSplineSpanCache *outCache) const;
};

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

template <>
struct FixedPoolListEx<RoadJunctionEndpoint, 8> {
    typedef RoadJunctionEndpoint T;
    typedef dsf::PoolListLink<T> Link;
    typedef dsf::PoolListNode<T> Node;

    Node                     *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    Node                      nodes[8];
    Link                      sentinel;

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
ROAD_STATIC_ASSERT(offsetof(RoadEndpointList, sentinel) == 0x12C, assert_road_endpoints_sentinel);
#undef ROAD_STATIC_ASSERT

class RoadJunctionCluster {
public:
    RoadEndpointList m_endpoints; // +0x00 .. +0x134

    int32_t FindSegmentIndex(const RoadSegment *seg) const;
};

// =========================================================================
// MinimapRoadMeshBuilder & MinimapRoadTile & MinimapRoadTileGrid
// =========================================================================

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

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
    void LoadTileHashes(uint32_t p1, float p2, bool p3, uint32_t p4, bool p5, uint32_t p6, uint32_t p7);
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

class TrafficLaneTrack {
public:
    float    m_zoneBoundaries[80]; // +0x000 .. +0x140
    uint32_t m_boundaryCount;      // +0x140
    uint32_t m_field144;           // +0x144
    bool8_t  m_field148;           // +0x148
    bool     m_initialZoneFlag;    // +0x149
    uint8_t  m_pad_14A[2];         // +0x14A
    float    m_totalLength;        // +0x14C
    float    m_invTotalLength;     // +0x150
    float    m_halfLength;         // +0x154
    uint32_t m_field158;           // +0x158
    uint32_t m_field15C;           // +0x15C
    uint32_t m_field160;           // +0x160
    void    *m_startLanePtr;       // +0x164
    uint32_t m_field168;           // +0x168 (total 0x16C)

    TrafficLaneTrack();

    float WrapDistance(float dist) const;
    void BuildZoneBoundaries();
    TrafficSplineIter FindIterAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;
    Mat44f EvaluateTransformAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;
    Vec4f EvaluatePositionAtDistance(float dist, TrafficSplineEvalCache *inCache, TrafficSplineEvalCache *outCache) const;

    float ShortestCyclicDistance(float a, float b) const;
    void GetSurroundingIntervalBounds(float dist, float *outA, float *outB, float *outC, float *outD) const;
    void InitZoneBoundaries(uint32_t param);
    TrafficSplineIter FindIterAtDistanceInPlace(float dist, TrafficSplineEvalCache *cache) const;
    Mat44f EvaluateTransformInPlace(float dist, TrafficSplineEvalCache *cache) const;
    Vec4f EvaluatePositionInPlace(float dist, TrafficSplineEvalCache *cache) const;
    void RefreshSplineSpanCache(float dist, TrafficSplineEvalCache *cache) const;
};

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

class MoviePlayer : public IActiveLifeBehaviour {
public:
    uint32_t    m_pad_04;             // +0x04
    QuadBatcher m_quadBatcher;        // +0x08 .. +0x90
    BinkPlayer *m_binkPlayer;         // +0x90
    uint32_t    m_pad_94;             // +0x94
    uint32_t    m_syncedTrackCrc32;   // +0x98
    float       m_frameRateOrTime;    // +0x9C
    int32_t     m_currentFrame;       // +0xA0
    uint32_t    m_playParam;          // +0xA4
    bool8_t     m_isOpen;             // +0xA8
    bool8_t     m_pendingPlay;        // +0xA9
    bool8_t     m_isPlaying;          // +0xAA
    bool8_t     m_loopFlag;           // +0xAB
    bool8_t     m_completedNaturally; // +0xAC
    bool8_t     m_hasSubtitles;       // +0xAD
    bool8_t     m_subtitleStarted;    // +0xAE
    bool8_t     m_isPaused;           // +0xAF
    bool8_t     m_fieldB0;            // +0xB0

    virtual ~MoviePlayer();

    bool Play(bool8_t loopFlag, uint32_t param);
    int32_t GetCurrentFrame() const;
    float GetFrameRateOrTime() const;
    void SetShaderUID(uint64_t uid);
    void Pause();
    void Resume();
    int32_t IsPaused() const;
    void SetVideoEnabled(bool8_t enabled);
    void SetEndFrame(uint32_t endFrame);
    void RequestSeek(int32_t frame, bool8_t keyframe);
    bool OpenFromHandle(void *handle);
    __declspec(noinline) void StopAndClose();
    bool Update();
};

#define MOVIE_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
MOVIE_STATIC_ASSERT(sizeof(MoviePlayer) == 0xB8, assert_movie_player_size);
#undef MOVIE_STATIC_ASSERT

void __cdecl MoviePlayer_InitStub();

#endif // DSF_SPIKE_TRAFFIC_LANE_MOVIE_H
