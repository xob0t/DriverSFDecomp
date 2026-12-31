#include "camera/CameraEffectCollision.h"
#include "camera/CameraSystem.h"

// Translation Unit 1 of 2: CameraSystem (0x005AA4A0..0x005AB450, 19 functions)
// Separate from camera.cpp matching Driver.exe's original TU boundary
// (prevents VC9 intra-TU IPRA from seeing Camera::SetNearZ preserves ECX).

// FUNCTION: DRIVER 0x005AA4A0
uint32_t CameraSystem::AllocateCameraHandle() {
    return GetEngine()->m_cameraController->AllocateCameraId();
}

// FUNCTION: DRIVER 0x005AA4C0
void CameraSystem::CreateBaseCamera(uint32_t handle) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x97);
    BaseCamera *cam = static_cast<BaseCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x97);
    cam->Initialize(handle);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 0);
}

// FUNCTION: DRIVER 0x005AA520
void CameraSystem::SetBehaviourDynamicVehicleChase(uint32_t handle, void *target, uint32_t param3) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x98);
    DynamicVehicleChaseCamera *cam = static_cast<DynamicVehicleChaseCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x98);
    cam->Initialize(handle, target, param3, 1);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 1);
    cam->SetNearZ(0.02f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AA5B0
void CameraSystem::SetBehaviourVehicleChaseTarget(uint32_t handle, void *target1, void *target2, uint32_t param4) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x9D);
    VehicleChaseTargetCamera *cam = static_cast<VehicleChaseTargetCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x9D);
    cam->Initialize(handle, target1, target2, param4);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 0);
    cam->SetNearZ(0.02f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AA640
void CameraSystem::SetBehaviourDynamicVehicleBumper(uint32_t handle, void *target, uint32_t param3) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x99);
    DynamicVehicleBumperCamera *cam = static_cast<DynamicVehicleBumperCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x99);
    cam->Initialize(handle, target, param3);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 1);
    cam->SetNearZ(0.014f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AA6D0
void CameraSystem::SetBehaviourDriverEye(uint32_t handle, void *target, uint32_t param3) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x9B);
    DriverEyeCamera *cam = static_cast<DriverEyeCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x9B);
    cam->Initialize(handle, target, param3, 4);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 1);
    cam->SetNearZ(0.0035f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AA760
void CameraSystem::SetBehaviourBonnet(uint32_t handle, void *target, uint32_t param3) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x9A);
    BonnetCamera *cam = static_cast<BonnetCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x9A);
    cam->Initialize(handle, target, param3);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 1);
    cam->SetNearZ(0.0026f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AA7F0
void CameraSystem::SetBehaviourDriverEyeTarget(uint32_t handle, void *target, uint32_t param3) {
    ClassFactoryHandle h = ClassFactory_MakeObject(0x9C);
    DriverEyeTargetCamera *cam = static_cast<DriverEyeTargetCamera *>(h.m_ptr);
    ClassFactory_GetClassInfo(0x9C);
    cam->Initialize(handle, target, param3);
    GetEngine()->m_cameraController->RegisterOrReplaceCamera(CameraPtr(cam), handle, 0);
    cam->SetNearZ(0.0035f);
    cam->SetFarZ(20000.0f);
}

// FUNCTION: DRIVER 0x005AAB70
void CameraSystem::DeleteBehaviour(uint32_t handle) {
    GetEngine()->m_cameraController->DeleteBehaviour(handle);
}

// FUNCTION: DRIVER 0x005AAB90
void CameraSystem::TickRealTime() {
    GetEngine()->m_cameraSubController->TickRealTime();
    GetEngine()->m_cameraController->Tick(1);
    CameraSceneManager *sceneMgr = GetEngine()->m_cameraSceneManager;
    sceneMgr->Tick(1);
}

// FUNCTION: DRIVER 0x005AAC30
CameraPtr CameraSystem::GetCameraByHandle(uint32_t handle) {
    CameraController *ctrl = GetEngine()->m_cameraController;
    if (ctrl != 0) {
        return ctrl->FindById(handle);
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005AAC70
CameraPtr CameraSystem::GetCameraByViewport(int32_t viewport) {
    CameraController *ctrl = GetEngine()->m_cameraController;
    if (ctrl != 0) {
        return ctrl->FindByViewport(viewport);
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005AACB0
CameraPtr CameraSystem::GetCameraByType(int32_t behaviourType) {
    CameraController *ctrl = GetEngine()->m_cameraController;
    if (ctrl != 0) {
        return ctrl->FindByBehaviorType(behaviourType);
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005AACF0
void CameraSystem::DeleteCamera(uint32_t handle) {
    GetEngine()->m_cameraController->DeleteCamera(handle);
}

// FUNCTION: DRIVER 0x005AAD10
void CameraSystem::Suspend() {
    GetEngine()->m_cameraSceneManager->Suspend();
    m_isSuspended = 1;
}

// FUNCTION: DRIVER 0x005AAD40
void CameraSystem::Resume() {
    GetEngine()->m_cameraSceneManager->Resume();
    m_isSuspended = 0;
}

// FUNCTION: DRIVER 0x005AAEB0
void CameraSystem::UpdateRamEffectValues(int32_t viewport, float param0, float param1) {
    CameraEffectParams params;
    params.m_param0 = param0;
    params.m_param1 = param1;
    params.m_flags = 0;
    params.m_effectType = 2;
    params.m_stateOrMode = 5;
    UpdateViewportEffect(params, viewport);
}

// FUNCTION: DRIVER 0x005AAF10
void CameraSystem::UpdateRamEffectState(int32_t viewport, int32_t state) {
    CameraEffectParams params;
    params.m_param0 = -3.402823466e+38f;
    params.m_param1 = -3.402823466e+38f;
    params.m_stateOrMode = state;
    params.m_flags = 0;
    params.m_effectType = 2;
    UpdateViewportEffect(params, viewport);
}

CameraSystem::~CameraSystem() {
    Engine_DestroyServiceSlot(0xD4);
    Engine_DestroyServiceSlot(0xD3);
    LuaController_ShutdownCameraActionMaps();
    Engine_DestroyServiceSlot(0xB0);
}

// FUNCTION: DRIVER 0x005AB450
CameraSystem *CameraSystem::ScalarDeletingDtor(uint32_t flags) {
    this->CameraSystem::~CameraSystem();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x005CE850
CameraEffectCollision::CameraEffectCollision() {
    probe_radius = 0.15f;
    near_z_override_timer = 0.0f;
}

// FUNCTION: DRIVER 0x005CE8A0
void CameraEffectCollision::UpdateParams(const CameraEffectParams *params) {
    probe_radius = params->m_param0;
}

// FUNCTION: DRIVER 0x005CE890
void CameraEffectCollision::Resume(CameraEffectParams params) {
    (void)params;
    skip_countdown = 8;
    high_freq_frames = 10;
}

// FUNCTION: DRIVER 0x005CEB60
void CameraEffectCollision::Start(CameraEffectParams params, void *camera) {
    (void)params;
    (void)camera;
    skip_countdown = 8;
    high_freq_frames = 10;
}
