#ifndef DSF_CAMERA_ENGINE_DIRECTORY_H
#define DSF_CAMERA_ENGINE_DIRECTORY_H

#include "common/dsf_base.h"

class PlatformHost;
class GameSoundManager;
class CameraSubController;
class CameraSystem;
class CameraController;
class CameraSceneManager;

struct CameraEngineDirectory {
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
};

DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_platformHost) == 0x1C, camera_directory_platform);
DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_gameSoundManager) == 0x25C, camera_directory_sound);
DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_cameraSubController) == 0x2C0, camera_directory_sub);
DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_cameraSystem) == 0x348, camera_directory_system);
DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_cameraController) == 0x34C, camera_directory_controller);
DSF_LAYOUT_ASSERT(offsetof(CameraEngineDirectory, m_cameraSceneManager) == 0x350, camera_directory_scene);

extern CameraEngineDirectory *g_Engine;
extern CameraEngineDirectory * __cdecl Engine_GetSingleton();

static __forceinline CameraEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

#endif
