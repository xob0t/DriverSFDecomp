#ifndef DSF_DECOMP_ZAP_CORE_H
#define DSF_DECOMP_ZAP_CORE_H

#include "common/SimulationSpeed.h"
#include "dsf_decomp.h"
#include "zap/ZapShieldZoneMgr.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"

class GameVehicle;
class PlayerZapController;

struct ZapLevel {
    int32_t value;
    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
    ZapLevel(const ZapLevel &other) : value(other.value) {}
    bool operator==(const ZapLevel &other) const { return value == other.value; }
    bool operator!=(const ZapLevel &other) const { return value != other.value; }
};

class PlayerZapState : public ZapComponentBase {
public:
    int32_t m_currentLevel;       // +0x14
    int32_t m_requestedLevel;     // +0x18
    int32_t m_level1C;            // +0x1C
    float   m_cameraLevelFloat;   // +0x20
    int32_t m_committedLevel;     // +0x24
    float   m_transitionProgress; // +0x28
    bool8_t m_flag2C;             // +0x2C
    bool8_t m_overrideAltitude;   // +0x2D

    ZapLevel GetCurrentLevel() const;
    ZapLevel GetRequestedLevel() const;
};

class ZapAttackController {
public:
    uint8_t  m_pad_00[0xA4];
    int32_t  m_postAttackCooldownTicks; // +0xA4

    bool IsUnblocked() const;
};

class ZapVehicleListMgr {
public:
    uint8_t                         m_pad_00[0x14];
    void                           *m_destructionListenerVtbl;   // +0x14
    FixedPoolList<GameVehicle *, 32> m_challengePoolA;           // +0x18 (sentinel @ +0x1A4)
    FixedPoolList<GameVehicle *, 32> m_challengePoolB;           // +0x1AC
    FixedPoolList<GameVehicle *, 15> m_lockedPool;               // +0x340 (sentinel @ +0x400)
    FixedPoolList<GameVehicle *, 16> m_unlockedPool;             // +0x408 (sentinel @ +0x4D4)
    float                           m_missionAudioPreviewRangeSq; // +0x4DC
    bool8_t                         m_allVehiclesLockedByDefault; // +0x4E0

    bool AddChallengeVehicle(GameVehicle *veh);
    bool RemoveChallengeVehicle(GameVehicle *veh);
    bool AddLockedVehicle(GameVehicle *veh);
    bool RemoveLockedVehicle(GameVehicle *veh, bool8_t skipUnregister);
    bool IsChallengeVehicle(GameVehicle *veh) const;
    bool IsLockedVehicle(GameVehicle *veh) const;
    bool IsUnlockedVehicle(GameVehicle *veh) const;
    bool8_t GetAllVehiclesLocked() const;
};

class ZapTimeController {
public:
    uint8_t m_pad_00[0x14];
    float   m_slowMotionMultiplier; // +0x14
    float   m_desiredSimSpeed;      // +0x18
    float   m_appliedSimSpeed;      // +0x1C
    float   m_param20;              // +0x20
    int32_t m_savedLevel24;         // +0x24
    bool8_t m_timeControlDisabled;  // +0x28
    bool8_t m_forceApplySpeed;      // +0x29
    bool8_t m_forceSlowMoAtLevel0;  // +0x2A

    void ApplySpeed(float speed);
};

class IZapTransitionTask {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void vslot6() = 0;
    virtual void RetargetPoint(const Vec4f *pt, float param) = 0; // +0x1C
};

class PlayerZapTransitionMgr {
public:
    uint8_t             m_pad_00[0x18];
    IZapTransitionTask *m_activeTask;         // +0x18
    uint8_t             m_pad_1C[4];
    int32_t             m_savedCameraType;    // +0x20
    int32_t             m_overrideCameraType; // +0x24

    int32_t GetResolvedCameraMode() const;
    void SetTransitionTargetPoint(const Vec4f *pt, float param);
};

#include "vehicle/GameVehicleHandle.h"

class ZapComponentBaseV {
public:
    virtual ~ZapComponentBaseV();
    virtual void Update(float dt);
    virtual void SetEnabled(bool enabled);

    PlayerZapController *m_owner;         // +0x04
    bool                 m_enabled;       // +0x08
    uint8_t              m_pad_09[3];
    uint32_t             m_tickCountdown; // +0x0C
    uint32_t             m_tickInterval;  // +0x10
};

class ZapCameraTargetController : public ZapComponentBaseV {
public:
    uint8_t m_pad_14[0x2C];
    Vec4f   m_targetPos;          // +0x40
    float   m_groundHeightOffset; // +0x50

    Vec4f GetTargetPos() const;
    void SetTargetPos(const Vec4f &pos);
    void SetZapActionTrackVehicle(GameVehicleHandle vehicle, bool8_t stopOnInput);
};

class ZapTargetSelector : public ZapComponentBaseV {
public:
    uint8_t      m_pad_14[4];
    GameVehicle *m_rayTargetVehicle; // +0x18
    GameVehicle *m_overrideVehicle;  // +0x1C

    void              SetTarget(GameVehicle *veh, bool isOverride);
    GameVehicleHandle GetTarget() const;
};

#include <stddef.h>
#define DSF_ZAP_CORE_STATIC_ASSERT(cond, name) typedef char dsf_zap_core_sa_##name[(cond) ? 1 : -1]
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(PlayerZapState) == 0x30, PlayerZapState_size);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapAttackController, m_postAttackCooldownTicks) == 0xA4, ZapAttackController_m_postAttackCooldownTicks);
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, ZapVehicleListMgr_size);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapVehicleListMgr, m_destructionListenerVtbl) == 0x14, ZapVehicleListMgr_m_destructionListenerVtbl);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapVehicleListMgr, m_challengePoolA) == 0x18, ZapVehicleListMgr_m_challengePoolA);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapVehicleListMgr, m_lockedPool) == 0x340, ZapVehicleListMgr_m_lockedPool);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapVehicleListMgr, m_unlockedPool) == 0x408, ZapVehicleListMgr_m_unlockedPool);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapVehicleListMgr, m_allVehiclesLockedByDefault) == 0x4E0, ZapVehicleListMgr_m_allVehiclesLockedByDefault);
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(ZapTimeController) == 0x2C, ZapTimeController_size);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapTimeController, m_slowMotionMultiplier) == 0x14, ZapTimeController_m_slowMotionMultiplier);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapTimeController, m_appliedSimSpeed) == 0x1C, ZapTimeController_m_appliedSimSpeed);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapTimeController, m_timeControlDisabled) == 0x28, ZapTimeController_m_timeControlDisabled);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapTimeController, m_forceSlowMoAtLevel0) == 0x2A, ZapTimeController_m_forceSlowMoAtLevel0);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_activeTask) == 0x18, PlayerZapTransitionMgr_m_activeTask);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_savedCameraType) == 0x20, PlayerZapTransitionMgr_m_savedCameraType);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_overrideCameraType) == 0x24, PlayerZapTransitionMgr_m_overrideCameraType);
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(ZapComponentBaseV) == 0x14, ZapComponentBaseV_size);
#undef DSF_ZAP_CORE_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_CORE_H
