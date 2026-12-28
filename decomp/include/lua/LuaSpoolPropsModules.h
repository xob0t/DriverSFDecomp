#ifndef DSF_SPIKE_LUA_SPOOL_PROPS_MODULES_H
#define DSF_SPIKE_LUA_SPOOL_PROPS_MODULES_H

#include "dsf_decomp.h"
#include "world/PropMatrix.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>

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

extern "C" {
    void __cdecl lua_settop(lua_State *L, int idx);
    void __cdecl lua_pushvalue(lua_State *L, int idx);
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isstring(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_toboolean(lua_State *L, int idx);
    const char *__cdecl lua_tolstring(lua_State *L, int idx, size_t *len);
    void __cdecl lua_pushnil(lua_State *L);
    void __cdecl lua_pushnumber(lua_State *L, float n);
    void __cdecl lua_pushstring(lua_State *L, const char *s);
    void __cdecl lua_pushboolean(lua_State *L, int b);
    void __cdecl lua_gettable(lua_State *L, int idx);
    void __cdecl lua_getfield(lua_State *L, int idx, const char *k);
    void __cdecl lua_createtable(lua_State *L, int narr, int nrec);
    void *__cdecl lua_newuserdata(lua_State *L, size_t sz);
    void __cdecl lua_settable(lua_State *L, int idx);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
    int __cdecl lua_setmetatable(lua_State *L, int objindex);
    void __cdecl luaL_register(lua_State *L, const char *libname, const luaL_Reg *l);
    const char *__cdecl luaL_checklstring(lua_State *L, int idx, size_t *len);
    void *__cdecl luaL_checkudata(lua_State *L, int ud, const char *tname);
    int __cdecl luaL_ref(lua_State *L, int t);
    void __cdecl luaL_unref(lua_State *L, int t, int ref);
    void __cdecl lua_pushvector_raw(lua_State *L, const LuaVec4f *vec);
    void __cdecl lua_tovector_raw(lua_State *L, int idx, LuaVec4f *out);
}

extern lua_State *g_lua_State;
extern const luaL_Reg g_LuaReg_initialise[];

extern bool __cdecl Lua_GetVectorField(lua_State *L, const char *key, LuaVec4f *out, int tableIdx);
extern bool __cdecl Lua_GetUserdataField(lua_State *L, const char *key, void **out);
extern void __cdecl Lua_PushVector(lua_State *L, const Vec4f &vec);
extern void __cdecl Lua_PushMatrix(lua_State *L, const Mat44f &mat);
extern uint32_t __cdecl Hash_ComputeCrc32DefaultSeed(const void *data, uint32_t len);
extern void __cdecl GameAllocator_Free(void *ptr);

// ---------------------------------------------------------------------------
// Engine directory & service handles
// ---------------------------------------------------------------------------
class BillProvider;
class SpoolSystem;
class SpoolCentreManager;
class SceneResource;
class WorldSectorPool;
class PropSystem;
class AlleyChaser;
class BillboardManager;

struct EngineDirectory {
    uint8_t               m_pad_000[0x1E4];
    BillProvider         *m_billProvider;           // +0x1E4
    uint8_t               m_pad_1E8[0x1C];
    SpoolSystem          *m_spoolSystem;            // +0x204
    uint8_t               m_pad_208[0x08];
    SpoolCentreManager   *m_spoolCentreManager;     // +0x210
    uint8_t               m_pad_214[0x2C];
    WorldSectorPool      *m_worldSectorPool;        // +0x240
    PropSystem           *m_propSystem;             // +0x244
    uint8_t               m_pad_248[0x18C];
    LuaScriptBindingManager *m_luaScriptBindingManager; // +0x3D4
    uint8_t               m_pad_3D8[0x3E4];
    AlleyChaser          *m_alleyChaser;            // +0x7BC
    uint8_t               m_pad_7C0[0x18];
    BillboardManager     *m_billboardManager;       // +0x7D8
};

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_billProvider) == 0x1E4, eng_billprov);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_spoolSystem) == 0x204, eng_spoolsys);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_spoolCentreManager) == 0x210, eng_spoolctr);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_worldSectorPool) == 0x240, eng_wsp);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_propSystem) == 0x244, eng_prop);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_alleyChaser) == 0x7BC, eng_alley);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_billboardManager) == 0x7D8, eng_billmgr);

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

static inline ServiceSlotRef<PropSystem> GetPropSystem() {
    ServiceSlotRef<PropSystem> ref;
    ref.ptr = GetEngine()->m_propSystem;
    return ref;
}

static inline ServiceSlotRef<WorldSectorPool> GetWorldSectorPool() {
    ServiceSlotRef<WorldSectorPool> ref;
    ref.ptr = GetEngine()->m_worldSectorPool;
    return ref;
}

static inline ServiceSlotRef<AlleyChaser> GetAlleyChaser() {
    ServiceSlotRef<AlleyChaser> ref;
    ref.ptr = GetEngine()->m_alleyChaser;
    return ref;
}

static inline ServiceSlotRef<BillboardManager> GetBillboardManager() {
    ServiceSlotRef<BillboardManager> ref;
    ref.ptr = GetEngine()->m_billboardManager;
    return ref;
}

static inline ServiceSlotRef<BillProvider> GetBillProvider() {
    ServiceSlotRef<BillProvider> ref;
    ref.ptr = GetEngine()->m_billProvider;
    return ref;
}

static inline ServiceSlotRef<SpoolCentreManager> GetSpoolCentreManager() {
    ServiceSlotRef<SpoolCentreManager> ref;
    ref.ptr = GetEngine()->m_spoolCentreManager;
    return ref;
}

