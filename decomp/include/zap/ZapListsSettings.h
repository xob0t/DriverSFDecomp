#ifndef DSF_DECOMP_ZAP_LISTS_SETTINGS_H
#define DSF_DECOMP_ZAP_LISTS_SETTINGS_H

#include "common/PointerArgHandle.h"
#include "zap/ZapComponentBase.h"
#include "zap/ZapVehiclePool.h"
#include "zap/ZapSettings.h"

inline void *__cdecl operator new(unsigned int, void *where) {
    return where;
}

class GameVehicle;
class PlayerZapController;

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted(GameVehicle *veh) = 0;
};

struct DeletionListenerPtr;

class GameVehicle {
public:
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

struct ZapLevel {
    int32_t value;
    ZapLevel() {}
    ZapLevel(int32_t v) : value(v) {}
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
    float    GetTransitionProgress() const;
};

class PlayerZapController {
public:
    uint8_t        m_pad_00[0x39C];
    PlayerZapState m_zapState; // +0x39C
};

class ZapVehicleListMgr : public ZapComponentBase, public IVehicleDeletionListener {
public:
    FixedPoolList<GameVehicle *, 32> m_challengePoolA;             // +0x18 (sentinel @ +0x1A4)
    FixedPoolList<GameVehicle *, 32> m_challengePoolB;             // +0x1AC
    FixedPoolList<GameVehicle *, 15> m_lockedPool;                 // +0x340 (sentinel @ +0x400)
    FixedPoolList<GameVehicle *, 16> m_unlockedPool;               // +0x408 (sentinel @ +0x4D4)
    float                            m_missionAudioPreviewRangeSq; // +0x4DC
    bool8_t                          m_allVehiclesLockedByDefault; // +0x4E0

    ZapVehicleListMgr();
    virtual void Init(PlayerZapController *owner);
    virtual ~ZapVehicleListMgr();
    virtual void Update();
    virtual void OnVehicleDeleted(GameVehicle *veh);

    void ClearAll();
    bool8_t GetAllVehiclesLocked() const;
    bool RemoveChallengeVehicle(GameVehicle *veh);
    bool RemoveLockedVehicle(GameVehicle *veh, bool8_t skipUnregisterListener);
    bool RemoveUnlockedVehicle(GameVehicle *veh, bool8_t skipUnregisterListener);
    bool AddChallengeVehicle(GameVehicle *veh);
    bool AddLockedVehicle(GameVehicle *veh);
    bool IsUnlockedVehicle(GameVehicle *veh) const {
        return m_unlockedPool.Contains(veh);
    }
    bool AddUnlockedVehicle(GameVehicle *veh);

private:
    PointerArgHandle GetDeletionListenerHandle() {
        return static_cast<IVehicleDeletionListener *>(this);
    }
};

#endif // DSF_DECOMP_ZAP_LISTS_SETTINGS_H
