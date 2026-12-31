#ifndef DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H
#define DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H

#include "common/dsf_base.h"
#include "lua/LuaVec4f.h"
#include "citylock/RouteArrowsManager.h"
#include "cutscene/CutsceneDirector.h"
#include "lua/ReflectedLuaEntry.h"
#include "lua/LuaEnumTable.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <malloc.h>
#include <new>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

enum {
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX  = -10001,
    LUA_GLOBALSINDEX  = -10002,

    LUA_TNIL          = 0,
    LUA_TBOOLEAN      = 1,
    LUA_TNUMBER       = 3,
    LUA_TSTRING       = 4,
    LUA_TTABLE        = 5,
    LUA_TFUNCTION     = 6
};

#define lua_pop(L, n) lua_settop((L), -(n) - 1)

#include "lua/LuaReg.h"

__declspec(align(8)) struct LuaVec2f {
    float x;
    float y;

    LuaVec2f() {}
    LuaVec2f(float px, float py) : x(px), y(py) {}
};
DSF_STATIC_ASSERT(sizeof(LuaVec2f) == 8, lua_vec2_size);
DSF_STATIC_ASSERT(offsetof(LuaVec2f, x) == 0, lua_vec2_x);
DSF_STATIC_ASSERT(offsetof(LuaVec2f, y) == 4, lua_vec2_y);
DSF_STATIC_ASSERT(__alignof(LuaVec2f) == 8, lua_vec2_align);

struct ColourRGBA8 {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    ColourRGBA8() {}
    ColourRGBA8(uint8_t pr, uint8_t pg, uint8_t pb, uint8_t pa) : r(pr), g(pg), b(pb), a(pa) {}
};

