#include "scoring/ScoringSystemStunts.h"

struct lua_State;
extern "C" int __cdecl lua_isnumber(lua_State *L, int index);
extern "C" void __cdecl lua_pushnumber(lua_State *L, float value);
extern "C" float __cdecl lua_tonumber(lua_State *L, int index);
extern "C" void __cdecl lua_pushboolean(lua_State *L, int value);
extern "C" int __cdecl lua_type(lua_State *L, int index);
extern "C" int __cdecl lua_toboolean(lua_State *L, int index);

// FUNCTION: DRIVER 0x00633F50 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetNarrowGapWidth(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetWidth(0));
    return 1;
}

// FUNCTION: DRIVER 0x00633F90
int __cdecl LuaWrap_scoringSystem_SetNarrowGapWidth(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetWidth(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00633FE0 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetNarrowGap2WheelWidth(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetTwoWheelWidth(0));
    return 1;
}

// FUNCTION: DRIVER 0x00634020
int __cdecl LuaWrap_scoringSystem_SetNarrowGap2WheelWidth(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetTwoWheelWidth(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634070 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingBeginDriftAngle(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetBeginAngle(0));
    return 1;
}

// FUNCTION: DRIVER 0x006340B0
int __cdecl LuaWrap_scoringSystem_SetDriftingBeginDriftAngle(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetBeginAngle(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634100 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingEndAngle(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetEndAngle(0));
    return 1;
}

// FUNCTION: DRIVER 0x00634140
int __cdecl LuaWrap_scoringSystem_SetDriftingEndAngle(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetEndAngle(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634190 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingSpinOutAngle(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetSpinOutAngle(0));
    return 1;
}

// FUNCTION: DRIVER 0x006341D0
int __cdecl LuaWrap_scoringSystem_SetDriftingSpinOutAngle(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetSpinOutAngle(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634220 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingBeginMinSpeed(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetBeginMinSpeed(0));
    return 1;
}

// FUNCTION: DRIVER 0x00634260
int __cdecl LuaWrap_scoringSystem_SetDriftingBeginMinSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetBeginMinSpeed(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006342B0 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingEndSpeed(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetEndSpeed(0));
    return 1;
}

// FUNCTION: DRIVER 0x006342F0
int __cdecl LuaWrap_scoringSystem_SetDriftingEndSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetEndSpeed(lua_tonumber(L, 1), 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634340 SIZE 55
int __cdecl LuaWrap_scoringSystem_GetDriftingDebugGraphics(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushboolean(L, stunts->GetDebugGraphics(0));
    return 1;
}

// FUNCTION: DRIVER 0x00634380
int __cdecl LuaWrap_scoringSystem_SetDriftingDebugGraphics(lua_State *L) {
    if (lua_type(L, 1) == 1) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetDebugGraphics(lua_toboolean(L, 1) != 0, 0);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006343E0 SIZE 51
int __cdecl LuaWrap_scoringSystem_GetTrafficOvertakingMaxDistanceToTrigger(lua_State *L) {
    const volatile TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
    lua_pushnumber(L, traffic->max_distance_to_trigger);
    return 1;
}

// FUNCTION: DRIVER 0x00634420
int __cdecl LuaWrap_scoringSystem_SetTrafficOvertakingMaxDistanceToTrigger(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
        traffic->max_distance_to_trigger = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634470 SIZE 51
int __cdecl LuaWrap_scoringSystem_GetTrafficOvertakingMinDistanceToReset(lua_State *L) {
    const volatile TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
    lua_pushnumber(L, traffic->min_distance_to_reset);
    return 1;
}

// FUNCTION: DRIVER 0x006344B0
int __cdecl LuaWrap_scoringSystem_SetTrafficOvertakingMinDistanceToReset(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
        traffic->min_distance_to_reset = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634500 SIZE 51
int __cdecl LuaWrap_scoringSystem_GetTrafficOvertakingMinSpeedForOncomingTrigger(lua_State *L) {
    const volatile TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
    lua_pushnumber(L, traffic->min_speed_for_oncoming_trigger);
    return 1;
}

// FUNCTION: DRIVER 0x00634540
int __cdecl LuaWrap_scoringSystem_SetTrafficOvertakingMinSpeedForOncomingTrigger(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
        traffic->min_speed_for_oncoming_trigger = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634590 SIZE 51
int __cdecl LuaWrap_scoringSystem_GetTrafficOvertakingTriggerOffsetMultiplier(lua_State *L) {
    const volatile TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
    lua_pushnumber(L, traffic->trigger_offset_multiplier);
    return 1;
}

// FUNCTION: DRIVER 0x006345D0
int __cdecl LuaWrap_scoringSystem_SetTrafficOvertakingTriggerOffsetMultiplier(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
        traffic->trigger_offset_multiplier = lua_tonumber(L, 1);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634660
int __cdecl LuaWrap_scoringSystem_SetTrafficOvertakingFlashGraphicsOn(lua_State *L) {
    if (lua_type(L, 1) == 1) {
        TrafficOvertakingScoring *traffic = Engine::GetSingleton()->m_scoringSystemOvertaking;
        traffic->flash_graphics_on = lua_toboolean(L, 1) != 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006346B0 SIZE 53
int __cdecl LuaWrap_scoringSystem_GetJumpOffMinPlayerSpeed(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetJumpOffMinPlayerSpeed());
    return 1;
}

// FUNCTION: DRIVER 0x006346F0
int __cdecl LuaWrap_scoringSystem_SetJumpOffMinPlayerSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetJumpOffMinPlayerSpeed(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634740 SIZE 53
int __cdecl LuaWrap_scoringSystem_GetJumpOffMinRelativeSpeed(lua_State *L) {
    ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
    lua_pushnumber(L, stunts->GetJumpOffMinRelativeSpeed());
    return 1;
}

// FUNCTION: DRIVER 0x00634780
int __cdecl LuaWrap_scoringSystem_SetJumpOffMinRelativeSpeed(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetJumpOffMinRelativeSpeed(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00634830
int __cdecl LuaWrap_scoringSystem_SetEnableFeedback(lua_State *L) {
    if (lua_type(L, 1) == 1) {
        ScoringSystemStunts *stunts = Engine::GetSingleton()->m_scoringSystemStunts;
        stunts->SetEnableFeedback(lua_toboolean(L, 1) == 1);
    }
    return 0;
}

struct lua_State;
extern lua_State *g_lua_State;
extern "C" {
void __cdecl lua_getfield(lua_State *, int, const char *);
void __cdecl lua_createtable(lua_State *, int, int);
void __cdecl lua_pushstring(lua_State *, const char *);
void __cdecl lua_rawset(lua_State *, int);
}
extern int __cdecl Lua_PCall(lua_State *, int, int, int);

// FUNCTION: DRIVER 0x007876F0
void JumpScoring::NotifyAirTimeStart(int32_t player) {
    lua_getfield(g_lua_State, -10002, "scoringAirTimeStart");
    lua_pushnumber(g_lua_State, static_cast<float>(player));
    Lua_PCall(g_lua_State, 1, 0, 1);
    lua_airtime_notified = 1;
}

// FUNCTION: DRIVER 0x00787740
void JumpScoring::NotifyAirTimeEnd(int32_t player) {
    lua_getfield(g_lua_State, -10002, "scoringAirTimeEnd");
    lua_createtable(g_lua_State, 0, 0);
    lua_pushstring(g_lua_State, "localID");
    lua_pushnumber(g_lua_State, static_cast<float>(player));
    lua_rawset(g_lua_State, -3);
    lua_pushstring(g_lua_State, "Distance");
    lua_pushnumber(g_lua_State, current_distance);
    lua_rawset(g_lua_State, -3);
    Lua_PCall(g_lua_State, 1, 0, 1);
    lua_airtime_notified = 0;
}

// FUNCTION: DRIVER 0x00787800
void JumpScoring::NotifyAirTimeDistanceCallback(int32_t player) {
    lua_getfield(g_lua_State, -10002, "scoringAirTimeDistanceCallback");
    lua_createtable(g_lua_State, 0, 0);
    lua_pushstring(g_lua_State, "localID");
    lua_pushnumber(g_lua_State, static_cast<float>(player));
    lua_rawset(g_lua_State, -3);
    lua_pushstring(g_lua_State, "Distance");
    lua_pushnumber(g_lua_State, current_distance);
    lua_rawset(g_lua_State, -3);
    Lua_PCall(g_lua_State, 1, 0, 1);
}
