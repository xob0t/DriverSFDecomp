#ifndef DSF_DECOMP_PLAYER_ZAP_CONTROLLER_H
#define DSF_DECOMP_PLAYER_ZAP_CONTROLLER_H

#include "dsf_decomp.h"
#include "zap/ZapCameraHandle.h"
#include "zap/ZapCore.h"
#include "zap/ZapSettings.h"
#include <stddef.h>

#define DSF_DECOMP_STATIC_ASSERT(cond, name) typedef char dsf_static_assert_##name[(cond) ? 1 : -1]

extern ZapLevel ZapLevel_Zero;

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

    bool              IsVehicleZappable(GameVehicleHandle vehicle);
};

class PlayerZapTransitionMgrFull : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x24];
};

class ZapCameraTargetControllerFull : public ZapCameraTargetController {
public:
    uint8_t m_pad_54[0x34];
};

#include "zap/ZapVisualComponent.h"

#include "zap/ZapCallbackMgr.h"

class ZapTimeControllerFull : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x18];
};

class ZapSpawnValidator : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x18];

    int32_t IsZapSpawnActive() const;
};

class ZapCutsceneStateSnapshot {
public:
    bool    m_componentEnabled00;  // +0x00
    bool    m_componentEnabled01;  // +0x01
    bool    m_componentEnabled02;  // +0x02
    bool    m_componentEnabled03;  // +0x03
    bool    m_componentEnabled04;  // +0x04
    bool    m_componentEnabled05;  // +0x05
    bool    m_componentEnabled06;  // +0x06
    bool    m_componentEnabled07;  // +0x07
    bool    m_componentEnabled08;  // +0x08
    bool    m_componentEnabled09;  // +0x09
    bool    m_componentEnabled10;  // +0x0A
    bool    m_componentEnabled11;  // +0x0B
    bool    m_componentEnabled12;  // +0x0C
    bool    m_componentEnabled13;  // +0x0D
    bool    m_componentEnabled14;  // +0x0E
    bool    m_timeControlDisabled; // +0x0F
    bool    m_selectionSuppressed; // +0x10
    uint8_t m_pad_11[3];           // +0x11..+0x13
    int32_t m_savedCurrentLevel;   // +0x14
    int32_t m_savedRequestedLevel; // +0x18

    ZapCutsceneStateSnapshot();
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

    void                 SetTargetedVehicle(GameVehicleHandle vehicle);
    GameVehicleHandle    GetTargetedVehicle() const;
    void                 SetZapSelectionColour(const Vec4f &primaryRgba, const Vec4f &secondaryRgba);
    float GetZapSelectionRadiusMajor() const;
    void SetZapSelectionRadiusMajor(float value);
    float GetZapSelectionRadiusMinor() const;
    void SetZapSelectionRadiusMinor(float value);
    float GetZapSelectionParamB4() const;
    void SetZapSelectionParamB4(float value);
    void ZapAttackShoot();
    void ZapAttackLowAbilityWarning();
    void SetZapSelectionHeightOffset(float offset);
    void SetVisualFlagD1();
    GameVehicleHandle GetZapAttackVehicle() const;
    bool                 IsVehicleZappable(GameVehicleHandle vehicle);
    bool                 AddChallengeVehicle(GameVehicleHandle vehicle);
    bool                 RemoveChallengeVehicle(GameVehicleHandle vehicle);
    bool                 AddLockedVehicle(GameVehicleHandle vehicle);
    bool                 RemoveLockedVehicle(GameVehicleHandle vehicle);
    bool                 IsLockedVehicle(GameVehicleHandle vehicle) const;
    bool                 IsUnlockedVehicle(GameVehicleHandle vehicle) const;
    bool8_t              GetAllVehiclesLocked() const;
    void                 InjectAutoPilotInput(float panY, float panX, bool8_t actionPressed);
    void                 ExitZapCB(GameVehicleHandle vehicle, bool skipFlag);
    void                 SetZapActionTeleport(const Vec4f &pos, float speed, float time);
    bool                 IsInZapOrTransitioning() const;
    Vec4f                GetZapCameraTargetPos() const;
    ZapLevelSettings    *GetLevelSettings(ZapLevel level);
    void                 ClearVisualFlashEffect();
    bool                 IsZapSpawnActive() const;
    bool                 IsInputEnabled() const;
    void                 CreateShiftVisualEffect();
    int32_t              IsShiftVisualEffectActive() const;
    void                 DestroyShiftVisualEffect();
    void                 EnableOnlineControllers(bool enable);
    void                 SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool stopOnInput);
    void                 ZapCameraSetTargetPos(const Vec4f &pos);
    void                 SetLevelCameraCollision(ZapLevel level, bool enable);
    void                 SetZapCamera(ZapCamera *camera);
    void                 SyncCameraAndGroundHeight();
    PlayerZapController *ScalarDeletingDtor(uint8_t flags);
};

