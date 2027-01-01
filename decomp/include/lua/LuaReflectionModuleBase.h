#ifndef DSF_LUA_REFLECTION_MODULE_BASE_H
#define DSF_LUA_REFLECTION_MODULE_BASE_H

#include "dsf_decomp.h"
#include "lua/ModuleNameBuf.h"

#ifndef DSF_STATIC_ASSERT
#define DSF_STATIC_ASSERT(cond, msg) typedef char dsf_static_assert_##msg[(cond) ? 1 : -1]
#endif

struct lua_State;
struct luaL_Reg;
struct ReflectedLuaEntry;

// The final vptr store in the deleting destructor selects 0x00EA5C30.
// Only its first slot belongs to the lifetime base.
class LuaModuleLifetime {
public:
    virtual ~LuaModuleLifetime() = 0;
};

inline LuaModuleLifetime::~LuaModuleLifetime() {}

class ILuaReflectionModule : public LuaModuleLifetime {
public:
    virtual void BindToLua(lua_State *L) = 0;       // +0x04
    virtual void UnbindFromLua(lua_State *L) = 0;   // +0x08
    virtual void RegisterLuaDocumentation() = 0;    // +0x0C
    virtual const char *GetName() = 0;              // +0x10
    virtual void InitMetadata(lua_State *L) = 0;    // +0x14
    virtual void OnUnbindCleanup(lua_State *L) = 0; // +0x18
};

class __declspec(novtable) LuaReflectionModuleBase : public ILuaReflectionModule {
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
    void RegisterLuaDocumentation() {}
    const char *GetName();
    void OnUnbindCleanup(lua_State *) {} // Shared empty slot at +0x18.
};

DSF_STATIC_ASSERT(sizeof(LuaReflectionModuleBase) == 0x44, lrm_shared_size);

#endif
