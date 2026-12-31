#ifndef DSF_ZAP_PLAYER_ZAP_TRANSITION_MGR_H
#define DSF_ZAP_PLAYER_ZAP_TRANSITION_MGR_H

#include "dsf_decomp.h"
#include "vehicle/GameVehicleHandle.h"
#include "zap/AsymmetricFloatFilter.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapHelperTypes.h"
#include "zap/ZapLevel.h"
#include <stddef.h>

class GameVehicle;
class PlayerZapController;
class IZapTransitionTask;

class PlayerZapTransitionMgr : public ZapComponentBase {
public:
    int32_t               m_state;               // +0x14
    IZapTransitionTask   *m_activeTask;          // +0x18
    GameVehicle          *m_attachedVehicle;     // +0x1C
    ZapCameraMode         m_savedCameraType;     // +0x20
    ZapCameraMode         m_requestedCameraMode; // +0x24
    AsymmetricFloatFilter m_fovFilter;           // +0x28..+0x37

    PlayerZapTransitionMgr();
    virtual void Init(PlayerZapController *owner);
    virtual ~PlayerZapTransitionMgr();
    virtual void Update();

    void SetAttachedVehicle(GameVehicle *veh) { m_attachedVehicle = veh; }

    int32_t GetResolvedCameraMode() const;
    void SetTransitionTargetPoint(const Vec4f *pt, float param);
    __declspec(noinline) void DestroyActiveTask();
    void CameraHandoff();
    __declspec(noinline) void ResetForNewTask();
    void CreateStandardTask();
    void CreateLeaveLevel0Task(float param);
    void CreateLeaveLevel5Task();
    void CreateEnterLevel5Task();
    void CreateSimpleEnterLevel0Task(GameVehicleHandle targetVeh);
    void ZapTransitionToPointTracking(const Vec4f *pt, bool8_t isLongDistance, float yawRad);
    void CreateEnterLevel0Task(
        GameVehicleHandle targetVeh,
        bool8_t isZapReturn,
        bool8_t flag4,
        bool8_t isLongDistance,
        bool8_t isTwoPhaseLongZap,
        bool8_t flag6,
        float param8);
    void Dispatch(const ZapLevel &fromLevel, const ZapLevel &toLevel);
    void AbortActiveTask();
    PlayerZapTransitionMgr *ScalarDeletingDtor(uint32_t flags);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_PZTM_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(PlayerZapTransitionMgr) == 0x38, pztm_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(PlayerZapTransitionMgr, m_state) == 0x14, pztm_state);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapTransitionMgr, m_activeTask) == 0x18, pztm_task);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapTransitionMgr, m_savedCameraType) == 0x20, pztm_saved);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapTransitionMgr, m_requestedCameraMode) == 0x24, pztm_req);
#endif
#ifdef DSF_LOCAL_PZTM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_PZTM_ASSERT
#endif

#endif // DSF_ZAP_PLAYER_ZAP_TRANSITION_MGR_H
