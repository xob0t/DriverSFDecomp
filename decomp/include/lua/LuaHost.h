#ifndef DSF_SPIKE_LUA_HOST_H
#define DSF_SPIKE_LUA_HOST_H

#include "dsf_decomp.h"
#include "zap/PlayerZapController.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

struct lua_State;

typedef void *(__cdecl *lua_Alloc)(void *ud, void *ptr, size_t osize, size_t nsize);
typedef int (__cdecl *lua_CFunction)(lua_State *L);

enum {
    LUA_REGISTRYINDEX = -10000,
    LUA_ENVIRONINDEX  = -10001,
    LUA_GLOBALSINDEX  = -10002,

    LUA_TNIL          = 0,
    LUA_TBOOLEAN      = 1,
    LUA_TTABLE        = 5,
    LUA_TFUNCTION     = 6
};

#define lua_upvalueindex(i) (LUA_GLOBALSINDEX - (i))
#define lua_pop(L, n)       lua_settop((L), -(n) - 1)
#define lua_tostring(L, i)  lua_tolstring((L), (i), 0)

template <typename T>
struct ServiceSlotRef {
    T *ptr;
};

struct ServiceHandle {
    void *ptr;
    ServiceHandle() {}
    ServiceHandle(void *p) : ptr(p) {}
    ServiceHandle(const ServiceHandle &other) : ptr(other.ptr) {}
};

class LogOutputService {
public:
    void __cdecl ReportFatalError(const char *fmt, ...);
};

class ShiftRenderOwner {
public:
    int32_t GetActiveViewportIndexClamped();
};

class FilesystemIOService {
public:
    bool ResolvePath(const char *virtualPath, uint32_t modeFlags, char *outPath);
};

class ScriptLoaderService {
public:
    virtual void vslot0() = 0;
    virtual bool IsPackageLoaded() = 0; // +0x04

    void OnInitStub();
    int32_t OpenScriptPackage(const char *path, bool useSpoolBuffer);
    void CloseScriptPackage();
};

class MspaceTable {
public:
    bool CreateSlot(uint32_t capacity, int32_t slotIndex, bool threadSafe);
    void DestroySlot(int32_t slotIndex);
};

class LuaBindingManager {
public:
    ~LuaBindingManager();
};

class LuaEngine {
public:
    union {
        void *m_serviceSlots[0x1A0];
        struct {
            FilesystemIOService *m_filesystemIOService;  // +0x000
            uint8_t              m_pad_004[0x10];
            ShiftRenderOwner    *m_shiftRenderOwner;     // +0x014
            uint8_t              m_pad_018[0x20];
            LogOutputService    *m_logOutputService;     // +0x038
            uint8_t              m_pad_03C[0xE4];
            ScriptLoaderService *m_scriptLoaderService;  // +0x120
            uint8_t              m_pad_124[0x554];
            PlayerZapController *m_zapControllers;       // +0x678
        };
    };
};

DSF_DECOMP_STATIC_ASSERT(offsetof(LuaEngine, m_filesystemIOService) == 0x000, eng_fsio);
DSF_DECOMP_STATIC_ASSERT(offsetof(LuaEngine, m_shiftRenderOwner) == 0x014, eng_shift);
DSF_DECOMP_STATIC_ASSERT(offsetof(LuaEngine, m_logOutputService) == 0x038, eng_log);
DSF_DECOMP_STATIC_ASSERT(offsetof(LuaEngine, m_scriptLoaderService) == 0x120, eng_scriptloader);
DSF_DECOMP_STATIC_ASSERT(offsetof(LuaEngine, m_zapControllers) == 0x678, eng_zap);

class CityState {
public:
    uint8_t  m_pad_000[0x190];
    float    m_field190;       // +0x190
    uint8_t  m_pad_194[0x0C];
    uint32_t m_modePreset;     // +0x1A0

    void SetModePreset(int32_t mode);
};

DSF_DECOMP_STATIC_ASSERT(offsetof(CityState, m_field190) == 0x190, city_190);
DSF_DECOMP_STATIC_ASSERT(offsetof(CityState, m_modePreset) == 0x1A0, city_1a0);

struct LuaVec4f {
    float x;
    float y;
    float z;
    float w;

    LuaVec4f() {}
    LuaVec4f(float px, float py, float pz, float pw) {
        x = px;
        y = py;
        z = pz;
        w = pw;
    }
};

class LuaMat44f {
public:
    Vec4f row0;
    Vec4f row1;
    Vec4f row2;
    Vec4f row3;

    void SetTransposedScalars(
        float m00, float m01, float m02, float m03,
        float m10, float m11, float m12, float m13,
        float m20, float m21, float m22, float m23,
        float m30, float m31, float m32, float m33);
};

extern LuaMat44f *__cdecl Mat4_ConstructFrom16Floats(
    LuaMat44f *out,
    float m00, float m01, float m02, float m03,
    float m10, float m11, float m12, float m13,
    float m20, float m21, float m22, float m23,
    float m30, float m31, float m32, float m33);

