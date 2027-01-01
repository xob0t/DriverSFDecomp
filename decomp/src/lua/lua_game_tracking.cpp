#include "lua/LuaRaceAtlasModules.h"

// FUNCTION: DRIVER 0x00640530 SIZE 45
int __cdecl LuaWrap_GameTracking_GameStart(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("GAME_START", "PlayMode=solo", -1);
    return 0;
}

// FUNCTION: DRIVER 0x00640560 SIZE 45
int __cdecl LuaWrap_GameTracking_GameStop(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("GAME_STOP", "PlayMode=solo&IsComplete=0", -1);
    return 0;
}

// FUNCTION: DRIVER 0x00640590 SIZE 45
int __cdecl LuaWrap_GameTracking_LevelStart(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("LEVEL_START", "Context=single&LvlType=Campaign&LvlName=LvlA&LvlSequence=1&LvlDifficulty=1&IsLoad=0", 1);
    return 0;
}

// FUNCTION: DRIVER 0x006405C0 SIZE 45
int __cdecl LuaWrap_GameTracking_LevelStop(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("LEVEL_STOP", "Context=single&LvlType=Campaign&LvlName=LvlA&LvlSequence=1&LvlDifficulty=1&IsComplete=1", 1);
    return 0;
}

// FUNCTION: DRIVER 0x006405F0 SIZE 45
int __cdecl LuaWrap_GameTracking_AwardUnlock(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("AWARD_UNLOCK", "AwdName=Collector&PlayMode=solo", 1);
    return 0;
}

// FUNCTION: DRIVER 0x00640620 SIZE 45
int __cdecl LuaWrap_GameTracking_PlayerDeath(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("PLAYER_DEATH", "PlayMode=solo&Context=single&LvlName=LvlB &Reason=shot", 1);
    return 0;
}

// FUNCTION: DRIVER 0x00640650 SIZE 45
int __cdecl LuaWrap_GameTracking_ServerSessionStart(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("SERVER-SESSION_START", "SessionID=123456&IsDedicated=0", 1);
    return 0;
}

// FUNCTION: DRIVER 0x00640680 SIZE 45
int __cdecl LuaWrap_GameTracking_ServerSessionStop(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("SERVER-SESSION_STOP", "SessionID=123456", 1);
    return 0;
}

// FUNCTION: DRIVER 0x006406B0 SIZE 45
int __cdecl LuaWrap_GameTracking_ServerMatchStart(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("SERVER-MATCH_START", "SessionID=123456&Context=Internet &MPType=Adversarial&Ranked=0&MPMode=Deathmatch&Map=Tunnel&NumPlayers=2", 1);
    return 0;
}

// FUNCTION: DRIVER 0x006406E0 SIZE 45
int __cdecl LuaWrap_GameTracking_ServerMatchStop(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("SERVER-MATCH_STOP", "SessionID=123456&Context=Internet &MPType=Adversarial&Ranked=0&MPMode=Deathmatch&Map=Tunnel&NumPlayers=2", 1);
    return 0;
}

// FUNCTION: DRIVER 0x00640710 SIZE 45
int __cdecl LuaWrap_GameTracking_FPSClientStart(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("FPSCLIENT_START", "Context=Internet&MPType=Adversarial&MPMode=Deathmatch&Map=Tunnel&Class=Sniper", 1);
    return 0;
}

// FUNCTION: DRIVER 0x00640740 SIZE 45
int __cdecl LuaWrap_GameTracking_FPSClientStop(lua_State *) {
    GetEngine()->m_gameTrackingManager->SendEventTag("FPSCLIENT_STOP", "Context=Internet&MPType=Adversarial&MPMode=Deathmatch&Map=Tunnel&Class=Sniper&WonLost=Lost", 1);
    return 0;
}
