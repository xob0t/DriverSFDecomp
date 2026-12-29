#ifndef DSF_DECOMP_CAMERA_SYSTEM_SERVICE_H
#define DSF_DECOMP_CAMERA_SYSTEM_SERVICE_H

#include <stddef.h>
#include "common/dsf_integer_types.h"
#include "camera/CameraPtr.h"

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

class CameraSystem {
public:
    bool8_t m_isSuspended; // +0x04
    uint8_t m_pad_05[3];   // +0x05

    virtual ~CameraSystem();

    CameraSystem *ScalarDeletingDtor(uint32_t flags);

    uint32_t AllocateCameraHandle();
    void CreateBaseCamera(uint32_t handle);
    CameraPtr CreateIntelligentCamera(uint32_t handle);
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

#define CAMERASYSTEM_STATIC_ASSERT(cond, name) typedef char assert_CameraSystem_##name[(cond) ? 1 : -1]
CAMERASYSTEM_STATIC_ASSERT(sizeof(CameraEffectParams) == 0x20, CameraEffectParams_size);
CAMERASYSTEM_STATIC_ASSERT(sizeof(CameraSystem) == 0x08, size);
#if defined(_MSC_VER) && !defined(__clang__)
CAMERASYSTEM_STATIC_ASSERT(offsetof(CameraSystem, m_isSuspended) == 0x04, m_isSuspended);
#endif
#undef CAMERASYSTEM_STATIC_ASSERT

#endif // DSF_DECOMP_CAMERA_SYSTEM_SERVICE_H
