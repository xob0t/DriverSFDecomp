#include "lua/LuaMarkersProps.h"
#include <new>

// Entry pointers are cached separately from the Lua registry references
// populated by LuaFunctionTable::Register (0x0063EB80).
#define DEFINE_LUA_MODULE_TABLES(Module) \
    const ReflectedLuaEntry *Module::s_instanceMethodEntries; \
    const ReflectedLuaEntry *Module::s_instancePropertyEntries; \
    LuaFunctionTable Module::s_instanceMethods; \
    LuaFunctionTable Module::s_instanceProperties; \
    LuaFunctionTable Module::s_properties;

DEFINE_LUA_MODULE_TABLES(ZapControllerLuaModule)
DEFINE_LUA_MODULE_TABLES(GamerTagLuaModule)
DEFINE_LUA_MODULE_TABLES(MarkerLuaModule)
DEFINE_LUA_MODULE_TABLES(ScorePromptLuaModule)

#undef DEFINE_LUA_MODULE_TABLES

// ===========================================================================
// ZapControllerLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x00660600
void ZapControllerLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("zapcontroller");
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

// FUNCTION: DRIVER 0x006606A0
ZapControllerLuaModule *ZapControllerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->ZapControllerLuaModule::~ZapControllerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

ZapControllerLuaModule::~ZapControllerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// ZapHighlightLuaModule & Lua_CopyOptionalVec4Field
// ===========================================================================

