#ifndef DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H
#define DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H

#include "common/SimulationSpeed.h"
#include "audio/GameSoundManager.h"
#include "dsf_decomp.h"
#include "camera/CameraController.h"
#include "camera/CameraSceneManager.h"
#include "camera/CameraSystemService.h"

// ============================================================================
// Forward declarations
// ============================================================================

class Camera;
class PlatformHost;

// ============================================================================
// Math extensions
// ============================================================================

#include "common/Vec4fInit.h"

// ============================================================================
// Smart pointer / handle wrappers (user-defined copy ctor -> sret ABI in VC9)
// ============================================================================

#include "common/ServiceProxy.h"

// ============================================================================
// External runtime / engine helpers
// ============================================================================

extern void __cdecl ObjectPool_Create(int32_t poolId, int32_t capacity);
extern void __cdecl ObjectPool_Destroy(int32_t poolId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t poolId, void *obj);

// ============================================================================
// Global camera registry (render listener registration)
// ============================================================================

#include "camera/CameraRegistry.h"

extern CameraRegistry g_CameraRegistry;

// ============================================================================
// PlatformHost interface
// ============================================================================

#include "common/PlatformHost.h"

// ============================================================================
// Engine directory (verified offsets from types/include/Engine.h)
// ============================================================================

#include "camera/CameraEngineDirectory.h"

static inline ServiceProxy<CameraSystem> GetCameraSystemProxy() {
    return ServiceProxy<CameraSystem>(GetEngine()->m_cameraSystem);
}

static inline ServiceProxy<CameraController> GetCameraControllerProxy() {
    return ServiceProxy<CameraController>(GetEngine()->m_cameraController);
}

static inline ServiceProxy<GameSoundManager> GetGameSoundManagerProxy() {
    return ServiceProxy<GameSoundManager>(GetEngine()->m_gameSoundManager);
}

// ============================================================================
// Camera (primary vtable @ +0x000, ICameraRenderListener @ +0x004)
// ============================================================================

#include "common/IActiveLifeBehaviour.h"

class __declspec(novtable) CameraBase : public IActiveLifeBehaviour {
public:
    virtual void VSlot1() {}
    virtual void SyncToRenderCamera() {}
    virtual void VSlot3() {}
    virtual void VSlot4() {}
    virtual void CopyStateFrom(uint32_t handle, CameraPtr other, bool8_t keepTransform) {}
    virtual void OnDeactivate() {}
    virtual void SnapshotPreviousState() {}
    virtual void SetViewport(int32_t viewport) {}
};

class Camera : public CameraBase, public ICameraRenderListener {
public:
    Mat44fOps m_viewMatrix;            // +0x008
    Mat44fOps m_projMatrix;            // +0x048
    Mat44fOps m_viewProjMatrix;        // +0x088
    Mat44fOps m_renderMatrix;          // +0x0C8
    Mat44fOps m_matrix;                // +0x108
    Mat44fOps m_prevMatrix;            // +0x148
    Vec4f     m_auxVectors188[4];      // +0x188
    Vec4f     m_projRow3Offset;        // +0x1C8
    float     m_nearZ;                 // +0x1D8
    float     m_farZ;                  // +0x1DC
    float     m_fovRadians;            // +0x1E0
    float     m_prevFovRadians;        // +0x1E4
    float     m_aspectRatio;           // +0x1E8
    int32_t   m_viewport;              // +0x1EC
    int32_t   m_behaviourType;         // +0x1F0
    uint32_t  m_handle;                // +0x1F4
    int32_t   m_stepType;              // +0x1F8
    bool8_t   m_flag1fc;               // +0x1FC
    bool8_t   m_flag1fd;               // +0x1FD
    uint8_t   m_pad_1FE[6];            // +0x1FE
    bool8_t   m_matricesDirty;         // +0x204
    bool8_t   m_fovScaleNearZ;         // +0x205
    uint8_t   m_pad_206[2];            // +0x206

