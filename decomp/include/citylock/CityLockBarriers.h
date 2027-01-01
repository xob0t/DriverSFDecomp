#ifndef DSF_DECOMP_CITYLOCK_BARRIERS_H
#define DSF_DECOMP_CITYLOCK_BARRIERS_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif
#include "common/RoadAtlas.h"
#include "citylock/CityLockMask.h"
#include "ai/AIVec4.h"
#include "ai/AIDrivingParams.h"
#include <algorithm>
#include "dsf_decomp.h"
#include "citylock/RouteArrowsManager.h"
#include "common/RoadSplineSpan.h"
#include <stddef.h>
#include <string.h>
#include <float.h>

#define DSF_ASSERT(expr) __assume(expr)

#include <new>

struct Vec4fInit {
    float x;
    float y;
    float z;
    float w;

    Vec4fInit() {}
    Vec4fInit(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}

    Vec4fInit &CopyFrom(const Vec4fInit &other) {
        memcpy(this, &other, sizeof(*this));
        return *this;
    }
};

struct Mat44fInit {
    Vec4fInit row0;
    Vec4fInit row1;
    Vec4fInit row2;
    Vec4fInit row3;
};

#include "lua/LuaCallbacks.h"
extern lua_State *g_lua_State;

extern "C" {
void __cdecl lua_getfield(lua_State *L, int32_t idx, const char *k);
void __cdecl lua_createtable(lua_State *L, int32_t narr, int32_t nrec);
void __cdecl lua_pushstring(lua_State *L, const char *s);
void __cdecl lua_pushinteger(lua_State *L, int32_t n);
}
extern "C" void __cdecl lua_rawset(lua_State *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);

#include "world/PhysicsWorld.h"

struct CityLockBarrierSegment {
    Vec4f m_pos;   // +0x00
    Vec4f m_dir;   // +0x10
    float m_width; // +0x20
};

extern float __cdecl CityLockBarrierSegment_DistanceToNearestPlayer(const CityLockBarrierSegment *segment);

struct CityLockRoadMask {
    uint32_t m_roadCount;
    uint32_t m_bitsOffset;

    __forceinline const uint32_t *GetBits() const {
        return reinterpret_cast<const uint32_t *>(
            reinterpret_cast<const uint8_t *>(this) + m_bitsOffset);
    }

    bool IsRoadAllowed(uint32_t roadId) const;
};
DSF_LAYOUT_ASSERT(offsetof(CityLockRoadMask, m_bitsOffset) == 0x04, CityLockRoadMask_bitsOffset);

struct RoadMaskRange {
    uint32_t m_begin;
    uint32_t m_end;

    RoadMaskRange(uint32_t begin, uint32_t end) : m_begin(begin), m_end(end) {}
};

struct CityLockBoundaryGeometryProvider {
    uint8_t m_pad_00[0x10];
    bool8_t m_active; // +0x10
};

struct CityLockRoadMaskProvider {
    uint8_t           m_pad_00[0x0C];
    CityLockRoadMask *m_roadMask;     // +0x0C
    uint32_t          m_roadMaskSize; // +0x10
    bool8_t           m_active;       // +0x14
};

class SpoolSystem {
public:
    void UnrequestEntityWrapper(int32_t pkgId, uint16_t entityId, const float *pos2d, int32_t reqType);
    void RequestEntityChecked(int32_t pkgId, uint16_t entityId, const float *pos2d, int32_t reqType);
};

#include "audio/SoundProgressionService.h"

class MinimapMarkerManager {
public:
    void SetWorldMarkerVisible(uint32_t markerId, bool8_t visible);
};

class CityLockManager;

class Engine {
public:
    uint8_t                           m_pad_000[0x1D0];
    CityLockBoundaryGeometryProvider *m_cityLockBoundaryGeometryProvider; // +0x1D0
    CityLockRoadMaskProvider         *m_cityLockRoadMaskProvider;         // +0x1D4
    uint8_t                           m_pad_1D8[0x2C];
    SpoolSystem                      *m_spoolSystem;                      // +0x204
    uint8_t                           m_pad_208[0x7C];
    SoundProgressionService          *m_soundProgressionService;          // +0x284
    uint8_t                           m_pad_288[0x404];
    CityLockManager                  *m_cityLockManager;                  // +0x68C
    uint8_t                           m_pad_690[0xD4];
    MinimapMarkerManager             *m_minimapMarkerManager;             // +0x764

