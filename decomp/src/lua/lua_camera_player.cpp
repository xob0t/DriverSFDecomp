#include "camera/CameraEngineDirectory.h"
#include "camera/CameraSceneManager.h"
#include "camera/CameraSystemService.h"
#include "camera/CameraController.h"
#include "camera/HeliCam.h"
#include "common/RoadSegment.h"
#include "lua/LuaVec4f.h"
#include "lua/LuaReflectionAdapters.h"
#include "zap/PlayerVehicleMgrLeaves.h"
#include <string.h>

struct lua_State;
extern "C" {
    int __cdecl lua_type(lua_State *L, int index);
    int __cdecl lua_toboolean(lua_State *L, int index);
    int __cdecl lua_isnumber(lua_State *L, int index);
    int __cdecl lua_isvector(lua_State *L, int index);
    float __cdecl lua_tonumber(lua_State *L, int index);
    void __cdecl lua_pushnumber(lua_State *L, float value);
    void __cdecl lua_pushboolean(lua_State *L, int value);
    void *__cdecl luaL_checkudata(lua_State *L, int index, const char *name);
}
extern LuaVec4f *__cdecl Lua_ToVector(LuaVec4f *out, lua_State *L, int index);

// FUNCTION: DRIVER 0x0060FC20 SIZE 18
int __cdecl LuaWrap_camera_SetCollisionCam(lua_State *L) {
    lua_type(L, 1);
    return 0;
}

// FUNCTION: DRIVER 0x0060FCA0 SIZE 18
int __cdecl LuaWrap_camera_viewport_rect(lua_State *L) {
    lua_toboolean(L, -1);
    return 0;
}

// FUNCTION: DRIVER 0x0060FCC0 SIZE 18
int __cdecl LuaWrap_camera_viewport_sprite(lua_State *L) {
    lua_toboolean(L, -1);
    return 0;
}

// FUNCTION: DRIVER 0x00610730 SIZE 33
int __cdecl LuaWrap_camera_ClearScene(lua_State *L) {
    GetEngine()->m_cameraSceneManager->ClearScene();
    return 0;
}