    Camera();
    virtual ~Camera();
    virtual void SnapshotPreviousState();
    virtual void OnResolutionChanged(uint32_t width, uint32_t height) {}

    Camera *ScalarDeletingDtor(uint32_t flags);

    // Already matched / external methods
    int32_t GetViewport() const;
    const Mat44f &GetMatrix() const;
    float GetFov() const;
    void UpdateMatrices();

    // Batch target methods
    float GetFarZ() const;
    void SetFarZ(float farZ);
    __declspec(noinline) int32_t GetBehaviourType() const;
    void SetBehaviourType(int32_t behaviourType);
    uint32_t GetHandle() const;
    int32_t GetStepType() const;
    __declspec(noinline) void SetStepType(int32_t stepType);
    float GetEffectiveNearZ() const;
    void SetRenderWorldMatrix(const Mat44f &matrix);
    const Mat44f &GetRenderWorldMatrix() const;
    Vec4f GetPosition() const;
    Vec4f GetForwardVector() const;
    virtual void CopyStateFrom(uint32_t handle, CameraPtr other, bool8_t keepTransform);
    const Mat44f &GetViewProjMatrix();
    const Mat44f &GetViewMatrix();
    const Mat44f &GetProjectionMatrix();
    void ProjectWorldToScreenUV(Vec4f *out, Vec4f worldPos);
};

float __cdecl Camera_GetDisplayAspectRatio();

#include <stddef.h>
#define DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(cond, name) typedef char dsf_camera_ctrl_scene_sa_##name[(cond) ? 1 : -1]
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(sizeof(CameraRegistry) == 0x204, CameraRegistry_size);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(CameraRegistry, m_entries) == 0, CameraRegistry_m_entries);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(CameraRegistry, m_count) == 0x200, CameraRegistry_m_count);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, CameraEngineDirectory_m_platformHost);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Engine, m_gameSoundManager) == 0x25C, CameraEngineDirectory_m_gameSoundManager);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, CameraEngineDirectory_m_cameraSystem);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Engine, m_cameraController) == 0x34C, CameraEngineDirectory_m_cameraController);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Engine, m_cameraSceneManager) == 0x350, CameraEngineDirectory_m_cameraSceneManager);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(sizeof(Camera) == 0x208, Camera_size);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_fovScaleNearZ) == 0x205, Camera_scaleNearZ);
// Camera offsets follow dsf_Camera in the PC 1.04 field ledger.
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_viewMatrix) == 0x8, Camera_m_viewMatrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_projMatrix) == 0x48, Camera_m_projMatrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_viewProjMatrix) == 0x88, Camera_m_viewProjMatrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_renderMatrix) == 0xC8, Camera_m_renderMatrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_matrix) == 0x108, Camera_m_matrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_prevMatrix) == 0x148, Camera_m_prevMatrix);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_auxVectors188) == 0x188, Camera_m_auxVectors188);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_projRow3Offset) == 0x1C8, Camera_m_projRow3Offset);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_nearZ) == 0x1D8, Camera_m_nearZ);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_farZ) == 0x1DC, Camera_m_farZ);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_fovRadians) == 0x1E0, Camera_m_fovRadians);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_prevFovRadians) == 0x1E4, Camera_m_prevFovRadians);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_aspectRatio) == 0x1E8, Camera_m_aspectRatio);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_viewport) == 0x1EC, Camera_m_viewport);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_behaviourType) == 0x1F0, Camera_m_behaviourType);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_handle) == 0x1F4, Camera_m_handle);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_stepType) == 0x1F8, Camera_m_stepType);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_flag1fc) == 0x1FC, Camera_m_flag1fc);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_flag1fd) == 0x1FD, Camera_m_flag1fd);
DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT(offsetof(Camera, m_matricesDirty) == 0x204, Camera_m_matricesDirty);
#undef DSF_CAMERA_CTRL_SCENE_STATIC_ASSERT

#endif // DSF_SPIKE_CAMERA_CONTROLLER_SCENE_H
