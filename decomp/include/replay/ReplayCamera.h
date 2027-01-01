#ifndef DSF_REPLAY_REPLAY_CAMERA_H
#define DSF_REPLAY_REPLAY_CAMERA_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class Camera;

struct ReplayMat44f : public Mat44f {
    void SetIdentity();
};

struct ReplayCameraKeyframe {
    Vec4f m_pos;  // +0x00
    Vec4f m_rot;  // +0x10
    float m_fov;  // +0x20
    float m_time; // +0x24
};

class ReplayFreeCamController {
public:
    Mat44f  m_worldMatrix;    // +0x00
    Vec4f   m_linearVelocity; // +0x40
    float   m_pitchVelocity;  // +0x50
    float   m_yawVelocity;    // +0x54
    float   m_fov;            // +0x58
    uint8_t m_pad_5C[0x70];   // +0x5C..+0xCC

    ~ReplayFreeCamController();
    uint32_t Update();
};

class ReplayCamera {
public:
    int32_t                 m_mode;              // +0x00
    uint32_t                m_cameraHandle;      // +0x04
    Camera                 *m_currentCamera;     // +0x08
    bool8_t                 m_cameraFlag1FD;     // +0x0C
    uint8_t                 m_pad_0D[3];
    ReplayCameraKeyframe    m_primaryKf0;        // +0x10
    ReplayCameraKeyframe    m_primaryKf1;        // +0x38
    ReplayCameraKeyframe    m_secondaryKf0;      // +0x60
    ReplayCameraKeyframe    m_secondaryKf1;      // +0x88
    ReplayMat44f            m_cachedMatrix;      // +0xB0
    float                   m_cachedFov;         // +0xF0
    bool8_t                 m_snapPrevTransform; // +0xF4
    bool8_t                 m_pendingCutFlush;   // +0xF5
    uint8_t                 m_pad_F6[2];
    ReplayFreeCamController m_freeCamController; // +0xF8..+0x1C4

    ~ReplayCamera();
    void SetCameraFlag1FD(bool8_t enabled);
    void SetPrimaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1);
    void SetSecondaryKeyframes(const ReplayCameraKeyframe *kf0, const ReplayCameraKeyframe *kf1);
    void RequestSnapCut();
    void ResetToElevatedIdentity();
    void ApplyTransform(const Mat44f *mat, float fov);
    void SetCustomTransform(const Mat44f *mat, float fov);
    void UpdateFreeCam(float dt);
    void DestroyActiveCamera();
    static bool __cdecl IsVehicleAttachedMode(int32_t mode);
};

DSF_LAYOUT_ASSERT(sizeof(ReplayMat44f) == 0x40, ReplayMat44f_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayCameraKeyframe) == 0x28, ReplayCameraKeyframe_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayFreeCamController) == 0xCC, ReplayFreeCamController_size);
DSF_LAYOUT_ASSERT(sizeof(ReplayCamera) == 0x1C4, ReplayCamera_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayCamera, m_primaryKf0) == 0x10, ReplayCamera_m_primaryKf0);
DSF_LAYOUT_ASSERT(offsetof(ReplayCamera, m_freeCamController) == 0xF8, ReplayCamera_m_freeCamController);

#endif // DSF_REPLAY_REPLAY_CAMERA_H