    CityLockRoadMaskProvider *GetCityLockRoadMaskProvider() const {
        CityLockRoadMaskProvider *p = m_cityLockRoadMaskProvider;
        DSF_ASSERT(p != 0);
        return p;
    }

    CityLockManager *GetCityLockManager() const {
        CityLockManager *p = m_cityLockManager;
        DSF_ASSERT(p != 0);
        return p;
    }

    SpoolSystem *GetSpoolSystem() const {
        SpoolSystem *p = m_spoolSystem;
        DSF_ASSERT(p != 0);
        return p;
    }
};

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

static inline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

struct ShaderParamKey {
    uint32_t type;
    uint32_t id;
};

struct ShaderParamBlock {
    uint32_t        m_capacity; // +0x00
    uint32_t        m_count;    // +0x04
    Vec4f          *m_values;   // +0x08
    ShaderParamKey *m_keys;     // +0x0C

    void AddVec4Param(const uint32_t &constId, Vec4f val) {
        ShaderParamKey *key = &m_keys[m_count];
        Vec4f *dst = &m_values[m_count];
        *dst = val;
        key->type = 3;
        key->id = constId;
        m_count++;
    }

    void AddTextureRef(const uint32_t *nameHash, const uint64_t *texUid);
};

extern Vec4f    g_CityLockWorldOverlayParams;
extern Vec4f    g_CityLockMinimapOverlayParams;
extern uint32_t g_ShaderConstId_CityLockOverlayStyle;
extern uint32_t g_ShaderParam_CityLockMaskTexture;

#include "citylock/CityLockManager.h"

#include "common/LineSegmentQuery.h"

typedef char assert_query_clamped_t[offsetof(LineSegmentQuery, m_clampedT) == 0x40 ? 1 : -1];
typedef char assert_query_closest_point[offsetof(LineSegmentQuery, m_closestPoint) == 0x60 ? 1 : -1];

struct LineSegmentQueryResult {
    LineSegmentQuery m_base;     // +0x00..+0x73
    uint16_t         m_extCount; // +0x74
    uint16_t         m_pad_76;   // +0x76
    Vec4fInit        m_extVec0;  // +0x78..+0x87
    Vec4fInit        m_extVec1;  // +0x88..+0x97

    void ResetExt();
};

struct CityLockBarrierDesc {
    Vec4fInit m_pos;   // +0x00
    Vec4fInit m_dir;   // +0x10
    float     m_width; // +0x20

    CityLockBarrierDesc();
    ~CityLockBarrierDesc();
    __declspec(noinline) void Clear();
};

class CityLockBarrierBuilder {
public:
    uint32_t            m_count;         // +0x00
    CityLockBarrierDesc m_barriers[200]; // +0x04

    __declspec(noinline) void Reset();
    ~CityLockBarrierBuilder();
    void AddJunctionBarrier(void *junctionInfo, Vec4f pos);
    void AddRoadSpanBarrier(RoadChunk *chunk, RoadSplineSpan *span, uint32_t spanIndex);
    __declspec(noinline) void TestRoadSpanCrossing(RoadChunk *chunk, RoadSplineSpan *span, uint32_t spanIndex);
    void ProcessRoadSpansRange(RoadChunk *chunk, RoadSplineSpan *span, uint32_t endIdx, uint32_t startIdx);
    void TestRoadSectionCrossing(RoadChunk *chunk, RoadSplineSpan *section);
    void ProcessRoadSectionsRange(RoadChunk *chunk, RoadSplineSpan *sectionsBase, uint32_t endIdx, uint32_t startIdx);
    void TestRoadChunkCrossing(RoadChunk *chunk);
    void GenerateFromRoadNetwork();
};

