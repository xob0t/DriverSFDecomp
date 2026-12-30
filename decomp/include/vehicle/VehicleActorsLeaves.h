#ifndef DSF_VEHICLEACTORSLEAVES_H
#define DSF_VEHICLEACTORSLEAVES_H

#include "dsf_decomp.h"
#include "common/PointerArgHandle.h"
#include "minimap/KeyedMap16Entry.h"
#include "vehicle/VehicleHandle.h"
#include "vehicle/PhysicsVehicleHandle.h"
#include "vehicle/VehicleTrajectoryBuffer.h"
#include "vehicle/GameVehicleTuningOverrides.h"
#include "vehicle/VehicleSpecVsct.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif


class PhysicsVehicle;
class VehicleTrailComponent;

class GameVehicle {
public:
    bool IsVisualDeformationDisabled() const;
    GameVehicleTuningOverrides *GetTuningOverrides();
};

// ---------------------------------------------------------------------------
// Handle wrappers matching existing decomp/include/vehicle/ headers
// ---------------------------------------------------------------------------
struct GunTargetHandle {
    int32_t id;
    GunTargetHandle() : id(0) {}
    GunTargetHandle(uint32_t v) : id(static_cast<int32_t>(v)) {}
    bool operator==(const GunTargetHandle &rhs) const { return id == rhs.id; }
};

struct TrailComponentHandle {
    VehicleTrailComponent *ptr;
    TrailComponentHandle() : ptr(0) {}
    TrailComponentHandle(VehicleTrailComponent *p) : ptr(p) {}
    TrailComponentHandle(const TrailComponentHandle &o) : ptr(o.ptr) {}
};

struct TrajectoryHandle {
    VehicleTrajectoryBuffer *ptr;
    TrajectoryHandle() : ptr(0) {}
    TrajectoryHandle(VehicleTrajectoryBuffer *p) : ptr(p) {}
    VehicleTrajectoryBuffer *operator->() const { return ptr; }
};

class IRoleOwner {
public:
    virtual void VSlot00() = 0;
    virtual void OnVehicleRoleChanged(VehicleHandle veh) = 0;
};

struct RoleOwnerHandle {
    IRoleOwner *ptr;
    RoleOwnerHandle() : ptr(0) {}
    RoleOwnerHandle(IRoleOwner *p) : ptr(p) {}
    IRoleOwner *operator->() const { return ptr; }
};

// ---------------------------------------------------------------------------
// OccupantAnimController & DynamicVehicleActor
// ---------------------------------------------------------------------------
class OccupantAnimController {
public:
    uint8_t m_pad_000[0x38F];
    bool8_t m_hidden; // +0x38F
    bool    m_frozen; // +0x390
};

DSF_LAYOUT_ASSERT(offsetof(OccupantAnimController, m_hidden) == 0x38F, occ_hidden);
DSF_LAYOUT_ASSERT(offsetof(OccupantAnimController, m_frozen) == 0x390, occ_frozen);

class DynamicVehicleActor {
public:
    void                   *m_vftable;                 // +0x000
    float                   m_splineCollisionScale;    // +0x004
    PhysicsVehicle         *m_physicsVehicle;          // +0x008
    GameVehicle            *m_ownerGameVehicle;        // +0x00C
    uint8_t                 m_pad_010[0x38];           // +0x010..+0x047
    float                   m_stuckTimer;              // +0x048
    uint8_t                 m_pad_04C[0x09];           // +0x04C..+0x054
    bool8_t                 m_stuckTrackingActive;     // +0x055
    uint8_t                 m_pad_056;                 // +0x056
    bool                    m_splineStoppedFlag;       // +0x057
    uint32_t                m_runtimeState58;          // +0x058
    float                   m_collisionBlameTimer;     // +0x05C
    uint8_t                 m_pad_060[0x240];          // +0x060..+0x29F
    OccupantAnimController *m_occupantActors[4];       // +0x2A0
    uint8_t                 m_pad_2B0[0x10];           // +0x2B0..+0x2BF
    GameVehicle            *m_collisionBlameAttacker;  // +0x2C0

    PhysicsVehicleHandle GetPhysicsVehicle() const;
    OccupantAnimController *GetOccupantActor(uint32_t seatIndex);
    void SetOccupantVisible(int32_t seatIndex, bool visible);
    void SetOccupantFrozen(int32_t seatIndex, bool frozen);
    VehicleHandle GetCollisionBlameAttacker() const;
    bool IsCollisionBlameActive() const;
    float GetCollisionBlameTimer() const;
};

DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_physicsVehicle) == 0x008, dva_phys);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_stuckTimer) == 0x048, dva_stuck_timer);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_stuckTrackingActive) == 0x055, dva_stuck_flag);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_splineStoppedFlag) == 0x057, dva_spline_stopped);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_collisionBlameTimer) == 0x05C, dva_blame_timer);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_occupantActors) == 0x2A0, dva_occupants);
DSF_LAYOUT_ASSERT(offsetof(DynamicVehicleActor, m_collisionBlameAttacker) == 0x2C0, dva_blame_attacker);

// ---------------------------------------------------------------------------
// PhysicsVehicle & deformation / smoke-fire helpers
// ---------------------------------------------------------------------------

// Embedded at PhysicsVehicle+0x112C (m_smoke at +0x0C / PV+0x1138, 30 bytes per symbols/fields.jsonl).
#pragma pack(push, 2)
struct VehicleSmokeFireCtrl {
    uint8_t m_pad_00[0x0C];    // +0x00..+0x0B
    float   m_smoke;           // +0x0C
    float   m_fire;            // +0x10
    float   m_targetSmoke;     // +0x14
    float   m_targetFire;      // +0x18
    bool8_t m_smokeFireActive; // +0x1C
    bool8_t m_exhaustEnabled;  // +0x1D

    void StepTowardsTargets(float dt);
};
#pragma pack(pop)

// Layout-compatible with VehicleModelNode (sizeof == 0x50, symbols/fields.jsonl UpvhRecord).
struct UpvhRecord {
    uint8_t  m_pad_00[0x0A]; // +0x00..+0x09
    uint16_t subType;        // +0x0A
    uint8_t  m_pad_0C[0x12]; // +0x0C..+0x1D
    int16_t  partIndex;      // +0x1E
    uint8_t  m_pad_20[0x30]; // +0x20..+0x4F
};

// Layout-compatible with VehicleDeformablePartTransform (sizeof == 0xB0).
struct VehiclePartRestTransform {
    Mat44f  m_transform;    // +0x00..+0x3F
    uint8_t m_pad_40[0x60]; // +0x40..+0x9F
    Vec4f   m_restPosition; // +0xA0..+0xAF
};

// Per-detachable-part deformation state block (stride 0x3C) at PhysicsVehicle+0xC04.
struct PanelBodyState {
    uint8_t m_pad_00[0x10]; // +0x00..+0x0F
    float   m_deformLeft;   // +0x10
    float   m_deformRight;  // +0x14
    uint8_t m_pad_18[0x24]; // +0x18..+0x3B
};

class PhysicsVehicle {
public:
    void                          **m_vftable;                           // +0x0000
    uint8_t                         m_pad_0004[0xA4C];                   // +0x0004..+0x0A4F
    GameVehicle                    *m_ownerGameVehicle;                  // +0x0A50
    uint8_t                         m_pad_0A54[0x04];                    // +0x0A54..+0x0A57
    GunTargetHandle                 m_gunTargetId;                       // +0x0A58
    Vec4f                           m_gunTargetPosition;                 // +0x0A5C
    uint8_t                         m_pad_0A6C[0x38];                    // +0x0A6C..+0x0AA3
    CVehicleSpecification          *m_vehicleSpec;                       // +0x0AA4
    uint8_t                         m_pad_0AA8[0x04];                    // +0x0AA8..+0x0AAB
    UpvhRecord                     *m_modelNodes;                        // +0x0AAC
    const VehiclePartRestTransform *m_partRestTransforms;                // +0x0AB0
    uint8_t                         m_pad_0AB4[0x20];                    // +0x0AB4..+0x0AD3
    int32_t                        *m_detachableNodeIndices;             // +0x0AD4
    uint8_t                         m_pad_0AD8[0x08];                    // +0x0AD8..+0x0ADF
    uint32_t                        m_detachableCount;                   // +0x0AE0
    uint8_t                         m_pad_0AE4[0x120];                   // +0x0AE4..+0x0C03
    PanelBodyState                 *m_deformPanels;                      // +0x0C04
    uint8_t                         m_pad_0C08[0x1B];                    // +0x0C08..+0x0C22
    uint8_t                         m_cameraHideBitmask;                 // +0x0C23
    uint8_t                         m_pad_0C24[0x5B4];                   // +0x0C24..+0x11D7
    uint32_t                        m_specialPartIndicesAndEngineDmg[6]; // +0x11D8..+0x11EF
    uint8_t                         m_pad_11F0[0xF4];                    // +0x11F0..+0x12E3
    VehicleTrailComponent          *m_trailComponent;                    // +0x12E4
    uint8_t                         m_pad_12E8[0x1C];                    // +0x12E8..+0x1303
    Vec4f                           m_playerGlowColors[2];               // +0x1304
    bool8_t                         m_playerGlowEnabled[2];              // +0x1324
    uint8_t                         m_pad_1326[2];                       // +0x1326..+0x1327