extern "C" {
    int __cdecl lua_gettop(lua_State *L);
    void __cdecl lua_settop(lua_State *L, int idx);
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isstring(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_tointeger(lua_State *L, int idx);
    int __cdecl lua_toboolean(lua_State *L, int idx);
    const char *__cdecl lua_tolstring(lua_State *L, int idx, size_t *len);
    void __cdecl lua_pushnil(lua_State *L);
    void __cdecl lua_pushboolean(lua_State *L, int b);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
    int __cdecl lua_next(lua_State *L, int idx);
    void __cdecl luaL_register(lua_State *L, const char *libname, const luaL_Reg *l);
    int __cdecl luaL_checkinteger(lua_State *L, int narg);
    void __cdecl lua_tovector_raw(lua_State *L, int idx, LuaVec4f *out);
}

extern lua_State *g_lua_State;
extern const luaL_Reg g_LuaReg_Cutscene[];

extern LuaVec4f *__cdecl Lua_ToVector(LuaVec4f *out, lua_State *L, int idx);
extern void __cdecl SpoolSystem_InitLuaAvailabilityTable(lua_State *L);
extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Engine directory & service handles
// ---------------------------------------------------------------------------
class SpoolSystem;
class SpoolCentreManager;
class TrafficSpooler;
class RoadSpawnSearchManager;
class GameVehicleManager;

class Engine {
public:
    uint8_t                          m_pad_000[0x204];
    SpoolSystem                     *m_spoolSystem;            // +0x204
    uint8_t                          m_pad_208[0x08];
    SpoolCentreManager              *m_spoolCentreManager;     // +0x210
    TrafficSpooler                  *m_trafficSpooler;         // +0x214
    uint8_t                          m_pad_218[0x1BC];
    LuaScriptBindingManager         *m_luaScriptBindingManager;  // +0x3D4
    uint8_t                          m_pad_3D8[0x2CC];
    RouteArrowsManager              *m_routeArrowsManager;     // +0x6A4
    uint8_t                          m_pad_6A8[0x50];
    RoadSpawnSearchManager          *m_roadSpawnSearchManager; // +0x6F8
    uint8_t                          m_pad_6FC[0x58];
    CutsceneDirector                *m_cutsceneDirector;       // +0x754
    uint8_t                          m_pad_758[0x3C];
    GameVehicleManager              *m_gameVehicleManager;     // +0x794
};

DSF_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, eng_spoolsys);
DSF_STATIC_ASSERT(offsetof(Engine, m_spoolCentreManager) == 0x210, eng_spoolctr);
DSF_STATIC_ASSERT(offsetof(Engine, m_trafficSpooler) == 0x214, eng_trafficspool);
DSF_STATIC_ASSERT(offsetof(Engine, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(Engine, m_routeArrowsManager) == 0x6A4, eng_routearrows);
DSF_STATIC_ASSERT(offsetof(Engine, m_roadSpawnSearchManager) == 0x6F8, eng_roadspawn);
DSF_STATIC_ASSERT(offsetof(Engine, m_cutsceneDirector) == 0x754, eng_cutscene);
DSF_STATIC_ASSERT(offsetof(Engine, m_gameVehicleManager) == 0x794, eng_gvm);

extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

#include "common/ServiceSlotRef.h"

static inline ServiceSlotRef<SpoolSystem> GetSpoolSystem() {
    ServiceSlotRef<SpoolSystem> ref;
    ref.ptr = GetEngine()->m_spoolSystem;
    return ref;
}

static inline ServiceSlotRef<SpoolCentreManager> GetSpoolCentreManager() {
    ServiceSlotRef<SpoolCentreManager> ref;
    ref.ptr = GetEngine()->m_spoolCentreManager;
    return ref;
}

static inline ServiceSlotRef<TrafficSpooler> GetTrafficSpooler() {
    ServiceSlotRef<TrafficSpooler> ref;
    ref.ptr = GetEngine()->m_trafficSpooler;
    return ref;
}

static inline ServiceSlotRef<RouteArrowsManager> GetRouteArrowsManager() {
    ServiceSlotRef<RouteArrowsManager> ref;
    ref.ptr = GetEngine()->m_routeArrowsManager;
    return ref;
}

static inline ServiceSlotRef<RoadSpawnSearchManager> GetRoadSpawnSearchManager() {
    ServiceSlotRef<RoadSpawnSearchManager> ref;
    ref.ptr = GetEngine()->m_roadSpawnSearchManager;
    return ref;
}

static inline ServiceSlotRef<CutsceneDirector> GetCutsceneDirector() {
    ServiceSlotRef<CutsceneDirector> ref;
    ref.ptr = GetEngine()->m_cutsceneDirector;
    return ref;
}

static inline ServiceSlotRef<GameVehicleManager> GetGameVehicleManager() {
    ServiceSlotRef<GameVehicleManager> ref;
    ref.ptr = GetEngine()->m_gameVehicleManager;
    return ref;
}

static inline ServiceSlotRef<LuaScriptBindingManager> GetLuaScriptBindingManager() {
    ServiceSlotRef<LuaScriptBindingManager> ref;
    ref.ptr = GetEngine()->m_luaScriptBindingManager;
    return ref;
}

// ---------------------------------------------------------------------------
// Lua Reflection Framework
// ---------------------------------------------------------------------------

class LuaFunctionTable {
public:
    int32_t m_tableRef;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
    int32_t Call(lua_State *L, const char *funcName, int32_t argCount);
};

#include "lua/ModuleNameBuf.h"

#include "lua/LuaReflectionModuleBase.h"

DSF_STATIC_ASSERT(sizeof(LuaReflectionModuleBase) == 0x44, lrm_size);

// The registered adapter owns BindToLua/UnbindFromLua and inherits the
// pure +0x14 slot. Only the concrete binding supplies InitMetadata.
#define DECLARE_LUA_MODULE_CLASS(ClassName) \
class ClassName : public LuaReflectionModuleBase { \
public: \
    static const char             *s_aliasName; \
    static const ReflectedLuaEntry *s_instanceMethodEntries; \
    static const ReflectedLuaEntry *s_instancePropertyEntries; \
    static LuaFunctionTable        s_instanceMethods; \
    static LuaFunctionTable        s_properties; \
    static LuaFunctionTable        s_instanceProperties; \
    static const ReflectedLuaEntry s_methodsReg[]; \
    static const ReflectedLuaEntry s_propertiesReg[]; \
    static const ReflectedLuaEntry s_instancePropertiesReg[]; \
    static const luaL_Reg          s_metatableReg[]; \
    static const luaL_Reg          s_instanceMetatableReg[]; \
    ClassName(); \
    virtual ~ClassName(); \
    virtual void BindToLua(lua_State *L) {} \
    virtual void UnbindFromLua(lua_State *L); \
    ClassName *ScalarDeletingDtor(uint8_t flags); \
}; \
class ClassName##Binding : public ClassName { \
public: \
    virtual void InitMetadata(lua_State *L); \
};

