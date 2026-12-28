#ifndef DSF_SPIKE_LUA_MARKERS_PROPS_H
#define DSF_SPIKE_LUA_MARKERS_PROPS_H

#include "dsf_decomp.h"
#include "world/PropMatrix.h"
#include "world/PropSmashContext.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>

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
    LUA_TTABLE        = 5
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

struct LuaEnumEntry {
    const char *name;
    int32_t     value;
};

extern "C" {
    void __cdecl lua_settop(lua_State *L, int idx);
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isstring(lua_State *L, int idx);
    int __cdecl lua_isuserdata(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    int __cdecl lua_rawequal(lua_State *L, int idx1, int idx2);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_toboolean(lua_State *L, int idx);
    const char *__cdecl lua_tolstring(lua_State *L, int idx, size_t *len);
    void *__cdecl lua_touserdata(lua_State *L, int idx);
    void __cdecl lua_pushnil(lua_State *L);
    void __cdecl lua_pushnumber(lua_State *L, float n);
    void __cdecl lua_pushinteger(lua_State *L, int32_t n);
    void __cdecl lua_pushstring(lua_State *L, const char *s);
    void __cdecl lua_pushboolean(lua_State *L, int b);
    void __cdecl lua_getfield(lua_State *L, int idx, const char *k);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
    int __cdecl lua_getmetatable(lua_State *L, int objindex);
    int __cdecl lua_next(lua_State *L, int idx);
    void *__cdecl luaL_checkudata(lua_State *L, int ud, const char *tname);
}

struct LuaVec4f {
    float x;
    float y;
    float z;
    float w;

    LuaVec4f() {}
    LuaVec4f(float px, float py, float pz, float pw) : x(px), y(py), z(pz), w(pw) {}
};

DSF_STATIC_ASSERT(sizeof(LuaVec4f) == sizeof(Vec4f), lua_vec4f_size);
DSF_STATIC_ASSERT(offsetof(LuaVec4f, x) == offsetof(Vec4f, x), lua_vec4f_x);
DSF_STATIC_ASSERT(offsetof(LuaVec4f, y) == offsetof(Vec4f, y), lua_vec4f_y);
DSF_STATIC_ASSERT(offsetof(LuaVec4f, z) == offsetof(Vec4f, z), lua_vec4f_z);
DSF_STATIC_ASSERT(offsetof(LuaVec4f, w) == offsetof(Vec4f, w), lua_vec4f_w);

extern bool __cdecl Lua_GetVectorField(lua_State *L, const char *key, LuaVec4f *out, int tableIdx);
extern LuaVec4f *__cdecl Lua_ToVector(LuaVec4f *out, lua_State *L, int idx);
extern void __cdecl Lua_PushVector(lua_State *L, const Vec4f &vec);
extern bool __cdecl Lua_GetHexUint64Field(lua_State *L, const char *key, uint64_t *out);
extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Engine directory & service handles
// ---------------------------------------------------------------------------
class GameVehicle;
class WorldSectorPool;
class PropSystem;
class GamerTagManager;
class MinimapMarkerManager;
class WorldMarkerRenderer;

struct EngineDirectory {
    uint8_t                m_pad_000[0x240];
    WorldSectorPool       *m_worldSectorPool;        // +0x240
    PropSystem            *m_propSystem;             // +0x244
    uint8_t                m_pad_248[0x18C];
    LuaScriptBindingManager *m_luaScriptBindingManager; // +0x3D4
    uint8_t                m_pad_3D8[0x340];
    GamerTagManager       *m_gamerTagManager;        // +0x718
    uint8_t                m_pad_71C[0x48];
    MinimapMarkerManager  *m_minimapMarkerManager;   // +0x764
    WorldMarkerRenderer   *m_worldMarkerRenderer;    // +0x768
};

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_worldSectorPool) == 0x240, eng_wsp);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_propSystem) == 0x244, eng_prop);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_gamerTagManager) == 0x718, eng_gamertag);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_minimapMarkerManager) == 0x764, eng_minimap_marker);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_worldMarkerRenderer) == 0x768, eng_world_marker);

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

template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
    T *operator->() { return ptr; }
};

static inline ServiceSlotRef<PropSystem> GetPropSystem() {
    ServiceSlotRef<PropSystem> ref;
    ref.ptr = GetEngine()->m_propSystem;
    return ref;
}

static inline ServiceProxy<MinimapMarkerManager> GetMinimapMarkerManager() {
    return ServiceProxy<MinimapMarkerManager>(GetEngine()->m_minimapMarkerManager);
}