// FUNCTION: DRIVER 0x00610790 SIZE 108
int __cdecl LuaWrap_camera_SetAttachmentLookAtOffset(lua_State *L) {
    if (lua_isvector(L, -1)) {
        CameraSceneManager *scene = GetEngine()->m_cameraSceneManager;
        LuaVec4f temp;
        Vec4f value;
        memcpy(&value, Lua_ToVector(&temp, L, -1), sizeof(value));
        scene->m_trackingBlock.m_primary.m_offset = value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00610800 SIZE 108
int __cdecl LuaWrap_camera_SetAttachmentLookFromOffset(lua_State *L) {
    if (lua_isvector(L, -1)) {
        CameraSceneManager *scene = GetEngine()->m_cameraSceneManager;
        LuaVec4f temp;
        Vec4f value;
        memcpy(&value, Lua_ToVector(&temp, L, -1), sizeof(value));
        scene->m_trackingBlock.m_secondary.m_offset = value;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00610870 SIZE 74
int __cdecl LuaWrap_camera_SetClippingPlanesForKidnappedBootShot(lua_State *L) {
    if (lua_type(L, -1) == 1) {
        CameraSceneManager *scene = GetEngine()->m_cameraSceneManager;
        scene->m_useCustomClipPlanes = lua_toboolean(L, -1) != 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00610920 SIZE 88
int __cdecl LuaWrap_camera_SceneDebugGraphics(lua_State *L) {
    bool enabled = false;
    if (lua_type(L, -1) == 1)
        enabled = lua_toboolean(L, -1) != 0;
    CameraSceneManager *scene = GetEngine()->m_cameraSceneManager;
    scene->SetSceneDebugGraphics(enabled);
    return 0;
}

// FUNCTION: DRIVER 0x00610980 SIZE 61
int __cdecl LuaWrap_camera_delete(lua_State *L) {
    const uint32_t *handle = static_cast<const uint32_t *>(
        luaL_checkudata(L, 1, LuaModule_CameraSystem::s_aliasName));
    GetEngine()->m_cameraSystem->DeleteCamera(*handle);
    return 0;
}

// FUNCTION: DRIVER 0x00610DD0 SIZE 61
int __cdecl LuaWrap_camera_deleteBehaviour(lua_State *L) {
    const uint32_t *handle = static_cast<const uint32_t *>(
        luaL_checkudata(L, 1, LuaModule_CameraSystem::s_aliasName));
    GetEngine()->m_cameraSystem->DeleteBehaviour(*handle);
    return 0;
}

// FUNCTION: DRIVER 0x00610EE0 SIZE 74
int __cdecl LuaWrap_camera_EnableLuaDebugCameras(lua_State *L) {
    if (lua_type(L, 1) == 1) {
        CameraController *controller = GetEngine()->m_cameraController;
        controller->m_luaSimUpdateEnabled = lua_toboolean(L, 1) != 0;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0062B740 SIZE 55
int __cdecl LuaWrap_player_closestDistanceAlongRoad(lua_State *L) {
    lua_pushnumber(L, GetEngine()->m_playerVehicleMgr->GetClosestDistanceAlongRoad(0));
    return 1;
}

// FUNCTION: DRIVER 0x0062B780 SIZE 55
int __cdecl LuaWrap_player_closestDistanceAcrossRoad(lua_State *L) {
    lua_pushnumber(L, GetEngine()->m_playerVehicleMgr->GetClosestDistanceAcrossRoad(0));
    return 1;
}

// FUNCTION: DRIVER 0x0062B8C0 SIZE 93
int __cdecl LuaWrap_player_closestRoadNumberOfWithLanes(lua_State *L) {
    RoadSegment *road = static_cast<RoadSegment *>(GetEngine()->m_playerVehicleMgr->GetClosestRoad(0));
    if (road)
        lua_pushnumber(L, static_cast<float>(road->m_laneCount[0]));
    else
        lua_pushnumber(L, 0.0f);
    return 1;
}

// FUNCTION: DRIVER 0x0062B920 SIZE 93
int __cdecl LuaWrap_player_closestRoadNumberOfAgainstLanes(lua_State *L) {
    RoadSegment *road = static_cast<RoadSegment *>(GetEngine()->m_playerVehicleMgr->GetClosestRoad(0));
    if (road)
        lua_pushnumber(L, static_cast<float>(road->m_laneCount[1]));
    else
        lua_pushnumber(L, 0.0f);
    return 1;
}

// Both vehicle-count queries keep the road lookup and push zero on either path.
// FUNCTION: DRIVER 0x0062B980 SIZE 80
int __cdecl LuaWrap_player_closestRoadNumberOfWithVehicles(lua_State *L) {
    RoadSegment *road = static_cast<RoadSegment *>(GetEngine()->m_playerVehicleMgr->GetClosestRoad(0));
    if (road)
        lua_pushnumber(L, 0.0f);
    else
        lua_pushnumber(L, 0.0f);
    return 1;
}

// FUNCTION: DRIVER 0x0062B9D0 SIZE 80
int __cdecl LuaWrap_player_closestRoadNumberOfAgainstVehicles(lua_State *L) {
    RoadSegment *road = static_cast<RoadSegment *>(GetEngine()->m_playerVehicleMgr->GetClosestRoad(0));
    if (road)
        lua_pushnumber(L, 0.0f);
    else
        lua_pushnumber(L, 0.0f);
    return 1;
}

// FUNCTION: DRIVER 0x0062BA20 SIZE 55
int __cdecl LuaWrap_player_drivingWithTrafficFlow(lua_State *L) {
    lua_pushboolean(L, GetEngine()->m_playerVehicleMgr->IsDrivingWithTrafficFlow(0));
    return 1;
}

// FUNCTION: DRIVER 0x0062BEF0 SIZE 73
int __cdecl LuaWrap_player_autoDowngrade(lua_State *L) {
    if (lua_type(L, 1) == 1) {
        bool enabled = lua_toboolean(L, 1) > 0;
        GetEngine()->m_playerVehicleMgr->m_autoDowngrade = enabled;
    }
    return 0;
}

// FUNCTION: DRIVER 0x006308D0 SIZE 73
int __cdecl LuaWrap_HeliCam_SetCursorAccelerationMultiplier(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetCursorAcceleration(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00630920 SIZE 73
int __cdecl LuaWrap_HeliCam_SetCursorFrictionCoEfficient(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetCursorFriction(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00630970 SIZE 73
int __cdecl LuaWrap_HeliCam_SetCursorMaxVelocity(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetCursorMaxVelocity(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x006309C0 SIZE 73
int __cdecl LuaWrap_HeliCam_SetScanSpeedMultipler(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetScanSpeed(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00630A10 SIZE 73
int __cdecl LuaWrap_HeliCam_SetMaxTimeInVehicle(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetMaxTimeInVehicle(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00630A60 SIZE 73
int __cdecl LuaWrap_HeliCam_SetMaxTimeBeforeLosingVehicle(lua_State *L) {
    if (lua_isnumber(L, 1)) {
        HeliCam *camera = GetEngine()->m_heliCamManager;
        camera->SetMaxTimeBeforeLosingVehicle(lua_tonumber(L, 1));
    }
    return 0;
}

// FUNCTION: DRIVER 0x00630B30 SIZE 33
int __cdecl LuaWrap_HeliCam_SoundStarted(lua_State *L) {
    GetEngine()->m_heliCamManager->SoundStarted();
    return 0;
}

// FUNCTION: DRIVER 0x00630B60 SIZE 33
int __cdecl LuaWrap_HeliCam_SoundStopped(lua_State *L) {
    GetEngine()->m_heliCamManager->SoundStopped();
    return 0;
}

// FUNCTION: DRIVER 0x00630D20 SIZE 33
int __cdecl LuaWrap_HeliCam_DisableHelicamUserControl(lua_State *L) {
    GetEngine()->m_heliCamManager->DisableUserControl();
    return 0;
}
