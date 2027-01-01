#ifndef DSF_CAMERA_ACTION_LEAVES_H
#define DSF_CAMERA_ACTION_LEAVES_H

#include "camera/CameraSceneManager.h"
#include "world/ResourceRegistry.h"
#include "common/dsf_base.h"
#include "camera/CameraSystemService.h"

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
    void SetFlag5A(bool8_t value);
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
    void AddImpactShake(float deltaAmplitude, float period);
};
// The flag is nested in flyto_state (+0x240) in fields.jsonl.
struct ICamFlyToState {
    uint8_t m_pad00[0x0c];
    int32_t m_transitionActiveFlag;
    uint8_t m_pad10[0x88];
    void Reset();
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
    __declspec(noinline) void Deactivate();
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
    uint8_t m_pad_1844[0x1920 - 0x1844];
    int32_t m_activeTargetIndex;
    uint8_t m_pad_1924[4];
    ICamShot m_activeShot;
    uint8_t m_pad_1c00[0x403C - 0x1C00];
    bool8_t m_queueFlag403c;
    uint8_t m_pad_403d[0x4078 - 0x403D];
    int32_t m_activeEventMode;
    uint8_t m_pad_407c[0x40A3 - 0x407C];
    bool8_t m_eventFlag40a3;
    uint8_t m_pad_40a4;
    bool8_t m_eventFlag40a5;

    void ResetActiveShot();
    int32_t GetTargetCount() const;
    float GetMinimumFov() const;
    float GetMaximumFov() const;
    void SignalMode5();
};

class GameVehicle;

struct ICamFixedCandidatePool {
    int32_t count;
    int32_t cursor;
    Vec4f positions[16];
};

struct ICamVehicleCandidatePool {
    float lastQueryTime;
    Vec4f lastQueryPosition;
    uint32_t count;
    uint32_t cursor;
    GameVehicle *vehicles[32];

    void Push(GameVehicle *vehicle, Vec4f position, float time);
};

struct ICamRoadCandidatePool {
    Vec4f lastQueryPosition;
    int32_t m_count;
    int32_t m_cursor;
    uint8_t entries[64][0x14];

    void Clear();
};

struct ICamShotCandidateBank {
    ICamFixedCandidatePool fixed_pool;
    ICamVehicleCandidatePool vehicle_pool;
    ICamRoadCandidatePool road_pool;
    uint8_t pad6BC[4];
    ICamShot scratch_shot;
    int32_t round_robin_pool_index;

    void ResetCursors();
    void ClearAll();
};

DSF_LAYOUT_ASSERT(sizeof(ICamFixedCandidatePool) == 0x108, camera_fixed_pool);
DSF_LAYOUT_ASSERT(sizeof(ICamVehicleCandidatePool) == 0x9C, camera_vehicle_pool);
DSF_LAYOUT_ASSERT(offsetof(ICamVehicleCandidatePool, count) == 0x14, camera_vehicle_count);
DSF_LAYOUT_ASSERT(offsetof(ICamVehicleCandidatePool, vehicles) == 0x1C, camera_vehicles);
DSF_LAYOUT_ASSERT(sizeof(ICamRoadCandidatePool) == 0x518, camera_road_pool);
DSF_LAYOUT_ASSERT(offsetof(ICamShotCandidateBank, vehicle_pool) == 0x108, camera_bank_vehicles);
DSF_LAYOUT_ASSERT(offsetof(ICamShotCandidateBank, road_pool) == 0x1A4, camera_bank_roads);
DSF_LAYOUT_ASSERT(offsetof(ICamShotCandidateBank, scratch_shot) == 0x6C0, camera_bank_shot);
DSF_LAYOUT_ASSERT(offsetof(ICamShotCandidateBank, round_robin_pool_index) == 0x998, camera_pool_index);

struct ICamTarget {
    uint8_t m_pad_00[4];
    bool8_t m_isActive;
    bool8_t m_useRawPosition;
    bool8_t m_useCustomForward;
    uint8_t m_pad_07;
    int32_t m_targetKind;
    GameVehicle *m_vehicle;
    Vec4f m_position;
    Vec4f m_customForward;
    Vec4f m_predictedPosition;
    bool8_t m_listenerRegistered;

    float GetSpeed();
    void SetCustomForward(const Vec4f *direction);
    void SetUseCustomForward(bool8_t enabled);
    bool8_t IsActive() const;
    int32_t GetKind() const;
    bool Reset(uint32_t);
    Vec4f GetPredictedPosition() const;
    dsf::ObjectHandle<GameVehicle> GetVehicle() const;
};

// The completion callback takes the effect type in one stack word.
// Scoring's ICameraEffectListener takes two and is a different interface.
struct CameraEffectCompletionListener;
struct CameraEffectSystem {
    uint8_t m_pad00[0x21C];
    FixedArray<CameraEffectCompletionListener *, 4> m_listeners;

    void AddListener(CameraEffectCompletionListener *listener);
    void RemoveListener(CameraEffectCompletionListener *listener);
};