// FUNCTION: DRIVER 0x00660720
ZapHighlightLuaModule::ZapHighlightLuaModule() {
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

// FUNCTION: DRIVER 0x00660940
void ZapHighlightLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x006609A0
void __cdecl Lua_CopyOptionalVec4Field(LuaVec4f *out, const char *key, lua_State *L) {
    LuaVec4f zero(0.0f, 0.0f, 0.0f, 0.0f);
    LuaVec4f tmp(zero);
    if (Lua_GetVectorField(L, key, &tmp, -2)) {
        *out = tmp;
    }
}

// FUNCTION: DRIVER 0x00660CB0
ZapHighlightLuaModule *ZapHighlightLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->ZapHighlightLuaModule::~ZapHighlightLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

ZapHighlightLuaModule::~ZapHighlightLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// GamerTagLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x00660D30
GamerTagLuaModule::GamerTagLuaModule() {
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

// FUNCTION: DRIVER 0x00660F50
void GamerTagLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00660FB0
GamerTagLuaModule *GamerTagLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->GamerTagLuaModule::~GamerTagLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

GamerTagLuaModule::~GamerTagLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x00661F50
void GamerTagLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("gamerTag");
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
// MarkerLuaModule & Marker Lua Properties/Wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00662020
MarkerLuaModule::MarkerLuaModule() {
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

// FUNCTION: DRIVER 0x00662240
void MarkerLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x006622A0
MarkerLuaModule *MarkerLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->MarkerLuaModule::~MarkerLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

MarkerLuaModule::~MarkerLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x006622F0
int32_t __cdecl Lua_IsMarkerUserdata(lua_State *L, int32_t idx) {
    int32_t result = 1;
    void *ud = lua_touserdata(L, idx);
    int32_t hasMt = lua_getmetatable(L, idx);
    lua_getfield(L, LUA_REGISTRYINDEX, "Marker_mt");
    if (ud == 0 || hasMt == 0 || lua_rawequal(L, -1, -2) == 0) {
        result = 0;
    }
    if (hasMt != 0) {
        lua_pop(L, 2);
    } else {
        lua_pop(L, 1);
    }
    return result;
}

// FUNCTION: DRIVER 0x00662680
__declspec(noinline) void MarkerLuaModule::InitTables(
    lua_State *L,
    const ModuleNameBuf &name,
    const ReflectedLuaEntry *methods,
    const ReflectedLuaEntry *props,
    const ReflectedLuaEntry *instProps,
    const ReflectedLuaEntry *instMethods)
{
    m_moduleName = name;
    m_methodsTable = methods;
    m_propertiesTable = props;
    m_metatableRegs = (props != 0) ? s_metatableReg : 0;
    m_instanceMetatableRegs = (instProps != 0 || instMethods != 0) ? s_instanceMetatableReg : 0;
    s_instanceMethodEntries = instMethods;
    m_instanceMethodsTable = instMethods;
    s_instancePropertyEntries = instProps;
    m_instancePropertiesTable = instProps;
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

// FUNCTION: DRIVER 0x006628E0 SIZE 0x100
int32_t __cdecl LuaWrap_Marker_AttachVehicle(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 2));
    if (Lua_IsGameVehicleUserdata(L, 3) != 0) {
        VehicleHandle veh;
        Lua_UnwrapGameVehicleOut(&veh, L, 3);
        switch (ud->m_type) {
        case 0:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachMinimapMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 1:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachWorldMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 2:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachTargetMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 3:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetShiftMarkerVehicle(ud->m_id, veh.ptr);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00662E20
int32_t __cdecl LuaProp_Marker_SetGamerTagMarkerParam(lua_State *L) {
    if (lua_toboolean(L, -1) == 0) {
        if (GetEngine()->m_worldMarkerRenderer != 0) {
            int32_t id = static_cast<int32_t>(lua_tonumber(L, 1));
            GamerTagMarkerParam param;
            param.m_id = static_cast<uint16_t>(id);
            param.m_pad = 0;
            GetEngine()->m_gamerTagManager->SetMarkerParam(&param);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00663180 SIZE 0x100
int32_t __cdecl LuaProp_Marker_SetGameVehicle(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    if (Lua_IsGameVehicleUserdata(L, 2) != 0) {
        VehicleHandle veh;
        Lua_UnwrapGameVehicleOut(&veh, L, 2);
        switch (ud->m_type) {
        case 0:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachMinimapMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 1:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachWorldMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 2:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->AttachTargetMarkerVehicle(ud->m_id, veh.ptr);
            break;
        case 3:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetShiftMarkerVehicle(ud->m_id, veh.ptr);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006635A0
int32_t __cdecl LuaProp_Marker_GetFlash(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 0: {
        bool flash = GetMinimapMarkerManager()->IsMinimapMarkerFlashing(ud->m_id);
        lua_pushboolean(L, flash);
        ret = 1;
        break;
    }
    case 1: {
        bool flash = GetMinimapMarkerManager()->IsWorldMarkerFlashing(ud->m_id);
        lua_pushboolean(L, flash);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00663640
int32_t __cdecl LuaProp_Marker_SetFlash(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    if (lua_type(L, 2) == LUA_TBOOLEAN) {
        bool flash = (lua_toboolean(L, 2) != 0);
        switch (ud->m_type) {
        case 0:
            GetMinimapMarkerManagerVolatile()->SetMinimapMarkerFlashing(ud->m_id, flash);
            break;
        case 1:
            GetMinimapMarkerManagerVolatile()->SetWorldMarkerFlashing(ud->m_id, flash);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006636E0
int32_t __cdecl LuaProp_Marker_GetHeading(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 0: {
        float h = GetMinimapMarkerManager()->GetMinimapMarkerHeading(ud->m_id);
        lua_pushnumber(L, h);
        ret = 1;
        break;
    }
    case 1: {
        float h = GetMinimapMarkerManager()->GetWorldMarkerHeading(ud->m_id);
        lua_pushnumber(L, h);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00663810
int32_t __cdecl LuaProp_Marker_GetRadius(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 0: {
        float r = GetMinimapMarkerManager()->GetMinimapMarkerRadius(ud->m_id);
        lua_pushnumber(L, r);
        ret = 1;
        break;
    }
    case 2: {
        float r = GetMinimapMarkerManager()->GetTargetMarkerRadius(ud->m_id);
        lua_pushnumber(L, r);
        ret = 1;
        break;
    }
    case 3: {
        float r = GetMinimapMarkerManager()->GetShiftMarkerRadius(ud->m_id);
        lua_pushnumber(L, r);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00663E00
int32_t __cdecl LuaProp_Marker_GetWillpower(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 1: {
        int32_t wp = GetMinimapMarkerManager()->GetWorldMarkerWillpower(ud->m_id);
        lua_pushinteger(L, wp);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00663F50
int32_t __cdecl LuaProp_Marker_SetOffset(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    if (lua_isvector(L, 2) != 0) {
        LuaVec4f vec;
        Lua_ToVector(&vec, L, 2);
        switch (ud->m_type) {
        case 1:
            GetMinimapMarkerManagerVolatile()->SetWorldMarkerOffset(ud->m_id, vec);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00663FC0
int32_t __cdecl LuaProp_Marker_GetScale(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 1: {
        Vec4f scale;
        memcpy(&scale, &static_cast<const LuaVec4f &>(
            GetMinimapMarkerManager()->GetWorldMarkerScale(ud->m_id)), sizeof(scale));
        Lua_PushVector(L, scale);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00664050
int32_t __cdecl LuaProp_Marker_SetScale(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    if (lua_isvector(L, 2) != 0) {
        LuaVec4f vec;
        Lua_ToVector(&vec, L, 2);
        switch (ud->m_type) {
        case 1:
            GetMinimapMarkerManagerVolatile()->SetWorldMarkerScale(ud->m_id, vec);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x006640C0
int32_t __cdecl LuaProp_Marker_GetShowDistance(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 2: {
        bool v = GetMinimapMarkerManager()->GetTargetMarkerShowDistance(ud->m_id);
        lua_pushboolean(L, v);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00664190
int32_t __cdecl LuaProp_Marker_GetZapBackPrompt(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 2: {
        bool v = GetMinimapMarkerManager()->GetTargetMarkerZapBackPrompt(ud->m_id);
        lua_pushboolean(L, v);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00664260
int32_t __cdecl LuaProp_Marker_GetZapBackPromptAboveCar(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 2: {
        bool v = GetMinimapMarkerManager()->GetTargetMarkerZapBackPromptAboveCar(ud->m_id);
        lua_pushboolean(L, v);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00664420 SIZE 0x10C
int32_t __cdecl LuaProp_Marker_SetAnimationType(lua_State *L) {
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    if (lua_isstring(L, 2) != 0) {
        const char *str = lua_tolstring(L, 2, 0);
        int32_t animType = g_MarkerAnimTypeEnums.StringToInt(L, str);
        switch (ud->m_type) {
        case 0:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetMinimapMarkerAnimationType(ud->m_id, animType);
            break;
        case 1:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetWorldMarkerAnimationType(ud->m_id, animType);
            break;
        case 2:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetTargetMarkerAnimationType(ud->m_id, animType, -1.0f);
            break;
        case 3:
            Engine_GetSlot(0x1D9).As<MinimapMarkerManager>()->SetShiftMarkerAnimationType(ud->m_id, animType, -1.0f);
            break;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00664650
int32_t __cdecl LuaProp_Marker_GetAttachedText(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 2: {
        const char *text = GetMinimapMarkerManager()->GetTargetMarkerText(ud->m_id);
        lua_pushstring(L, text);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00666ED0
int32_t __cdecl LuaProp_Marker_GetUValue(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 1: {
        float u = GetMinimapMarkerManager()->GetWorldMarkerUValue(ud->m_id);
        lua_pushnumber(L, u);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00666FA0
int32_t __cdecl LuaProp_Marker_GetVValue(lua_State *L) {
    int32_t ret = 0;
    MarkerUserdata *ud = reinterpret_cast<MarkerUserdata *>(lua_touserdata(L, 1));
    switch (ud->m_type) {
    case 1: {
        float v = GetMinimapMarkerManager()->GetWorldMarkerVValue(ud->m_id);
        lua_pushnumber(L, v);
        ret = 1;
        break;
    }
    }
    return ret;
}

// FUNCTION: DRIVER 0x00667860
void MarkerLuaModuleBinding::InitMetadata(lua_State *L) {
    InitTables(L, ModuleNameBuf("Marker"), s_methodsReg, s_propertiesReg, s_instancePropertiesReg, 0);
    g_MarkerTypeEnums.Register(L, g_MarkerTypeEnumEntries);
    g_MarkerIconEnums.Register(L, g_MarkerIconEnumEntries);
    g_MarkerAnimTypeEnums.Register(L, g_MarkerAnimTypeEnumEntries);
    g_MarkerRadiusEnums.Register(L, g_MarkerRadiusEnumEntries);
    g_MarkerEventEnums.Register(L, g_MarkerEventEnumEntries);
}

// ===========================================================================
// ScorePromptLuaModule
// ===========================================================================

// FUNCTION: DRIVER 0x00667920
ScorePromptLuaModule::ScorePromptLuaModule() {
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

// FUNCTION: DRIVER 0x00667B40
void ScorePromptLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00667DF0
void ScorePromptLuaModuleBinding::InitMetadata(lua_State *L) {
    m_moduleName = ModuleNameBuf("scoreprompt");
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

// FUNCTION: DRIVER 0x00667E90
ScorePromptLuaModule *ScorePromptLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->ScorePromptLuaModule::~ScorePromptLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

ScorePromptLuaModule::~ScorePromptLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// ===========================================================================
// PropSystemLuaModule & PropSystem helpers/wrappers
// ===========================================================================

// FUNCTION: DRIVER 0x00667F10
PropSystemLuaModule::PropSystemLuaModule() {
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

// FUNCTION: DRIVER 0x00668130
void PropSystemLuaModule::UnbindFromLua(lua_State *L) {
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

// FUNCTION: DRIVER 0x00668190
PropSystemLuaModule *PropSystemLuaModule::ScalarDeletingDtor(uint8_t flags) {
    this->PropSystemLuaModule::~PropSystemLuaModule();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

PropSystemLuaModule::~PropSystemLuaModule() {
    GetEngine()->m_luaScriptBindingManager->RemoveModule(this);
}

// FUNCTION: DRIVER 0x006681E0
RuntimePropHandle PropSystem::GetRuntimeProp(uint32_t packedId) {
    uint32_t gen = packedId / 70u;
    RuntimeProp *prop = &m_runtimePropPool[packedId % 70u];
    if (prop != 0 &&
        (reinterpret_cast<uint32_t>(prop) - reinterpret_cast<uint32_t>(m_runtimePropPool)) % sizeof(RuntimeProp) == 0 &&
        static_cast<uint32_t>(prop->m_generation) == gen &&
        gen != 0xFFFFFFFFu) {
        return RuntimePropHandle(prop, gen);
    }
    return g_InvalidPropHandle;
}

// FUNCTION: DRIVER 0x00668260
Mat44fEx RuntimePropTransformAccessor::GetTransformCopy(RuntimePropHandle handle) {
    return handle.m_prop->GetTransformReturnOut();
}

// FUNCTION: DRIVER 0x00668500 SIZE 0x49
__declspec(noinline) PropModelLookupRange *PropModelLookupMap::EqualRange(PropModelLookupRange *out, const uint32_t &key) {
    PropModelLookupLink *first = m_sentinel.next;
    PropModelLookupLink *end = &m_sentinel;
    while (first != end && first->Entry().m_key < key) {
        first = first->next;
    }
    PropModelLookupLink *second = first;
    while (second != end && !(key < second->Entry().m_key)) {
        second = second->next;
    }
    out->first = first;
    out->second = second;
    return out;
}

// FUNCTION: DRIVER 0x00668550
uint64_t &PropModelLookupMap::FindOrInsert(const uint32_t &key) {
    // VC9 uses the same 16-byte stack slot for the range and the new entry.
    union {
        PropModelLookupRange range;
        PropModelLookupEntry entry;
    } slot;
    new (&slot.range) PropModelLookupRange;
    EqualRange(&slot.range, key);
    PropModelLookupLink *pos = slot.range.first;
    if (pos != slot.range.second) {
        return pos->Entry().m_modelUid;
    }
    new (&slot.entry) PropModelLookupEntry;
    slot.entry.m_key = key;
    slot.entry.m_modelUid = 0;
    PropModelLookupNode *node = Pool24_Alloc(slot.entry);
    PropModelLookupLink *prev = pos->prev;
    node->next = pos;
    node->prev = prev;
    pos->prev = node;
    prev->next = node;
    return node->entry.m_modelUid;
}

// FUNCTION: DRIVER 0x00668810
int32_t __cdecl LuaWrap_PropSystem_DisablePropTypes(lua_State *L) {
    uint64_t modelUid = 0xFFFFFFFFFFFFFFFFULL;
    if (lua_type(L, 1) == LUA_TTABLE) {
        lua_pushnil(L);
        while (lua_next(L, 1) != 0) {
            if (lua_type(L, 1) == LUA_TTABLE) {
                Lua_GetHexUint64Field(L, "modelUID", &modelUid);
                GetPropSystem().ptr->DisablePropTypes(modelUid);
            }
            lua_pop(L, 1);
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00668A10
int32_t __cdecl LuaWrap_PropSystem_SmashRuntimeProp(lua_State *L) {
    RuntimePropHandle *handle = reinterpret_cast<RuntimePropHandle *>(luaL_checkudata(L, 1, "propManager.propHandle"));
    RuntimePropSmashContext ctx;
    ctx.m_forceSmash = 1;
    ctx.m_handle = *handle;
    if (lua_isuserdata(L, 2) != 0) {
        LuaVec4f vec;
        memcpy(&ctx.m_hitPos, Lua_ToVector(&vec, L, 2), sizeof(ctx.m_hitPos));
    }
    GetPropSystem().ptr->SmashRuntimeProp(&ctx);
    return 0;
}

// FUNCTION: DRIVER 0x00668AC0
int32_t __cdecl LuaWrap_PropSystem_SmashStaticProp(lua_State *L) {
    if (lua_isnumber(L, 1) != 0 && lua_isnumber(L, 2) != 0) {
        uint32_t propIndex = static_cast<uint32_t>(lua_tonumber(L, 1));
        uint32_t sectorId = static_cast<uint32_t>(lua_tonumber(L, 2));
        StaticPropSmashContext ctx(0);
        Engine *eng = *reinterpret_cast<Engine * volatile *>(&g_Engine);
        if (eng == 0) {
            eng = Engine_GetSingleton();
            g_Engine = eng;
        }
        ctx.m_handle.m_sector = eng->m_worldSectorPool->FindSectorById(sectorId);
        ctx.m_handle.m_propIndex = propIndex;
        ctx.m_forceSmash = 1;
        eng->m_propSystem->SmashStaticProp(&ctx);
    }
    return 0;
}

// PC 1.04 zero-filled storage.
LuaEnumTable g_MarkerTypeEnums = {}; // 0x0123B960
LuaEnumTable g_MarkerIconEnums = {}; // 0x0123B968
LuaEnumTable g_MarkerAnimTypeEnums = {}; // 0x0123B970

LuaEnumTable g_MarkerRadiusEnums = {}; // 0x0123B980

LuaEnumTable g_MarkerEventEnums = {}; // 0x0123B988

const char *ZapHighlightLuaModule::s_aliasName;              // 0x0123B64C
const char *GamerTagLuaModule::s_aliasName;                  // 0x0123B6E8
const char *MarkerLuaModule::s_aliasName;                    // 0x0123B824
const char *ScorePromptLuaModule::s_aliasName;               // 0x0123B994
const char *PropSystemLuaModule::s_aliasName;                // 0x0123BAD4
