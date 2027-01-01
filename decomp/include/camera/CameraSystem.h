#ifndef DSF_SPIKE_CAMERA_SYSTEM_H
#define DSF_SPIKE_CAMERA_SYSTEM_H

#include "common/EngineServiceSlot.h"
#include "dsf_decomp.h"
#include "ai/AIVec4.h"
#include "common/LaggedFibRng.h"
#include "camera/CameraController.h"
#include "camera/CameraSceneManager.h"
#include "camera/CameraSystemService.h"
#include "vehicle/GameVehicleCore.h"
#include <math.h>

class Camera;
class BaseCamera;
class DynamicVehicleChaseCamera;
class VehicleChaseTargetCamera;
class DynamicVehicleBumperCamera;
class DriverEyeCamera;
class BonnetCamera;
class DriverEyeTargetCamera;
class CameraSubController;

#include "common/ClassFactoryHandle.h"

extern ClassFactoryHandle __cdecl ClassFactory_MakeObject(uint32_t classId);
extern const char * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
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

#include "camera/CameraEngineDirectory.h"

class Camera {
public:
    float GetMinimumFov() const;
    float GetMaximumFov() const;
    float GetFovSlot11() const;

    void   **m_renderListenerVftable; // +0x004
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
    virtual void SnapshotPreviousState();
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
    float GetMinimumFov() const;
    float GetMaximumFov() const;

    uint8_t m_pad_208[0x43C - 0x208];
    float m_defaultAngleQuarterPi;
    float m_defaultAngleHalfPi;

    void Initialize(uint32_t handle);
};

class DynamicVehicleChaseCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3, int32_t mode);
    float ComputeNormalizedSpeed(
        uint32_t unusedA,
        uint32_t unusedB,
        const Vec4f *velocity,
        const CVehicleSpecification *spec) const;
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
    uint8_t      m_pad_208[0x230]; // +0x208..+0x437
    GameVehicle *m_targetVehicle;  // +0x438
    uint8_t      m_pad_43C[0x0C];  // +0x43C..+0x447
    Vec4f        m_eyeOffsetRest;  // +0x448..+0x457

    void Initialize(uint32_t handle, void *target, uint32_t param3, int32_t mode);
    void ClampEyeOffset(Vec4f *ioEyeLocal);
};

class BonnetCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3);
};

class DriverEyeTargetCamera : public Camera {
public:
    void Initialize(uint32_t handle, void *target, uint32_t param3);
};

class SphericalCamera : public Camera {
public:
    uint8_t m_pad_208[0x248];  // +0x208..+0x44F
    float   m_polarAngleRad;   // +0x450
    float   m_azimuthAngleRad; // +0x454
    uint8_t m_pad_458[0x08];   // +0x458..+0x45F
    bool8_t m_flag460;         // +0x460
    uint8_t m_pad_461[0x07];   // +0x461..+0x467
    float   m_polarSpeed;      // +0x468
    float   m_rotation;        // +0x46C
    float   m_damping;         // +0x470
    int16_t m_polarDir;        // +0x474
    int16_t m_azimuthDir;      // +0x476

    void SetDamping(float value);
    void StepInertiaAndDamping();
    void SetAzimuthVelocity(float speed);
};

class CameraEffectShake {
public:
    uint8_t      m_pad_00[0x08]; // +0x00..+0x07
    LaggedFibRng m_rng;          // +0x08..+0x4F

    void AddRandomJitterXY(Vec4f *ioPos, Vec4f amplitude);
};

struct WrappedAngle {
    float m_radians; // +0x00

    WrappedAngle() {}
    WrappedAngle(float radians);
};

WrappedAngle __cdecl operator-(const WrappedAngle &lhs, const WrappedAngle &rhs);
WrappedAngle __cdecl Angle_ScaleAndWrapPi(float scale, const WrappedAngle &inAngle);
float __cdecl Math_SignedAngleDeltaRadians(float fromRad, float toRad);

struct Vec4HistoryBuffer5 {
    Vec4f    m_samples[5]; // +0x00..+0x4F
    uint32_t m_count;      // +0x50

    struct Iter {
        Vec4f *ptr;
        Iter() {}
        Iter(Vec4f *p) : ptr(p) {}
    };

    Vec4f ComputeMeanDelta() const;
    Iter EraseAt(Iter elemIt);
};

struct IndexedFloatRef {
    float  *m_vec;  // +0x00
    int32_t m_lane; // +0x04

    IndexedFloatRef() {}
    IndexedFloatRef(float *v, int32_t l) : m_vec(v), m_lane(l) {}

