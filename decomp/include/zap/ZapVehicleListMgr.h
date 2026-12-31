#ifndef DSF_ZAP_VEHICLE_LIST_MGR_H
#define DSF_ZAP_VEHICLE_LIST_MGR_H

#include "common/PointerArgHandle.h"
#include "zap/ZapVehicleDeletionListener.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"
#include <stddef.h>

class GameVehicle;
class PlayerZapController;

class ZapVehicleListMgr : public ZapComponentBase, public IVehicleDeletionListener {
public:
    FixedPoolList<GameVehicle *, 32> m_challengePoolA;             // +0x18 (sentinel @ +0x1A4)
    FixedPoolList<GameVehicle *, 32> m_challengePoolB;             // +0x1AC
    FixedPoolList<GameVehicle *, 15> m_lockedPool;                 // +0x340 (sentinel @ +0x400)
    FixedPoolList<GameVehicle *, 16> m_unlockedPool;               // +0x408 (sentinel @ +0x4D4)
    float                            m_missionAudioPreviewRangeSq; // +0x4DC
    bool8_t                          m_allVehiclesLockedByDefault; // +0x4E0
    uint8_t                          m_pad_4E1[3];

    ZapVehicleListMgr();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapVehicleListMgr();
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    void ClearAll();
    __declspec(noinline) void SetAllVehiclesLocked(bool8_t locked);
    bool8_t GetAllVehiclesLocked() const;
    bool AddChallengeVehicle(GameVehicle *veh);
    bool RemoveChallengeVehicle(GameVehicle *veh);
    bool AddLockedVehicle(GameVehicle *veh);
    bool RemoveLockedVehicle(GameVehicle *veh, bool8_t skipUnregisterListener);
    bool IsChallengeVehicle(GameVehicle *veh) const;
    bool IsLockedVehicle(GameVehicle *veh) const;
    bool IsUnlockedVehicle(GameVehicle *veh) const;
    bool AddUnlockedVehicle(GameVehicle *veh);
    bool RemoveUnlockedVehicle(GameVehicle *veh, bool8_t skipUnregisterListener);
    ZapVehicleListMgr *ScalarDeletingDtor(uint8_t flags);

private:
    PointerArgHandle GetDeletionListenerHandle() {
        return static_cast<IVehicleDeletionListener *>(this);
    }
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZVLM_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ZapVehicleListMgr) == 0x4E4, zvlm_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(ZapVehicleListMgr, m_challengePoolA) == 0x18, zvlm_poolA);
DSF_LAYOUT_ASSERT(offsetof(ZapVehicleListMgr, m_lockedPool) == 0x340, zvlm_locked);
DSF_LAYOUT_ASSERT(offsetof(ZapVehicleListMgr, m_unlockedPool) == 0x408, zvlm_unlocked);
DSF_LAYOUT_ASSERT(offsetof(ZapVehicleListMgr, m_allVehiclesLockedByDefault) == 0x4E0, zvlm_allLocked);
#endif
#ifdef DSF_LOCAL_ZVLM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZVLM_ASSERT
#endif

#endif // DSF_ZAP_VEHICLE_LIST_MGR_H
