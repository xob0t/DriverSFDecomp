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

struct NameHash;

class UidlManager {
public:
    uint64_t LookupUidByHash(const uint32_t *hash);
    uint64_t LookupUidByHash(const NameHash *hash);
};

struct SpeechChannel;

class SubtitleManager {
public:
    void Initialize();
    void Shutdown();
    void ClearCompletionCallback(SpeechChannel *channel);
    void Update();
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
    void SetPaused(bool paused);
    void Render(void *renderCtx);
};

class MinimapMarkerManager {
public:
    void SetPlayerMarkerColour(uint32_t markerHandle, const uint32_t *colour);
};

#include "common/ServiceProxy.h"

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

    void BindViewport(int32_t viewportId);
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

class TrafficLaneTrack;

struct TrafficLaneMeta {
    TrafficLaneTrack *m_laneTrack; // +0x00
    float             m_startDist; // +0x04
    float             m_endDist;   // +0x08
    uint8_t           m_pad_0C[0x24];
    float             m_speed;     // +0x30
    uint8_t           m_pad_34[0x08]; // total 0x3C (60B)
};

struct RoadAtlasTrafficSetEntry;

struct TrafficSettingsTable {
    uint32_t               m_pad_00;          // +0x00
    RoadSegment           *m_roadSegments;    // +0x04
    uint8_t                m_pad_08[0x84];    // +0x08
    const RoadOffsetCurve *m_lanes;           // +0x8C
    uint8_t                m_pad_90[0x94];    // +0x90
    uint16_t              *m_trafficModelIds; // +0x124