#define DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(cond, name) typedef char dsf_city_lock_barriers_sa_##name[(cond) ? 1 : -1]
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(Mat44fInit) == 0x40, Mat44fInit_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Mat44fInit, row0) == 0, Mat44fInit_row0);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Mat44fInit, row3) == 0x30, Mat44fInit_row3);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(CityLockBarrierSegment) == 0x24, CityLockBarrierSegment_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierSegment, m_pos) == 0, CityLockBarrierSegment_m_pos);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierSegment, m_dir) == 0x10, CityLockBarrierSegment_m_dir);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierSegment, m_width) == 0x20, CityLockBarrierSegment_m_width);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LineSegmentQuery) == 0x74, LineSegmentQuery_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQuery, m_clampedT) == 0x40, LineSegmentQuery_m_clampedT);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQuery, m_closestPoint) == 0x60, LineSegmentQuery_m_closestPoint);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQuery, m_distSq) == 0x70, LineSegmentQuery_m_distSq);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(CityLockBarrierDesc) == 0x24, CityLockBarrierDesc_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierDesc, m_pos) == 0, CityLockBarrierDesc_m_pos);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierDesc, m_dir) == 0x10, CityLockBarrierDesc_m_dir);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBarrierDesc, m_width) == 0x20, CityLockBarrierDesc_m_width);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadChunk) == 0x34, RoadChunk_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockBoundaryGeometryProvider, m_active) == 0x10, CityLockBoundaryGeometryProvider_m_active);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockRoadMaskProvider, m_roadMask) == 0x0C, CityLockRoadMaskProvider_m_roadMask);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockRoadMaskProvider, m_roadMaskSize) == 0x10, CityLockRoadMaskProvider_m_roadMaskSize);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(CityLockRoadMaskProvider, m_active) == 0x14, CityLockRoadMaskProvider_m_active);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_cityLockBoundaryGeometryProvider) == 0x1D0, CityLockEngine_m_cityLockBoundaryGeometryProvider);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_cityLockRoadMaskProvider) == 0x1D4, CityLockEngine_m_cityLockRoadMaskProvider);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, CityLockEngine_m_spoolSystem);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_soundProgressionService) == 0x284, CityLockEngine_m_soundProgressionService);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_cityLockManager) == 0x68C, CityLockEngine_m_cityLockManager);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(Engine, m_minimapMarkerManager) == 0x764, CityLockEngine_m_minimapMarkerManager);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LineSegmentQueryResult) == 0x98, LineSegmentQueryResult_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQueryResult, m_base) == 0, LineSegmentQueryResult_m_base);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQueryResult, m_extCount) == 0x74, LineSegmentQueryResult_m_extCount);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQueryResult, m_extVec0) == 0x78, LineSegmentQueryResult_m_extVec0);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LineSegmentQueryResult, m_extVec1) == 0x88, LineSegmentQueryResult_m_extVec1);

// ===========================================================================
// Consolidated TU23_p1 RoadSpawn & Felony Chase/Timer Leaves (000F07F0)
// ===========================================================================

extern float __cdecl Math_FastSin(float angle);

struct Mat44fOps : public Mat44f {
    void SetIdentity();
};

// ---------------------------------------------------------------------------
// LaneIntervalEvent & STL sort helpers (0x007F9090, 0x007F9110, 0x007F9310, 0x007F93F0)
// ---------------------------------------------------------------------------
struct LaneIntervalEvent {
    float   m_s;    // +0x00
    int32_t m_type; // +0x04

    bool operator<(const LaneIntervalEvent &rhs) const {
        return (rhs.m_s > m_s) || (rhs.m_s == m_s && rhs.m_type > m_type);
    }
};

struct LaneIntervalEventHeap : public LaneIntervalEvent {
    LaneIntervalEventHeap &operator=(const LaneIntervalEventHeap &rhs) {
        uint32_t s;
        memcpy(&s, &rhs.m_s, sizeof(s));
        memcpy(&m_s, &s, sizeof(m_s));
        m_type = rhs.m_type;
        return *this;
    }
};

struct LaneIntervalEventHeapIter {
    LaneIntervalEventHeap *m_ptr;

    LaneIntervalEventHeap &operator*() const { return *m_ptr; }
    ptrdiff_t operator-(LaneIntervalEventHeapIter rhs) const { return m_ptr - rhs.m_ptr; }
    LaneIntervalEventHeapIter operator+(ptrdiff_t n) const {
        LaneIntervalEventHeapIter r;
        r.m_ptr = m_ptr + n;
        return r;
    }
};

struct LaneIntervalEventCopyIter {
    LaneIntervalEvent *m_ptr;

