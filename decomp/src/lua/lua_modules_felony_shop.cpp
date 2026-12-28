#include "lua/LuaModulesFelonyShop.h"

// Entry pointers are cached separately from the Lua registry references
// populated by LuaFunctionTable::Register (0x0063EB80).
#define DEFINE_LUA_MODULE_TABLES(Module) \
    const ReflectedLuaEntry *Module::s_instanceMethodEntries; \
    const ReflectedLuaEntry *Module::s_instancePropertyEntries; \
    LuaFunctionTable Module::s_instanceMethods; \
    LuaFunctionTable Module::s_instanceProperties; \
    LuaFunctionTable Module::s_properties;

DEFINE_LUA_MODULE_TABLES(LuaModule_damageFakerVehicleList)
DEFINE_LUA_MODULE_TABLES(LuaModule_AbandonedVehicles)
DEFINE_LUA_MODULE_TABLES(LuaModule_PlayerAnalysis)
DEFINE_LUA_MODULE_TABLES(LuaModule_Shop)
DEFINE_LUA_MODULE_TABLES(LuaModule_SplitScreen)
DEFINE_LUA_MODULE_TABLES(LuaModule_Chase)
DEFINE_LUA_MODULE_TABLES(LuaModule_FelonyVehicleSpawnManager)

#undef DEFINE_LUA_MODULE_TABLES

// ===========================================================================
// LuaModule_damageFakerVehicleList
// ===========================================================================

// FUNCTION: DRIVER 0x00680160
void LuaModule_damageFakerVehicleList::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00680510
void LuaModule_damageFakerVehicleListBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("damageFakerVehicleList");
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

// FUNCTION: DRIVER 0x006805B0
LuaModule_damageFakerVehicleList *LuaModule_damageFakerVehicleList::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_damageFakerVehicleList::~LuaModule_damageFakerVehicleList();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_damageFakerVehicleList::~LuaModule_damageFakerVehicleList() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_AbandonedVehicles
// ===========================================================================

