#ifndef DSF_SPIKE_LUA_MARKERS_PROPS_H
#define DSF_SPIKE_LUA_MARKERS_PROPS_H

#include "common/dsf_base.h"
#include "lua/LuaVec4f.h"
#include "lua/LuaRuntimeProp.h"
#include "world/PropSmashContext.h"
#include "world/WorldSectorPool.h"
#include "lua/LuaFunctionTable.h"
#include "lua/LuaEnumTable.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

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

#include "lua/LuaReg.h"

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

#include "common/ServiceSlotRef.h"

#include "common/ServiceProxy.h"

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
#include "lua/ModuleNameBuf.h"

#include "lua/LuaReflectionModuleBase.h"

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
#include "vehicle/VehicleHandle.h"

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

#include "common/GamerTagManager.h"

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
#include "world/RuntimePropHandle.h"

extern RuntimePropHandle g_InvalidPropHandle;

struct RuntimePropTransformAccessor {
    Mat44fEx GetTransformCopy(RuntimePropHandle handle);
};

#include "lua/PropModelLookupTypes.h"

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

struct RuntimePropSmashContext : public PropSmashContext {
    RuntimePropHandle m_handle; // +0x40
};

DSF_STATIC_ASSERT(sizeof(RuntimePropSmashContext) == 0x48, rpsc_size);

class __declspec(align(8)) PropSystem {
public:
    uint8_t     m_pad_000[0x198];
    RuntimeProp m_runtimePropPool[70]; // +0x198

    RuntimePropHandle GetRuntimeProp(uint32_t packedId);
    void DisablePropTypes(uint64_t modelUid);
    void SmashRuntimeProp(const RuntimePropSmashContext *ctx);
    void SmashStaticProp(const StaticPropSmashContext *ctx);
};

DSF_STATIC_ASSERT(offsetof(PropSystem, m_runtimePropPool) == 0x198, ps_pool);

#define DSF_LUA_MARKERS_PROPS_STATIC_ASSERT(cond, name) typedef char dsf_lua_markers_props_sa_##name[(cond) ? 1 : -1]
DSF_LUA_MARKERS_PROPS_STATIC_ASSERT(sizeof(GamerTagMarkerParam) == 4, GamerTagMarkerParam_size);
DSF_LUA_MARKERS_PROPS_STATIC_ASSERT(offsetof(GamerTagMarkerParam, m_id) == 0, GamerTagMarkerParam_m_id);
DSF_LUA_MARKERS_PROPS_STATIC_ASSERT(offsetof(GamerTagMarkerParam, m_pad) == 2, GamerTagMarkerParam_m_pad);
#undef DSF_LUA_MARKERS_PROPS_STATIC_ASSERT

#endif // DSF_SPIKE_LUA_MARKERS_PROPS_H
