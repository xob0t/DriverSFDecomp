#ifndef DSF_DECOMP_ZAP_CORE_H
#define DSF_DECOMP_ZAP_CORE_H

#include "common/SimulationSpeed.h"
#include "dsf_decomp.h"
#include "zap/ZapShieldZoneMgr.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"

class GameVehicle;
class PlayerZapController;

#include "zap/ZapLevel.h"

#include "zap/PlayerZapState.h"

class ZapAttackController {
public:
    uint8_t  m_pad_00[0xA4];
    int32_t  m_postAttackCooldownTicks; // +0xA4

    bool IsUnblocked() const;
};

#include "zap/ZapVehicleListMgr.h"

#include "zap/ZapTimeController.h"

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

#include "zap/PlayerZapTransitionMgr.h"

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

#include "zap/ZapCameraTargetController.h"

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
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(ZapTimeController) == 0x2C, ZapTimeController_size);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(ZapTimeController, m_forceSlowMoAtLevel0) == 0x2A, ZapTimeController_m_forceSlowMoAtLevel0);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_activeTask) == 0x18, PlayerZapTransitionMgr_m_activeTask);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_savedCameraType) == 0x20, PlayerZapTransitionMgr_m_savedCameraType);
DSF_ZAP_CORE_STATIC_ASSERT(offsetof(PlayerZapTransitionMgr, m_requestedCameraMode) == 0x24, PlayerZapTransitionMgr_m_overrideCameraType);
#endif
DSF_ZAP_CORE_STATIC_ASSERT(sizeof(ZapComponentBaseV) == 0x14, ZapComponentBaseV_size);
#undef DSF_ZAP_CORE_STATIC_ASSERT

#endif // DSF_DECOMP_ZAP_CORE_H
