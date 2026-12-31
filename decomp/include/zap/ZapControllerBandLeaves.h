#ifndef DSF_SPIKE_000F07E0_ZAP_CONTROLLER_LEAVES_H
#define DSF_SPIKE_000F07E0_ZAP_CONTROLLER_LEAVES_H

#include "vehicle/GameVehicleHandle.h"
#include "dsf_decomp.h"
#include "zap/ZapCameraHandle.h"
#include "zap/ZapCore.h"
#include "zap/ZapSettings.h"
#include "zap/ZapVisualComponent.h"
#include "zap/ZapCallbackMgr.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(cond, name) typedef char dsf_layout_assert_##name[(cond) ? 1 : -1]
#endif

class ZapCamera {
public:
    uint8_t m_pad_000[0x4E0];
    int32_t m_localId;                // +0x4E0
    uint8_t m_pad_4E4[0x02];
    bool    m_cameraCollisionEnabled; // +0x4E6
    uint8_t m_pad_4E7;
};

class ZapInputController : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x30];

    void InjectOverrideInput(float panY, float panX, bool8_t actionPressed);
};

class ZapAttackControllerFull : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x70];
    int32_t m_state;
    uint8_t m_pad_88[0x4D];
    bool8_t m_overchargeShakeMode;
    uint8_t m_pad_D6[0xA6];
    GameVehicle *m_targetVehicle;
    uint8_t m_pad_180[0xB0];
};

class ZapTargetSelectorFull : public ZapTargetSelector {
public:
    uint8_t m_pad_20[0x0C];

    bool IsVehicleZappable(GameVehicleHandle vehicle);
};

class PlayerZapTransitionMgrFull : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x24];
};

class ZapCameraTargetControllerFull : public ZapCameraTargetController {
public:
    Vec4f   m_approachVelocity; // +0x54 (PlayerZapController +0x420)
    uint8_t m_pad_64[0x24];     // +0x64..+0x87
};

class ZapTimeControllerFull : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x18];
};

class ZapSpawnValidator : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x18];

    int32_t IsZapSpawnActive() const;
};

class PlayerZapController {
public:
    virtual ~PlayerZapController();

    uint8_t                       m_pad_004[0x0C0];
    ZapInputController            m_inputController;        // +0x0C4
    ZapAttackControllerFull       m_attackController;       // +0x108
    ZapTargetSelectorFull         m_targetSelector;         // +0x338
    PlayerZapTransitionMgrFull    m_transitionMgr;          // +0x364
    PlayerZapState                m_zapState;               // +0x39C
    ZapCameraTargetControllerFull m_cameraTargetController; // +0x3CC
    ZapVisualController           m_visualController;       // +0x454
    ZapCallbackMgr                m_callbackMgr;            // +0x544
    uint8_t                       m_pad_56C[0x090];
    ZapVehicleListMgr             m_vehicleLists;           // +0x5FC
    ZapTimeControllerFull         m_timeController;         // +0xAE0
    ZapSpawnValidator             m_spawnController;        // +0xB0C
    uint8_t                       m_pad_B38[0x020];
    ZapSettings                   m_settings;               // +0xB58..+0xED7
    int32_t                       m_localId;                // +0xED8
    ZapCamera                    *m_zapCamera;              // +0xEDC
    bool8_t                       m_enterLevel0Active;      // +0xEE0
    uint8_t                       m_pad_EE1[3];

    bool              RemoveChallengeVehicle(GameVehicleHandle vehicle);
    bool              AddLockedVehicle(GameVehicleHandle vehicle);
    bool              RemoveLockedVehicle(GameVehicleHandle vehicle);
    void              ExitZapCB(GameVehicleHandle vehicle, bool skipFlag);
    void              SetZapActionTeleport(const Vec4f &pos, float speed, float time);
    ZapLevelSettings *GetLevelSettings(ZapLevel level);
    bool              IsInputEnabled() const;
    void              SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool stopOnInput);
    void              ZapCameraSetTargetPos(const Vec4f &pos);
    void              SetLevelCameraCollision(ZapLevel level, bool enable);
    void              SetZapCamera(ZapCamera *camera);
};

class ZapController {
public:
    PlayerZapController m_players[2]; // +0x000 (stride 0xEE4)

