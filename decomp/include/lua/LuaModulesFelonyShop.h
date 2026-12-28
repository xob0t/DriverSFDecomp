#ifndef DSF_SPIKE_LUA_MODULES_FELONY_SHOP_H
#define DSF_SPIKE_LUA_MODULES_FELONY_SHOP_H

#include "dsf_decomp.h"
#include "lua/LuaScriptBindingManager.h"
#include <stddef.h>
#include <string.h>
#include <new>

#define DSF_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

struct lua_State;

typedef int (__cdecl *lua_CFunction)(lua_State *L);

enum {
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX  = -10001,
    LUA_GLOBALSINDEX  = -10002,

    LUA_TNIL          = 0,
    LUA_TBOOLEAN      = 1,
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
    float __cdecl lua_tonumber(lua_State *L, int idx);
    uint32_t __cdecl lua_tointeger_u(lua_State *L, int idx);
    const char *__cdecl lua_tolstring(lua_State *L, int idx, size_t *len);
    void __cdecl lua_pushnil(lua_State *L);
    void __cdecl lua_pushboolean(lua_State *L, int b);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
    int __cdecl lua_next(lua_State *L, int idx);
    void __cdecl luaL_register(lua_State *L, const char *libname, const luaL_Reg *l);
}

extern lua_State *g_lua_State;
extern const luaL_Reg g_EBoardLuaRegs[];

extern void __cdecl Lua_ReportFormattedError(lua_State *L, const char *fmt, ...);
extern bool __cdecl Lua_GetIntField(lua_State *L, const char *key, int32_t *out, int32_t idx);
extern bool __cdecl Lua_GetFloatField(lua_State *L, const char *key, float *out, int32_t idx);
extern void __cdecl GameAllocator_Free(void *ptr);

__declspec(noinline) int32_t __cdecl StdCharTraits_Compare(const char *lhs, const char *rhs, uint32_t count);

// ---------------------------------------------------------------------------
// Service slot helper & engine directory
// ---------------------------------------------------------------------------
template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

class GameVehicle;
class GaragesManager;
class FelonyChaseManager;
class FelonyGetawayManager;
class FelonyVehicleSpawnManager;

struct EngineDirectory {
    uint8_t                    m_pad_000[0x3D4];
    LuaScriptBindingManager   *m_luaScriptBindingManager;  // +0x3D4
    uint8_t                    m_pad_3D8[0x318];
    GaragesManager            *m_garagesManager;            // +0x6F0
    uint8_t                    m_pad_6F4[0x10];
    FelonyChaseManager        *m_chaseManager;              // +0x704
    uint8_t                    m_pad_708[0x0C];
    FelonyVehicleSpawnManager *m_felonyVehicleSpawnManager; // +0x714
};

DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_luaScriptBindingManager) == 0x3D4, eng_luabind);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_garagesManager) == 0x6F0, eng_garages);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_chaseManager) == 0x704, eng_chase);
DSF_STATIC_ASSERT(offsetof(EngineDirectory, m_felonyVehicleSpawnManager) == 0x714, eng_fvsm);

extern EngineDirectory *g_Engine;
extern EngineDirectory *__cdecl Engine_GetSingleton();

static __forceinline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

inline ServiceSlotRef<GaragesManager> GetGaragesManager() {
    ServiceSlotRef<GaragesManager> ref;
    ref.ptr = GetEngine()->m_garagesManager;
    return ref;
}

inline ServiceSlotRef<FelonyChaseManager> GetChaseManager() {
    ServiceSlotRef<FelonyChaseManager> ref;
    ref.ptr = GetEngine()->m_chaseManager;
    return ref;
}

inline FelonyChaseManager *GetChaseManagerVolatile() {
    return *reinterpret_cast<FelonyChaseManager * volatile *>(&GetEngine()->m_chaseManager);
}

inline FelonyVehicleSpawnManager *GetFelonyVehicleSpawnManagerVolatile() {
    return *reinterpret_cast<FelonyVehicleSpawnManager * volatile *>(&GetEngine()->m_felonyVehicleSpawnManager);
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
    int32_t m_tableRef;
    void Register(lua_State *L, const LuaEnumEntry *entries);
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
    ModuleNameBuf            m_moduleName;             // +0x04 (33B + 3B pad -> +0x28)
    const ReflectedLuaEntry *m_methodsTable;           // +0x28
    const ReflectedLuaEntry *m_propertiesTable;        // +0x2C
    const ReflectedLuaEntry *m_instanceMethodsTable;   // +0x30
    const ReflectedLuaEntry *m_instancePropertiesTable;// +0x34
    const luaL_Reg          *m_metatableRegs;          // +0x38
    const luaL_Reg          *m_instanceMetatableRegs;  // +0x3C
    bool8_t                  m_isBound;                // +0x40
    uint8_t                  m_pad_41[3];

    void BindToLua(lua_State *L);
    void vslot3();
    const char *GetName();
    void OnUnbindCleanup(lua_State *L);
};

DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_moduleName) == 0x04, lrm_name);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_methodsTable) == 0x28, lrm_methods);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_propertiesTable) == 0x2C, lrm_props);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_instanceMethodsTable) == 0x30, lrm_inst_methods);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_instancePropertiesTable) == 0x34, lrm_inst_props);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_metatableRegs) == 0x38, lrm_meta);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_instanceMetatableRegs) == 0x3C, lrm_inst_meta);
DSF_STATIC_ASSERT(offsetof(LuaReflectionModuleBase, m_isBound) == 0x40, lrm_bound);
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
    static const luaL_Reg           s_metatableReg[]; \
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

DECLARE_LUA_MODULE_CLASS(LuaModule_damageFakerVehicleList)
DECLARE_LUA_MODULE_CLASS(LuaModule_AbandonedVehicles)
DECLARE_LUA_MODULE_CLASS(LuaModule_PlayerAnalysis)
DECLARE_LUA_MODULE_CLASS(LuaModule_Shop)
DECLARE_LUA_MODULE_CLASS(LuaModule_SplitScreen)
DECLARE_LUA_MODULE_CLASS(LuaModule_Chase)
DECLARE_LUA_MODULE_CLASS(LuaModule_FelonyVehicleSpawnManager)
DECLARE_LUA_MODULE_CLASS(LuaModule_Getaway)

// Only the registration and teardown functions are landed for this module.
class LuaModule_Garages : public LuaReflectionModuleBase {
public:
    static const char *s_aliasName;

    LuaModule_Garages();
    virtual ~LuaModule_Garages();
    virtual void BindToLua(lua_State *L);
    virtual void UnbindFromLua(lua_State *L);
    virtual void InitMetadata(lua_State *L);
    LuaModule_Garages *ScalarDeletingDtor(uint8_t flags);
};

extern LuaEnumTable       g_ChaseEnumTable;
extern const LuaEnumEntry g_FelonyModeLuaEnums[];

// ---------------------------------------------------------------------------
// CStrKeyedMap16 (AbandonedVehicles category map)
// ---------------------------------------------------------------------------
struct CStrIntPair {
    const char *key;
    int32_t     value;

    CStrIntPair() {}
    CStrIntPair(const char *k, int32_t v) : key(k), value(v) {}
};

struct CStrMapNode {
    CStrMapNode *prev;
    CStrMapNode *next;
    CStrIntPair  kv;
};

struct CStrMapRange {
    CStrMapNode *first;
    CStrMapNode *second;

    CStrMapRange() {}
    CStrMapRange(CStrMapNode *f, CStrMapNode *s) : first(f), second(s) {}
};

struct CStrMapSentinel {
    CStrMapNode *prev;
    CStrMapNode *next;
};

class CStrKeyedMap16 {
public:
    void            *m_freeHead;    // +0x00
    uint32_t         m_freeCount;   // +0x04
    uint32_t         m_count;       // +0x08
    CStrMapNode      m_nodes[15];   // +0x0C..+0xFB
    CStrMapSentinel  m_sentinel;    // +0xFC..+0x103

    CStrMapNode **InsertNode(CStrMapNode **out, CStrMapNode *pos, const CStrIntPair *kv);
    CStrMapRange EqualRange(const char * const &key);
    int32_t &GetOrInsert(const char * const &key);
};

DSF_STATIC_ASSERT(offsetof(CStrKeyedMap16, m_sentinel) == 0xFC, cstrmap_sentinel);

// ---------------------------------------------------------------------------
// GaragesManager
// ---------------------------------------------------------------------------
class GaragesManager {
public:
    void SetRewards(float timeIntervalSec, float wpPerGaragePerSec, float wpPer10PctPerSec);
    void SetMoneyBags(float level1, float level2, float level3);
};

// ---------------------------------------------------------------------------
// FixedString<132> & FixedString<100>
// ---------------------------------------------------------------------------
template <typename T>
static __forceinline const T &MinRef(const T &a, const T &b) {
    return (a < b) ? a : b;
}

struct FixedString132 {
    char     m_data[132];
    uint32_t m_length;

    FixedString132() : m_length(0) {}
    FixedString132(const char *s) {
        size_t len = strlen(s);
        m_length = static_cast<uint32_t>(len);
        memcpy_s(m_data, len, s, len);
    }
    FixedString132(const FixedString132 &other) {
        m_length = other.m_length;
        memcpy_s(m_data, other.m_length, other.m_data, other.m_length);
    }