    IndexedFloatRef operator=(const Vec4f &src);
};

float __cdecl FloatArray_MinWithScalar(float scalar, IndexedFloatRef elem);
uint32_t __cdecl Int64_LessThan(int64_t a, int64_t b);

#include <stddef.h>
#define DSF_CAMERA_SYSTEM_STATIC_ASSERT(cond, name) typedef char dsf_camera_system_sa_##name[(cond) ? 1 : -1]
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Engine, m_cameraSubController) == 0x2C0, CameraEngineDirectory_m_cameraSubController);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, CameraEngineDirectory_m_cameraSystem);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Engine, m_cameraController) == 0x34C, CameraEngineDirectory_m_cameraController);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Engine, m_cameraSceneManager) == 0x350, CameraEngineDirectory_m_cameraSceneManager);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(Camera) == 0x208, Camera_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(DriverEyeCamera, m_targetVehicle) == 0x438, DriverEyeCamera_m_targetVehicle);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(DriverEyeCamera, m_eyeOffsetRest) == 0x448, DriverEyeCamera_m_eyeOffsetRest);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_polarAngleRad) == 0x450, SphericalCamera_m_polarAngleRad);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_azimuthAngleRad) == 0x454, SphericalCamera_m_azimuthAngleRad);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_flag460) == 0x460, SphericalCamera_m_flag460);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_polarSpeed) == 0x468, SphericalCamera_m_polarSpeed);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_rotation) == 0x46C, SphericalCamera_m_rotation);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_damping) == 0x470, SphericalCamera_m_damping);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_polarDir) == 0x474, SphericalCamera_m_polarDir);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(SphericalCamera, m_azimuthDir) == 0x476, SphericalCamera_m_azimuthDir);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(CameraEffectShake, m_rng) == 0x08, CameraEffectShake_m_rng);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(CameraEffectShake) == 0x50, CameraEffectShake_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(WrappedAngle) == 0x04, WrappedAngle_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Vec4HistoryBuffer5, m_samples) == 0x00, Vec4HistoryBuffer5_m_samples);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Vec4HistoryBuffer5, m_count) == 0x50, Vec4HistoryBuffer5_m_count);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(Vec4HistoryBuffer5) == 0x54, Vec4HistoryBuffer5_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(Vec4HistoryBuffer5::Iter) == 0x04, Vec4HistoryBuffer5_Iter_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(IndexedFloatRef, m_vec) == 0x00, IndexedFloatRef_m_vec);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(IndexedFloatRef, m_lane) == 0x04, IndexedFloatRef_m_lane);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(sizeof(IndexedFloatRef) == 0x08, IndexedFloatRef_size);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(BaseCamera, m_defaultAngleQuarterPi) == 0x43C, BaseCamera_m_defaultAngleQuarterPi);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(BaseCamera, m_defaultAngleHalfPi) == 0x440, BaseCamera_m_defaultAngleHalfPi);
// Camera offsets follow dsf_Camera in the PC 1.04 field ledger.
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_viewMatrix) == 0x8, Camera_m_viewMatrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_projMatrix) == 0x48, Camera_m_projMatrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_viewProjMatrix) == 0x88, Camera_m_viewProjMatrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_renderMatrix) == 0xC8, Camera_m_renderMatrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_matrix) == 0x108, Camera_m_matrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_prevMatrix) == 0x148, Camera_m_prevMatrix);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_auxVectors188) == 0x188, Camera_m_auxVectors188);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_projRow3Offset) == 0x1C8, Camera_m_projRow3Offset);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_nearZ) == 0x1D8, Camera_m_nearZ);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_farZ) == 0x1DC, Camera_m_farZ);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_fovRadians) == 0x1E0, Camera_m_fovRadians);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_prevFovRadians) == 0x1E4, Camera_m_prevFovRadians);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_aspectRatio) == 0x1E8, Camera_m_aspectRatio);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_viewport) == 0x1EC, Camera_m_viewport);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_behaviourType) == 0x1F0, Camera_m_behaviourType);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_handle) == 0x1F4, Camera_m_handle);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_stepType) == 0x1F8, Camera_m_stepType);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_flag1fc) == 0x1FC, Camera_m_flag1fc);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_flag1fd) == 0x1FD, Camera_m_flag1fd);
DSF_CAMERA_SYSTEM_STATIC_ASSERT(offsetof(Camera, m_matricesDirty) == 0x204, Camera_m_matricesDirty);
#undef DSF_CAMERA_SYSTEM_STATIC_ASSERT

#endif // DSF_SPIKE_CAMERA_SYSTEM_H