static inline ServiceProxy<MinimapMarkerManager> GetMinimapMarkerManagerVolatile() {
    return ServiceProxy<MinimapMarkerManager>(*reinterpret_cast<MinimapMarkerManager * volatile *>(&GetEngine()->m_minimapMarkerManager));
}

struct MarkerManagerHandle {
    MinimapMarkerManager *m_ptr;
    MarkerManagerHandle() {}
    MarkerManagerHandle(MinimapMarkerManager *p) : m_ptr(p) {}
    MarkerManagerHandle(const MarkerManagerHandle &rhs) : m_ptr(rhs.m_ptr) {}
    MinimapMarkerManager *operator->() const { return m_ptr; }
};

extern MarkerManagerHandle __cdecl Engine_GetSlot(int32_t slotIndex);

// ---------------------------------------------------------------------------
// Lua Reflection Framework
// ---------------------------------------------------------------------------
class LuaFunctionTable {
public:
    int32_t m_tableRef;
    void Register(lua_State *L, const ReflectedLuaEntry *entries);
    int32_t Call(lua_State *L, const char *funcName, int32_t argCount);
};

class LuaEnumTable {
public:
    int32_t m_forwardRef;
    int32_t m_reverseRef;
    void Register(lua_State *L, const LuaEnumEntry *entries);
    int32_t StringToInt(lua_State *L, const char *name);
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

// The final vptr store in the deleting destructor selects 0x00EA5C30.
// Only its first slot belongs to the lifetime base.
class LuaModuleLifetime {
public:
    virtual ~LuaModuleLifetime() {}
};

class ILuaReflectionModule : public LuaModuleLifetime {
public:
    virtual void BindToLua(lua_State *L) = 0;       // +0x04
    virtual void UnbindFromLua(lua_State *L) = 0;   // +0x08
    virtual void vslot3() = 0;                      // +0x0C
    virtual const char *GetName() = 0;              // +0x10
    virtual void InitMetadata(lua_State *L) = 0;    // +0x14
    virtual void OnUnbindCleanup(lua_State *L) = 0; // +0x18
};

class LuaReflectionModuleBase : public ILuaReflectionModule {
public:
    ModuleNameBuf            m_moduleName;              // +0x04 (33B + 3B pad -> +0x28)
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

// The registered adapter owns BindToLua/UnbindFromLua and inherits the
// pure +0x14 slot. Only the concrete binding supplies InitMetadata.
#define DECLARE_LUA_MODULE_CLASS(ClassName) \
class ClassName : public LuaReflectionModuleBase { \
public: \
    static const char              *s_aliasName; \
    static const ReflectedLuaEntry *s_instanceMethodEntries; \
    static const ReflectedLuaEntry *s_instancePropertyEntries; \
    static LuaFunctionTable         s_instanceMethods; \
    static LuaFunctionTable         s_properties; \
    static LuaFunctionTable         s_instanceProperties; \
    static const ReflectedLuaEntry  s_methodsReg[]; \
    static const ReflectedLuaEntry  s_propertiesReg[]; \
    static const ReflectedLuaEntry  s_instancePropertiesReg[]; \
    static const luaL_Reg           s_metatableReg[]; \
    static const luaL_Reg           s_instanceMetatableReg[]; \
    ClassName(); \
    virtual ~ClassName(); \
    virtual void BindToLua(lua_State *L); \
    virtual void UnbindFromLua(lua_State *L); \
    ClassName *ScalarDeletingDtor(uint8_t flags); \
}; \
class ClassName##Binding : public ClassName { \
public: \
    virtual void InitMetadata(lua_State *L); \
};

DECLARE_LUA_MODULE_CLASS(ZapControllerLuaModule)
DECLARE_LUA_MODULE_CLASS(GamerTagLuaModule)
DECLARE_LUA_MODULE_CLASS(ScorePromptLuaModule)
DECLARE_LUA_MODULE_CLASS(PropSystemLuaModule)

// Only the registration and teardown functions are landed for this module.
class ZapHighlightLuaModule : public LuaReflectionModuleBase {
public:
    static const char *s_aliasName;

