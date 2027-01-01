#include "lua/LuaSpoolPropsModules.h"

// Entry pointers are cached separately from the Lua registry references
// populated by LuaFunctionTable::Register (0x0063EB80).
#define DEFINE_LUA_MODULE_TABLES(Module) \
    const ReflectedLuaEntry *Module::s_instanceMethodEntries; \
    const ReflectedLuaEntry *Module::s_instancePropertyEntries; \
    LuaFunctionTable Module::s_instanceMethods; \
    LuaFunctionTable Module::s_instanceProperties; \
    LuaFunctionTable Module::s_properties;

DEFINE_LUA_MODULE_TABLES(PropSystemLuaModule)
DEFINE_LUA_MODULE_TABLES(TransitionsLuaModule)
DEFINE_LUA_MODULE_TABLES(PvsDiagnosticsLuaModule)
DEFINE_LUA_MODULE_TABLES(AlleyChaserLuaModule)
DEFINE_LUA_MODULE_TABLES(BillboardManagerLuaModule)
DEFINE_LUA_MODULE_TABLES(GuiSpoolerLuaModule)
DEFINE_LUA_MODULE_TABLES(LocalisationSpoolerLuaModule)

#undef DEFINE_LUA_MODULE_TABLES

// ===========================================================================
// PropSystem Lua Wrappers, Lookup Table & Module Register
// ===========================================================================

// FUNCTION: DRIVER 0x006692F0
int32_t __cdecl LuaWrap_PropSystem_GetRuntimePropTransform(lua_State *L) {
    RuntimePropHandle *handle = reinterpret_cast<RuntimePropHandle *>(luaL_checkudata(L, 1, "propManager.propHandle"));
    Mat44fEx mat = GetPropSystem().ptr->GetRuntimePropTransform(*handle);
    Lua_PushMatrix(L, mat);
    return 1;
}

// FUNCTION: DRIVER 0x006693E0
int32_t __cdecl LuaWrap_PropSystem_GetRuntimeProp(lua_State *L) {
    uint32_t packedId = static_cast<uint32_t>(lua_tonumber(L, 1));
    RuntimePropHandle *ud = reinterpret_cast<RuntimePropHandle *>(lua_newuserdata(L, sizeof(RuntimePropHandle)));
    *ud = GetPropSystem().ptr->GetRuntimeProp(packedId);
    lua_getfield(L, LUA_REGISTRYINDEX, "propManager.propHandle");
    lua_setmetatable(L, -2);
    return 1;
}

