#ifndef DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H
#define DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H

#include "dsf_decomp.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <malloc.h>
#include <new>
#include <intrin.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

struct lua_State;

typedef int (__cdecl *lua_CFunction)(lua_State *L);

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

struct luaL_Reg {
    const char   *name;
    lua_CFunction func;
};

struct ReflectedLuaEntry {
    const char         *name;
    lua_CFunction       func;
    const char * const *upvalueKeys;
    const char         *docstring;
};

struct ReflectedLuaEnumEntry {
    const char *name;
    int32_t     value;
};

__declspec(align(8)) struct LuaVec2f {
    float x;
    float y;

    LuaVec2f() {}
    LuaVec2f(float px, float py) : x(px), y(py) {}
};

struct LuaVec4f {
    float x;
    float y;
    float z;
    float w;

    LuaVec4f() {}
    LuaVec4f(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
    LuaVec4f &operator=(const LuaVec4f &rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        w = rhs.w;
        return *this;
    }
};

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
class RouteArrowsManager;
class RoadSpawnSearchManager;
class CutsceneDirector;
class GameVehicleManager;

struct EngineDirectory {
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

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_spoolSystem) == 0x204, eng_spoolsys);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_spoolCentreManager) == 0x210, eng_spoolctr);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_trafficSpooler) == 0x214, eng_trafficspool);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_routeArrowsManager) == 0x6A4, eng_routearrows);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_roadSpawnSearchManager) == 0x6F8, eng_roadspawn);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_cutsceneDirector) == 0x754, eng_cutscene);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_gameVehicleManager) == 0x794, eng_gvm);

extern EngineDirectory *g_Engine;
extern EngineDirectory *__cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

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
    const ReflectedLuaEntry *m_entries;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
};

class LuaEnumTable {
public:
    int32_t m_forwardRef;
    int32_t m_reverseRef;
    void Register(lua_State *L, const ReflectedLuaEnumEntry *entries);
    int32_t StringToInt(lua_State *L, const char *name);
    const char *IntToString(lua_State *L, int32_t value);
};

struct ModuleNameBuf {
    char data[33];

    ModuleNameBuf() {}
    ModuleNameBuf(const char *s) {
        int i = 0;
        char c;
        do {
            c = s[i];
            data[i] = c;
            ++i;
        } while (c != '\0');
    }
};

class ILuaReflectionModule {
public:
    virtual ~ILuaReflectionModule() {}
    virtual void BindToLua(lua_State *L) = 0;       // +0x04
    virtual void UnbindFromLua(lua_State *L) = 0;   // +0x08
    virtual void vslot3() = 0;                      // +0x0C
    virtual const char *GetName() = 0;              // +0x10
    virtual void InitMetadata(lua_State *L) = 0;    // +0x14
    virtual void OnUnbindCleanup(lua_State *L) = 0; // +0x18
};

class LuaReflectionModuleBase : public ILuaReflectionModule {
public:
    ModuleNameBuf            m_moduleName;              // +0x04
    const ReflectedLuaEntry *m_methodsTable;            // +0x28
    const ReflectedLuaEntry *m_propertiesTable;         // +0x2C
    const ReflectedLuaEntry *m_instanceMethodsTable;    // +0x30
    const ReflectedLuaEntry *m_instancePropertiesTable; // +0x34
    const luaL_Reg          *m_metatableRegs;           // +0x38
    const luaL_Reg          *m_instanceMetatableRegs;   // +0x3C
    bool8_t                  m_isBound;                 // +0x40
    uint8_t                  m_pad_41[3];

    void BindToLua(lua_State *L);
    void vslot3();
    const char *GetName();
    void OnUnbindCleanup(lua_State *L);
};

DSF_STATIC_ASSERT(sizeof(LuaReflectionModuleBase) == 0x44, lrm_size);

#define DECLARE_LUA_MODULE_CLASS(ClassName) \
class ClassName : public LuaReflectionModuleBase { \
public: \
    static const char             *s_aliasName; \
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
    virtual void UnbindFromLua(lua_State *L); \
    virtual void InitMetadata(lua_State *L); \
    ClassName *ScalarDeletingDtor(uint8_t flags); \
};

DECLARE_LUA_MODULE_CLASS(SpoolSystemLuaModule)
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
    virtual void UnbindFromLua(lua_State *L);
    virtual void InitMetadata(lua_State *L);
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
// SpoolSystem, SpoolCentreManager, TrafficSpooler, CutsceneDirector
// ---------------------------------------------------------------------------
class SpoolSystem {
public:
    bool IsEntityLoaded(int32_t entityType, uint16_t entityId);
};

class SpoolCentreManager {
public:
    bool IsLocationResident(const LuaVec2f *xz);
    void AddSpoolCentre(LuaVec4f pos, int32_t slot);
    void SetNonSimSpoolCentre(int32_t slot, bool nonSim);
    void UpdateSpoolCentre(float x, float y, float z, int32_t slot);
};

struct TrafficOpPlaceholder {
    uint32_t m_data[3];
};

class TrafficSpooler {
public:
    uint32_t m_queuedTrafficModels[50]; // +0x000
    int32_t  m_pendingQueueA;           // +0x0C8
    uint8_t  m_pad_0CC[0x8D4];
    FixedPoolList<TrafficOpPlaceholder, 50> m_pendingOpQueue; // +0x9A0 (size at +0x9A8)
    uint8_t  m_pad_D9C[0x10];
    int32_t  m_playerSwapState;         // +0xDAC

    bool HasPendingWork() const;
    void RequestTrafficVehicles(const uint32_t *vehicleIds, int32_t count);
};

DSF_STATIC_ASSERT(offsetof(TrafficSpooler, m_pendingQueueA) == 0xC8, ts_pending_a);
DSF_STATIC_ASSERT(offsetof(TrafficSpooler, m_pendingOpQueue) == 0x9A0, ts_pending_op);
DSF_STATIC_ASSERT(offsetof(TrafficSpooler, m_playerSwapState) == 0xDAC, ts_swap_state);

class CutsceneDirector {
public:
    bool HintNext(int32_t cutsceneId);
};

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

struct GameVehicleHandle {
    GameVehicle *m_ptr;
    GameVehicleHandle() {}
    GameVehicleHandle(GameVehicle *p) : m_ptr(p) {}
};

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

// ---------------------------------------------------------------------------
// RouteArrowsManager
// ---------------------------------------------------------------------------
class RouteArrowsManager {
public:
    void SetHidden(int32_t playerIdx, bool8_t hidden);
    void SetSimpleDrawMode(int32_t playerIdx, bool8_t simpleDraw);
    void SetDistanceToShowArrowsInFront(int32_t playerIdx, float dist);
    void SetDistanceToShowArrowsBehind(int32_t playerIdx, float dist);
    void SetActiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
    void SetInactiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
};

#endif // DSF_SPIKE_LUA_SPAWN_ROUTES_MODULES_H