    ZapHighlightLuaModule();
    virtual ~ZapHighlightLuaModule();
    virtual void BindToLua(lua_State *L);
    virtual void UnbindFromLua(lua_State *L);
    virtual void InitMetadata(lua_State *L);
    ZapHighlightLuaModule *ScalarDeletingDtor(uint8_t flags);
};

class MarkerLuaModule : public LuaReflectionModuleBase {
public:
    static const char              *s_aliasName;
    static const ReflectedLuaEntry *s_instanceMethodEntries;
    static const ReflectedLuaEntry *s_instancePropertyEntries;
    static LuaFunctionTable         s_instanceMethods;
    static LuaFunctionTable         s_properties;
    static LuaFunctionTable         s_instanceProperties;
    static const ReflectedLuaEntry  s_methodsReg[];
    static const ReflectedLuaEntry  s_propertiesReg[];
    static const ReflectedLuaEntry  s_instancePropertiesReg[];
    static const luaL_Reg           s_metatableReg[];
    static const luaL_Reg           s_instanceMetatableReg[];

    MarkerLuaModule();
    virtual ~MarkerLuaModule();
    virtual void BindToLua(lua_State *L);
    virtual void UnbindFromLua(lua_State *L);
    __declspec(noinline) void InitTables(
        lua_State *L,
        const ModuleNameBuf &name,
        const ReflectedLuaEntry *methods,
        const ReflectedLuaEntry *props,
        const ReflectedLuaEntry *instProps,
        const ReflectedLuaEntry *instMethods);
    MarkerLuaModule *ScalarDeletingDtor(uint8_t flags);
};

class MarkerLuaModuleBinding : public MarkerLuaModule {
public:
    virtual void InitMetadata(lua_State *L);
};

extern LuaEnumTable g_MarkerTypeEnums;
extern LuaEnumTable g_MarkerIconEnums;
extern LuaEnumTable g_MarkerAnimTypeEnums;
extern LuaEnumTable g_MarkerRadiusEnums;
extern LuaEnumTable g_MarkerEventEnums;

extern const LuaEnumEntry g_MarkerTypeEnumEntries[];
extern const LuaEnumEntry g_MarkerIconEnumEntries[];
extern const LuaEnumEntry g_MarkerAnimTypeEnumEntries[];
extern const LuaEnumEntry g_MarkerRadiusEnumEntries[];
extern const LuaEnumEntry g_MarkerEventEnumEntries[];

// ---------------------------------------------------------------------------
// VehicleHandle, MarkerUserdata, GamerTagManager, MinimapMarkerManager
// ---------------------------------------------------------------------------
struct VehicleHandle {
    GameVehicle *m_ptr;
    VehicleHandle() {}
    VehicleHandle(GameVehicle *p) : m_ptr(p) {}
    VehicleHandle(const VehicleHandle &rhs) : m_ptr(rhs.m_ptr) {}
};

extern int32_t __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int32_t idx);
extern VehicleHandle *__cdecl Lua_UnwrapGameVehicleOut(VehicleHandle *out, lua_State *L, int32_t idx);

struct MarkerUserdata {
    int32_t m_id;
    int32_t m_type;
};

struct GamerTagMarkerParam {
    uint16_t m_id;
    uint16_t m_pad;
};

