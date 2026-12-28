#include "replay/ReplayCore.h"

// FUNCTION: DRIVER 0x0073B3B0
ReplayStreamHeader *ReplaySystem::GetActiveStreamHeader() const {
    if (m_activeStream != 0) {
        return &m_activeStream->m_header;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0073B3D0
ReplayStreamHeader *ReplaySystem::GetSaveStreamHeader() const {
    if (m_saveStream != 0) {
        return &m_saveStream->m_header;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0073BB20
bool __cdecl ReplayCamera::IsVehicleAttachedMode(int32_t mode) {
    switch (mode) {
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}

// FUNCTION: DRIVER 0x0073C420
void ReplayCamera::SetCameraFlag1FD(bool8_t enabled) {
    m_cameraFlag1FD = enabled;
    if (m_currentCamera != 0) {
        m_currentCamera->m_flag1FD = enabled;
    }
}

// FUNCTION: DRIVER 0x0073C510
void ReplayCamera::SetCustomTransform(const Mat44f *mat, float fov) {
    ApplyTransform(mat, fov);
}
