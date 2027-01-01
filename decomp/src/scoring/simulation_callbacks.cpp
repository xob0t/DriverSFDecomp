#include "dsf_decomp.h"
#include "common/SimulationSpeed.h"

struct lua_State;
extern lua_State *g_lua_State;
extern int32_t __cdecl Lua_PCall(lua_State *, int32_t, int32_t, int32_t);

float g_SimBaseRateScale = 1.0f; // 0x00F2D3EC
float g_SimSpeed = 1.0f;         // 0x00F2D3F0

extern void __cdecl TimeMgr_SetGlobalSimRate(float scaledRate);

// FUNCTION: DRIVER 0x0078BC00
void __cdecl ScoringLuaEvent_Dispatch() {
    Lua_PCall(g_lua_State, 1, 0, 1);
}

// FUNCTION: DRIVER 0x0079DAE0
void __cdecl Sim_SetSpeed(float speed) {
    g_SimSpeed = speed;
    TimeMgr_SetGlobalSimRate(g_SimBaseRateScale * speed);
}