    LaneIntervalEvent &operator*() const { return *m_ptr; }
    LaneIntervalEventCopyIter &operator--() { --m_ptr; return *this; }
    bool operator!=(const LaneIntervalEventCopyIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

struct LaneIntervalEventIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef LaneIntervalEvent value_type;
    typedef ptrdiff_t difference_type;
    typedef LaneIntervalEvent *pointer;
    typedef LaneIntervalEvent &reference;

    LaneIntervalEvent *m_ptr;

    LaneIntervalEventIter() {}
    explicit LaneIntervalEventIter(LaneIntervalEvent *p) : m_ptr(p) {}

    LaneIntervalEvent &operator*() const { return *m_ptr; }
    LaneIntervalEventIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    LaneIntervalEventIter operator+(ptrdiff_t n) const {
        LaneIntervalEventIter tmp = *this;
        return (tmp += n);
    }
    bool operator!=(const LaneIntervalEventIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

__declspec(noinline) void __cdecl LaneIntervalSort_PushHeap(
    LaneIntervalEventHeapIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t topIdx,
    LaneIntervalEventHeap val);
LaneIntervalEventCopyIter __cdecl Pair8_CopyBackward(
    LaneIntervalEventCopyIter first,
    LaneIntervalEventCopyIter last,
    LaneIntervalEventCopyIter destEnd);
void __cdecl LaneIntervalSort_Median3(
    LaneIntervalEventIter first,
    LaneIntervalEventIter mid,
    LaneIntervalEventIter last);
void __cdecl LaneIntervalSort_MakeHeap(LaneIntervalEventHeapIter first, LaneIntervalEventHeapIter last);
void __cdecl LaneIntervalSort_AdjustHeap(
    LaneIntervalEventHeapIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t count,
    LaneIntervalEventHeap val);

// ---------------------------------------------------------------------------
// RoadSpawnCandidate & STL sort helpers (0x007FB5A0, 0x007FB620, 0x007FB660)
// ---------------------------------------------------------------------------
struct RoadSpawnCandidate {
    void     *m_roadSegment;   // +0x00
    float     m_startDist;     // +0x04
    float     m_endDist;       // +0x08
    float     m_minPathDist;   // +0x0C
    uint32_t  m_directionFlag; // +0x10
    float     m_turnCount;     // +0x14
    float     m_score;         // +0x18

    bool operator<(const RoadSpawnCandidate &rhs) const {
        return m_score > rhs.m_score;
    }
};

struct RoadSpawnCandidateIter {
    RoadSpawnCandidate *m_ptr;

    RoadSpawnCandidate &operator*() const { return *m_ptr; }
    RoadSpawnCandidateIter &operator--() { --m_ptr; return *this; }
    RoadSpawnCandidateIter operator+(ptrdiff_t n) const {
        RoadSpawnCandidateIter r;
        r.m_ptr = m_ptr + n;
        return r;
    }
    bool operator!=(const RoadSpawnCandidateIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

void __cdecl RoadSpawnCandidate_PushHeap(
    RoadSpawnCandidateIter first,
    ptrdiff_t holeIdx,
    ptrdiff_t topIdx,
    RoadSpawnCandidate val);
RoadSpawnCandidateIter __cdecl RoadSpawnCandidate_CopyBackward(
    RoadSpawnCandidateIter first,
    RoadSpawnCandidateIter last,
    RoadSpawnCandidateIter destEnd);
void __cdecl RoadSpawnCandidate_MedianOf3(
    RoadSpawnCandidateIter first,
    RoadSpawnCandidateIter mid,
    RoadSpawnCandidateIter last);

// ---------------------------------------------------------------------------
// RoadSpawnScorer leaves (0x007FC5E0, 0x007FC720)
// ---------------------------------------------------------------------------
class RoadSpawnScorerBase {
public:
    void    *m_vftable;    // +0x00
    int32_t  m_maxResults; // +0x04
};

class RoadSpawnRandomScorer : public RoadSpawnScorerBase {
public:
    float m_paramA; // +0x08
    float m_paramB; // +0x0C

    void SetParams(float paramA, float paramB);
};

class RoadSpawnRingScorer : public RoadSpawnScorerBase {
public:
    uint8_t            m_pad_08[0x1C];           // +0x08..+0x23
    Vec4f              m_ringTargetPoints[10];   // +0x24..+0xC3
    RoadSpawnCandidate m_bestSlotCandidates[10]; // +0xC4..+0x1DB

    void BuildTargetRing(AIVec4 center, float radius, float startAngle, bool halfStepOffset);
};

// ---------------------------------------------------------------------------
// FelonyEventRecordList, FelonyTimer, FelonyChase, FelonyActiveMap
// (0x007FD670, 0x007FD7F0, 0x007FFB10, 0x007FFBF0, 0x00801760)
// ---------------------------------------------------------------------------
class GameVehicle;

struct FelonyEventRecord {
    int32_t m_key0;         // +0x00
    int32_t m_key1;         // +0x04
    uint8_t m_pad_08[0x54]; // +0x08..+0x5B
};

class FelonyEventRecordList {
public:
    FelonyEventRecord m_records[32]; // +0x000..+0xB7F
    int32_t           m_count;       // +0xB80

    FelonyEventRecord *FindByKeyPair(int32_t key0, int32_t key1);
};

class FelonyTimer {
public:
    float   m_duration;   // +0x00
    float   m_remaining;  // +0x04
    float   m_stepRate;   // +0x08
    bool8_t m_isPaused;   // +0x0C
    bool8_t m_hasExpired; // +0x0D
    uint8_t m_pad_0E[2];  // +0x0E..+0x0F

    int32_t IsFull() const;
    void Tick();
};

struct FelonyChaseChaser {
    uint8_t m_pad00[8];
    bool8_t m_inSight;
    bool8_t m_isAiChaser;
    bool8_t m_isWrecked;
    bool8_t m_useGlobalDrivingParams;
    bool8_t m_aiActive;
    uint8_t m_pad0D[3];
    int32_t m_minimapInsightIconId;
    int32_t m_minimapOutOfSightIconId;
    int32_t m_worldDamageBarId;
    int32_t m_worldReturnArrowId;
    uint8_t m_hudFadeStep;
    uint8_t m_pad21[3];
};

class FelonyChase {
public:
    GameVehicle     *m_targetVehicle;                   // +0x000
    uint8_t          m_pad_004[0x1C];                   // +0x004..+0x01F
    AIDrivingParams  m_baseGetawayDrivingParams;        // +0x020..+0x0F3
    uint8_t          m_pad_0F4[0x108];                  // +0x0F4..+0x1FB
    float            m_radius;                          // +0x1FC
    uint8_t          m_pad_200[0x34];                   // +0x200..+0x233
    float            m_normalRbRadiusFollowDistMult;    // +0x234
    uint8_t          m_pad_238[0x0C];                   // +0x238..+0x243
    float            m_fullPaRbVelocity0;               // +0x244
    float            m_fullPaRbVelocity1;               // +0x248
    float            m_fullPaRbPlayerStrength;          // +0x24C
    float            m_fullPaRbPlayerFollowDistance;    // +0x250
    float            m_fullPaRbPlayerFollowRange;       // +0x254
    float            m_fullPaRbCatchupPerformanceTweak; // +0x258
    uint8_t          m_pad_25C[0x38];
    FelonyChaseChaser m_chasers[10];                   // +0x294
    int32_t          m_chaserCount;                     // +0x3FC
    uint8_t          m_pad_400[0xD0];
    int32_t          m_catchupWindowTicks;              // +0x4D0
    int32_t          m_getawayHelperTicks;              // +0x4D4

    void ActivateChaserAI(FelonyChaseChaser *chaser);
    void CreateChaserAI(FelonyChaseChaser *chaser);
    GameVehicle **GetTargetVehiclePtr();
    FelonyChaseChaser *GetChasers();
    int32_t GetChaserCount() const;
    AIDrivingParams BuildGetawayDrivingParams() const;
};

struct FelonyActiveMapLink {
    FelonyActiveMapLink *prev; // +0x00
    FelonyActiveMapLink *next; // +0x04
};

struct FelonyActiveMapNode : public FelonyActiveMapLink {
    uint32_t key;   // +0x08
    uint32_t value; // +0x0C
};

struct FelonyActiveMapIter {
    FelonyActiveMapLink *m_node;

    FelonyActiveMapIter() {}
    explicit FelonyActiveMapIter(FelonyActiveMapLink *n) : m_node(n) {}
};

class FelonyActiveMap {
public:
    void                *m_freeHead;  // +0x00
    uint32_t             m_freeCount; // +0x04
    uint32_t             m_count;     // +0x08
    FelonyActiveMapNode  m_nodes[1];  // +0x0C..+0x1B
    FelonyActiveMapLink  m_sentinel;  // +0x1C..+0x23

    FelonyActiveMapIter Find(const uint32_t &keyVehicle);
};

DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(Mat44fOps) == 0x40, Mat44fOps_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LaneIntervalEvent) == 0x08, LaneIntervalEvent_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(LaneIntervalEvent, m_type) == 0x04, LaneIntervalEvent_m_type);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LaneIntervalEventHeap) == 0x08, LaneIntervalEventHeap_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LaneIntervalEventHeapIter) == 0x04, LaneIntervalEventHeapIter_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LaneIntervalEventCopyIter) == 0x04, LaneIntervalEventCopyIter_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(LaneIntervalEventIter) == 0x04, LaneIntervalEventIter_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadSpawnCandidate) == 0x1C, RoadSpawnCandidate_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnCandidate, m_directionFlag) == 0x10, RoadSpawnCandidate_m_directionFlag);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnCandidate, m_turnCount) == 0x14, RoadSpawnCandidate_m_turnCount);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnCandidate, m_score) == 0x18, RoadSpawnCandidate_m_score);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadSpawnCandidateIter) == 0x04, RoadSpawnCandidateIter_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadSpawnScorerBase) == 0x08, RoadSpawnScorerBase_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnScorerBase, m_maxResults) == 0x04, RoadSpawnScorerBase_m_maxResults);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadSpawnRandomScorer) == 0x10, RoadSpawnRandomScorer_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnRandomScorer, m_paramA) == 0x08, RoadSpawnRandomScorer_m_paramA);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnRandomScorer, m_paramB) == 0x0C, RoadSpawnRandomScorer_m_paramB);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(RoadSpawnRingScorer) == 0x1DC, RoadSpawnRingScorer_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnRingScorer, m_ringTargetPoints) == 0x24, RoadSpawnRingScorer_m_ringTargetPoints);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(RoadSpawnRingScorer, m_bestSlotCandidates) == 0xC4, RoadSpawnRingScorer_m_bestSlotCandidates);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyEventRecord) == 0x5C, FelonyEventRecord_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyEventRecordList, m_count) == 0xB80, FelonyEventRecordList_m_count);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyTimer) == 0x10, FelonyTimer_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyTimer, m_remaining) == 0x04, FelonyTimer_m_remaining);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyTimer, m_stepRate) == 0x08, FelonyTimer_m_stepRate);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyTimer, m_isPaused) == 0x0C, FelonyTimer_m_isPaused);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyTimer, m_hasExpired) == 0x0D, FelonyTimer_m_hasExpired);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_baseGetawayDrivingParams) == 0x020, FelonyChase_m_baseGetawayDrivingParams);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyChaseChaser) == 0x24, chase_chaser_stride);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChaseChaser, m_inSight) == 0x8, FelonyChaseChaser_m_inSight);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChaseChaser, m_aiActive) == 0xC, FelonyChaseChaser_m_aiActive);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChaseChaser, m_minimapInsightIconId) == 0x10, FelonyChaseChaser_m_minimapInsightIconId);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChaseChaser, m_hudFadeStep) == 0x20, FelonyChaseChaser_m_hudFadeStep);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_targetVehicle) == 0x0, FelonyChase_m_targetVehicle);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_chasers) == 0x294, FelonyChase_m_chasers);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_chaserCount) == 0x3FC, FelonyChase_m_chaserCount);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_radius) == 0x1FC, FelonyChase_m_radius);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_normalRbRadiusFollowDistMult) == 0x234, FelonyChase_m_normalRbRadiusFollowDistMult);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_fullPaRbVelocity0) == 0x244, FelonyChase_m_fullPaRbVelocity0);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_catchupWindowTicks) == 0x4D0, FelonyChase_m_catchupWindowTicks);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyChase, m_getawayHelperTicks) == 0x4D4, FelonyChase_m_getawayHelperTicks);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyActiveMapLink) == 0x08, FelonyActiveMapLink_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyActiveMapNode) == 0x10, FelonyActiveMapNode_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(sizeof(FelonyActiveMapIter) == 0x04, FelonyActiveMapIter_size);
DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT(offsetof(FelonyActiveMap, m_sentinel) == 0x1C, FelonyActiveMap_m_sentinel);

#undef DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT

#include "common/LaggedFibRng.h"
struct RoadSpawnLane {
    void *lane_ptr;
    void *road_or_dest_ptr;
    void *src_road_ptr;
    void *junction_lane_ptr;
    int32_t direction;
    int32_t src_direction;
    int32_t segment_kind;
    uint8_t m_pad_1C[0x150];
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnLane) == 0x16C, road_spawn_lane_stride);

class RoadSpawnFinder {
public:
    RoadSpawnLane lanes[5];
    int32_t m_laneCount;
    LaggedFibRng m_rng;
    RoadSpawnFinder();
    bool ClaimForwardSlot(float vehicleLen, float vehicleSpeed, Mat44f *outMatrix);
    bool ClaimBackwardSlot(float vehicleLen, float vehicleSpeed, Mat44f *outMatrix);
    bool FindSpawnTransform(float vehicleLen, float vehicleSpeed, int32_t searchDir, Mat44f *outMatrix);
};
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnFinder, m_laneCount) == 0x71C, rsf_lanes);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnFinder, m_rng) == 0x720, rsf_rng);
#endif // DSF_DECOMP_CITYLOCK_BARRIERS_H