// Engine globals
extern LuaEngine   *g_EngineSingleton;
extern lua_State   *g_lua_State;
extern MspaceTable *g_HeapManager;
extern const char   g_EmptyString[];
extern const char   g_LuaMediaPathDefault[];
extern char         g_LuaErrorFormatBuffer[256];
extern uint32_t     g_CityStateZapLevelPresets[9];
extern uint32_t     g_CityStateModePresets[7];

// Engine extern functions
extern LuaEngine *__cdecl Engine_GetSingleton();
extern int32_t __cdecl Game_Vsnprintf(char *buf, size_t bufSize, const char *fmt, va_list args);
extern ServiceHandle __cdecl ClassFactory_CreateService(uint32_t classId);
extern int32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(int32_t classId, void *obj);
extern void __cdecl Engine_DestroyServiceSlot(int32_t slotId);
extern void __cdecl CallLuaFunction(const char *fn, const char *sig, ...);
extern void __cdecl LuaUpdateHook_Step();
extern void __cdecl LuaController_Step();
extern void *__cdecl Game_LuaAlloc(void *ud, void *ptr, size_t osize, size_t nsize);
extern void __cdecl OpenScriptLoader(lua_State *L);
extern int32_t __cdecl ScriptLoader_DoFile(lua_State *L, const char *filename);
extern void __cdecl Lua_RegisterAllLibraries();
extern void __cdecl Lua_UnregisterAllLibraries();
extern int __cdecl Lua_PrintCallback(lua_State *L);

// Lua C API & Reflections vector/matrix extensions
extern "C" {
    lua_State *__cdecl lua_newstate(lua_Alloc f, void *ud);
    void __cdecl lua_close(lua_State *L);
    void __cdecl luaL_openlibs(lua_State *L);
    void __cdecl lua_settop(lua_State *L, int idx);
    void __cdecl lua_pushvalue(lua_State *L, int idx);
    void __cdecl lua_remove(lua_State *L, int idx);
    int __cdecl lua_type(lua_State *L, int idx);
    int __cdecl lua_isnumber(lua_State *L, int idx);
    int __cdecl lua_isstring(lua_State *L, int idx);
    int __cdecl lua_isuserdata(lua_State *L, int idx);
    int __cdecl lua_isvector(lua_State *L, int idx);
    int __cdecl lua_ismatrix(lua_State *L, int idx);
    float __cdecl lua_tonumber(lua_State *L, int idx);
    int __cdecl lua_toboolean(lua_State *L, int idx);
    const char *__cdecl lua_tolstring(lua_State *L, int idx, size_t *len);
    void *__cdecl lua_touserdata(lua_State *L, int idx);
    const void *__cdecl lua_topointer(lua_State *L, int idx);
    void __cdecl lua_pushnumber(lua_State *L, float n);
    void __cdecl lua_pushstring(lua_State *L, const char *s);
    void __cdecl lua_pushcclosure(lua_State *L, lua_CFunction fn, int n);
    void __cdecl lua_gettable(lua_State *L, int idx);
    void __cdecl lua_getfield(lua_State *L, int idx, const char *k);
    void __cdecl lua_setfield(lua_State *L, int idx, const char *k);
    int __cdecl lua_pcall(lua_State *L, int nargs, int nresults, int errfunc);
    int __cdecl luaL_ref(lua_State *L, int t);

    void __cdecl lua_tovector(lua_State *L, int idx, float *out);
    void __cdecl lua_tomatrix(lua_State *L, int idx, float *out);
    void __cdecl lua_pushvector(lua_State *L, const float *v);
    void __cdecl lua_pushmatrix(lua_State *L, const float *m);
    void __cdecl lua_setmatrix(lua_State *L, int idx, const float *m);
    void __cdecl lua_setvector(lua_State *L, int idx, const float *v);
}

inline LuaEngine *GetLuaEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

inline ServiceSlotRef<LogOutputService> GetLogOutputService() {
    ServiceSlotRef<LogOutputService> ref;
    ref.ptr = GetLuaEngineSingleton()->m_logOutputService;
    return ref;
}

inline ServiceSlotRef<ScriptLoaderService> GetScriptLoaderService() {
    ServiceSlotRef<ScriptLoaderService> ref;
    ref.ptr = GetLuaEngineSingleton()->m_scriptLoaderService;
    return ref;
}

// Forward declarations for TU-11 functions called across the TU
__declspec(noinline) void __cdecl Lua_RegisterPrint(lua_State *L);
bool __cdecl Lua_GetUintFieldFromStackKey(lua_State *L, uint32_t *out);
bool __cdecl Lua_GetFunctionRefFromStackKey(lua_State *L, const void **outPtr, int32_t *outRef);
bool __cdecl Lua_CopyStringFieldFromStackKey(lua_State *L, char *outBuf);
bool __cdecl Lua_GetVectorFieldFromStackKey(lua_State *L, LuaVec4f *out, int tableIdx);
bool __cdecl Lua_GetMatrixFieldFromStackKey(lua_State *L, LuaMat44f *out);
bool __cdecl Lua_GetMatrixFieldTransposedFromStackKey(lua_State *L, LuaMat44f *out);

#endif // DSF_SPIKE_LUA_HOST_H
