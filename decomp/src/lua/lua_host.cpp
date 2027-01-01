#include "lua/LuaControllerManager.h"
#include "lua/LuaHost.h"

// 0x012536AC: zero-initialized heap manager pointer.
MspaceTable *g_HeapManager;

// FUNCTION: DRIVER 0x005E4630
void CityState::SetModePreset(int32_t mode) {
    if (mode == 1) {
        int32_t viewport = GetLuaEngineSingleton()->m_shiftRenderOwner->GetActiveViewportIndexClamped();
        ZapLevel level = GetLuaEngineSingleton()->m_zapControllers[viewport].m_zapState.GetCurrentLevel();
        m_modePreset = g_CityStateZapLevelPresets[level.value];
        m_field190 = 0.0f;
        return;
    }
    m_modePreset = g_CityStateModePresets[mode];
    m_field190 = 0.0f;
}

// FUNCTION: DRIVER 0x005E4700
bool __cdecl Lua_IsGlobalNil(const char *name) {
    lua_getfield(g_lua_State, LUA_GLOBALSINDEX, name);
    bool isNil = (lua_type(g_lua_State, -1) == LUA_TNIL);
    lua_pop(g_lua_State, 1);
    return isNil;
}

// FUNCTION: DRIVER 0x005E4750
const char *__cdecl Lua_GetEmptyStringStub() {
    return "";
}

// FUNCTION: DRIVER 0x005E4760
int32_t __cdecl Lua_PCall(lua_State *L, int nargs, int nresults, int unusedFlag) {
    lua_pcall(L, nargs, nresults, 0);
    return 0;
}

// FUNCTION: DRIVER 0x005E4A70
void __cdecl StepLua(bool paused) {
    if (g_lua_State != 0 && !paused) {
        lua_settop(g_lua_State, 0);
        CallLuaFunction("updateLuaUserFunctions", ">");
        LuaUpdateHook_Step();
        LuaController_Step();
    }
}

// FUNCTION: DRIVER 0x005E4B30
void __cdecl Lua_ReportTopError(lua_State *L) {
    const char *msg = lua_tostring(L, -1);
    if (msg == 0) {
        msg = "Unknown Lua Error";
    }
    GetLogOutputService().ptr->ReportFatalError("%s\n%s", msg, "");
}

// FUNCTION: DRIVER 0x005E4B80
void __cdecl Lua_ReportFormattedError(lua_State *L, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    Game_Vsnprintf(g_LuaErrorFormatBuffer, 0x100, fmt, args);
    va_end(args);
    lua_pushstring(L, g_LuaErrorFormatBuffer);
    Lua_ReportTopError(L);
}

// FUNCTION: DRIVER 0x005E4BF0
void __cdecl LuaHeap_InitArena() {
    if (g_lua_State == 0) {
        g_HeapManager->CreateSlot(0xA00000, 3, 0);
        ClassFactoryHandle h = ClassFactory_CreateService(0x48);
        ScriptLoaderService *loader = static_cast<ScriptLoaderService *>(h.m_ptr);
        GetLuaEngineSingleton()->m_scriptLoaderService = loader;
        loader->OnInitStub();
        GetScriptLoaderService().ptr->OpenScriptPackage("Media\\ScriptsLuaScripts.fchunk", false);
    }
}

// FUNCTION: DRIVER 0x005E7C90
FILE *__cdecl LuaIO_FOpen(const char *path, const char *mode) {
    FilesystemIOService *fs = GetLuaEngineSingleton()->m_filesystemIOService;
    uint32_t modeFlags = (strstr(mode, "w") != 0 || strstr(mode, "a") != 0 || strstr(mode, "+") != 0) ? 1 : 0;
    char resolved[1028];
    if (fs->ResolvePath(path, modeFlags, resolved)) {
        return fopen(resolved, mode);
    }
    return 0;
}

// FUNCTION: DRIVER 0x005E7D30
void __cdecl Lua_ReportGlobalError() {
    const char *msg = lua_tostring(g_lua_State, -1);
    if (msg == 0) {
        msg = "Unknown Lua Error";
    }
    GetLogOutputService().ptr->ReportFatalError("%s\n%s", msg, "");
}

