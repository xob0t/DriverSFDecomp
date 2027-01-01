#ifndef DSF_RENDER_SCENE_RENDER_CAMERA_H
#define DSF_RENDER_SCENE_RENDER_CAMERA_H

#include "common/CameraMatrixOps.h"

class SceneRenderCamera {
public:
    Mat44fOps m_viewMatrix;      // +0x000
    Mat44fOps m_projMatrix;      // +0x040
    Mat44fOps m_viewProjMatrix;  // +0x080
    Mat44fOps m_worldMatrix;     // +0x0C0
    float     m_nearClip;        // +0x100
    float     m_farClip;         // +0x104
    float     m_fovXRad;         // +0x108
    float     m_aspectRatio;     // +0x10C
    bool8_t   m_dirtyFlag;       // +0x110
    bool8_t   m_scaleNearByFov;  // +0x111
    uint8_t   m_pad_112[2];      // +0x112

    SceneRenderCamera();

    const Mat44f &GetRenderWorldMatrix() const;
    void UpdateMatrices();
    Vec4f GetForwardVector() const;
    void SetProjectionMatrix(const Mat44f &proj);
    void SetWorldAndProjectionMatrices(const Mat44f &view, const Mat44f &proj);
    void SetWorldMatrix(const Mat44f &world);
    const Mat44f &GetProjectionMatrix();
    const Mat44f &GetViewProjMatrix();
    const Mat44f &FlushDirtyMatrices();
    void ProjectWorldToScreenUV(Vec4f *out, Vec4f worldPos);
};


DSF_LAYOUT_ASSERT(sizeof(SceneRenderCamera) == 0x114, scene_camera_size);
DSF_LAYOUT_ASSERT(offsetof(SceneRenderCamera, m_scaleNearByFov) == 0x111, scene_camera_fov_scale);

#endif