// FUNCTION: DRIVER 0x00680630
LuaModule_AbandonedVehicles::LuaModule_AbandonedVehicles() {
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

// FUNCTION: DRIVER 0x00680850
void LuaModule_AbandonedVehicles::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x006808B0
LuaModule_AbandonedVehicles *LuaModule_AbandonedVehicles::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_AbandonedVehicles::~LuaModule_AbandonedVehicles();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_AbandonedVehicles::~LuaModule_AbandonedVehicles() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00680900
CStrMapRange CStrKeyedMap16::EqualRange(const char * const &key) {
    CStrMapNode *end = reinterpret_cast<CStrMapNode *>(&m_sentinel);
    CStrMapNode *first = m_sentinel.next;
    while (first != end && strcmp(first->kv.key, key) != 0) {
        first = first->next;
    }
    CStrMapNode *second = first;
    while (second != end && strcmp(key, second->kv.key) == 0) {
        second = second->next;
    }
    return CStrMapRange(first, second);
}

// FUNCTION: DRIVER 0x006809B0
int32_t &CStrKeyedMap16::GetOrInsert(const char * const &key) {
    CStrMapRange range = EqualRange(key);
    CStrMapNode *node = range.first;
    if (node == range.second) {
        CStrIntPair kv(key, 0);
        CStrMapNode *inserted;
        node = *InsertNode(&inserted, node, &kv);
    }
    return node->kv.value;
}

// FUNCTION: DRIVER 0x00681010
void LuaModule_AbandonedVehiclesBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("AbandonedVehicles");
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
// LuaModule_PlayerAnalysis
// ===========================================================================

// FUNCTION: DRIVER 0x006810E0
LuaModule_PlayerAnalysis::LuaModule_PlayerAnalysis() {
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

// FUNCTION: DRIVER 0x00681300
void LuaModule_PlayerAnalysis::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00681940
void LuaModule_PlayerAnalysisBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("PlayerAnalysis");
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

// FUNCTION: DRIVER 0x006819E0
LuaModule_PlayerAnalysis *LuaModule_PlayerAnalysis::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_PlayerAnalysis::~LuaModule_PlayerAnalysis();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_PlayerAnalysis::~LuaModule_PlayerAnalysis() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_Garages + Garages bindings + EBoard
// ===========================================================================

// FUNCTION: DRIVER 0x00681A70
LuaModule_Garages::LuaModule_Garages() {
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

// FUNCTION: DRIVER 0x00681C90
void LuaModule_Garages::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00681CF0
LuaModule_Garages *LuaModule_Garages::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_Garages::~LuaModule_Garages();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_Garages::~LuaModule_Garages() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x006820D0
int32_t __cdecl Lua_Garages_SetRewards(lua_State *L) {
    int32_t timeInterval = 5;
    Lua_GetIntField(L, "timeInterval", &timeInterval, -2);
    int32_t wpPerGarage = 99;
    Lua_GetIntField(L, "willpowerPerGaragePerMinute", &wpPerGarage, -2);
    int32_t wpPer10Pct = 99;
    Lua_GetIntField(L, "willpowerPer10PercentVehcilesPerMinute", &wpPer10Pct, -2);
    float intervalSec = (float)timeInterval * 60.0f;
    float wpPerGarageSec = (float)wpPerGarage * (1.0f / 60.0f);
    float wpPer10PctSec = (float)wpPer10Pct * (1.0f / 60.0f);
    GetGaragesManager().ptr->SetRewards(intervalSec, wpPerGarageSec, wpPer10PctSec);
    return 0;
}

// FUNCTION: DRIVER 0x006821B0
int32_t __cdecl Lua_Garages_SetMoneyBags(lua_State *L) {
    float level1 = 1.5f;
    Lua_GetFloatField(L, "level1", &level1, -2);
    float level2 = 3.0f;
    Lua_GetFloatField(L, "level2", &level2, -2);
    float level3 = 5.0f;
    Lua_GetFloatField(L, "level3", &level3, -2);
    GetGaragesManager().ptr->SetMoneyBags(level1, level2, level3);
    return 0;
}

// FUNCTION: DRIVER 0x00682460
void __cdecl Lua_RegisterEBoardLibrary() {
    luaL_register(g_lua_State, "EBoard", g_EBoardLuaRegs);
}

// ===========================================================================
// LuaModule_Shop + IndexMetaMethod
// ===========================================================================

// FUNCTION: DRIVER 0x00682910
void LuaModule_ShopBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("Shop");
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

// FUNCTION: DRIVER 0x006829B0
int32_t __cdecl Lua_Shop_IndexMetaMethod(lua_State *L) {
    int32_t result = 0;
    if (lua_type(L, -1) != LUA_TSTRING) {
        Lua_ReportFormattedError(L, "Table index must be a string!");
    } else {
        const char *key = lua_tolstring(L, -1, 0);
        lua_pushboolean(L, 1);
        result = LuaModule_Shop::s_properties.Call(L, key, 1);
    }
    return result;
}

// FUNCTION: DRIVER 0x00682A70
LuaModule_Shop::LuaModule_Shop() {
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

// FUNCTION: DRIVER 0x00682C90
void LuaModule_Shop::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00682CF0
LuaModule_Shop *LuaModule_Shop::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_Shop::~LuaModule_Shop();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_Shop::~LuaModule_Shop() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_SplitScreen
// ===========================================================================

// FUNCTION: DRIVER 0x00682D70
LuaModule_SplitScreen::LuaModule_SplitScreen() {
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

// FUNCTION: DRIVER 0x00682F90
void LuaModule_SplitScreen::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00683090
void LuaModule_SplitScreenBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("SplitScreen");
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

// FUNCTION: DRIVER 0x00683130
LuaModule_SplitScreen *LuaModule_SplitScreen::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_SplitScreen::~LuaModule_SplitScreen();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_SplitScreen::~LuaModule_SplitScreen() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_Chase + Chase helpers & bindings
// ===========================================================================

// FUNCTION: DRIVER 0x006831B0
LuaModule_Chase::LuaModule_Chase() {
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

// FUNCTION: DRIVER 0x006833D0
void LuaModule_Chase::UnbindFromLua(lua_State *L) {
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

__declspec(noinline) int32_t __cdecl StdCharTraits_Compare(const char *lhs, const char *rhs, uint32_t count) {
    const uint8_t *a = reinterpret_cast<const uint8_t *>(lhs);
    const uint8_t *b = reinterpret_cast<const uint8_t *>(rhs);
    while (count > 0) {
        if (*a != *b) {
            return (*a < *b) ? -1 : 1;
        }
        ++a;
        ++b;
        --count;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006839C0
int32_t FixedString132::CompareCStr(const char *rhs) const {
    uint32_t rhsLen = static_cast<uint32_t>(strlen(rhs));
    uint32_t len = m_length;
    uint32_t minLen = len < rhsLen ? len : rhsLen;
    int32_t cmp = StdCharTraits_Compare(m_data, rhs, minLen);
    if (cmp == 0) {
        cmp = static_cast<int32_t>(len - rhsLen);
    }
    return cmp;
}

// FUNCTION: DRIVER 0x00683A10
FelonyRouteGenPreset __cdecl FelonyChase_ParseRouteGenPreset(FixedString132 preset) {
    FelonyRouteGenPreset result;
    if (preset.CompareCStr("Hardest") == 0) {
        result.value = 0;
        return result;
    }
    if (preset.CompareCStr("Hard") == 0) {
        result.value = 1;
        return result;
    }
    if (preset.CompareCStr("Medium") == 0) {
        result.value = 2;
        return result;
    }
    if (preset.CompareCStr("Easy") == 0) {
        result.value = 3;
        return result;
    }
    result.value = 4;
    return result;
}

// FUNCTION: DRIVER 0x00683AB0
FixedString104 &FixedString104::AssignCStr(const char *s) {
    size_t len = strlen(s);
    m_length = static_cast<uint32_t>(len);
    memcpy_s(m_data, len, s, len);
    return *this;
}

// FUNCTION: DRIVER 0x00684580
void __cdecl FelonyChaseSettings_ParseLuaTable(FelonyChaseSettings *settings, lua_State *L) {
    lua_pushnil(L);
    while (lua_next(L, -2) != 0) {
        const char *keyStr = lua_tolstring(L, -2, 0);
        FixedString132 key(keyStr);
        FelonyChaseSettings_ParseLuaField(L, settings, key);
        lua_pop(L, 1);
    }
}

// FUNCTION: DRIVER 0x006847D0
int32_t __cdecl Lua_Chase_AddChaser(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, -2)) {
        VehicleHandle handle;
        GameVehicle *evader = Lua_UnwrapGameVehicleOut(&handle, L, -2)->m_ptr;
        FixedArray<GameVehicle *, 10> chasers;
        if (Lua_IsGameVehicleUserdata(L, -1)) {
            GameVehicle *chaser = Lua_UnwrapGameVehicleOut(&handle, L, -1)->m_ptr;
            chasers.PushBack(chaser);
        }
        GetChaseManagerVolatile()->AddChaser(evader, chasers);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00684A00
int32_t __cdecl Lua_Chase_SetSettings(lua_State *L) {
    if (Lua_IsGameVehicleUserdata(L, -2)) {
        VehicleHandle target;
        GameVehicle *v = Lua_UnwrapGameVehicleOut(&target, L, -2)->m_ptr;
        target.m_ptr = v;
        if (lua_type(L, -1) == LUA_TTABLE) {
            FelonyChaseSettings settings = *GetEngine()->m_chaseManager->GetSettings(v);
            FelonyChaseSettings_ParseLuaTable(&settings, L);
            GetChaseManager().ptr->SetSettings(target.m_ptr, &settings);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00684B20
void LuaModule_ChaseBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("Chase");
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
    g_ChaseEnumTable.Register(L, g_FelonyModeLuaEnums);
}

// FUNCTION: DRIVER 0x00684BD0
LuaModule_Chase *LuaModule_Chase::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_Chase::~LuaModule_Chase();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_Chase::~LuaModule_Chase() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_FelonyVehicleSpawnManager + AttrSet + AddModelType
// ===========================================================================

// FUNCTION: DRIVER 0x00684C50
LuaModule_FelonyVehicleSpawnManager::LuaModule_FelonyVehicleSpawnManager() {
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

// FUNCTION: DRIVER 0x00684E70
void LuaModule_FelonyVehicleSpawnManager::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00684F90
AttrInsertResult *FelonySpawnModelAttrSet::Insert(AttrInsertResult *out, const AttrPair &pair) {
    uint32_t bucket = pair.key - (pair.key / 67u) * 67u;
    AttrHashNode **slot = &m_buckets[bucket];
    for (AttrHashNode *it = *slot; it != 0; it = it->nextInBucket) {
        if (it->key == pair.key) {
            out->first = it;
            out->second = 0;
            return out;
        }
    }
    AttrHashNode *node = AllocPairNode16(&pair);
    if (*slot != 0) {
        node->nextAll = (*slot)->nextAll;
        node->nextInBucket = (*slot)->nextInBucket;
        (*slot)->nextAll = node;
        (*slot)->nextInBucket = node;
    } else {
        node->nextAll = m_listHead;
        node->nextInBucket = 0;
        *slot = node;
        m_listHead = node;
    }
    out->first = node;
    out->second = 1;
    return out;
}

// FUNCTION: DRIVER 0x00685040
int32_t __cdecl Lua_FelonyVehicleSpawnManager_AddModelType(lua_State *L) {
    union {
        float    weight;
        AttrPair pair;
    } scratch;
    uint32_t modelId = lua_tointeger_u(L, -3);
    scratch.weight = lua_tonumber(L, -2);
    FelonySpawnModelEntry *entry = GetFelonyVehicleSpawnManagerVolatile()->AddModelType(modelId, scratch.weight);
    if (lua_type(L, -1) == LUA_TTABLE) {
        lua_pushnil(L);
        while (lua_next(L, -2) != 0) {
            int32_t attr = static_cast<int32_t>(lua_tonumber(L, -1));
            scratch.pair.key = attr;
            scratch.pair.value = attr;
            AttrInsertResult res;
            entry->m_attrSet.Insert(&res, scratch.pair);
            lua_pop(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006851F0
void LuaModule_FelonyVehicleSpawnManagerBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("FelonyVehicleSpawnManager");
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

// FUNCTION: DRIVER 0x00685290
LuaModule_FelonyVehicleSpawnManager *LuaModule_FelonyVehicleSpawnManager::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_FelonyVehicleSpawnManager::~LuaModule_FelonyVehicleSpawnManager();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_FelonyVehicleSpawnManager::~LuaModule_FelonyVehicleSpawnManager() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// LuaModule_Getaway + FelonyGetawaySettings_ParseLuaTable
// ===========================================================================

// FUNCTION: DRIVER 0x00685310
LuaModule_Getaway::LuaModule_Getaway() {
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

// FUNCTION: DRIVER 0x00685530
void LuaModule_Getaway::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00685590
LuaModule_Getaway *LuaModule_Getaway::ScalarDeletingDtor(uint8_t flags) {
    this->LuaModule_Getaway::~LuaModule_Getaway();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

LuaModule_Getaway::~LuaModule_Getaway() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00686750
void __cdecl FelonyGetawaySettings_ParseLuaTable(FelonyGetawaySettings *settings, lua_State *L) {
    lua_pushnil(L);
    while (lua_next(L, -2) != 0) {
        const char *keyStr = lua_tolstring(L, -2, 0);
        FixedString132 key(keyStr);
        FelonyGetawaySettings_ParseLuaField(L, settings, key);
        lua_pop(L, 1);
    }
}