// FUNCTION: DRIVER 0x005E7D80
bool __cdecl Lua_InitState() {
    if (g_lua_State == 0) {
        if (GetLuaEngineSingleton()->m_scriptLoaderService->IsPackageLoaded()) {
            g_lua_State = lua_newstate(Game_LuaAlloc, 0);
            luaL_openlibs(g_lua_State);
            Lua_RegisterPrint(g_lua_State);
            lua_pushstring(g_lua_State, "COM:");
            lua_setfield(g_lua_State, LUA_GLOBALSINDEX, "MediaPath");
            OpenScriptLoader(g_lua_State);
            if (ScriptLoader_DoFile(g_lua_State, "COM:luaScripts\\loadFiles.lua") != 0) {
                Lua_ReportFormattedError(g_lua_State, "Cannot run file: luaScripts\\loadFiles.lua");
            }
            Lua_RegisterAllLibraries();
        } else {
            return false;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x005E7E40
void __cdecl DeleteLuaState() {
    if (g_lua_State == 0) {
        ScriptLoaderService *loader = GetLuaEngineSingleton()->m_scriptLoaderService;
        if (loader != 0) {
            loader->CloseScriptPackage();
            Engine_DestroyServiceSlot(0x48);
        }
    } else {
        Lua_UnregisterAllLibraries();
        lua_close(g_lua_State);
        g_HeapManager->DestroySlot(3);
        g_lua_State = 0;
        GetLuaEngineSingleton()->m_scriptLoaderService->CloseScriptPackage();
        Engine_DestroyServiceSlot(0x48);
    }
}

// FUNCTION: DRIVER 0x005E7ED0
void __cdecl Engine_DestroyLuaBindingManagerSlot(int32_t slotIndex) {
    LuaBindingManager *mgr = reinterpret_cast<LuaBindingManager *>(GetLuaEngineSingleton()->m_serviceSlots[slotIndex]);
    int32_t classId = ClassFactory_ClassOf(mgr);
    if (classId != 0x5B) {
        mgr->~LuaBindingManager();
        ClassFactory_FreeObject(classId, mgr);
    } else {
        if (mgr != 0) {
            mgr->~LuaBindingManager();
            GameAllocator_Free(mgr);
        }
    }
    GetLuaEngineSingleton()->m_serviceSlots[slotIndex] = 0;
}

// FUNCTION: DRIVER 0x005E7FA0
bool __cdecl Lua_GetFloatField(lua_State *L, const char *key, float *out, int tableIdx) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, tableIdx);
    if (lua_isnumber(L, -1) != 0) {
        *out = lua_tonumber(L, -1);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8050
bool __cdecl Lua_GetFloatFieldByUpvalue(lua_State *L, int upvalueIdx, float *out, int tableIdx) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    bool found = false;
    lua_gettable(L, tableIdx);
    if (lua_isnumber(L, -1) != 0) {
        *out = lua_tonumber(L, -1);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8100
bool __cdecl Lua_GetBoolField(lua_State *L, const char *key, bool *out) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, -2);
    if (lua_type(L, -1) == LUA_TBOOLEAN) {
        *out = lua_toboolean(L, -1) != 0;
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8160
bool __cdecl Lua_GetBoolFieldByUpvalue(lua_State *L, int upvalueIdx, bool *out) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    bool found = false;
    lua_gettable(L, -2);
    if (lua_type(L, -1) == LUA_TBOOLEAN) {
        *out = lua_toboolean(L, -1) != 0;
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8210
bool __cdecl Lua_GetIntField(lua_State *L, const char *key, int32_t *out, int tableIdx) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, tableIdx);
    if (lua_isnumber(L, -1) != 0) {
        *out = static_cast<int32_t>(lua_tonumber(L, -1));
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E82A0
bool __cdecl Lua_GetIntFieldByUpvalue(lua_State *L, int upvalueIdx, int32_t *out, int tableIdx) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    bool found = false;
    lua_gettable(L, tableIdx);
    if (lua_isnumber(L, -1) != 0) {
        *out = static_cast<int32_t>(lua_tonumber(L, -1));
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8300
bool __cdecl Lua_GetUintFieldFromStackKey(lua_State *L, uint32_t *out) {
    bool found = false;
    lua_gettable(L, -2);
    if (lua_isnumber(L, -1) != 0) {
        *out = static_cast<uint32_t>(lua_tonumber(L, -1));
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8370
bool __cdecl Lua_GetUintField(lua_State *L, const char *key, uint32_t *out) {
    lua_pushstring(L, key);
    return Lua_GetUintFieldFromStackKey(L, out);
}

// FUNCTION: DRIVER 0x005E8410
bool __cdecl Lua_GetHexUint64Field(lua_State *L, const char *key, uint64_t *out) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, -2);
    if (lua_isstring(L, -1) != 0) {
        const char *str = lua_tostring(L, -1);
        sscanf(str, "%llx", out);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E84D0
bool __cdecl Lua_GetFunctionRefFromStackKey(lua_State *L, const void **outPtr, int32_t *outRef) {
    bool found = false;
    lua_gettable(L, -2);
    if (lua_type(L, -1) == LUA_TFUNCTION) {
        *outPtr = lua_topointer(L, -1);
        lua_pushvalue(L, -1);
        *outRef = luaL_ref(L, LUA_REGISTRYINDEX);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8530
bool __cdecl Lua_GetFunctionRefField(lua_State *L, const char *key, const void **outPtr, int32_t *outRef) {
    lua_pushstring(L, key);
    return Lua_GetFunctionRefFromStackKey(L, outPtr, outRef);
}

// FUNCTION: DRIVER 0x005E85E0
bool __cdecl Lua_GetStringField(lua_State *L, const char *key, const char **out) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, -2);
    if (lua_isstring(L, -1) != 0) {
        *out = lua_tostring(L, -1);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8630
bool __cdecl Lua_GetStringFieldByUpvalue(lua_State *L, int upvalueIdx, const char **out) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    bool found = false;
    lua_gettable(L, -2);
    if (lua_isstring(L, -1) != 0) {
        *out = lua_tostring(L, -1);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8690
bool __cdecl Lua_CopyStringFieldFromStackKey(lua_State *L, char *outBuf) {
    bool result = false;
    lua_gettable(L, -2);
    if (lua_isstring(L, -1) != 0) {
        strcpy(outBuf, lua_tostring(L, -1));
        result = true;
    }
    lua_pop(L, 1);
    return result;
}

// FUNCTION: DRIVER 0x005E86E0
bool __cdecl Lua_CopyStringField(lua_State *L, const char *key, char *outBuf) {
    lua_pushstring(L, key);
    return Lua_CopyStringFieldFromStackKey(L, outBuf);
}

// FUNCTION: DRIVER 0x005E8780
bool __cdecl Lua_GetUserdataField(lua_State *L, const char *key, void **out) {
    lua_pushstring(L, key);
    bool found = false;
    lua_gettable(L, -2);
    if (lua_isuserdata(L, -1) != 0) {
        *out = lua_touserdata(L, -1);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8830
bool __cdecl Lua_PushField(lua_State *L, const char *key, int tableIdx) {
    lua_pushstring(L, key);
    lua_gettable(L, tableIdx);
    bool found = (lua_type(L, -1) != LUA_TNIL);
    if (!found) {
        lua_pop(L, 1);
    }
    return found;
}

// FUNCTION: DRIVER 0x005E8870
bool __cdecl Lua_PushFieldByUpvalue(lua_State *L, int upvalueIdx) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    lua_gettable(L, -2);
    bool found = (lua_type(L, -1) != LUA_TNIL);
    if (!found) {
        lua_pop(L, 1);
    }
    return found;
}

// FUNCTION: DRIVER 0x005E88C0
bool __cdecl Lua_PushIndexField(lua_State *L, int index) {
    lua_pushnumber(L, static_cast<float>(index));
    lua_gettable(L, -2);
    bool found = (lua_type(L, -1) != LUA_TNIL);
    if (!found) {
        lua_pop(L, 1);
    }
    return found;
}

// FUNCTION: DRIVER 0x005E8910
bool __cdecl Lua_PushGlobalTableFunction(lua_State *L, const char *tableName, const char *funcName) {
    lua_getfield(L, LUA_GLOBALSINDEX, tableName);
    if (lua_type(L, -1) != LUA_TTABLE) {
        lua_pop(L, 1);
        return false;
    }
    lua_getfield(L, -1, funcName);
    if (lua_type(L, -1) != LUA_TFUNCTION) {
        lua_pop(L, 2);
        return false;
    }
    lua_replace(L, -2);
    return true;
}

// FUNCTION: DRIVER 0x005E8A60
void __cdecl Lua_PushVector(lua_State *L, const Vec4f &vec) {
    LuaVec4f v;
    v.x = vec.x;
    v.y = vec.y;
    v.z = vec.z;
    v.w = vec.w;
    lua_pushvector(L, &v);
}

// FUNCTION: DRIVER 0x005E8AB0
void __cdecl Lua_SetVectorAtIndex(lua_State *L, int idx, const Vec4f &vec) {
    float v[4];
    v[0] = vec.x;
    v[1] = vec.y;
    v[2] = vec.z;
    v[3] = vec.w;
    lua_setvector(L, idx, v);
}

// FUNCTION: DRIVER 0x005E8B00
LuaMat44f *__cdecl Lua_ToMatrixTransposed(LuaMat44f *out, lua_State *L, int idx) {
    float m[16];
    lua_tomatrix(L, idx, m);
    Mat4_ConstructFrom16Floats(
        out,
        m[0], m[4], m[8],  m[12],
        m[1], m[5], m[9],  m[13],
        m[2], m[6], m[10], m[14],
        m[3], m[7], m[11], m[15]);
    return out;
}

// FUNCTION: DRIVER 0x005E8BC0
void __cdecl Lua_PushMatrix(lua_State *L, const Mat44f &mat) {
    float m[16];
    m[0]  = mat.row0.x; m[1]  = mat.row0.y; m[2]  = mat.row0.z; m[3]  = mat.row0.w;
    m[4]  = mat.row1.x; m[5]  = mat.row1.y; m[6]  = mat.row1.z; m[7]  = mat.row1.w;
    m[8]  = mat.row2.x; m[9]  = mat.row2.y; m[10] = mat.row2.z; m[11] = mat.row2.w;
    m[12] = mat.row3.x; m[13] = mat.row3.y; m[14] = mat.row3.z; m[15] = mat.row3.w;
    lua_pushmatrix(L, m);
}

// FUNCTION: DRIVER 0x005E8C90
void __cdecl Lua_SetMatrixAtIndex(lua_State *L, int idx, const LuaMat44f &mat) {
    float m[16];
    m[0]  = mat.row0.x; m[1]  = mat.row0.y; m[2]  = mat.row0.z; m[3]  = mat.row0.w;
    m[4]  = mat.row1.x; m[5]  = mat.row1.y; m[6]  = mat.row1.z; m[7]  = mat.row1.w;
    m[8]  = mat.row2.x; m[9]  = mat.row2.y; m[10] = mat.row2.z; m[11] = mat.row2.w;
    m[12] = mat.row3.x; m[13] = mat.row3.y; m[14] = mat.row3.z; m[15] = mat.row3.w;
    lua_setmatrix(L, idx, m);
}

// FUNCTION: DRIVER 0x005E8D60
bool __cdecl Lua_GetVectorFieldFromStackKey(lua_State *L, LuaVec4f *out, int tableIdx) {
    bool found = false;
    lua_gettable(L, tableIdx);
    if (lua_isvector(L, -1) != 0) {
        LuaVec4f v;
        lua_tovector(L, -1, &v);
        *out = LuaVec4f(v.x, v.y, v.z, v.w);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8E00
bool __cdecl Lua_GetVectorField(lua_State *L, const char *key, LuaVec4f *out, int tableIdx) {
    lua_pushstring(L, key);
    return Lua_GetVectorFieldFromStackKey(L, out, tableIdx);
}

// FUNCTION: DRIVER 0x005E8E80
bool __cdecl Lua_GetVectorFieldByUpvalue(lua_State *L, int upvalueIdx, LuaVec4f *out, int tableIdx) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    return Lua_GetVectorFieldFromStackKey(L, out, tableIdx);
}

// FUNCTION: DRIVER 0x005E8EB0
bool __cdecl Lua_GetMatrixFieldFromStackKey(lua_State *L, LuaMat44f *out) {
    bool found = false;
    lua_gettable(L, -2);
    if (lua_ismatrix(L, -1) != 0) {
        float m[16];
        lua_tomatrix(L, -1, m);
        out->SetTransposedScalars(
            m[0],  m[1],  m[2],  m[3],
            m[4],  m[5],  m[6],  m[7],
            m[8],  m[9],  m[10], m[11],
            m[12], m[13], m[14], m[15]);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E8F90
bool __cdecl Lua_GetMatrixField(lua_State *L, const char *key, LuaMat44f *out) {
    lua_pushstring(L, key);
    return Lua_GetMatrixFieldFromStackKey(L, out);
}

// FUNCTION: DRIVER 0x005E8FE0
bool __cdecl Lua_GetMatrixFieldTransposedFromStackKey(lua_State *L, LuaMat44f *out) {
    bool found = false;
    lua_gettable(L, -2);
    if (lua_ismatrix(L, -1) != 0) {
        float m[16];
        lua_tomatrix(L, -1, m);
        out->SetTransposedScalars(
            m[0], m[4], m[8],  m[12],
            m[1], m[5], m[9],  m[13],
            m[2], m[6], m[10], m[14],
            m[3], m[7], m[11], m[15]);
        found = true;
    }
    lua_pop(L, 1);
    return found;
}

// FUNCTION: DRIVER 0x005E90E0
bool __cdecl Lua_GetMatrixFieldTransposedByUpvalue(lua_State *L, int upvalueIdx, LuaMat44f *out) {
    lua_pushvalue(L, lua_upvalueindex(upvalueIdx));
    return Lua_GetMatrixFieldTransposedFromStackKey(L, out);
}

// FUNCTION: DRIVER 0x005E9110
LuaVec4f *__cdecl Lua_ToVector(LuaVec4f *out, lua_State *L, int idx) {
    LuaVec4f v;
    lua_tovector(L, idx, &v);
    *out = LuaVec4f(v.x, v.y, v.z, v.w);
    return out;
}

// FUNCTION: DRIVER 0x005E9190
__declspec(noinline) void __cdecl Lua_RegisterPrint(lua_State *L) {
    lua_pushcclosure(L, Lua_PrintCallback, 0);
    lua_setfield(L, LUA_GLOBALSINDEX, "print");
}

// PC 1.04 zero-filled storage.
char g_LuaErrorFormatBuffer[256] = {}; // 0x0122B540

// PC 1.04, 0x0122B498. Populated during Lua startup.
lua_State *g_lua_State = 0;

uint32_t g_CityStateModePresets[7] = {}; // 0x0122B47C

// FUNCTION: DRIVER 0x0065BED0 SIZE 103
int __cdecl LuaWrap_zapcontroller_SetZapSelectionHeightOffset(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    float value = lua_tonumber(L, 1);
    GetLuaEngineSingleton()->m_zapControllers[player].SetZapSelectionHeightOffset(value);
    return 0;
}

// FUNCTION: DRIVER 0x0065BF40 SIZE 103
int __cdecl LuaWrap_zapcontroller_SetZapSelectionMissileZapScale(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    float value = lua_tonumber(L, 1);
    GetLuaEngineSingleton()->m_zapControllers[player].SetLevelOneReticleScale(value);
    return 0;
}

// FUNCTION: DRIVER 0x0065BFB0 SIZE 103
int __cdecl LuaWrap_zapcontroller_SetZapSelectionAerialLowScale(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    float value = lua_tonumber(L, 1);
    GetLuaEngineSingleton()->m_zapControllers[player].SetLevelTwoReticleScale(value);
    return 0;
}

// FUNCTION: DRIVER 0x0065C020 SIZE 103
int __cdecl LuaWrap_zapcontroller_SetZapSelectionAerialMidScale(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    float value = lua_tonumber(L, 1);
    GetLuaEngineSingleton()->m_zapControllers[player].SetLevelThreeReticleScale(value);
    return 0;
}

// FUNCTION: DRIVER 0x0060D9D0
int __cdecl lua_pad_inputClear(lua_State *L) {
    if (lua_gettop(L) == 1) {
        g_LuaControllerManager->ClearAllPadStateStacks();
        return 0;
    }
    int32_t padIdx = lua_tointeger(L, 2);
    g_LuaControllerManager->ClearPadStateStack(padIdx);
    return 0;
}