    int32_t CompareCStr(const char *rhs) const;
};

DSF_STATIC_ASSERT(offsetof(FixedString132, m_length) == 0x84, fs132_len);
DSF_STATIC_ASSERT(sizeof(FixedString132) == 0x88, fs132_size);

struct FixedString104 {
    char     m_data[100];
    uint32_t m_length;

    FixedString104 &AssignCStr(const char *s);
};

DSF_STATIC_ASSERT(offsetof(FixedString104, m_length) == 100, fs104_len);
DSF_STATIC_ASSERT(sizeof(FixedString104) == 104, fs104_size);

// ---------------------------------------------------------------------------
// Felony Chase / Getaway Lua helpers & GameVehicle handle
// ---------------------------------------------------------------------------
struct VehicleHandle {
    GameVehicle *m_ptr;
    VehicleHandle() {}
    VehicleHandle(GameVehicle *p) : m_ptr(p) {}
    VehicleHandle(const VehicleHandle &rhs) : m_ptr(rhs.m_ptr) {}
};

extern int32_t __cdecl Lua_IsGameVehicleUserdata(lua_State *L, int32_t idx);
extern VehicleHandle __cdecl Lua_UnwrapGameVehicle(lua_State *L, int32_t idx);
extern VehicleHandle *__cdecl Lua_UnwrapGameVehicleOut(VehicleHandle *out, lua_State *L, int32_t idx);

template <typename T, int Capacity>
struct FixedArray {
    T       m_items[Capacity];
    int32_t m_count;

    FixedArray() : m_count(0) {}
    void PushBack(T val) {
        T *slot = &m_items[m_count];
        if (slot != 0) {
            *slot = val;
        }
        ++m_count;
    }
};

struct FelonyRouteGenPreset {
    int32_t value;
};

struct FelonyChaseSettings {
    uint32_t m_words[0x9D];
};

DSF_STATIC_ASSERT(sizeof(FelonyChaseSettings) == 0x274, chase_settings_size);

struct FelonyGetawaySettings {
    uint32_t m_words[0x9D];
};

extern void __cdecl FelonyChaseSettings_ParseLuaField(lua_State *L, FelonyChaseSettings *settings, FixedString132 key);
extern void __cdecl FelonyGetawaySettings_ParseLuaField(lua_State *L, FelonyGetawaySettings *settings, FixedString132 key);

class FelonyChaseManager {
public:
    void AddChaser(GameVehicle *evader, const FixedArray<GameVehicle *, 10> &chasers);
    const FelonyChaseSettings *GetSettings(GameVehicle *target);
    void SetSettings(GameVehicle *target, const FelonyChaseSettings *settings);
};

// ---------------------------------------------------------------------------
// FelonyVehicleSpawnManager & FelonySpawnModelAttrSet
// ---------------------------------------------------------------------------
struct AttrPair {
    uint32_t key;
    uint32_t value;
};

struct AttrHashNode {
    AttrHashNode *nextInBucket;
    AttrHashNode *nextAll;
    uint32_t      key;
    uint32_t      value;
};

DSF_STATIC_ASSERT(sizeof(AttrHashNode) == 16, attr_node_size);

struct AttrInsertResult {
    AttrHashNode *first;
    bool8_t       second;
    uint8_t       pad[3];
};

class FelonySpawnModelAttrSet {
public:
    void         *m_freeHead;       // +0x000
    uint32_t      m_freeCount;      // +0x004
    uint32_t      m_count;          // +0x008
    AttrHashNode  m_nodes[64];      // +0x00C..+0x40B
    AttrHashNode *m_buckets[67];    // +0x40C..+0x517
    AttrHashNode *m_listHead;       // +0x518

    AttrHashNode *AllocPairNode16(const AttrPair *pair);
    AttrInsertResult *Insert(AttrInsertResult *out, const AttrPair &pair);
};

DSF_STATIC_ASSERT(offsetof(FelonySpawnModelAttrSet, m_buckets) == 0x40C, attrset_buckets);
DSF_STATIC_ASSERT(offsetof(FelonySpawnModelAttrSet, m_listHead) == 0x518, attrset_head);

struct FelonySpawnModelEntry {
    uint32_t                m_modelId; // +0x00
    float                   m_weight;  // +0x04
    FelonySpawnModelAttrSet m_attrSet; // +0x08
    uint32_t                m_pad;     // +0x524
};

DSF_STATIC_ASSERT(sizeof(FelonySpawnModelEntry) == 0x528, spawn_entry_size);

class FelonyVehicleSpawnManager {
public:
    FelonySpawnModelEntry *AddModelType(uint32_t modelId, float weight);
};

#endif // DSF_SPIKE_LUA_MODULES_FELONY_SHOP_H
