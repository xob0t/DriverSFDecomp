#ifndef DSF_CAMERA_SCENE_OUTPUT_SHARED_H
#define DSF_CAMERA_SCENE_OUTPUT_SHARED_H

#include "common/CameraMatrixOps.h"

struct CameraSceneOutput {
    float     m_fovRadians;      // +0x00
    Mat44fOps m_worldMatrix;     // +0x04
    Mat44fOps m_prevWorldMatrix; // +0x44
    Vec4f     m_upVector;        // +0x84
    int32_t   m_behaviourType;   // +0x94
    uint32_t  m_extraParam438;   // +0x98

    __declspec(noinline) CameraSceneOutput();
};

DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_worldMatrix) == 0x04, cso_wmat);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_prevWorldMatrix) == 0x44, cso_pmat);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneOutput, m_upVector) == 0x84, cso_up);
DSF_LAYOUT_ASSERT(sizeof(CameraSceneOutput) == 0x9C, cso_size);

#endif
