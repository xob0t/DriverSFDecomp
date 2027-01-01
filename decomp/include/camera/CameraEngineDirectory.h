#ifndef DSF_CAMERA_ENGINE_DIRECTORY_H
#define DSF_CAMERA_ENGINE_DIRECTORY_H

#include "common/dsf_base.h"

class PlatformHost;
class GameSoundManager;
class CameraSubController;
class CameraSystem;
class CameraController;
class CameraSceneManager;
class PlayerVehicleMgr;
class HeliCam;

class Engine {
public:
    uint8_t m_pad_000[0x1C];
    PlatformHost *m_platformHost; // +0x01C
    uint8_t m_pad_020[0x23C];
    GameSoundManager * volatile m_gameSoundManager; // +0x25C
    uint8_t m_pad_260[0x60];
    CameraSubController *m_cameraSubController; // +0x2C0
    uint8_t m_pad_2C4[0x84];
    CameraSystem * volatile m_cameraSystem; // +0x348
    CameraController * volatile m_cameraController; // +0x34C
    CameraSceneManager * volatile m_cameraSceneManager; // +0x350
    uint8_t m_pad_354[0x330];
    PlayerVehicleMgr *m_playerVehicleMgr; // +0x684
    uint8_t m_pad_688[0x40];
    HeliCam *m_heliCamManager; // +0x6C8
};

DSF_LAYOUT_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, camera_directory_platform);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_gameSoundManager) == 0x25C, camera_directory_sound);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_cameraSubController) == 0x2C0, camera_directory_sub);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, camera_directory_system);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_cameraController) == 0x34C, camera_directory_controller);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_cameraSceneManager) == 0x350, camera_directory_scene);

DSF_LAYOUT_ASSERT(offsetof(Engine, m_playerVehicleMgr) == 0x684, camera_directory_player_vehicle);
DSF_LAYOUT_ASSERT(offsetof(Engine, m_heliCamManager) == 0x6C8, camera_directory_heli);

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

static __forceinline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

#endif