class GamerTagManager {
public:
    virtual void vslot000() = 0; virtual void vslot004() = 0; virtual void vslot008() = 0; virtual void vslot00C() = 0;
    virtual void vslot010() = 0; virtual void vslot014() = 0; virtual void vslot018() = 0; virtual void vslot01C() = 0;
    virtual void vslot020() = 0; virtual void vslot024() = 0; virtual void vslot028() = 0; virtual void vslot02C() = 0;
    virtual void vslot030() = 0; virtual void vslot034() = 0; virtual void vslot038() = 0; virtual void vslot03C() = 0;
    virtual void vslot040() = 0; virtual void vslot044() = 0; virtual void vslot048() = 0; virtual void vslot04C() = 0;
    virtual void vslot050() = 0; virtual void vslot054() = 0; virtual void vslot058() = 0; virtual void vslot05C() = 0;
    virtual void vslot060() = 0; virtual void vslot064() = 0; virtual void vslot068() = 0; virtual void vslot06C() = 0;
    virtual void vslot070() = 0; virtual void vslot074() = 0; virtual void vslot078() = 0; virtual void vslot07C() = 0;
    virtual void vslot080() = 0; virtual void vslot084() = 0; virtual void vslot088() = 0; virtual void vslot08C() = 0;
    virtual void vslot090() = 0; virtual void vslot094() = 0; virtual void vslot098() = 0; virtual void vslot09C() = 0;
    virtual void vslot0A0() = 0; virtual void vslot0A4() = 0; virtual void vslot0A8() = 0; virtual void vslot0AC() = 0;
    virtual void vslot0B0() = 0; virtual void vslot0B4() = 0; virtual void vslot0B8() = 0; virtual void vslot0BC() = 0;
    virtual void vslot0C0() = 0; virtual void vslot0C4() = 0; virtual void vslot0C8() = 0; virtual void vslot0CC() = 0;
    virtual void vslot0D0() = 0; virtual void vslot0D4() = 0; virtual void vslot0D8() = 0; virtual void vslot0DC() = 0;
    virtual void vslot0E0() = 0; virtual void vslot0E4() = 0; virtual void vslot0E8() = 0; virtual void vslot0EC() = 0;
    virtual void vslot0F0() = 0; virtual void vslot0F4() = 0; virtual void vslot0F8() = 0; virtual void vslot0FC() = 0;
    virtual void vslot100() = 0; virtual void vslot104() = 0; virtual void vslot108() = 0; virtual void vslot10C() = 0;
    virtual void vslot110() = 0; virtual void vslot114() = 0; virtual void vslot118() = 0; virtual void vslot11C() = 0;
    virtual void vslot120() = 0; virtual void vslot124() = 0; virtual void vslot128() = 0; virtual void vslot12C() = 0;
    virtual void vslot130() = 0; virtual void vslot134() = 0; virtual void vslot138() = 0; virtual void vslot13C() = 0;
    virtual void vslot140() = 0; virtual void vslot144() = 0; virtual void vslot148() = 0; virtual void vslot14C() = 0;
    virtual void vslot150() = 0; virtual void vslot154() = 0; virtual void vslot158() = 0; virtual void vslot15C() = 0;
    virtual void vslot160() = 0; virtual void vslot164() = 0; virtual void vslot168() = 0; virtual void vslot16C() = 0;
    virtual void vslot170() = 0; virtual void vslot174() = 0; virtual void vslot178() = 0; virtual void vslot17C() = 0;
    virtual void vslot180() = 0; virtual void vslot184() = 0; virtual void vslot188() = 0; virtual void vslot18C() = 0;
    virtual void vslot190() = 0; virtual void vslot194() = 0; virtual void vslot198() = 0; virtual void vslot19C() = 0;
    virtual void vslot1A0() = 0; virtual void vslot1A4() = 0; virtual void vslot1A8() = 0; virtual void vslot1AC() = 0;
    virtual void vslot1B0() = 0; virtual void vslot1B4() = 0; virtual void vslot1B8() = 0; virtual void vslot1BC() = 0;
    virtual void vslot1C0() = 0; virtual void vslot1C4() = 0; virtual void vslot1C8() = 0; virtual void vslot1CC() = 0;
    virtual void vslot1D0() = 0; virtual void vslot1D4() = 0; virtual void vslot1D8() = 0; virtual void vslot1DC() = 0;
    virtual void SetMarkerParam(const GamerTagMarkerParam *param) = 0; // +0x1E0
};

class MinimapMarkerManager {
public:
    void AttachMinimapMarkerVehicle(int32_t id, GameVehicle *veh);
    void AttachWorldMarkerVehicle(int32_t id, GameVehicle *veh);
    void AttachTargetMarkerVehicle(int32_t id, GameVehicle *veh);
    void SetShiftMarkerVehicle(int32_t id, GameVehicle *veh);

    bool IsMinimapMarkerFlashing(int32_t id);
    bool IsWorldMarkerFlashing(int32_t id);
    void SetMinimapMarkerFlashing(int32_t id, bool flashing);
    void SetWorldMarkerFlashing(int32_t id, bool flashing);

    float GetMinimapMarkerHeading(int32_t id);
    float GetWorldMarkerHeading(int32_t id);

    float GetMinimapMarkerRadius(int32_t id);
    float GetTargetMarkerRadius(int32_t id);
    float GetShiftMarkerRadius(int32_t id);

    int32_t GetWorldMarkerWillpower(int32_t id);
    void SetWorldMarkerOffset(int32_t id, const LuaVec4f &offset);
    LuaVec4f GetWorldMarkerScale(int32_t id);
    void SetWorldMarkerScale(int32_t id, const LuaVec4f &scale);

    bool GetTargetMarkerShowDistance(int32_t id);
    bool GetTargetMarkerZapBackPrompt(int32_t id);
    bool GetTargetMarkerZapBackPromptAboveCar(int32_t id);

