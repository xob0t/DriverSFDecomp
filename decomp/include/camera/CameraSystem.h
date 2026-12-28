#ifndef DSF_SPIKE_CAMERA_SYSTEM_H
#define DSF_SPIKE_CAMERA_SYSTEM_H

#include "dsf_decomp.h"
#include "camera/CameraPtr.h"

class Camera;
class BaseCamera;
class DynamicVehicleChaseCamera;
class VehicleChaseTargetCamera;
class DynamicVehicleBumperCamera;
class DriverEyeCamera;
class BonnetCamera;
class DriverEyeTargetCamera;
class CameraController;
class CameraSceneManager;
class CameraSubController;

struct ClassFactoryHandle {
    void *m_ptr;

    ClassFactoryHandle() {}
    ClassFactoryHandle(void *p) : m_ptr(p) {}
};

struct CameraEffectParams {
    float    m_param0;     // +0x00
    float    m_param1;     // +0x04
    float    m_param2;     // +0x08
    float    m_param3;     // +0x0C
    int32_t  m_stateOrMode;// +0x10
    float    m_param5;     // +0x14
    uint32_t m_flags;      // +0x18
    int32_t  m_effectType; // +0x1C
};

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern void __cdecl Engine_DestroyServiceSlot(int32_t slotIndex);
extern void __cdecl LuaController_ShutdownCameraActionMaps();
extern Mat44f * __cdecl Mat4_InterpolateBasisAndPos(
    Mat44f *out,
    const Mat44f *from,
    const Mat44f *to,
    float alpha,
    int32_t axis1,
    int32_t axis2
);

class CameraSubController {
public:
    virtual void VSlot0() = 0;
    virtual void VSlot1() = 0;
    virtual void TickRealTime() = 0; // +0x08
};

class CameraController {
public:
    uint32_t AllocateCameraId();
    void RegisterOrReplaceCamera(CameraPtr camera, const uint32_t &handle, int32_t copyFlag);
    void DeleteBehaviour(uint32_t handle);
    void Tick(int32_t stepType);
    CameraPtr FindById(uint32_t handle);
    CameraPtr FindByViewport(int32_t viewport);
    CameraPtr FindByBehaviorType(int32_t behaviourType);
    void DeleteCamera(uint32_t handle);
};

class CameraSceneManager {
public:
    void Tick(int32_t stepType);
    void Suspend();
    void Resume();
};

struct CameraEngineDirectory {
    uint8_t                       m_pad_000[0x2C0];       // +0x000..+0x2BF
    CameraSubController          *m_cameraSubController;  // +0x2C0
    uint8_t                       m_pad_2C4[0x84];        // +0x2C4..+0x347
    void                         *m_cameraSystem;         // +0x348
    CameraController             *m_cameraController;     // +0x34C
    CameraSceneManager * volatile m_cameraSceneManager;   // +0x350
};

extern CameraEngineDirectory *g_Engine;
extern CameraEngineDirectory * __cdecl Engine_GetSingleton();

static inline CameraEngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

class CameraSystem {
public:
    bool8_t m_isSuspended; // +0x04
    uint8_t m_pad_05[3];   // +0x05

    virtual ~CameraSystem();

    CameraSystem *ScalarDeletingDtor(uint32_t flags);

    uint32_t AllocateCameraHandle();
    void CreateBaseCamera(uint32_t handle);
    void SetBehaviourDynamicVehicleChase(uint32_t handle, void *target, uint32_t param3);
    void SetBehaviourVehicleChaseTarget(uint32_t handle, void *target1, void *target2, uint32_t param4);
    void SetBehaviourDynamicVehicleBumper(uint32_t handle, void *target, uint32_t param3);
    void SetBehaviourDriverEye(uint32_t handle, void *target, uint32_t param3);
    void SetBehaviourBonnet(uint32_t handle, void *target, uint32_t param3);
    void SetBehaviourDriverEyeTarget(uint32_t handle, void *target, uint32_t param3);
    void DeleteBehaviour(uint32_t handle);
    void TickRealTime();
    CameraPtr GetCameraByHandle(uint32_t handle);
    CameraPtr GetCameraByViewport(int32_t viewport);
    CameraPtr GetCameraByType(int32_t behaviourType);
    void DeleteCamera(uint32_t handle);
    void Suspend();
    void Resume();
    static void __cdecl UpdateViewportEffect(CameraEffectParams params, int32_t viewport);
    void UpdateRamEffectValues(int32_t viewport, float param0, float param1);
    void UpdateRamEffectState(int32_t viewport, int32_t state);
};

class Camera {
public:
    void    *m_renderListenerVftable; // +0x004
    Mat44f   m_viewMatrix;            // +0x008
    Mat44f   m_projMatrix;            // +0x048
    Mat44f   m_viewProjMatrix;        // +0x088
    Mat44f   m_renderMatrix;          // +0x0C8
    Mat44f   m_matrix;                // +0x108
    Mat44f   m_prevMatrix;            // +0x148
    Vec4f    m_auxVectors188[4];      // +0x188
    Vec4f    m_projRow3Offset;        // +0x1C8
    float    m_nearZ;                 // +0x1D8
    float    m_farZ;                  // +0x1DC
    float    m_fovRadians;            // +0x1E0
    float    m_prevFovRadians;        // +0x1E4
    float    m_aspectRatio;           // +0x1E8
    int32_t  m_viewport;              // +0x1EC
    int32_t  m_behaviourType;         // +0x1F0
    uint32_t m_handle;                // +0x1F4
    int32_t  m_stepType;              // +0x1F8
    bool8_t  m_flag1fc;               // +0x1FC
    bool8_t  m_flag1fd;               // +0x1FD
    uint8_t  m_pad_1FE[6];            // +0x1FE
    bool8_t  m_matricesDirty;         // +0x204
    bool8_t  m_fovScaleNearZ;         // +0x205
    uint8_t  m_pad_206[2];            // +0x206

    virtual ~Camera();

    void InterpolateRenderMatrix(float alpha);
    void SnapshotPreviousState();
    int32_t GetViewport() const;
    void SetMatrix(const Mat44f &matrix);
    const Mat44f &GetMatrix() const;
    void SetPrevMatrix(const Mat44f &matrix);
    const Mat44f &GetPrevMatrix() const;
    float GetFov() const;
    void SetFov(float fovRadians);
    void SetPrevFov(float prevFovRadians);
    float GetAspectRatio() const;
    void SetAspectRatio(float aspectRatio);
    float GetNearZ() const;
    void SetNearZ(float nearZ);
    void SetFarZ(float farZ);
};

class BaseCamera : public Camera {
public:
    void Initialize(uint32_t handle);
};

class DynamicVehicleChaseCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3, int32_t mode);
};

class VehicleChaseTargetCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target1, void *target2, uint32_t param4);
};

class DynamicVehicleBumperCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3);
};

class DriverEyeCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3, int32_t mode);
};

class BonnetCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3);
};

class DriverEyeTargetCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3);
};

#endif // DSF_SPIKE_CAMERA_SYSTEM_H