DSF_LAYOUT_ASSERT(offsetof(CameraEffectSystem, m_listeners) == 0x21C, effect_listeners);
typedef FixedArray<CameraEffectCompletionListener *, 4> CameraCompletionListeners;
DSF_LAYOUT_ASSERT(offsetof(CameraEffectSystem, m_listeners) + offsetof(CameraCompletionListeners, m_size) == 0x22C, effect_listener_count);
DSF_LAYOUT_ASSERT(sizeof(CameraEffectSystem) == 0x230, effect_system_size);

// These handlers consume 0x20 bytes of arguments without reading them.
struct CameraEffectArgs {
    uint8_t m_data[0x20];
};

struct CameraEffectRam {
    bool8_t m_isStopping;
    bool8_t m_isFinished;
    uint8_t m_pad_02[2];
    float   m_zOffsetFilter[4];
    uint8_t m_pad_14[0x50];
    int32_t m_ramPhase;
    uint8_t m_pad_68[0x08];
    float   m_chargeRatio;
    float   m_impactStrength;
    uint8_t m_pad_78[0x38];

    void Stop(CameraEffectArgs args);
    bool8_t IsFinished() const;
    void UpdateParams(CameraEffectParams params);
};

struct CameraEffectPullBack {
    float   m_param0;
    float   m_pullbackDistance;
    float   m_behaviourScale;
    bool8_t m_isActive;
    bool8_t m_isFinished;

    CameraEffectPullBack();
    void Stop(CameraEffectArgs args);
    void Resume(CameraEffectArgs args);
    void UpdateParams(CameraEffectParams params);
};

struct CameraEffectNitro {
    uint8_t m_pad_00[0xA1];
    bool8_t m_isStopping;
    bool8_t m_isFinished;

    void Stop(CameraEffectArgs args);
    bool8_t IsFinished() const;
};

void __cdecl ShiftRenderFlags_AndMask(uint8_t *flag, uint8_t mask);
void __cdecl ShiftRenderFlags_ApplyOverride(bool8_t *flag, int32_t overrideMode);
float __cdecl Math_Clamp01(float value);

struct ListenerNotifyBinder {
    void (__thiscall *m_fn)(void *, int32_t);
    int32_t m_effectType;

    ListenerNotifyBinder(void (__thiscall *fn)(void *, int32_t), int32_t effectType)
        : m_fn(fn), m_effectType(effectType) {}
};
DSF_LAYOUT_ASSERT(sizeof(ListenerNotifyBinder) == 0x08, ListenerNotifyBinder_size);

ListenerNotifyBinder __cdecl CameraEffectListener_ForEachNotify(
    void **first, void **last, ListenerNotifyBinder binder);

struct ICamCandidateEntry {
    uint8_t m_pad_00[0x1C];
    float   m_qualityScore;
};
DSF_LAYOUT_ASSERT(offsetof(ICamCandidateEntry, m_qualityScore) == 0x1C, ICamCandidateEntry_score);

class ICamCandidateQueue {
public:
    ICamCandidateEntry m_entries[1];
    uint8_t            m_pad_20[0x2268];
    int32_t            m_count;

    float GetTopScore() const;
};
DSF_LAYOUT_ASSERT(offsetof(ICamCandidateQueue, m_count) == 0x2288, ICamCandidateQueue_count);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectRam, m_ramPhase) == 0x64, CameraEffectRam_ramPhase);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectRam, m_chargeRatio) == 0x70, CameraEffectRam_chargeRatio);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectRam, m_impactStrength) == 0x74, CameraEffectRam_impactStrength);
DSF_LAYOUT_ASSERT(sizeof(CameraEffectRam) == 0xB0, CameraEffectRam_size);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectPullBack, m_pullbackDistance) == 0x04, CameraEffectPullBack_dist);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectPullBack, m_behaviourScale) == 0x08, CameraEffectPullBack_scale);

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

DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_isActive) == 0x4, ICamTarget_m_isActive);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_targetKind) == 0x8, ICamTarget_m_targetKind);
DSF_LAYOUT_ASSERT(offsetof(CameraEffectRam, m_isFinished) == 0x1, CameraEffectRam_m_isFinished);
DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_queueFlag403c) == 0x403C, IntelligentCamera_m_queueFlag403c);
DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_activeEventMode) == 0x4078, IntelligentCamera_m_activeEventMode);
DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_eventFlag40a3) == 0x40A3, IntelligentCamera_m_eventFlag40a3);
DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_eventFlag40a5) == 0x40A5, IntelligentCamera_m_eventFlag40a5);

DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_vehicle) == 0xC, ICamTarget_m_vehicle);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_position) == 0x10, ICamTarget_m_position);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_customForward) == 0x20, ICamTarget_m_customForward);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_predictedPosition) == 0x30, ICamTarget_m_predictedPosition);
DSF_LAYOUT_ASSERT(offsetof(ICamTarget, m_listenerRegistered) == 0x40, ICamTarget_m_listenerRegistered);

DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_activeTargetIndex) == 0x1920, icam_target_index);
DSF_LAYOUT_ASSERT(offsetof(IntelligentCamera, m_activeShot) == 0x1928, icam_active_shot);
DSF_LAYOUT_ASSERT(sizeof(ICamShot) == 0x2D8, icam_shot_size);

#endif