    RoadAtlasTrafficSetEntry *FindTrafficSet(uint32_t setHash);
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

#include "minimap/TrafficRoadOverlay.h"

extern TrafficRoadOverlay g_TrafficRoadOverlayTable[1];
extern uint32_t           g_TrafficRoadOverlayCount;

TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntry(const RoadSegment *seg);
const TrafficRoadOverlay * __cdecl TrafficRoadOverlay_GetEntryConst(const RoadSegment *seg);
void __cdecl TrafficRoadOverlay_ResetAll();

// =========================================================================
// MoviePlayer & BinkPlayer
// =========================================================================

struct BinkVideoHandle {
    uint32_t m_width;        // +0x00
    uint32_t m_height;       // +0x04
    uint32_t m_frames;       // +0x08
    uint32_t m_frameNum;     // +0x0C
    uint32_t m_lastFrameNum; // +0x10
    uint32_t m_frameRate;    // +0x14
    uint32_t m_frameRateDiv; // +0x18
};

struct BinkPlaneTextureHandles {
    uint64_t m_planeY;     // +0x00
    uint64_t m_planeCR;    // +0x08
    uint64_t m_planeCB;    // +0x10
    uint64_t m_planeAlpha; // +0x18
};

struct BinkRenderFrameInfo {
    float                   m_frameRate;        // +0x00
    uint32_t                m_frameIndex0Based; // +0x04
    uint32_t                m_videoWidth;       // +0x08
    uint32_t                m_videoHeight;      // +0x0C
    uint32_t                m_decodeWidth;      // +0x10
    uint32_t                m_decodeHeight;     // +0x14
    uint32_t                m_chromaWidth;      // +0x18
    uint32_t                m_chromaHeight;     // +0x1C
    BinkPlaneTextureHandles m_textures;         // +0x20..+0x3F
};

struct BinkFrameSlot {
    uint8_t  m_planeLockDescs[4][20];   // +0x00..+0x4F
    uint64_t m_planeTextureHandles[4];  // +0x50..+0x6F
    bool8_t  m_isUnlocked;              // +0x70
    uint8_t  m_pad_71[7];               // +0x71..+0x77
};

class BinkPlayer {
public:
    uint8_t          m_pad_000[0x18];           // +0x000..+0x017
    uint32_t         m_activeFrameSlotIdx;      // +0x018
    uint8_t          m_pad_01C[0x4A0];          // +0x01C..+0x4BB
    BinkVideoHandle *m_hbink;                   // +0x4BC
    uint32_t         m_localizedSpeechTrackId;  // +0x4C0
    uint32_t         m_activeTrackIds[5];       // +0x4C4..+0x4D7
    uint32_t         m_activeTrackCount;        // +0x4D8
    uint32_t         m_decodeWidth;             // +0x4DC
    uint32_t         m_decodeHeight;            // +0x4E0
    uint32_t         m_pad_4E4;                 // +0x4E4
    uint64_t         m_openFrameCounter64;      // +0x4E8
    int32_t          m_currentFrame1Based;      // +0x4F0
    int32_t          m_seekTargetFrame1Based;   // +0x4F4
    uint32_t         m_endFrame1Based;          // +0x4F8
    uint32_t         m_playbackState;           // +0x4FC
    uint8_t          m_pad_500[0x0D];           // +0x500..+0x50C
    bool8_t          m_isPlaying;               // +0x50D
    uint8_t          m_pad_50E;                 // +0x50E
    bool8_t          m_isPaused;                // +0x50F
    uint8_t          m_pad_510[2];              // +0x510..+0x511
    bool8_t          m_pendingConfigDirty;      // +0x512
    uint8_t          m_pad_513[5];              // +0x513..+0x517
    BinkFrameSlot    m_frameSlots[2];           // +0x518..+0x607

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
    void SetDecodeHeight(uint32_t unusedWidth, uint32_t decodeHeight);
    int32_t HasReachedEndFrame() const;
    bool GetRenderFrameInfo(BinkRenderFrameInfo *outInfo) const;
    void InitDefaultSoundTracks();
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
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(Engine, m_graphicsManager) == 0xC, Engine_m_graphicsManager);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(Engine, m_binkManager) == 0x60, Engine_m_binkManager);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(Engine, m_uidlManager) == 0x198, Engine_m_uidlManager);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(Engine, m_subtitleManager) == 0x1E8, Engine_m_subtitleManager);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(Engine, m_minimapMarkerManager) == 0x764, Engine_m_minimapMarkerManager);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapPlayerMarker, m_colour) == 0x24, MinimapPlayerMarker_m_colour);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(MinimapPlayerMarker, m_markerHandle) == 0x28, MinimapPlayerMarker_m_markerHandle);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(RoadOffsetCurve) == 0x24, RoadOffsetCurve_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(MinimapRoadMeshBuilder) == 0x6800C, MinimapRoadMeshBuilder_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(MinimapRoadTileGrid) == 0x8D38, MinimapRoadTileGrid_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(TrafficLaneMeta) == 0x3C, TrafficLaneMeta_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficLaneMeta, m_startDist) == 0x4, TrafficLaneMeta_m_startDist);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficLaneMeta, m_endDist) == 0x8, TrafficLaneMeta_m_endDist);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficSettingsTable, m_roadSegments) == 0x4, TrafficSettingsTable_m_roadSegments);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(TrafficSettingsTable, m_lanes) == 0x8C, TrafficSettingsTable_m_lanes);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(BinkVideoHandle) == 0x1C, BinkVideoHandle_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(BinkPlaneTextureHandles) == 0x20, BinkPlaneTextureHandles_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(BinkRenderFrameInfo) == 0x40, BinkRenderFrameInfo_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(BinkFrameSlot) == 0x78, BinkFrameSlot_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkFrameSlot, m_planeTextureHandles) == 0x50, BinkFrameSlot_textures);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkFrameSlot, m_isUnlocked) == 0x70, BinkFrameSlot_isUnlocked);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(sizeof(BinkPlayer) == 0x608, BinkPlayer_size);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_activeFrameSlotIdx) == 0x18, BinkPlayer_activeFrameSlotIdx);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_hbink) == 0x4BC, BinkPlayer_hbink);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_localizedSpeechTrackId) == 0x4C0, BinkPlayer_localizedSpeechTrackId);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_activeTrackIds) == 0x4C4, BinkPlayer_activeTrackIds);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_activeTrackCount) == 0x4D8, BinkPlayer_activeTrackCount);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_decodeWidth) == 0x4DC, BinkPlayer_decodeWidth);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_decodeHeight) == 0x4E0, BinkPlayer_decodeHeight);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_currentFrame1Based) == 0x4F0, BinkPlayer_currentFrame1Based);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_endFrame1Based) == 0x4F8, BinkPlayer_endFrame1Based);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_playbackState) == 0x4FC, BinkPlayer_m_playbackState);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_isPlaying) == 0x50D, BinkPlayer_m_isPlaying);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_isPaused) == 0x50F, BinkPlayer_m_isPaused);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_pendingConfigDirty) == 0x512, BinkPlayer_m_pendingConfigDirty);
DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT(offsetof(BinkPlayer, m_frameSlots) == 0x518, BinkPlayer_m_frameSlots);
#undef DSF_TRAFFIC_LANE_MOVIE_STATIC_ASSERT

#endif // DSF_SPIKE_TRAFFIC_LANE_MOVIE_H