class SpoolSystemLuaModule : public LuaReflectionModuleBase {
public:
    static const char             *s_aliasName;
    static const ReflectedLuaEntry *s_instanceMethodEntries;
    static const ReflectedLuaEntry *s_instancePropertyEntries;
    static LuaFunctionTable        s_instanceMethods;
    static LuaFunctionTable        s_properties;
    static LuaFunctionTable        s_instanceProperties;
    static const ReflectedLuaEntry s_methodsReg[];
    static const ReflectedLuaEntry s_propertiesReg[];
    static const ReflectedLuaEntry s_instancePropertiesReg[];
    static const luaL_Reg          s_metatableReg[];
    static const luaL_Reg          s_instanceMetatableReg[];
    SpoolSystemLuaModule();
    virtual ~SpoolSystemLuaModule();
    virtual void BindToLua(lua_State *L) {}
    virtual void UnbindFromLua(lua_State *L);
    virtual void InitMetadata(lua_State *L);
    SpoolSystemLuaModule *ScalarDeletingDtor(uint8_t flags);
};

DECLARE_LUA_MODULE_CLASS(TrafficSpoolerLuaModule)
DECLARE_LUA_MODULE_CLASS(VehicleLodSpoolerLuaModule)
DECLARE_LUA_MODULE_CLASS(SpawnLuaModuleBase)
DECLARE_LUA_MODULE_CLASS(RouteArrowsManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(IntelligentCameraLuaModule)
DECLARE_LUA_MODULE_CLASS(ChaseManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(OnlineRaceManagerLuaModule)

class SpawnLuaModuleBaseForDerived : public LuaReflectionModuleBase {
public:
    virtual ~SpawnLuaModuleBaseForDerived();
    virtual void BindToLua(lua_State *L) {}
    virtual void UnbindFromLua(lua_State *L);
};

class SpawnLuaModule : public SpawnLuaModuleBaseForDerived {
public:
    virtual ~SpawnLuaModule();
    SpawnLuaModule *ScalarDeletingDtor(uint8_t flags);
};

extern SpawnLuaModule *g_LuaModule_Spawn_CachedPtr;
extern LuaEnumTable g_SpoolEntityTypeEnums;
extern const ReflectedLuaEnumEntry g_LuaReflEnum_SpoolPackage[];
extern LuaEnumTable g_RoadDirectionEnums;
extern const ReflectedLuaEnumEntry g_LuaReflEnum_RoadDirection[];

// ---------------------------------------------------------------------------
// SpoolSystem, SpoolCentreManager, TrafficSpooler
// ---------------------------------------------------------------------------
class SpoolSystem {
public:
    bool IsEntityLoaded(int32_t entityType, uint16_t entityId);
};

class SpoolCentreManager {
public:
    ~SpoolCentreManager();
    bool IsLocationResident(const LuaVec2f *xz);
    void AddSpoolCentre(LuaVec4f pos, int32_t slot);
    void SetNonSimSpoolCentre(int32_t slot, bool nonSim);
    void GetPositionRaw(LuaVec4f *out, int32_t slot);
    LuaVec4f GetPosition(int32_t slot);
    void UpdateSpoolCentre(float x, float y, float z, int32_t slot);
    bool IsSlotActive(int32_t slot) const;
};

struct TrafficOpPlaceholder {
    uint32_t m_data[3];
};

#include "vehicle/TrafficSpooler.h"

// ---------------------------------------------------------------------------
// Spawn & RoadSpawn types
// ---------------------------------------------------------------------------
class RoadSegment;
class GameVehicle;
class RoadSpawnScorerBase;
struct RoadSpawnCandidate;

struct RoadSpawnSpan {
    RoadSegment *m_startRoadSegment; // +0x00
    uint32_t     m_startDirection;   // +0x04
    RoadSegment *m_endRoadSegment;   // +0x08
    uint32_t     m_endDirection;     // +0x0C
    float        m_startDistance;    // +0x10
    float        m_endDistance;      // +0x14
    uint32_t     m_spanMode;         // +0x18

    RoadSpawnSpan(RoadSegment *seg, uint32_t dir, float startDist, float endDist);
};

DSF_STATIC_ASSERT(offsetof(RoadSpawnSpan, m_spanMode) == 0x18, rss_mode);

template <typename T, int Capacity>
struct PooledList12 {
    void                     *m_poolNext;   // +0x00
    uint32_t                  m_freeCount;  // +0x04
    uint32_t                  m_size;       // +0x08
    IntrusiveNode<T>          m_nodes[Capacity]; // +0x0C
    IntrusiveListSentinel<T>  m_sentinel;   // +0x0C + Capacity*12

    struct Iterator {
        IntrusiveNode<T> *node;
    };

    void PushBack(const T &val) {
        IntrusiveNode<T> *node = reinterpret_cast<IntrusiveNode<T> *>(m_poolNext);
        if (m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            --m_freeCount;
            m_poolNext = nextFree;
        } else {
            new (&node->value) T(val);
            m_poolNext = reinterpret_cast<uint8_t *>(m_poolNext) + sizeof(IntrusiveNode<T>);
        }
        ++m_size;
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&m_sentinel);
        node->prev = end->prev;
        node->next = end;
        end->prev->next = node;
        end->prev = node;
    }

    __forceinline Iterator InsertBefore(Iterator pos, const T &val) {
        IntrusiveNode<T> *node = reinterpret_cast<IntrusiveNode<T> *>(m_poolNext);
        if (m_freeCount != 0) {
            void *nextFree = node->prev;
            new (&node->value) T(val);
            --m_freeCount;
            m_poolNext = nextFree;
        } else {
            new (&node->value) T(val);
            m_poolNext = reinterpret_cast<uint8_t *>(m_poolNext) + sizeof(IntrusiveNode<T>);
        }
        ++m_size;
        IntrusiveNode<T> *prev = pos.node->prev;
        node->prev = prev;
        node->next = pos.node;
        pos.node->prev = node;
        prev->next = node;
        Iterator out;
        out.node = node;
        return out;
    }
};

DSF_STATIC_ASSERT(sizeof(PooledList12<void *, 5>) == 0x50, pl12_cap5_size);

struct PooledList12Cap5_Ptr : public PooledList12<void *, 5> {
    void PushBackAnchor(void * const &val);
};

struct PooledList12Cap5_Float : public PooledList12<float, 5> {
    void PushBackAnchor(const float &val);
    Iterator InsertBeforeAnchor(Iterator pos, const float &val);
};

#include "vehicle/GameVehicleHandle.h"

class IVehicleSearchFilter {
public:
    virtual bool Accept(GameVehicle *veh) = 0;
};

class SpawnAnyVehicleFilter : public IVehicleSearchFilter {
public:
    virtual bool Accept(GameVehicle *veh) {
        return true;
    }
};

class GameVehicleManager {
public:
    void *m_vtables[3]; // +0x00
    GameVehicleHandle FindNearestVehicleInRadius(
        Vec4f pos,
        float radius,
        IVehicleSearchFilter *filter,
        bool flag1,
        bool flag2);
};

struct RoadSpawnCandidateArray {
    uint8_t  m_storage[2800];
    uint32_t m_count;

    RoadSpawnCandidateArray() : m_count(0) {}
};

DSF_STATIC_ASSERT(sizeof(RoadSpawnCandidateArray) == 2804, rsca_size);

class RoadSpawnSearchManager {
public:
    ~RoadSpawnSearchManager();
    void CollectCandidates(
        LuaVec4f origin,
        float maxRadius,
        float targetDist,
        RoadSpawnScorerBase *scorer,
        uint32_t flags,
        RoadSpawnCandidateArray *outCandidates);
    bool SelectBestCandidate(
        RoadSpawnScorerBase *scorer,
        RoadSpawnCandidateArray *candidates,
        RoadSpawnCandidate *outBest);
};

#endif // DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H
