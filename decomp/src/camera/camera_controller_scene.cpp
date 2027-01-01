#include "camera/CameraControllerScene.h"

// ============================================================================
// Camera (20 EXACT MATCH functions)
// ============================================================================

// FUNCTION: DRIVER 0x005AB6A0
float Camera::GetFarZ() const {
    return m_farZ;
}

// FUNCTION: DRIVER 0x005AB6B0
void Camera::SetFarZ(float farZ) {
    m_farZ = farZ;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB6D0
int32_t Camera::GetBehaviourType() const {
    return m_behaviourType;
}

// FUNCTION: DRIVER 0x005AB6E0
void Camera::SetBehaviourType(int32_t behaviourType) {
    m_behaviourType = behaviourType;
}

// FUNCTION: DRIVER 0x005AB6F0
uint32_t Camera::GetHandle() const {
    return m_handle;
}

// FUNCTION: DRIVER 0x005AB700
int32_t Camera::GetStepType() const {
    return m_stepType;
}

// FUNCTION: DRIVER 0x005AB710
void Camera::SetStepType(int32_t stepType) {
    m_stepType = stepType;
}

// FUNCTION: DRIVER 0x005AB730
float Camera::GetEffectiveNearZ() const {
    float nearZ = m_nearZ;
    if (m_fovScaleNearZ != 0) {
        nearZ = (56.0f / m_fovRadians) * nearZ;
    }
    return nearZ;
}

// FUNCTION: DRIVER 0x005AB770
void Camera::SetRenderWorldMatrix(const Mat44f &matrix) {
    m_renderMatrix = static_cast<const Mat44fOps &>(matrix);
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB7A0
const Mat44f &Camera::GetRenderWorldMatrix() const {
    return m_renderMatrix;
}

// FUNCTION: DRIVER 0x005AB7B0
Vec4f Camera::GetPosition() const {
    return m_renderMatrix.row3;
}

// FUNCTION: DRIVER 0x005AB7E0
Vec4f Camera::GetForwardVector() const {
    return Vec4fInit(
        -m_renderMatrix.row2.x,
        -m_renderMatrix.row2.y,
        -m_renderMatrix.row2.z,
        -m_renderMatrix.row2.w);
}

// FUNCTION: DRIVER 0x005AB890
void Camera::CopyStateFrom(uint32_t handle, CameraPtr other, bool8_t keepTransform) {
    m_matricesDirty = 1;
    if (keepTransform == 0) {
        m_matrix = other.m_ptr->m_matrix;
        m_prevMatrix = other.m_ptr->m_prevMatrix;
        m_fovRadians = other.m_ptr->m_fovRadians;
        m_prevFovRadians = other.m_ptr->m_fovRadians;
    }
    m_nearZ = other.m_ptr->m_nearZ;
    m_farZ = other.m_ptr->m_farZ;
    m_aspectRatio = other.m_ptr->m_aspectRatio;
    m_viewport = other.m_ptr->m_viewport;
    m_handle = handle;
}

// FUNCTION: DRIVER 0x005ABBC0
const Mat44f &Camera::GetViewProjMatrix() {
    UpdateMatrices();
    return m_viewProjMatrix;
}

// FUNCTION: DRIVER 0x005ABBD0
const Mat44f &Camera::GetViewMatrix() {
    UpdateMatrices();
    return m_viewMatrix;
}

// FUNCTION: DRIVER 0x005ABBE0
const Mat44f &Camera::GetProjectionMatrix() {
    UpdateMatrices();
    return m_projMatrix;
}

// FUNCTION: DRIVER 0x005ABC90
Camera::Camera() {
    ICameraRenderListener **slot = g_CameraRegistry.m_entries + g_CameraRegistry.m_count;
    if (slot != 0) {
        *slot = static_cast<ICameraRenderListener *>(this);
    }
    g_CameraRegistry.m_count = g_CameraRegistry.m_count + 1;
}

// FUNCTION: DRIVER 0x005ABCD0
Camera::~Camera() {
    g_CameraRegistry.Remove(static_cast<ICameraRenderListener *>(this));
}

// FUNCTION: DRIVER 0x005AC250
float __cdecl Camera_GetDisplayAspectRatio() {
    float aspect;
    if (GetEngine()->m_platformHost->IsWidescreen() != 0) {
        aspect = 1.7777778f;
    } else {
        aspect = 1.3333334f;
    }
    return aspect;
}

// FUNCTION: DRIVER 0x005AC3F0
Camera *Camera::ScalarDeletingDtor(uint32_t flags) {
    this->Camera::~Camera();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// ============================================================================
// CameraController & CameraMap (10 single-TU EXACT MATCH functions;
// 0x005AC4B0 FindByBehaviorType is in spike_cross_tu.cpp because it calls
// Camera::GetBehaviourType from a separate TU in Driver.exe)
// ============================================================================

// FUNCTION: DRIVER 0x005AC460
CameraPtr CameraController::FindByViewport(int32_t viewport) {
    CameraMapNode *node = m_cameraMap.m_sentinel.next;
    while (node != m_cameraMap.End()) {
        if (node->value->GetViewport() == viewport) {
            return CameraPtr(node->value);
        }
        node = node->next;
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005AC500 SIZE 0x34
void CameraController::SetAllCamerasFlag1FC(bool8_t value) {
    for (CameraMapNode *node = m_cameraMap.m_sentinel.next;
         node != m_cameraMap.End();
         node = node->next) {
        node->value->m_flag1fc = value;
    }
}

// FUNCTION: DRIVER 0x005AC540
CameraPtr CameraController::FindById(uint32_t handle) {
    CameraMapNode *node = m_cameraMap.Find(handle);
    if (node != m_cameraMap.End()) {
        return CameraPtr(node->value);
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005AC5A0
uint32_t CameraController::AllocateCameraId() {
    uint32_t id = m_lastAllocatedId + 1;
    CameraMapNode *end = m_cameraMap.End();
    while (true) {
        if (id == 0xFFFFFFFFu) {
            id = 0;
            continue;
        }
        if (end == m_cameraMap.FindInlined(id)) {
            break;
        }
        ++id;
    }
    m_lastAllocatedId = id;
    return id;
}

// FUNCTION: DRIVER 0x005AC600
void CameraController::Initialize() {
    ObjectPool_Create(0x20, 10);
    ObjectPool_Create(0x21, 1);
    m_lastAllocatedId = 0xFFFFFFFFu;
    uint32_t handle = GetCameraSystemProxy()->AllocateCameraHandle();
    GetCameraSystemProxy()->CreateIntelligentCamera(handle);
    m_luaSimTickCounter = 0;
    m_luaSimTickInterval = 2;
    m_luaSimUpdateEnabled = 0;
    m_tickDisabled = 0;
}

// FUNCTION: DRIVER 0x005AC690
CameraController::~CameraController() {
    CameraMapNode *node = m_cameraMap.m_sentinel.next;
    while (node != m_cameraMap.End()) {
        node->value->OnDeactivate();
        Camera *cam = node->value;
        uint32_t poolId = ClassFactory_ClassOf(cam);
        if (poolId != 0x5B) {
            cam->~Camera();
            ClassFactory_FreeObject(poolId, cam);
        } else {
            delete cam;
        }
        node = node->next;
    }
    m_cameraMap.m_poolHead = m_cameraMap.m_inlineNodes;
    m_cameraMap.m_freeCount = 0;
    m_cameraMap.m_activeCount = 0;
    CameraMapNode *end = m_cameraMap.End();
    m_cameraMap.m_sentinel.next = end;
    m_cameraMap.m_sentinel.prev = end;
    ObjectPool_Destroy(0x20);
    ObjectPool_Destroy(0x21);
}

// FUNCTION: DRIVER 0x005AC730
void CameraController::RegisterOrReplaceCamera(CameraPtr camera, const uint32_t &handle, int32_t copyFlag) {
    CameraMapIterator it = m_cameraMap.FindIter(handle);
    if (it != m_cameraMap.EndIter()) {
        it.m_node->value->OnDeactivate();
        camera->CopyStateFrom(handle, CameraPtr(it.m_node->value), static_cast<bool8_t>(copyFlag));
        Camera *oldCam = it.m_node->value;
        uint32_t poolId = ClassFactory_ClassOf(oldCam);
        if (poolId != 0x5B) {
            oldCam->~Camera();
            ClassFactory_FreeObject(poolId, oldCam);
        } else {
            delete oldCam;
        }
    } else {
        it = CameraMapIterator(m_cameraMap.FindOrInsert(CameraMapPair(handle, 0)).first);
    }
    it.m_node->value = camera.m_ptr;
    camera->SnapshotPreviousState();
}

// FUNCTION: DRIVER 0x005AC810
void CameraController::DeleteCamera(uint32_t handle) {
    CameraMapNode *node = m_cameraMap.Find(handle);
    if (node != m_cameraMap.End()) {
        node->value->OnDeactivate();
        Camera *cam = node->value;
        uint32_t poolId = ClassFactory_ClassOf(cam);
        if (poolId != 0x5B) {
            cam->~Camera();
            ClassFactory_FreeObject(poolId, cam);
        } else {
            delete cam;
        }
        m_cameraMap.Erase(node);
    }
}

// FUNCTION: DRIVER 0x005ACAA0
CameraMapInsertResult CameraMap::FindOrInsert(const CameraMapPair &entry) {
    CameraMapRange range = EqualRange(entry.first);
    CameraMapInsertResult result;
    if (range.first != range.second) {
        result.first = range.first;
        result.second = 0;
        return result;
    }
    result.first = InsertBefore(range.first, entry).m_node;
    result.second = 1;
    return result;
}

// FUNCTION: DRIVER 0x005ACB00
CameraController *CameraController::ScalarDeletingDtor(uint32_t flags) {
    this->CameraController::~CameraController();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// ============================================================================
// CameraSceneManager (12 single-TU EXACT MATCH functions;
// 0x005ADDE0 CaptureInitialViewportCamera is in spike_cross_tu.cpp because it
// calls CameraController::FindByViewport from a separate TU in Driver.exe)
// ============================================================================

// FUNCTION: DRIVER 0x005ACB90
CameraSceneOutput *CameraSceneManager::GetOutputState() {
    return &m_outputState;
}

// FUNCTION: DRIVER 0x005ACBD0
CameraSceneTarget *CameraSceneManager::GetActiveTargetBinding() {
    return &m_activeTargetBinding;
}

// FUNCTION: DRIVER 0x005ACC10
void CameraSceneManager::Suspend() {
    if (m_state != 5) {
        m_savedState = m_state;
        m_state = 5;
    }
}

// FUNCTION: DRIVER 0x005AD4F0
uint32_t CameraSceneManager::GetSplineNodeCount() const {
    return m_splineNodes.m_count;
}

// FUNCTION: DRIVER 0x005AD500
CameraSplineNode *CameraSceneManager::GetSplineNode(uint32_t index) {
    if (index >= m_splineNodes.m_count) {
        static CameraSplineNode s_defaultNode;
        s_defaultNode.m_param40 = 0.0f;
        s_defaultNode.m_transform.SetIdentity();
        return &s_defaultNode;
    }
    return &m_splineNodes.Nodes()[index];
}

// FUNCTION: DRIVER 0x005AD5A0
void CameraSceneManager::AppendSplineNode(CameraSplineNode node) {
    if (m_splineNodes.m_count < 99) {
        m_splineNodes.PushBack(node);
    }
}

// FUNCTION: DRIVER 0x005ADAF0
void CameraSceneManager::Resume() {
    if (m_state == 5) {
        m_state = m_savedState;
        if (m_savedState == 3) {
            EnterPausedSceneMode(0, 0);
        }
    }
}

// FUNCTION: DRIVER 0x005ADF30
void CameraSceneManager::ClearScene() {
    DeactivateSceneCamera();
    m_outputState.m_fovRadians = 1.0471976f;
    m_outputState.m_upVector = Vec4fInit(0.0f, 1.0f, 0.0f, 0.0f);
    {
        Mat44fOps id;
        id.SetIdentity();
        m_outputState.m_worldMatrix = id;
    }
    m_useCustomClipPlanes = 0;
    ResetState();
}

// FUNCTION: DRIVER 0x005AE3E0
void CameraSceneManager::SetTrackingTargets(CameraSceneTrackingBlock block) {
    bool changed = false;
    if (block.m_secondary.m_mode != 1) {
        m_trackingBlock.m_secondary.m_mode = block.m_secondary.m_mode;
        m_trackingBlock.m_secondary.m_targetPtr = block.m_secondary.m_targetPtr;
        m_trackingBlock.m_secondary.m_offset = block.m_secondary.m_offset;
        changed = true;
    }
    if (block.m_primary.m_mode != 1) {
        m_trackingBlock.m_primary.m_mode = block.m_primary.m_mode;
        m_trackingBlock.m_primary.m_targetPtr = block.m_primary.m_targetPtr;
        m_trackingBlock.m_primary.m_offset = block.m_primary.m_offset;
        changed = true;
    }
    m_trackingBlock.m_overrideFlag = block.m_overrideFlag;
    if (changed) {
        CameraSceneTarget emptyTarget(0, 0xFFFFFFFFu, 0, 0);
        SetTargetBinding(emptyTarget);
    }
}

// FUNCTION: DRIVER 0x005AE5A0
CameraSceneManager::~CameraSceneManager() {
    ClearScene();
    GetCameraSystemProxy()->DeleteCamera(m_sceneCameraId);
    ObjectPool_Destroy(0x22);
}

// FUNCTION: DRIVER 0x005AE720
CameraSceneManager::CameraSceneManager() {
}

// FUNCTION: DRIVER 0x005AE790
CameraSceneManager *CameraSceneManager::ScalarDeletingDtor(uint32_t flags) {
    this->CameraSceneManager::~CameraSceneManager();
    if ((flags & 1) != 0) {
        operator delete(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x005ACB70 SIZE 18
void CameraSceneManager::SetParallelRemaining(uint32_t count) {
    m_parallelRemaining = count;
    m_parallelMaxDuration = 0.0f;
}

// FUNCTION: DRIVER 0x005ACBE0 SIZE 13
void CameraSceneManager::SetSceneDebugGraphics(bool8_t value) {
    m_sceneDebugGraphics = value;
}

// FUNCTION: DRIVER 0x005ACC00 SIZE 13
void CameraSceneManager::SetSyncToReplay(bool8_t value) {
    m_syncToReplay = value;
}

CameraRegistry g_CameraRegistry;                    // 0x016ED53C
