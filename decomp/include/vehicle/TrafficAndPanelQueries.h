#ifndef DSF_VEHICLE_TRAFFICANDPANELQUERIES_H
#define DSF_VEHICLE_TRAFFICANDPANELQUERIES_H

#include "common/dsf_base.h"

struct TrafficLaneChain {
    uint8_t pad_00[0x164];
    int32_t trackId;
};

struct CivilianLaneRestrictions {
    struct Link { Link *prev; Link *next; };
    struct Node : Link { int32_t trackId; };
    uint8_t pad_00[0x5CA84D];
    bool8_t enabled;
    uint8_t pad_5CA84E[6];
    bool8_t checkAbandoned;
    uint8_t pad_5CA855[0x18F];
    Link tracks;

    bool IsLaneTrackStopped(const TrafficLaneChain *lane) const;
    bool IsLaneTrackAbandoned(const TrafficLaneChain *lane) const;
};

struct DeformPanelState {
    uint8_t data[0x3C];
};

struct VehiclePanelState {
    uint8_t pad_00[0x850];
    Mat44f inCarArms;
    uint8_t pad_890[0x250];
    int32_t partCount;
    uint8_t pad_AE4[0x120];
    DeformPanelState *panels;
    uint8_t pad_C08[0x4A];
    bool8_t panel2Open;
    uint8_t pad_C53[5];
    int16_t panel2Active;

    void SetInCarArmsMatrix(const Mat44f *matrix);
    int32_t IsPanel2Idle() const;
    DeformPanelState *GetDeformPanelState(int32_t index) const;
};

struct VelocityProvider {
    virtual void Slot00() = 0;
    virtual void Slot04() = 0;
    virtual void Slot08() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot10() = 0;
    virtual void Slot14() = 0;
    virtual void Slot18() = 0;
    virtual void GetLinearVelocity(Vec4f *out) = 0;
};

struct VehicleActorVelocity {
    uint8_t pad_00[8];
    VelocityProvider *physics;

    Vec4f *GetLinearVelocity(Vec4f *out);
    Vec4f *GetFullBodyLinearVelocity(Vec4f *out, uint32_t unused);
};

DSF_LAYOUT_ASSERT(sizeof(CivilianLaneRestrictions::Link) == 8, lane_link_size);
DSF_LAYOUT_ASSERT(offsetof(CivilianLaneRestrictions::Node, trackId) == 8, lane_track_id);
DSF_LAYOUT_ASSERT(sizeof(DeformPanelState) == 0x3C, panel_stride);
DSF_LAYOUT_ASSERT(sizeof(VelocityProvider) == 4, velocity_provider);
DSF_LAYOUT_ASSERT(offsetof(TrafficLaneChain, trackId) == 0x164, TrafficLaneChain_trackId);
DSF_LAYOUT_ASSERT(offsetof(CivilianLaneRestrictions, enabled) == 0x5CA84D, CivilianLaneRestrictions_enabled);
DSF_LAYOUT_ASSERT(offsetof(CivilianLaneRestrictions, checkAbandoned) == 0x5CA854, CivilianLaneRestrictions_checkAbandoned);
DSF_LAYOUT_ASSERT(offsetof(CivilianLaneRestrictions, tracks) == 0x5CA9E4, CivilianLaneRestrictions_tracks);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelState, inCarArms) == 0x850, VehiclePanelState_inCarArms);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelState, partCount) == 0xAE0, VehiclePanelState_partCount);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelState, panels) == 0xC04, VehiclePanelState_panels);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelState, panel2Open) == 0xC52, VehiclePanelState_panel2Open);
DSF_LAYOUT_ASSERT(offsetof(VehiclePanelState, panel2Active) == 0xC58, VehiclePanelState_panel2Active);
DSF_LAYOUT_ASSERT(offsetof(VehicleActorVelocity, physics) == 0x8, VehicleActorVelocity_physics);

#endif