extern void __cdecl GameAllocator_Free(void *ptr);

DSF_DECOMP_STATIC_ASSERT(sizeof(ZapComponentBaseV) == 0x14, ZapComponentBaseV_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapInputController) == 0x44, ZapInputController_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapAttackControllerFull) == 0x230, ZapAttackControllerFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapTargetSelectorFull) == 0x2C, ZapTargetSelectorFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(PlayerZapTransitionMgrFull) == 0x38, PlayerZapTransitionMgrFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapStateFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapCameraTargetControllerFull) == 0x88, ZapCameraTargetControllerFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapVisualController) == 0xF0, ZapVisualController_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapCallbackMgr) == 0x28, ZapCallbackMgr_size);
DSF_DECOMP_STATIC_ASSERT(offsetof(ZapCallbackMgr, m_owner) == 0x04, off_cb_owner);
DSF_DECOMP_STATIC_ASSERT(offsetof(ZapCallbackMgr, m_callbackCtx) == 0x08, off_cb_ctx);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, ZapVehicleListMgr_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapTimeControllerFull) == 0x2C, ZapTimeControllerFull_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapSpawnValidator) == 0x2C, ZapSpawnValidator_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapLevelSettings) == 0x54, ZapLevelSettings_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(ZapCutsceneStateSnapshot) == 0x1C, ZapCutsceneStateSnapshot_size);
DSF_DECOMP_STATIC_ASSERT(sizeof(PlayerZapController) == 0xEE4, PlayerZapController_size);

DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_inputController) == 0x0C4, off_input);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_attackController) == 0x108, off_attack);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_targetSelector) == 0x338, off_target);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_transitionMgr) == 0x364, off_trans);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_zapState) == 0x39C, off_state);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_cameraTargetController) == 0x3CC, off_camtarget);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_visualController) == 0x454, off_visual);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_callbackMgr) == 0x544, off_cb);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_vehicleLists) == 0x5FC, off_vehlists);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_timeController) == 0xAE0, off_time);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_spawnController) == 0xB0C, off_spawn);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_settings) == 0xB58, off_settings);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_localId) == 0xED8, off_localid);
DSF_DECOMP_STATIC_ASSERT(offsetof(PlayerZapController, m_zapCamera) == 0xEDC, off_cam);

DSF_DECOMP_STATIC_ASSERT(offsetof(ZapCamera, m_localId) == 0x4E0, zap_cam_local_id);
DSF_DECOMP_STATIC_ASSERT(offsetof(ZapCamera, m_cameraCollisionEnabled) == 0x4E6, zap_cam_col_enabled);

DSF_DECOMP_STATIC_ASSERT(offsetof(ZapAttackControllerFull, m_state) == 0x84, ZapAttackControllerFull_m_state);
DSF_DECOMP_STATIC_ASSERT(offsetof(ZapAttackControllerFull, m_overchargeShakeMode) == 0xD5, ZapAttackControllerFull_m_overchargeShakeMode);
DSF_DECOMP_STATIC_ASSERT(offsetof(ZapAttackControllerFull, m_targetVehicle) == 0x17C, ZapAttackControllerFull_m_targetVehicle);

#endif // DSF_DECOMP_PLAYER_ZAP_CONTROLLER_H
