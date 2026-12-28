#ifndef DSF_DECOMP_CITYLOCK_BARRIERS_H
#define DSF_DECOMP_CITYLOCK_BARRIERS_H

#include "dsf_decomp.h"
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
extern void __cdecl PhysicsWall_InitInlineStorage(void *buf, uint32_t size);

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
extern uint64_t g_CityLockDefaultMaskTextureId;

struct CityLockBarrierVisualSlot {
    uint32_t m_lowerMarkerId; // +0x00
    uint32_t m_upperMarkerId; // +0x04
    bool8_t  m_isFree;        // +0x08
    uint8_t  m_pad_09[3];     // +0x09

    CityLockBarrierVisualSlot();
};

struct PhysicsWallInlineStorage {
    uint8_t        m_buf[0x70]; // +0x00
    void *volatile m_ptr;       // +0x70

    PhysicsWallInlineStorage() : m_ptr(0) {
        m_ptr = m_buf;
        PhysicsWall_InitInlineStorage(m_buf, 0x70);
    }
};

class __declspec(align(16)) CityLockPhysicsWall {
public:
    void                    *m_physicsBody; // +0x00
    uint8_t                  m_pad_04[0x0C];// +0x04
    PhysicsWallInlineStorage m_storage;     // +0x10..+0x83
    uint8_t                  m_pad_84[0x0C];// +0x84..+0x8F

    __declspec(noinline) CityLockPhysicsWall();
    __declspec(noinline) void Destroy();
    void Create(Vec4f pos, Vec4f dir, float width);
};

class __declspec(align(16)) CityLockActiveBarrier {
public:
    CityLockBarrierSegment *m_segment;         // +0x00
    uint8_t                 m_pad_04[0x0C];    // +0x04
    CityLockPhysicsWall     m_physicsWall;     // +0x10..+0x9F
    bool8_t                 m_hasVisualSlot;   // +0xA0
    uint8_t                 m_pad_A1[3];       // +0xA1
    uint32_t                m_visualSlotIndex; // +0xA4
    uint8_t                 m_pad_A8[8];       // +0xA8..+0xAF

    CityLockActiveBarrier();
    __declspec(noinline) CityLockActiveBarrier(const CityLockActiveBarrier &src);
    ~CityLockActiveBarrier();

    __declspec(noinline) void  Reset();
    void  SpawnPhysicsWall();
    __declspec(noinline) void  DestroyPhysicsWall();
    float GetDistanceToNearestPlayer() const;
};

struct CityLockActiveBarrierNode {
    CityLockActiveBarrierNode *prev;         // +0x00
    CityLockActiveBarrierNode *next;         // +0x04
    uint8_t                    pad_08[8];    // +0x08
    uint8_t                    storage[0xB0];// +0x10..+0xBF (raw storage for CityLockActiveBarrier)

    CityLockActiveBarrier *ValuePtr() {
        return reinterpret_cast<CityLockActiveBarrier *>(storage);
    }
};

struct CityLockActiveBarrierSentinel {
    CityLockActiveBarrierNode *prev; // +0x00
    CityLockActiveBarrierNode *next; // +0x04
};

struct CityLockActiveBarrierList {
    CityLockActiveBarrierNode     *pool_free_head; // +0x00
    uint32_t                       free_count;     // +0x04
    uint32_t                       active_count;   // +0x08
    uint32_t                       pad_0C;         // +0x0C
    CityLockActiveBarrierNode      nodes[12];      // +0x10..+0x90F (12 * 0xC0 = 0x900)
    CityLockActiveBarrierSentinel  sentinel;       // +0x910..+0x917 (total 0x918)

    struct Iterator {
        CityLockActiveBarrierNode *node;
        Iterator() : node(0) {}
        Iterator(CityLockActiveBarrierNode *n) : node(n) {}
    };

    ~CityLockActiveBarrierList() {
        for (CityLockActiveBarrierNode *it = sentinel.next;
             it != reinterpret_cast<CityLockActiveBarrierNode *>(&sentinel);
             it = it->next) {
            it->ValuePtr()->~CityLockActiveBarrier();
        }
    }

    void Clear() {
        CityLockActiveBarrierNode *end = reinterpret_cast<CityLockActiveBarrierNode *>(&sentinel);
        for (CityLockActiveBarrierNode *it = sentinel.next; it != end; it = it->next) {
            it->ValuePtr()->~CityLockActiveBarrier();
        }
        sentinel.next = end;
        sentinel.prev = end;
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
    }

    Iterator EraseNode(Iterator it);
    void     PushBack(const CityLockActiveBarrier &src);
    Iterator InsertBefore(Iterator beforeIt, const CityLockActiveBarrier &src);
};