    void SetGunTarget(GunTargetHandle targetId, const Vec4f *pos);
    GunTargetHandle GetGunTargetId() const;
    const Vec4f *GetGunTargetPosition() const;
    void SetTrailComponent(TrailComponentHandle trail);
    void SetPlayerGlowColor(int32_t playerIndex, const Vec4f *color);
    void SetCameraHideBit(bool hide, uint8_t viewportBit);
    Vec4f GetPartRestPosition(int32_t detachableIdx) const;
    void BlendSidePanelDeform();
    float GetDamageMultiplier() const;
};

DSF_LAYOUT_ASSERT(sizeof(VehicleSmokeFireCtrl) == 0x1E, VehicleSmokeFireCtrl_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleSmokeFireCtrl, m_smoke) == 0x0C, VehicleSmokeFireCtrl_smoke);
DSF_LAYOUT_ASSERT(offsetof(VehicleSmokeFireCtrl, m_fire) == 0x10, VehicleSmokeFireCtrl_fire);
DSF_LAYOUT_ASSERT(offsetof(VehicleSmokeFireCtrl, m_targetSmoke) == 0x14, VehicleSmokeFireCtrl_targetSmoke);
DSF_LAYOUT_ASSERT(offsetof(VehicleSmokeFireCtrl, m_targetFire) == 0x18, VehicleSmokeFireCtrl_targetFire);
DSF_LAYOUT_ASSERT(sizeof(UpvhRecord) == 0x50, UpvhRecord_size);
DSF_LAYOUT_ASSERT(offsetof(UpvhRecord, subType) == 0x0A, UpvhRecord_subType);
DSF_LAYOUT_ASSERT(offsetof(UpvhRecord, partIndex) == 0x1E, UpvhRecord_partIndex);
DSF_LAYOUT_ASSERT(sizeof(VehiclePartRestTransform) == 0xB0, VehiclePartRestTransform_size);
DSF_LAYOUT_ASSERT(offsetof(VehiclePartRestTransform, m_restPosition) == 0xA0, VehiclePartRestTransform_restPosition);
DSF_LAYOUT_ASSERT(sizeof(PanelBodyState) == 0x3C, PanelBodyState_size);
DSF_LAYOUT_ASSERT(offsetof(PanelBodyState, m_deformLeft) == 0x10, PanelBodyState_deformLeft);
DSF_LAYOUT_ASSERT(offsetof(PanelBodyState, m_deformRight) == 0x14, PanelBodyState_deformRight);
DSF_LAYOUT_ASSERT(offsetof(CVehicleSpecification, m_config) + offsetof(VehicleSpecConfig, m_params) + 0x1F5 * sizeof(SpecFloatParam) == 0x3444, vehicleSpec_damageMultiplier);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_ownerGameVehicle) == 0x0A50, pv_owner_gv);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_gunTargetId) == 0x0A58, pv_gun_id);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_gunTargetPosition) == 0x0A5C, pv_gun_pos);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_vehicleSpec) == 0x0AA4, pv_veh_spec);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_modelNodes) == 0x0AAC, pv_model_nodes);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_partRestTransforms) == 0x0AB0, pv_part_rest);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_detachableNodeIndices) == 0x0AD4, pv_detach_idx);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_detachableCount) == 0x0AE0, pv_detach_cnt);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_cameraHideBitmask) == 0x0C23, pv_cam_hide_bit);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_deformPanels) == 0x0C04, pv_deform_panels);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_specialPartIndicesAndEngineDmg) == 0x11D8, pv_special_parts);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_trailComponent) == 0x12E4, pv_trail);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_playerGlowColors) == 0x1304, pv_glow_colors);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_playerGlowEnabled) == 0x1324, pv_glow_enabled);
DSF_LAYOUT_ASSERT(sizeof(PhysicsVehicle) == 0x1328, pv_size);

// ---------------------------------------------------------------------------
// VehicleCarrierControlProxy
// ---------------------------------------------------------------------------
class VehicleCarrierControlProxy {
public:
    VehicleTrajectoryBuffer *m_trajectory;    // +0x00
    bool8_t                  m_carrierFlag04; // +0x04
    uint8_t                  m_pad_05[3];