    ~ZapController();
    bool8_t                 IsInZapOrTransitioning(int32_t playerIdx);
    GameVehicleHandle GetTargetedGameVehicle(int32_t localId) const;
    void                    InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);

    void              RemoveChallengeVehicle(int32_t localId, GameVehicleHandle vehicle);
    void              AddLockedVehicle(int32_t localId, GameVehicleHandle vehicle);
    void              RemoveLockedVehicle(int32_t localId, GameVehicleHandle vehicle);
    ZapLevelSettings *GetLevelSettings(int32_t localId, ZapLevel level);
    void              ExitZapCBForPlayer(int32_t localId, GameVehicleHandle vehicle, bool skipFlag);
    void              SetZapActionTrackVehicle(int32_t localId, GameVehicleHandle vehicle, bool stopOnInput);
    void              SetZapActionTeleport(int32_t localId, const Vec4f &pos, float speed, float time);
    void              ZapCameraSetTargetPosForPlayer(int32_t localId, const Vec4f &pos);
    void              SetZapCameraVelocities(int32_t localId, ZapLevel level, float velocity);
    void              SetLevelRotationSpeed(int32_t localId, int32_t level, float rotationSpeed);
    void              SetLevelOrientationSpeed(int32_t localId, int32_t level, float orientationSpeed);
    void              SetMomentumFromVehicle(int32_t localId, int32_t unusedLevel, float momentum);
    void              SetMomentumToVehicle(int32_t localId, int32_t unusedLevel, float momentum);
    void              SetLevelTargetCollision(int32_t localId, int32_t level, bool enabled);
    void              SetZapCamera(int32_t localId, ZapCamera *camera);
    void              SetCameraCollision(int32_t localId, ZapLevel level, bool enabled);
    void              SetLevelCanReorient(int32_t localId, int32_t level, bool enabled);
    void              SetLevelDistanceFromTarget(int32_t localId, int32_t level, float distance);
    void              SetLevelCanZapUp(int32_t localId, int32_t level, bool enabled);
    void              SetLevelRollMultiplier(int32_t localId, int32_t level, float rollMult);
    void              SetZapInTime(int32_t localId, float durationSec);
    void              SetZapOutTime(int32_t localId, float durationSec);
    void              SetZapTransitionMaxSpeed(int32_t localId, float maxSpeed);
    Vec4f             GetApproachVelocity(int32_t localId) const;
    bool              IsInputEnabled(int32_t localId) const;
};

DSF_LAYOUT_ASSERT(sizeof(ZapCamera) == 0x4E8, ZapCamera_size);
DSF_LAYOUT_ASSERT(offsetof(ZapCamera, m_localId) == 0x4E0, ZapCamera_m_localId);
DSF_LAYOUT_ASSERT(offsetof(ZapCamera, m_cameraCollisionEnabled) == 0x4E6, ZapCamera_m_cameraCollisionEnabled);
DSF_LAYOUT_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);
DSF_LAYOUT_ASSERT(sizeof(ZapAttackControllerFull) == 0x230, ZapAttackControllerFull_size);
DSF_LAYOUT_ASSERT(sizeof(ZapTargetSelectorFull) == 0x2C, ZapTargetSelectorFull_size);
DSF_LAYOUT_ASSERT(sizeof(PlayerZapTransitionMgrFull) == 0x38, PlayerZapTransitionMgrFull_size);
DSF_LAYOUT_ASSERT(sizeof(ZapTimeControllerFull) == 0x2C, ZapTimeControllerFull_size);
DSF_LAYOUT_ASSERT(sizeof(ZapSpawnValidator) == 0x2C, ZapSpawnValidator_size);
DSF_LAYOUT_ASSERT(sizeof(ZapCameraTargetControllerFull) == 0x88, ZapCameraTargetControllerFull_size);
DSF_LAYOUT_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);
DSF_LAYOUT_ASSERT(sizeof(ZapController) == 0x1DC8, ZapController_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ZapCameraTargetControllerFull, m_approachVelocity) == 0x54, ZapCameraTargetControllerFull_m_approachVelocity);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapController, m_cameraTargetController) == 0x3CC, PlayerZapController_m_cameraTargetController);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapController, m_settings) == 0xB58, PlayerZapController_m_settings);
DSF_LAYOUT_ASSERT(offsetof(ZapController, m_players) == 0x00, ZapController_m_players);
#endif
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_levels) == 0x000, ZapSettings_m_levels);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param310) == 0x310, ZapSettings_m_param310);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param314) == 0x314, ZapSettings_m_param314);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_leaveLevel0Param) == 0x360, ZapSettings_m_leaveLevel0Param);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_param364) == 0x364, ZapSettings_m_param364);
DSF_LAYOUT_ASSERT(offsetof(ZapSettings, m_angleRateClamp) == 0x368, ZapSettings_m_angleRateClamp);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_camParam08) == 0x08, ZapLevelSettings_m_camParam08);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_targetHeight) == 0x28, ZapLevelSettings_m_targetHeight);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_panSpeed) == 0x2C, ZapLevelSettings_m_panSpeed);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_fovOrSpool30) == 0x30, ZapLevelSettings_m_fovOrSpool30);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_zoomRate34) == 0x34, ZapLevelSettings_m_zoomRate34);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_zoomRate38) == 0x38, ZapLevelSettings_m_zoomRate38);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_canZoomOut) == 0x4A, ZapLevelSettings_m_canZoomOut);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_canAdjustZoom4E) == 0x4E, ZapLevelSettings_m_canAdjustZoom4E);
DSF_LAYOUT_ASSERT(offsetof(ZapLevelSettings, m_flag50) == 0x50, ZapLevelSettings_m_flag50);

DSF_LAYOUT_ASSERT(offsetof(ZapAttackControllerFull, m_state) == 0x84, ZapAttackControllerFull_m_state);
DSF_LAYOUT_ASSERT(offsetof(ZapAttackControllerFull, m_overchargeShakeMode) == 0xD5, ZapAttackControllerFull_m_overchargeShakeMode);
DSF_LAYOUT_ASSERT(offsetof(ZapAttackControllerFull, m_targetVehicle) == 0x17C, ZapAttackControllerFull_m_targetVehicle);

#endif // DSF_SPIKE_000F07E0_ZAP_CONTROLLER_LEAVES_H