    void SetMinimapMarkerAnimationType(int32_t id, int32_t animType);
    void SetWorldMarkerAnimationType(int32_t id, int32_t animType);
    void SetTargetMarkerAnimationType(int32_t id, int32_t animType, float param);
    void SetShiftMarkerAnimationType(int32_t id, int32_t animType, float param);

    const char *GetTargetMarkerText(int32_t id);
    float GetWorldMarkerUValue(int32_t id);
    float GetWorldMarkerVValue(int32_t id);
};

// ---------------------------------------------------------------------------
// PropSystem, RuntimeProp, PropModelLookupMap, PropSmashContext
// ---------------------------------------------------------------------------
class RuntimeProp {
public:
    uint8_t  m_pad_000[0x194];
    uint32_t m_generation; // +0x194
    uint8_t  m_pad_198[0x18];

    Mat44fEx GetTransformReturnOut();
};

DSF_STATIC_ASSERT(offsetof(RuntimeProp, m_generation) == 0x194, rp_gen);
DSF_STATIC_ASSERT(sizeof(RuntimeProp) == 0x1B0, rp_size);

struct RuntimePropHandle {
    RuntimeProp *m_prop;
    uint32_t     m_generation;

    RuntimePropHandle() : m_prop(0), m_generation(0) {}
    RuntimePropHandle(RuntimeProp *p, uint32_t g) : m_prop(p), m_generation(g) {}
};

extern RuntimePropHandle g_InvalidPropHandle;

struct RuntimePropTransformAccessor {
    Mat44fEx GetTransformCopy(RuntimePropHandle handle);
};

struct PropModelLookupEntry {
    uint32_t m_key;
    uint64_t m_modelUid;
};

// The sentinel contains just the links. Only pool nodes carry an entry.
struct PropModelLookupLink {
    PropModelLookupLink *prev;
    PropModelLookupLink *next;

    PropModelLookupEntry &Entry();
};

struct PropModelLookupNode : PropModelLookupLink {
    PropModelLookupEntry entry;
};

inline PropModelLookupEntry &PropModelLookupLink::Entry() {
    return static_cast<PropModelLookupNode *>(this)->entry;
}

DSF_STATIC_ASSERT(sizeof(PropModelLookupNode) == 24, pml_node_size);
DSF_STATIC_ASSERT(offsetof(PropModelLookupNode, entry.m_modelUid) == 0x10, pml_node_uid);

struct PropModelLookupRange {
    PropModelLookupLink *first;
    PropModelLookupLink *second;
};

class PropModelLookupMap {
public:
    PropModelLookupNode *m_freeHead;      // +0x0000
    uint32_t             m_freeCount;     // +0x0004
    uint32_t             m_count;         // +0x0008
    PropModelLookupNode  m_nodes[256];    // +0x0010
    PropModelLookupLink  m_sentinel;      // +0x1810

    PropModelLookupNode *Pool24_Alloc(const PropModelLookupEntry &entry);
    __declspec(noinline) PropModelLookupRange *EqualRange(PropModelLookupRange *out, const uint32_t &key);
    uint64_t &FindOrInsert(const uint32_t &key);
};

DSF_STATIC_ASSERT(offsetof(PropModelLookupMap, m_nodes) == 0x10, pml_nodes);
DSF_STATIC_ASSERT(offsetof(PropModelLookupMap, m_sentinel.prev) == 0x1810, pml_sent_prev);
DSF_STATIC_ASSERT(offsetof(PropModelLookupMap, m_sentinel.next) == 0x1814, pml_sent_next);

class WorldSectorPool {
public:
    SceneResource *FindSectorById(int32_t sectorId);
};

struct RuntimePropSmashContext : public PropSmashContext {
    RuntimePropHandle m_handle; // +0x40
};

DSF_STATIC_ASSERT(sizeof(RuntimePropSmashContext) == 0x48, rpsc_size);

class PropSystem {
public:
    uint8_t     m_pad_000[0x198];
    RuntimeProp m_runtimePropPool[70]; // +0x198

    RuntimePropHandle GetRuntimeProp(uint32_t packedId);
    void DisablePropTypes(uint64_t modelUid);
    void SmashRuntimeProp(const RuntimePropSmashContext *ctx);
    void SmashStaticProp(const StaticPropSmashContext *ctx);
};

DSF_STATIC_ASSERT(offsetof(PropSystem, m_runtimePropPool) == 0x198, ps_pool);

#endif // DSF_SPIKE_LUA_MARKERS_PROPS_H