    void SetTrajectory(TrajectoryHandle trajectory);
    TrajectoryHandle GetTrajectory() const;
    float GetSpeedAtTime(float time) const;
};

DSF_LAYOUT_ASSERT(offsetof(VehicleCarrierControlProxy, m_trajectory) == 0x00, vccp_traj);

// ---------------------------------------------------------------------------
// KeyedMap16 & GameVehicleManager
// ---------------------------------------------------------------------------
class KeyedMap16 {
public:
    void           *m_poolFreeHead; // +0x000
    uint32_t        m_freeCount;    // +0x004
    uint32_t        m_activeCount;  // +0x008
    KeyedMap16Node  m_nodes[16];    // +0x00C..+0x10B
    KeyedMap16Node *m_sentinelPrev; // +0x10C
    KeyedMap16Node *m_sentinelNext; // +0x110

    KeyedMap16Node *End() {
        return reinterpret_cast<KeyedMap16Node *>(&m_sentinelPrev);
    }

    __forceinline KeyedMap16Node *FindNode(const int32_t &key) {
        KeyedMap16Range range;
        EqualRange(&range, key);
        if (range.first == range.second) {
            return End();
        }
        return range.first;
    }

    __forceinline void EraseNode(KeyedMap16Node *node) {
        KeyedMap16Node *prev = node->prev;
        KeyedMap16Node *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = reinterpret_cast<KeyedMap16Node *>(m_poolFreeHead);
        m_freeCount++;
        m_activeCount--;
        m_poolFreeHead = node;
    }

    KeyedMap16Range *EqualRange(KeyedMap16Range *out, const int32_t &key);
    KeyedMap16Val &OperatorIndex(const int32_t &key);
};

DSF_LAYOUT_ASSERT(offsetof(KeyedMap16, m_sentinelPrev) == 0x10C, km16_sent_prev);
DSF_LAYOUT_ASSERT(sizeof(KeyedMap16) == 0x114, km16_size);

class GameVehicleManager {
public:
    void      *m_vtables[3];          // +0x0000
    uint8_t    m_pad_000C[0x8554];    // +0x000C..+0x855F
    KeyedMap16 m_roleOwnerMap;        // +0x8560..+0x8677

    void RegisterRoleOwner(int32_t role, PointerArgHandle owner);
    void UnregisterRoleOwner(int32_t role);
    RoleOwnerHandle FindRoleOwner(uint32_t role);
};

DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_roleOwnerMap) == 0x8560, gvm_role_map);

// ---------------------------------------------------------------------------
// RoadSegment (matching decomp/include/common/RoadSegment.h layout)
// ---------------------------------------------------------------------------
class RoadSegment {
public:
    float    m_totalLength;           // +0x00
    uint16_t m_adjLinkStart[2];       // +0x04
    uint16_t m_juncLinkStart[2];      // +0x08
    uint16_t m_laneStart[2];          // +0x0C
    uint16_t m_junctionIdx[2];        // +0x10
    uint16_t m_junctionGeomIdx[2];    // +0x14
    uint16_t m_firstSplineSectionIdx; // +0x18
    uint16_t m_firstSidewalkLaneIdx;  // +0x1A
    uint16_t m_nameOffset;            // +0x1C
    uint8_t  m_adjLinkCount[2];       // +0x1E
    uint8_t  m_juncLinkCount[2];      // +0x20
    uint8_t  m_fwdLaneCount;          // +0x22
    uint8_t  m_revLaneCount;          // +0x23
    uint8_t  m_pad_24[2];             // +0x24
    uint8_t  m_splineSectionCount;    // +0x26
    uint8_t  m_laneStripCount;        // +0x27
    uint8_t  m_pad_28;                // +0x28
    uint8_t  m_drivabilityDirMask;    // +0x29
    uint16_t m_flags;                 // +0x2A
    uint16_t m_firstRampIdx;          // +0x2C
    uint16_t m_pad_2E;                // +0x2E
    uint16_t m_firstOverlapLinkIdx;   // +0x30
    uint16_t m_overlapLinkCount;      // +0x32

    uint8_t GetAdjacentLinkCount(int32_t endIdx) const;
    uint8_t GetJunctionLinkCount(int32_t endIdx) const;
};

DSF_LAYOUT_ASSERT(sizeof(RoadSegment) == 0x34, rs_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_adjLinkCount) == 0x1E, rs_adj);
DSF_LAYOUT_ASSERT(offsetof(RoadSegment, m_juncLinkCount) == 0x20, rs_junc);


#endif // DSF_VEHICLEACTORSLEAVES_H
