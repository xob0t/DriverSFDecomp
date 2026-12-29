#ifndef DSF_DECOMP_CITYLOCK_BARRIERS_H
#define DSF_DECOMP_CITYLOCK_BARRIERS_H

#include "citylock/CityLockMask.h"
#include "dsf_decomp.h"
#include "citylock/RouteArrowsManager.h"
#include "common/RoadSplineSpan.h"
#include <stddef.h>
#include <string.h>
#include <float.h>

#define DSF_ASSERT(expr) __assume(expr)

inline void * __cdecl operator new(size_t, void *p) { return p; }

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

struct lua_State;
extern lua_State *g_luaState;

extern void __cdecl lua_getfield(lua_State *L, int32_t idx, const char *k);
extern void __cdecl lua_createtable(lua_State *L, int32_t narr, int32_t nrec);
extern void __cdecl lua_pushstring(lua_State *L, const char *s);
extern void __cdecl lua_pushinteger(lua_State *L, int32_t n);
extern void __cdecl lua_rawset(lua_State *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t errfunc);
extern void __cdecl LuaCallback_InvokeVoid(lua_State *L, int32_t luaRef);
extern void __cdecl LuaCallback_ReleaseRef(lua_State *L, int32_t luaRef);

extern void __cdecl PhysicsWall_DestroyBody(void *body);

struct CityLockBarrierSegment {
    Vec4f m_pos;   // +0x00
    Vec4f m_dir;   // +0x10
    float m_width; // +0x20
};

extern float __cdecl CityLockBarrierSegment_DistanceToNearestPlayer(const CityLockBarrierSegment *segment);

struct CityLockRoadMask {
    bool IsRoadAllowed(uint32_t roadId) const;
};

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

class SoundProgressionService {
public:
    void PlayBoundaryPushbackEvent();
};

class MinimapMarkerManager {
public:
    void SetWorldMarkerVisible(uint32_t markerId, bool8_t visible);
};

class CityLockManager;

struct CityLockEngine {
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

extern CityLockEngine *g_Engine;
extern CityLockEngine * __cdecl Engine_GetSingleton();

static inline CityLockEngine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

struct ShaderParamKey {
    uint32_t m_type;
    uint32_t m_constId;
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
        key->m_type = 3;
        key->m_constId = constId;
        m_count++;
    }

    void AddTextureRef(const uint32_t *nameHash, const uint64_t *texUid);
};

extern Vec4f    g_CityLockWorldOverlayParams;
extern Vec4f    g_CityLockMinimapOverlayParams;
extern uint32_t g_ShaderConstId_CityLockOverlayStyle;
extern uint32_t g_ShaderParam_CityLockMaskTexture;

#include "citylock/CityLockManager.h"

struct LineSegmentQuery {
    Vec4f m_segStart;      // +0x00
    Vec4f m_segEnd;        // +0x10
    Vec4f m_queryPoint;    // +0x20
    Vec4f m_segDelta;      // +0x30
    Vec4f m_clampedT;      // +0x40
    Vec4f m_offsetToPoint; // +0x50
    Vec4f m_closestPoint;  // +0x60
    float m_distSq;        // +0x70

    LineSegmentQuery &Copy(const LineSegmentQuery &src);
};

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

struct RoadChunk {
    uint8_t m_pad_00[0x34];
};

struct RoadNetworkTable {
    uint32_t   m_chunkCount; // +0x00
    RoadChunk *m_chunks;     // +0x04
};

extern RoadNetworkTable *g_TrafficSettingsTable;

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
#undef DSF_CITY_LOCK_BARRIERS_STATIC_ASSERT

#endif // DSF_DECOMP_CITYLOCK_BARRIERS_H
