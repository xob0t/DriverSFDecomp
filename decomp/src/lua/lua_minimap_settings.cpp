#include "minimap/MinimapMspace.h"

struct lua_State;
extern "C" {
    void __cdecl lua_pushnumber(lua_State *L, float value);
    int __cdecl lua_gettop(lua_State *L);
    int __cdecl lua_tointeger(lua_State *L, int index);
    int __cdecl lua_isnumber(lua_State *L, int index);
    float __cdecl lua_tonumber(lua_State *L, int index);
    int __cdecl lua_type(lua_State *L, int index);
    int __cdecl lua_toboolean(lua_State *L, int index);
}

enum { LUA_TBOOLEAN = 1 };

// FUNCTION: DRIVER 0x006140B0 SIZE 109
int __cdecl LuaWrap_minimap_GetRotationDampeningFactor(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_rotationDampeningFactor);
    return 1;
}

// FUNCTION: DRIVER 0x00614120 SIZE 105
int __cdecl LuaWrap_minimap_SetViewportAspectRatio(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetViewportAspectRatio(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614190 SIZE 109
int __cdecl LuaWrap_minimap_GetViewportAspectRatio(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_viewportAspectRatio);
    return 1;
}

// FUNCTION: DRIVER 0x00614200 SIZE 105
int __cdecl LuaWrap_minimap_SetViewportFOV(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetViewportFOV(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614270 SIZE 109
int __cdecl LuaWrap_minimap_GetViewportFOV(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_viewportFov);
    return 1;
}

// FUNCTION: DRIVER 0x006142E0 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraHeight(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraHeight(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614350 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraHeight(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraHeight);
    return 1;
}

// FUNCTION: DRIVER 0x006143C0 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraDistanceBehind(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraDistanceBehind(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614430 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraDistanceBehind(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraDistanceBehind);
    return 1;
}

// FUNCTION: DRIVER 0x00614640 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraHeightUnexpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraHeightUnexpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006146B0 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraHeightUnexpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraHeightUnexpanded);
    return 1;
}

// FUNCTION: DRIVER 0x00614720 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraHeightExpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraHeightExpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614790 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraHeightExpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraHeightExpanded);
    return 1;
}

// FUNCTION: DRIVER 0x00614800 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraPitchUnexpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraPitchUnexpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614870 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraPitchUnexpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraPitchUnexpanded);
    return 1;
}

// FUNCTION: DRIVER 0x006148E0 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraPitchExpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraPitchExpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614950 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraPitchExpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraPitchExpanded);
    return 1;
}

// FUNCTION: DRIVER 0x006149C0 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraDistanceBehindUnexpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraDistanceBehindUnexpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614A30 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraDistanceBehindUnexpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraDistanceUnexpanded);
    return 1;
}

// FUNCTION: DRIVER 0x00614AA0 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraDistanceBehindExpanded(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraDistanceBehindExpanded(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614B10 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraDistanceBehindExpanded(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraDistanceExpanded);
    return 1;
}

// FUNCTION: DRIVER 0x00614B80 SIZE 105
int __cdecl LuaWrap_minimap_SetCameraPitch(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetCameraPitch(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614BF0 SIZE 109
int __cdecl LuaWrap_minimap_GetCameraPitch(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_cameraPitch);
    return 1;
}

// FUNCTION: DRIVER 0x00614C60 SIZE 105
int __cdecl LuaWrap_minimap_SetSpriteWidth(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetSpriteWidth(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614CD0 SIZE 109
int __cdecl LuaWrap_minimap_GetSpriteWidth(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_spriteWidth);
    return 1;
}

// FUNCTION: DRIVER 0x00614D40 SIZE 105
int __cdecl LuaWrap_minimap_SetSpriteHeight(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetSpriteHeight(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614DB0 SIZE 109
int __cdecl LuaWrap_minimap_GetSpriteHeight(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_spriteHeight);
    return 1;
}

// FUNCTION: DRIVER 0x00614E20 SIZE 105
int __cdecl LuaWrap_minimap_SetSpriteYPosition(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetSpriteYPosition(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00614E90 SIZE 109
int __cdecl LuaWrap_minimap_GetSpriteYPosition(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_spriteY);
    return 1;
}

// FUNCTION: DRIVER 0x006152E0 SIZE 111
int __cdecl LuaWrap_minimap_SetRoadOutlinesEnabled(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_type(L, 1) == LUA_TBOOLEAN) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetRoadOutlinesEnabled(lua_toboolean(L, 1) != 0, player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006153C0 SIZE 105
int __cdecl LuaWrap_minimap_SetRoadOutlineWidthInLanes(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetRoadOutlineWidthInLanes(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00615770 SIZE 111
int __cdecl LuaWrap_minimap_SetRoadDensityColoursEnabled(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_type(L, 1) == LUA_TBOOLEAN) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetRoadDensityColoursEnabled(lua_toboolean(L, 1) != 0, player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00615850 SIZE 105
int __cdecl LuaWrap_minimap_SetDensityColourRoadMultiplier(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetDensityColourRoadMultiplier(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006158C0 SIZE 109
int __cdecl LuaWrap_minimap_GetDensityColourRoadMultiplier(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_densityMultiplier);
    return 1;
}

// FUNCTION: DRIVER 0x00615A20 SIZE 111
int __cdecl LuaWrap_minimap_SetVehicles(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_type(L, 1) == LUA_TBOOLEAN) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetVehicles(lua_toboolean(L, 1) != 0, player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x006164E0 SIZE 109
int __cdecl LuaWrap_minimap_GetHighlightedVehicleScaleFactor(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_value19FAC);
    return 1;
}

// FUNCTION: DRIVER 0x006165E0 SIZE 109
int __cdecl LuaWrap_minimap_GetHighlightedAnimDuration(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_value1A044);
    return 1;
}

// FUNCTION: DRIVER 0x006166E0 SIZE 109
int __cdecl LuaWrap_minimap_GetHighlightedAnimStepLength(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_value1A048);
    return 1;
}

// FUNCTION: DRIVER 0x00616A90 SIZE 111
int __cdecl LuaWrap_minimap_SetDrawJunctionExitDensityIndicator(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_type(L, 1) == LUA_TBOOLEAN) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetDrawJunctionExitDensityIndicator(lua_toboolean(L, 1) != 0, player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00616F90 SIZE 105
int __cdecl LuaWrap_minimap_SetMarkerFadeDistance(lua_State *L) {
    int player = 0;
    if (lua_gettop(L) >= 2)
        player = lua_tointeger(L, 2);
    if (lua_isnumber(L, 1)) {
        MinimapManager *mgr = Engine::Get()->m_minimapManager;
        mgr->SetMarkerFadeDistance(lua_tonumber(L, 1), player);
    }
    return 0;
}

// FUNCTION: DRIVER 0x00617000 SIZE 109
int __cdecl LuaWrap_minimap_GetMarkerFadeDistance(lua_State *L) {
    int viewport = 0;
    if (lua_gettop(L) >= 1 && lua_isnumber(L, 1))
        viewport = lua_tointeger(L, 1);
    lua_pushnumber(L, Engine::Get()->m_minimapManager->m_viewports[viewport].m_markerFadeDistance);
    return 1;
}
