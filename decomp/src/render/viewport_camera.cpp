#include "render/RenderViewport.h"
#include "render/SceneRenderCamera.h"
#include "camera/CameraControllerScene.h"

// FUNCTION: DRIVER 0x00699B30 SIZE 42
void RenderViewport::SetScaleNearByFov(bool value) {
    if (external_camera)
        external_camera->m_fovScaleNearZ = value;
    else
        active->m_scaleNearByFov = value;
}

// FUNCTION: DRIVER 0x00699BB0 SIZE 103
void RenderViewport::ProjectWorldToScreenUV(Vec4f *out, Vec4f pos) {
    if (external_camera)
        external_camera->ProjectWorldToScreenUV(out, pos);
    else
        active->ProjectWorldToScreenUV(out, pos);
}