class CityLockManager {
public:
    uint8_t                   m_pad_000[0x10];
    uint32_t                  m_defaultRoadMaskPtr;        // +0x10
    bool8_t                   m_minimapMaskEnabled;        // +0x14
    uint8_t                   m_pad_015[3];                // +0x15
    Vec4f                     m_maskUvTransform;           // +0x18
    Vec4f                     m_lastPushbackPos;           // +0x28
    int32_t                   m_lastPushbackLocalId;       // +0x38
    CityLockBarrierVisualSlot m_barrierVisualSlots[12];    // +0x3C..+0xCB
    uint8_t                   m_pad_0CC[4];                // +0xCC
    CityLockActiveBarrierList m_activeBarrierList;         // +0xD0..+0x9E7
    uint8_t                   m_pad_9E8[0x60];             // +0x9E8..+0xA47
    int32_t                   m_worldOverlayMode;          // +0xA48
    bool8_t                   m_trackFocusFromCamera;      // +0xA4C
    uint8_t                   m_pad_A4D;                   // +0xA4D
    bool8_t                   m_barrierQueryEnabled;       // +0xA4E
    bool8_t                   m_suppressWorldMask;         // +0xA4F
    float                     m_barrierFadeInnerRadius;    // +0xA50
    float                     m_barrierActivateDistParam;  // +0xA54
    float                     m_barrierCullDistParam;      // +0xA58
    float                     m_upperBarrierHeightOffset;  // +0xA5C
    bool8_t                   m_spawnPhysicsWalls;         // +0xA60
    bool8_t                   m_pushbackEnabled;           // +0xA61
    uint8_t                   m_pad_A62;                   // +0xA62
    bool8_t                   m_cityLockEnabled;           // +0xA63
    int32_t                   m_spoolState;                // +0xA64
    uint16_t                  m_pad_A68;                   // +0xA68
    uint16_t                  m_pendingPackageId;          // +0xA6A
    float                     m_pushbackThresholdDistance; // +0xA6C
    float                     m_boundaryParamA70;          // +0xA70
    float                     m_worldGridExtents[4];       // +0xA74
    bool8_t                   m_boundaryActive;            // +0xA84
    uint8_t                   m_pad_A85[3];                // +0xA85
    uint64_t                  m_activeMaskTextureId;       // +0xA88
    uint16_t                  m_loadedPackageId;           // +0xA90
    uint8_t                   m_pad_A92[2];                // +0xA92
    int32_t                   m_luaLoadCallbackRef;        // +0xA94
    Vec4f                     m_closestBoundaryPoint;      // +0xA98
    float                     m_boundaryDistanceMetric;    // +0xAA8
    Vec4f                     m_cachedEdgeTangent;         // +0xAAC

    void       BindBoundaryShaderParams(ShaderParamBlock *block, bool8_t isMinimap);
    void       ComputeClosestBoundaryPoint(const Vec4f *queryPos);
    Mat44fInit BuildBoundaryTransformAtPoint(const Vec4f *queryPos);

    void          TriggerProgressionBoundaryPushback(Vec4f pos, int32_t localId);
    void          BindWorldOverlayShaderParams(ShaderParamBlock *block);
    void          BindMinimapShaderParams(ShaderParamBlock *block);
    RoadMaskRange GetLockedRoadMaskRange();
    bool          IsRoadAllowed(uint32_t roadId);
    void          HideBarrierVisualSlot(CityLockBarrierVisualSlot *slot);
    __declspec(noinline) float GetSignedDistanceToBoundary(const Vec4f &queryPos);
    float         GetSignedDistanceAndClosestPoint(const Vec4f *queryPos, Vec4f *outClosestPoint);
    __declspec(noinline) void UnrequestSpooledLockPackage();
    ~CityLockManager();
    void          ShutdownActiveBarriers();
    __declspec(noinline) void ClearActiveBarriers();
    bool          InsideLockedArea(Vec4f pos);
    void          RequestLockPackage(uint32_t packageEntityId);
    void          OnLockPackageSpoolEvent(int32_t resourceKind);
};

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

struct RouteArrowsPlayerSlot {
    uint8_t  m_pad_0000[0x2370];
    uint32_t m_activeArrowColour;   // +0x2370
    uint32_t m_inactiveArrowColour; // +0x2374
    float    m_distanceInFront;     // +0x2378
    float    m_distanceBehind;      // +0x237C
    bool8_t  m_isHidden;            // +0x2380
    bool8_t  m_simpleDrawMode;      // +0x2381
    uint8_t  m_pad_2382[0x1E];      // +0x2382..+0x239F (total 0x23A0)
};

class RouteArrowsManager {
public:
    RouteArrowsPlayerSlot m_slots[2];

    void SetSimpleDrawMode(int32_t playerIdx, bool8_t enabled);
    void SetActiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
    void SetInactiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
    void SetDistanceToShowArrowsInFront(int32_t playerIdx, float distanceM);
    void SetDistanceToShowArrowsBehind(int32_t playerIdx, float distanceM);
};

#endif // DSF_DECOMP_CITYLOCK_BARRIERS_H
