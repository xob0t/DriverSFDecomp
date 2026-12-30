#ifndef DSF_GAMEVEHICLELEAVES_H
#define DSF_GAMEVEHICLELEAVES_H

#include "dsf_decomp.h"
#include "vehicle/VehicleHandle.h"
#include "world/SpatialRoadProxy.h"
#include "ai/PtrHandleArg.h"
#include "cutscene/CutscenePtrHandle.h"
#include <stddef.h>


class GameVehicle;

class TowingLink {
public:
    GameVehicle *m_tractor;   // +0x00
    GameVehicle *m_trailer;   // +0x04
    uint8_t      m_pad_08[0x6D];
    bool8_t      m_isCoupled; // +0x75
    uint8_t      m_pad_76[0x02];
};

DSF_LAYOUT_ASSERT(sizeof(TowingLink) == 0x78, tl_size);
DSF_LAYOUT_ASSERT(offsetof(TowingLink, m_tractor) == 0x00, tl_tractor);
DSF_LAYOUT_ASSERT(offsetof(TowingLink, m_trailer) == 0x04, tl_trailer);

class GameVehicle {
public:
    void             *m_vftable;              // +0x000
    uint8_t           m_pad_004[0x528];       // +0x004..+0x52B
    int32_t           m_raceId;               // +0x52C
    uint8_t           m_pad_530[0x44];        // +0x530..+0x573
    TowingLink       *m_towingLink;           // +0x574
    SpatialRoadProxy *m_spatialRoadProxy;     // +0x578
    uint8_t           m_pad_57C[0x40];        // +0x57C..+0x5BB
    uint32_t          m_roleOverride;         // +0x5BC
    uint8_t           m_pad_5C0[0x17];        // +0x5C0..+0x5D6
    uint8_t           m_simModeLockMask;      // +0x5D7
    uint8_t           m_hideReasonMask;       // +0x5D8
    uint8_t           m_pad_5D9[0x03];        // +0x5D9..+0x5DB
    bool              m_zapAttackGlowEnabled; // +0x5DC
    uint8_t           m_pad_5DD[0x0A];        // +0x5DD..+0x5E6
    bool              m_isActive;             // +0x5E7
    uint8_t           m_pad_5E8[0x0C];        // +0x5E8..+0x5F3

    void SetRoleOverride(uint32_t role);
    bool IsActive() const;
    void SetZapAttackGlowEnabled(bool enabled);
    PtrHandle<TowingLink> GetTowingLink();
    bool8_t GetHideFlagBit3() const;
    int32_t GetRaceId() const;
    void SetRaceId(int32_t raceId);
    void ClearTrailerSyncFlags(uint8_t mask);
    PtrHandleArg<SpatialRoadProxy> GetSpatialRoadProxy() const;
    VehicleHandle GetChildVehicle() const;
    PtrHandleArg<GameVehicle> GetParentVehicle() const;
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_raceId) == 0x52C, gv_race_id);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_towingLink) == 0x574, gv_towing_link);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spatialRoadProxy) == 0x578, gv_road_proxy);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_roleOverride) == 0x5BC, gv_role_override);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_simModeLockMask) == 0x5D7, gv_sim_lock);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_hideReasonMask) == 0x5D8, gv_hide_mask);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_zapAttackGlowEnabled) == 0x5DC, gv_zap_glow);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_isActive) == 0x5E7, gv_is_active);
DSF_LAYOUT_ASSERT(sizeof(GameVehicle) == 0x5F4, gv_size);


#endif // DSF_GAMEVEHICLELEAVES_H