// FUNCTION: DRIVER 0x00669760
int32_t __cdecl LuaWrap_PropSystem_DetachRuntimePropWithImpulse(lua_State *L) {
    RuntimePropHandle *handle = reinterpret_cast<RuntimePropHandle *>(luaL_checkudata(L, 1, "propManager.propHandle"));
    if (GetPropSystem().ptr->IsValidHandle(*handle)) {
        LuaVec4f zero(0.0f, 0.0f, 0.0f, 0.0f);
        LuaVec4f impulse(zero);
        Lua_GetVectorField(L, "impulse", &impulse, -2);
        GetPropSystem().ptr->DetachRuntimePropWithImpulse(handle, &impulse);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00669A10
int32_t __cdecl LuaWrap_PropSystem_FindAttachedProps(lua_State *L) {
    if (lua_type(L, 1) != LUA_TFUNCTION) {
        lua_pushboolean(L, 0);
        return 0;
    }
    lua_pushvalue(L, 1);
    int32_t cbRef = luaL_ref(L, LUA_REGISTRYINDEX);
    void *vehicleUserdata = 0;
    void *veh = 0;
    if (Lua_GetUserdataField(L, "attachVehicle", &vehicleUserdata)) {
        memcpy(&veh, vehicleUserdata, sizeof(veh));
    }
    if (veh == 0) {
        luaL_unref(L, LUA_REGISTRYINDEX, cbRef);
        lua_pushboolean(L, 0);
        return 0;
    }
    PropSystemLuaSearchVisitor visitor(cbRef);
    PropVehiclePtrArg vehArg = { veh };
    GetPropSystem().ptr->FindAttachedProps(vehArg, &visitor);
    luaL_unref(L, LUA_REGISTRYINDEX, cbRef);
    lua_pushboolean(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x00669D30
void __cdecl PropSystem_LoadLookupTable(lua_State *L) {
    if (lua_type(L, -2) == LUA_TSTRING) {
        const char *name = luaL_checklstring(L, -2, 0);
        uint32_t hash = Hash_ComputeCrc32DefaultSeed(name, strlen(name));
        if (lua_type(L, -1) == LUA_TTABLE) {
            lua_pushstring(L, "modelUID");
            lua_gettable(L, -2);
            const char *uidStr = luaL_checklstring(L, -1, 0);
            uint64_t uid = 0;
            sscanf(uidStr, "%llx", &uid);
            lua_pop(L, 1);
            if (g_PropModelLookupMap.m_count < 0x100) {
                uint32_t key = hash;
                g_PropModelLookupMap.FindOrInsert(key) = uid;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00669E00
uint64_t __cdecl PropSystem_LookupModelUIDByName(const char *name) {
    uint32_t hash = Hash_ComputeCrc32DefaultSeed(name, strlen(name));
    PropModelLookupLink *end = &g_PropModelLookupMap.m_sentinel;
    PropModelLookupLink *first = g_PropModelLookupMap.m_sentinel.next;
    while (first != end && first->Entry().m_key < hash) {
        first = first->next;
    }
    PropModelLookupLink *second = first;
    while (second != end && !(hash < second->Entry().m_key)) {
        second = second->next;
    }
    if (first != second) {
        return first->Entry().m_modelUid;
    }
    return 0xFFFFFFFFFFFFFFFFULL;
}

// FUNCTION: DRIVER 0x0066A760
void PropSystemLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("PropSystem");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = s_propertiesReg;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// ===========================================================================
// TransitionsLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0066A830
TransitionsLuaModule::TransitionsLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066AA50
void TransitionsLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066ADF0
void TransitionsLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("transitions");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// FUNCTION: DRIVER 0x0066AE90
TransitionsLuaModule *TransitionsLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->TransitionsLuaModule::~TransitionsLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

TransitionsLuaModule::~TransitionsLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// PvsDiagnosticsLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0066AF10
PvsDiagnosticsLuaModule::PvsDiagnosticsLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066B130
void PvsDiagnosticsLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066B2E0
void PvsDiagnosticsLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("pvsdiagnostics");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
    g_PvsDiag_Stat0 = 0;
    g_PvsDiag_Stat1 = 0;
    g_PvsDiag_Stat2 = 0;
}

// FUNCTION: DRIVER 0x0066B390
PvsDiagnosticsLuaModule *PvsDiagnosticsLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->PvsDiagnosticsLuaModule::~PvsDiagnosticsLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

PvsDiagnosticsLuaModule::~PvsDiagnosticsLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// AlleyChaserLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x0066B410
AlleyChaserLuaModule::AlleyChaserLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066B630
void AlleyChaserLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066B860
int32_t __cdecl LuaWrap_AlleyChaser_AlleyChaserTweak(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0 && lua_isnumber(L, 3) != 0) {
        float a = lua_tonumber(L, 1);
        float b = lua_tonumber(L, 2);
        float c = lua_tonumber(L, 3);
        GetAlleyChaser().ptr->AlleyChaserTweak(a, b, c);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066B960
void AlleyChaserLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("AlleyChaser");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// FUNCTION: DRIVER 0x0066BA00
AlleyChaserLuaModule *AlleyChaserLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->AlleyChaserLuaModule::~AlleyChaserLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

AlleyChaserLuaModule::~AlleyChaserLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// BillboardManagerLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x0066BB40
BillboardManagerLuaModule::BillboardManagerLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066BD60
void BillboardManagerLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066BF00
int32_t __cdecl LuaWrap_BillboardManager_BlendBillBoardOut(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0 && lua_isnumber(L, 3) != 0) {
        int32_t id = static_cast<int16_t>(lua_tonumber(L, 1));
        float a = lua_tonumber(L, 2);
        float b = lua_tonumber(L, 3);
        GetBillboardManager().ptr->BlendBillBoardOut(id, a, b);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066C110
int32_t __cdecl LuaWrap_BillboardManager_GetBillboardPosition(lua_State *L) {
    if (lua_isnumber(L, 1) != 0) {
        int16_t id = static_cast<int16_t>(lua_tonumber(L, 1));
        Vec4f pos;
        if (GetBillProvider().ptr->GetBillboardPosition(id, &pos)) {
            Lua_PushVector(L, pos);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066C1F0
void BillboardManagerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("BillboardManager");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = g_LuaReflection_EmptyPropertyTable;
    m_metatableRegs = s_metatableReg;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// FUNCTION: DRIVER 0x0066C290
BillboardManagerLuaModule::~BillboardManagerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x0066C2C0
BillboardManagerLuaModule *BillboardManagerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->BillboardManagerLuaModule::~BillboardManagerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// ===========================================================================
// Initialise Library & GuiSpoolerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0066C340
void __cdecl Lua_RegisterInitialiseLibrary() {
    luaL_register(g_lua_State, "initialise", g_LuaReg_initialise);
}

// FUNCTION: DRIVER 0x0066C7C0
GuiSpoolerLuaModule::GuiSpoolerLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066C9E0
void GuiSpoolerLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066CBD0
void GuiSpoolerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("GuiSpooler");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// FUNCTION: DRIVER 0x0066CC70
GuiSpoolerLuaModule *GuiSpoolerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->GuiSpoolerLuaModule::~GuiSpoolerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

GuiSpoolerLuaModule::~GuiSpoolerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LocalisationSpoolerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x0066CCF0
LocalisationSpoolerLuaModule::LocalisationSpoolerLuaModule() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066CF10
void LocalisationSpoolerLuaModule::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066CF70
LocalisationSpoolerLuaModule *LocalisationSpoolerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->LocalisationSpoolerLuaModule::~LocalisationSpoolerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LocalisationSpoolerLuaModule::~LocalisationSpoolerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x0066D060
void LocalisationSpoolerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("LocalisationSpooler");
    m_methodsTable = s_methodsReg;
    m_propertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    s_instanceMethodEntries = 0;
    m_instanceMethodsTable = 0;
    s_instancePropertyEntries = 0;
    m_instancePropertiesTable = 0;
    if (m_instanceMethodsTable != 0) {
        s_instanceMethods.Register(L, m_instanceMethodsTable);
    }
    if (m_propertiesTable != 0) {
        s_properties.Register(L, m_propertiesTable);
    }
    if (m_instancePropertiesTable != 0) {
        s_instanceProperties.Register(L, m_instancePropertiesTable);
    }
}

// ===========================================================================
// SpoolSystemLuaModule & Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x0066D130
void __cdecl SpoolSystem_InitLuaAvailabilityTable(lua_State *L) {
    lua_createtable(L, 0, 0);
    for (int32_t i = 0; i < 14; ++i) {
        g_SpoolEntityTypeEnums.IntToString(L, i);
        lua_createtable(L, 0, 0);
        lua_settable(L, -3);
    }
    lua_setfield(L, LUA_GLOBALSINDEX, g_SpoolAvailabilityTableName);
    g_SpoolAvailabilityTableInitialized = 1;
}

// FUNCTION: DRIVER 0x0066D1C0
void __cdecl SpoolSystem_UpdateLuaAvailabilityEntry(lua_State *L, int32_t entityType, uint16_t entityId, bool isAvailable) {
    if (g_SpoolAvailabilityTableInitialized != 0) {
        lua_getfield(L, LUA_GLOBALSINDEX, g_SpoolAvailabilityTableName);
        g_SpoolEntityTypeEnums.IntToString(L, entityType);
        lua_gettable(L, -2);
        lua_pushnumber(L, static_cast<float>(entityId));
        if (isAvailable) {
            lua_pushboolean(L, 1);
        } else {
            lua_pushnil(L);
        }
        lua_settable(L, -3);
        lua_pop(L, 2);
    }
}

// FUNCTION: DRIVER 0x0066D250
SpoolSystemLuaModuleBase::SpoolSystemLuaModuleBase() {
    const char *src = "";
    char *dst = m_moduleName.data;
    char c;
    do {
        c = *src;
        *dst = c;
        ++src;
        ++dst;
    } while (c != '\0');
    m_methodsTable = 0;
    m_propertiesTable = 0;
    m_instancePropertiesTable = 0;
    m_metatableRegs = 0;
    m_instanceMetatableRegs = 0;
    m_isBound = 0;
    GetEngine()->m_luaScriptBindingManager->AddModule(this);
    s_aliasName = 0;
}

// FUNCTION: DRIVER 0x0066D470
void SpoolSystemLuaModuleBase::UnbindFromLua(lua_State *L) {
    if (m_isBound != 0) {
        lua_pushnil(L);
        lua_setfield(L, LUA_GLOBALSINDEX, m_moduleName.data);
        if (m_instanceMetatableRegs != 0) {
            lua_pushnil(L);
            lua_setfield(L, LUA_GLOBALSINDEX, s_aliasName);
        }
        OnUnbindCleanup(L);
        m_isBound = 0;
    }
}

// FUNCTION: DRIVER 0x0066D4D0
SpoolSystemLuaModuleBase *SpoolSystemLuaModuleBase::ScalarDeletingDtor(uint8_t flags) {
    this->SpoolSystemLuaModuleBase::~SpoolSystemLuaModuleBase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

SpoolSystemLuaModuleBase::~SpoolSystemLuaModuleBase() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x0066D5E0
void SpoolSystemLuaModule::OnUnbindCleanup(lua_State *L) {
    lua_pushnil(L);
    lua_setfield(L, LUA_GLOBALSINDEX, g_SpoolAvailabilityTableName);
    g_SpoolAvailabilityTableInitialized = 0;
}

// FUNCTION: DRIVER 0x0066D610
int32_t __cdecl LuaWrap_spoolsystem_position(lua_State *L) {
    if (lua_toboolean(L, -1) != 0) {
        LuaVec4f pos;
        const LuaVec4f &source = GetSpoolCentreManager().ptr->GetPosition(0);
        pos.x = source.x;
        pos.y = source.y;
        pos.z = source.z;
        pos.w = source.w;
        lua_pushvector(L, &pos);
        return 1;
    }
    if (lua_isvector(L, -2) != 0) {
        LuaVec4f pos;
        lua_tovector(L, -2, &pos);
        GetSpoolCentreManager().ptr->UpdateSpoolCentre(pos.x, pos.y, pos.z, 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066D700
int32_t __cdecl LuaWrap_spoolsystem_RequestRequiredEntity(lua_State *L) {
    if (lua_isstring(L, 1) != 0) {
        const char *typeName = lua_tolstring(L, 1, 0);
        int32_t entityType = g_SpoolEntityTypeEnums.StringToInt(L, typeName);
        if (lua_isnumber(L, 2) != 0) {
            uint16_t entityId = static_cast<uint16_t>(static_cast<int32_t>(lua_tonumber(L, 2)));
            if (entityType != 0) {
                GetSpoolSystem().ptr->RequestEntityChecked(entityType, entityId, 0, 1);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066D7B0
int32_t __cdecl LuaWrap_spoolsystem_RequestPreferredEntity(lua_State *L) {
    if (lua_isstring(L, 1) != 0) {
        const char *typeName = lua_tolstring(L, 1, 0);
        int32_t entityType = g_SpoolEntityTypeEnums.StringToInt(L, typeName);
        if (lua_isnumber(L, 2) != 0) {
            uint16_t entityId = static_cast<uint16_t>(static_cast<int32_t>(lua_tonumber(L, 2)));
            if (entityType != 0) {
                GetSpoolSystem().ptr->RequestEntityChecked(entityType, entityId, 0, 2);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066D860
int32_t __cdecl LuaWrap_spoolsystem_UnrequestEntity(lua_State *L) {
    if (lua_isstring(L, 1) != 0) {
        const char *typeName = lua_tolstring(L, 1, 0);
        int32_t entityType = g_SpoolEntityTypeEnums.StringToInt(L, typeName);
        if (lua_isnumber(L, 2) != 0) {
            uint16_t entityId = static_cast<uint16_t>(static_cast<int32_t>(lua_tonumber(L, 2)));
            if (entityType != 0) {
                GetSpoolSystem().ptr->UnrequestEntity(entityType, entityId, 0, 1);
            }
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x0066D980
int32_t __cdecl LuaWrap_spoolsystem_IsEntityPresent(lua_State *L) {
    if (lua_isstring(L, 1) != 0) {
        const char *typeName = lua_tolstring(L, 1, 0);
        int32_t entityType = g_SpoolEntityTypeEnums.StringToInt(L, typeName);
        if (lua_isnumber(L, 2) != 0) {
            uint16_t entityId = static_cast<uint16_t>(static_cast<int32_t>(lua_tonumber(L, 2)));
            bool present = GetSpoolSystem().ptr->IsEntityPresent(entityType, entityId);
            lua_pushboolean(L, present);
            return 1;
        }
    }
    return 0;
}

// Zero-filled .data in PC 1.04.
bool8_t g_SpoolAvailabilityTableInitialized = 0; // 0x0123C214

uint32_t g_PvsDiag_Stat0; // 0x0123BD64
uint32_t g_PvsDiag_Stat1; // 0x0123BD54
uint32_t g_PvsDiag_Stat2; // 0x0123BD5C

const char *g_SpoolAvailabilityTableName = "spoolavailability"; // 0x00F0F934

const char *TransitionsLuaModule::s_aliasName;               // 0x0123BC14
const char *PvsDiagnosticsLuaModule::s_aliasName;            // 0x0123BDDC
const char *AlleyChaserLuaModule::s_aliasName;               // 0x0123BF20
const char *BillboardManagerLuaModule::s_aliasName;          // 0x0123BFB8
const char *GuiSpoolerLuaModule::s_aliasName;                // 0x0123C0D8
const char *LocalisationSpoolerLuaModule::s_aliasName;       // 0x0123C174
const char *SpoolSystemLuaModuleBase::s_aliasName;           // 0x0123C2C0
