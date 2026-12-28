#include "camera/CameraControllerScene.h"

// Cross-TU verified EXACT MATCH functions (2 functions):
// In Driver.exe, Camera (0x005AB4B0..0x005AC3F0), CameraController
// (0x005AC460..0x005ACB00), and CameraSceneManager (0x005ACB90..0x005AE790)
// were compiled as separate TUs. When compiled in the same TU as their callees
// (Camera::GetBehaviourType / CameraController::FindByViewport), VC9 performs
// intra-TU register-usage / escape analysis that alters register allocation.
// When compiled in their own TU (this file), both match 100% byte-for-byte.

// FUNCTION: DRIVER 0x005AC4B0
CameraPtr CameraController::FindByBehaviorType(int32_t behaviourType) {
    CameraMapNode *node = m_cameraMap.m_sentinel.next;
    while (node != m_cameraMap.End()) {
        if (node->value->GetBehaviourType() == behaviourType) {
            return CameraPtr(node->value);
        }
        node = node->next;
    }
    return CameraPtr(0);
}

// FUNCTION: DRIVER 0x005ADDE0
void CameraSceneManager::CaptureInitialViewportCamera() {
    if (m_snapshotCaptured == 0) {
        CameraPtr cam = GetCameraControllerProxy()->FindByViewport(0);
        m_outputState.m_fovRadians = cam.m_ptr->GetFov();
        m_outputState.m_worldMatrix = static_cast<const Mat44fOps &>(cam.m_ptr->GetMatrix());
        m_snapshotCaptured = 1;
    }
}
