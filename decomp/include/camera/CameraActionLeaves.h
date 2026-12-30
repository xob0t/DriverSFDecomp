#ifndef DSF_CAMERA_ACTION_LEAVES_H
#define DSF_CAMERA_ACTION_LEAVES_H

#include "camera/CameraSceneManager.h"
#include "common/dsf_base.h"

struct CameraSceneLookPoint {
    Vec4f m_position;
    void *m_vehicle;
    int32_t m_mode;
};
struct CameraScenePoint {
    Vec4f m_position;
    Vec4f m_up;
    void *m_vehicle;
    int32_t m_mode;
};
struct CameraSceneAction {
    void *m_vftable;
    int32_t m_actionType;
    CameraSceneLookPoint m_lookSpec;
    CameraScenePoint m_posSpec;
    float m_fovRadians;
    bool8_t m_hasFov;
    uint8_t m_pad4d[3];
    float m_startTime, m_endTime;
    bool8_t m_triggerFlag, m_flag59, m_flag5a;
    uint8_t m_pad5b;
    CameraSceneTarget m_targetBinding;
    CameraSceneTrackingBlock m_trackingBlock;
    bool8_t m_hasResolvedPose, m_firstEvalPending, m_isEnded;
    void OnEnd();
    void SetStartTime(float value);
    void SetEndTime(float value);
    float GetStartTime();
    float GetEndTime();
    float GetDuration();
    bool8_t IsParallelOrInstantFlag();
    bool8_t GetFlag5A();
    void SetTrackingBlock(CameraSceneTrackingBlock value);
    void SetTargetBinding(const CameraSceneTarget *value);
};
struct ICamShake {
    bool8_t m_channelEnabled[4];
    uint8_t m_pad04[0x2c];
    float m_ch1SpeedParams[5];
    uint8_t m_pad44[0x2c];
    float m_ch0AngleParams[5];
    uint8_t m_pad84[0x2c];
    float m_ch2ImpactParams[2];
    uint8_t m_padb8[0x20];
    float m_ch3HandheldParams[5];
    uint8_t m_padEc[4];
    void SetChannelEnabled(int32_t index, bool8_t value);
    void SetChannel0Params(float a, float b, float c, float d, float e);
    void SetChannel1Params(float a, float b, float c, float d, float e);
    void SetChannel3Params(float a, float b, float c, float d, float e);
};
// The flag is nested in flyto_state (+0x240) in fields.jsonl.
struct ICamFlyToState {
    uint8_t m_pad00[0x0c];
    int32_t m_transitionActiveFlag;
    uint8_t m_pad10[0x88];
};
struct ICamShot {
    void **m_vftable;
    uint8_t m_pad04[0x10];
    float quality_score;
    float shot_elapsed_sec;
    uint8_t m_pad1c[0xa4];
    ICamShake m_shake;
    Mat44f m_vehicleAttachOffsetMatrix;
    uint8_t m_pad1f0[0x50];
    ICamFlyToState m_flytoState;
    bool IsTransitionActive();
    void AdvanceElapsedTime(float seconds);
    void SetQualityScoreClamped(float score);
};


DSF_LAYOUT_ASSERT(sizeof(CameraSceneLookPoint) == 0x18, cam_action_look_size);
DSF_LAYOUT_ASSERT(sizeof(CameraScenePoint) == 0x28, cam_action_point_size);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneAction, m_startTime) == 0x50, cam_action_start);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneAction, m_targetBinding) == 0x5c, cam_action_target);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneAction, m_trackingBlock) == 0x6c, cam_action_tracking);
DSF_LAYOUT_ASSERT(offsetof(CameraSceneAction, m_isEnded) == 0xa2, cam_action_ended);
DSF_LAYOUT_ASSERT(offsetof(ICamShake, m_ch1SpeedParams) == 0x30, cam_action_ch1);
DSF_LAYOUT_ASSERT(offsetof(ICamShake, m_ch0AngleParams) == 0x70, cam_action_ch0);
DSF_LAYOUT_ASSERT(offsetof(ICamShake, m_ch2ImpactParams) == 0xb0, cam_action_ch2);
DSF_LAYOUT_ASSERT(offsetof(ICamShake, m_ch3HandheldParams) == 0xd8, cam_action_ch3);
DSF_LAYOUT_ASSERT(sizeof(ICamShake) == 0xf0, cam_action_shake_size);
DSF_LAYOUT_ASSERT(offsetof(ICamShot, quality_score) == 0x14, shot_quality);
DSF_LAYOUT_ASSERT(offsetof(ICamShot, shot_elapsed_sec) == 0x18, shot_elapsed);
DSF_LAYOUT_ASSERT(offsetof(ICamShot, m_flytoState) == 0x240, cam_action_flyto);
DSF_LAYOUT_ASSERT(offsetof(ICamFlyToState, m_transitionActiveFlag) == 0x0c, cam_action_transition);

// Partial layouts for the target list, road candidates and nitro effect.
struct IntelligentCamera {
    uint8_t m_pad_00[0x1840];
    int32_t m_targetCount;

    int32_t GetTargetCount() const;
};

struct ICamRoadCandidatePool {
    uint8_t m_pad_00[0x10];
    int32_t m_count;
    int32_t m_cursor;

    void Clear();
};

struct ICamTarget {
    uint8_t m_pad_00[6];
    bool8_t m_useCustomForward;

    void SetUseCustomForward(bool8_t enabled);
};

// These handlers consume 0x20 bytes of arguments without reading them.
struct CameraEffectArgs {
    uint8_t m_data[0x20];
};

struct CameraEffectRam {
    bool8_t m_isStopping;

    void Stop(CameraEffectArgs args);
};

struct CameraEffectPullBack {
    uint8_t m_pad00[0x0C];
    bool8_t m_isActive;
    bool8_t m_isFinished;

    void Stop(CameraEffectArgs args);
    void Resume(CameraEffectArgs args);
};

struct CameraEffectNitro {
    uint8_t m_pad_00[0xA1];
    bool8_t m_isStopping;
    bool8_t m_isFinished;

    void Stop(CameraEffectArgs args);
    bool8_t IsFinished() const;
};

void __cdecl ShiftRenderFlags_AndMask(uint8_t *flag, uint8_t mask);

DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_targetCount) == 0x1840, camera_target_count);
DSF_LAYOUT_ASSERT(offsetof(ICamRoadCandidatePool, m_count) == 0x10, road_candidate_count);
DSF_LAYOUT_ASSERT(offsetof(ICamRoadCandidatePool, m_cursor) == 0x14, road_candidate_cursor);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_useCustomForward) == 6, camera_target_forward);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectNitro, m_isFinished) == 0xA2, nitro_finished);

DSF_LAYOUT_ASSERT(sizeof(CameraEffectArgs) == 0x20, camera_effect_arg_size);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectRam, m_isStopping) == 0, ram_stopping);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectPullBack, m_isActive) == 0x0C, pullback_active);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectPullBack, m_isFinished) == 0x0D, pullback_finished);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectNitro, m_isStopping) == 0xA1, nitro_stopping);

#endif