static inline ServiceSlotRef<SpoolSystem> GetSpoolSystem() {
    ServiceSlotRef<SpoolSystem> ref;
    ref.ptr = GetEngine()->m_spoolSystem;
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

class LuaEnumTable {
public:
    int32_t m_forwardRef;
    int32_t m_reverseRef;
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

DECLARE_LUA_MODULE_CLASS(PropSystemLuaModule)
DECLARE_LUA_MODULE_CLASS(TransitionsLuaModule)
DECLARE_LUA_MODULE_CLASS(PvsDiagnosticsLuaModule)
DECLARE_LUA_MODULE_CLASS(AlleyChaserLuaModule)
DECLARE_LUA_MODULE_CLASS(BillboardManagerLuaModule)
DECLARE_LUA_MODULE_CLASS(GuiSpoolerLuaModule)
DECLARE_LUA_MODULE_CLASS(LocalisationSpoolerLuaModule)

class SpoolSystemLuaModuleBase : public LuaReflectionModuleBase {
public:
    static const char *s_aliasName;

    SpoolSystemLuaModuleBase();
    virtual ~SpoolSystemLuaModuleBase();
    virtual void BindToLua(lua_State *L);
    virtual void UnbindFromLua(lua_State *L);
    SpoolSystemLuaModuleBase *ScalarDeletingDtor(uint8_t flags);
};

// Base +0x18 at 0x00E09848 is the shared no-op. The concrete table
// (0x00E0984C) replaces both +0x14 and +0x18.
class SpoolSystemLuaModule : public SpoolSystemLuaModuleBase {
public:
    virtual void InitMetadata(lua_State *L);
    virtual void OnUnbindCleanup(lua_State *L);
};

// ---------------------------------------------------------------------------
// PvsDiagnostics globals
// ---------------------------------------------------------------------------
extern uint32_t g_PvsDiag_Stat0;
extern uint32_t g_PvsDiag_Stat1;
extern uint32_t g_PvsDiag_Stat2;

// ---------------------------------------------------------------------------
// PropSystem, WorldSector, RuntimeProp, PropModelLookupMap
// ---------------------------------------------------------------------------
struct WorldSector {
    uint8_t  m_pad_00[0x24];
    uint32_t m_smashedPropBits[1]; // +0x24

    bool IsStaticPropSmashed(uint32_t propIndex) const {
        return ((m_smashedPropBits[propIndex >> 5] >> (propIndex & 31)) & 1) != 0;
    }
};

DSF_STATIC_ASSERT(offsetof(WorldSector, m_smashedPropBits) == 0x24, ws_bits);

class WorldSectorPool {
public:
    SceneResource *FindSectorById(int32_t sectorId);
};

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

class IPropSearchVisitor {
public:
    virtual void OnPropFound(RuntimePropHandle handle) = 0;
};

class PropSystemLuaSearchVisitor : public IPropSearchVisitor {
public:
    int32_t m_luaCallbackRef; // +0x04

    PropSystemLuaSearchVisitor(int32_t cbRef) : m_luaCallbackRef(cbRef) {}
    virtual void OnPropFound(RuntimePropHandle handle);
};

class PropSystem {
public:
    uint8_t     m_pad_000[0x198];
    RuntimeProp m_runtimePropPool[70]; // +0x198

    RuntimePropHandle GetRuntimeProp(uint32_t packedId);
    void DetachRuntimePropWithImpulse(const RuntimePropHandle *handle, const LuaVec4f *impulse);
    void FindAttachedProps(void *vehicle, IPropSearchVisitor *visitor);

    bool IsValidHandle(RuntimePropHandle h) const {
        return h.m_prop != 0 &&
               (reinterpret_cast<uint32_t>(h.m_prop) - reinterpret_cast<uint32_t>(m_runtimePropPool)) % sizeof(RuntimeProp) == 0 &&
               h.m_prop->m_generation == h.m_generation &&
               h.m_generation != 0xFFFFFFFFu;
    }

    Mat44fEx GetRuntimePropTransform(RuntimePropHandle h) const {
        return h.m_prop->GetTransformReturnOut();
    }
};

DSF_STATIC_ASSERT(offsetof(PropSystem, m_runtimePropPool) == 0x198, ps_pool);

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

extern PropModelLookupMap g_PropModelLookupMap;

// ---------------------------------------------------------------------------
// AlleyChaser, BillboardManager, BillProvider, SpoolSystem, SpoolCentreManager
// ---------------------------------------------------------------------------
class AlleyChaser {
public:
    void AlleyChaserTweak(float a, float b, float c);
};

class BillboardManager {
public:
    void BlendBillBoardOut(int32_t id, float a, float b);
};

class BillProvider {
public:
    bool GetBillboardPosition(int16_t id, Vec4f *out);
};

class SpoolCentreManager {
public:
    void GetPositionRaw(LuaVec4f *out, int32_t slot);
    __forceinline LuaVec4f GetPosition(int32_t slot) {
        LuaVec4f out;
        GetPositionRaw(&out, slot);
        return out;
    }
    void UpdateSpoolCentre(float x, float y, float z, int32_t slot);
};

class SpoolSystem {
public:
    void RequestEntityChecked(int32_t entityType, uint16_t entityId, int32_t a, int32_t priority);
    void UnrequestEntity(int32_t entityType, uint16_t entityId, int32_t a, int32_t b);
    bool IsEntityPresent(int32_t entityType, uint16_t entityId);
};

extern LuaEnumTable g_SpoolEntityTypeEnums;
extern const char  *g_SpoolAvailabilityTableName;
extern bool8_t      g_SpoolAvailabilityTableInitialized;

#endif // DSF_SPIKE_LUA_SPOOL_PROPS_MODULES_H
