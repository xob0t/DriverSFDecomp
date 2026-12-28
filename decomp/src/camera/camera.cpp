#include "camera/CameraSystem.h"

// Translation Unit 2 of 2: Camera (0x005AB4B0..0x005AB680, 14 functions)

// FUNCTION: DRIVER 0x005AB4B0
void Camera::InterpolateRenderMatrix(float alpha) {
    Mat44f tmp;
    m_renderMatrix = *Mat4_InterpolateBasisAndPos(&tmp, &m_prevMatrix, &m_matrix, alpha, 1, 2);
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB500
void Camera::SnapshotPreviousState() {
    m_prevFovRadians = m_fovRadians;
    m_prevMatrix = m_matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB530
int32_t Camera::GetViewport() const {
    return m_viewport;
}

// FUNCTION: DRIVER 0x005AB540
void Camera::SetMatrix(const Mat44f &matrix) {
    m_matrix = matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB570
const Mat44f &Camera::GetMatrix() const {
    return m_matrix;
}

// FUNCTION: DRIVER 0x005AB580
void Camera::SetPrevMatrix(const Mat44f &matrix) {
    m_prevMatrix = matrix;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB5B0
const Mat44f &Camera::GetPrevMatrix() const {
    return m_prevMatrix;
}

// FUNCTION: DRIVER 0x005AB5C0
float Camera::GetFov() const {
    return m_fovRadians;
}

// FUNCTION: DRIVER 0x005AB600
void Camera::SetFov(float fovRadians) {
    m_fovRadians = fovRadians;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB620
void Camera::SetPrevFov(float prevFovRadians) {
    m_prevFovRadians = prevFovRadians;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB640
float Camera::GetAspectRatio() const {
    return m_aspectRatio;
}

// FUNCTION: DRIVER 0x005AB650
void Camera::SetAspectRatio(float aspectRatio) {
    m_aspectRatio = aspectRatio;
    m_matricesDirty = 1;
}

// FUNCTION: DRIVER 0x005AB670
float Camera::GetNearZ() const {
    return m_nearZ;
}

// FUNCTION: DRIVER 0x005AB680
void Camera::SetNearZ(float nearZ) {
    m_nearZ = nearZ;
    m_matricesDirty = 1;
}
