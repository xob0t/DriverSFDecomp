#ifndef DSF_SPIKE_000F07D2_VEHICLE_1HOP_H
#define DSF_SPIKE_000F07D2_VEHICLE_1HOP_H

#include "dsf_decomp.h"
#include "common/CoreMathLeaves.h"
#include "common/LaggedFibRng.h"
#include "common/PointerArgHandle.h"
#include "vehicle/VehicleHandle.h"
#include "vehicle/PhysicsVehicleHandle.h"
#include <math.h>
#include <new>
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ============================================================================
// Callee declarations (canonical matched & Wave 7/8 COFF signatures)
// ============================================================================

// Vec4Ex and Mat44Ex included from common/CoreMathLeaves.h

class GameVehicle;
class RoadSegment;
class OccupantAnimController;

// ============================================================================
// RoadLocationTracker & VehicleSpatialRoadProxy (0x008ED6B0, 0x008ED620)
// ============================================================================

struct RoadPoint4 {
    uint32_t v[4];
    __forceinline RoadPoint4() {
        v[0] = 0;
        *static_cast<volatile uint32_t *>(&v[1]) = 0;
        v[2] = 0;
        v[3] = 0;
    }
};

struct RltMat44 : public AIMat44 {
    __forceinline RltMat44() {
        SetIdentity();
    }
};

class RoadLocationTracker {
public:
    float        m_distanceAlongRoad;         // +0x00
    float        m_lateralOffset;             // +0x04
    uint8_t      m_pad_08[0x10];              // +0x08..+0x17
    RoadPoint4   m_roadPoint;                 // +0x18..+0x27
    RltMat44     m_roadBasisMatrix;           // +0x28..+0x67
    AIVec4       m_lastQueryWorldPos;         // +0x68..+0x77
    RoadSegment *m_currentRoadSegment;        // +0x78
    int32_t      m_currentLaneIndex;          // +0x7C
    int32_t      m_roadDirection;             // +0x80
    int32_t      m_headingDirection;          // +0x84
    int32_t      m_junctionEndFlag;           // +0x88
    int32_t      m_roadSegmentIndex;          // +0x8C
    bool8_t      m_isWithTrafficDirection;    // +0x90
    uint8_t      m_pad_91[3];                 // +0x91..+0x93
    float        m_maxSameDirSpeedLimit;      // +0x94
    float        m_maxOppositeDirSpeedLimit;  // +0x98
    uint16_t     m_roadZoneId;                // +0x9C
    uint8_t      m_pad_9E[2];                 // +0x9E..+0x9F

    RoadLocationTracker();
    ~RoadLocationTracker(); // 0x008ED6A0 (000F07CC)
};

class VehicleSpatialRoadProxy : public RoadLocationTracker {
public:
    uint32_t m_extraState[4];        // +0xA0
    bool8_t  m_isInitialized;        // +0xB0
    uint8_t  m_pad_B1[3];            // +0xB1..+0xB3
    float    m_lastUpdateTime;       // +0xB4
    bool8_t  m_enableLanePrediction; // +0xB8
    uint8_t  m_updateCountdown;      // +0xB9
    uint8_t  m_pad_BA[2];            // +0xBA..+0xBB

    ~VehicleSpatialRoadProxy();
};

// ============================================================================
// PhysicsVehicle, DynamicVehicleActor, VehicleSpec, GameVehicle, TowingLink
// (0x008E9AD0, 0x008CEA10, 0x008CE010)
// ============================================================================

class PhysicsVehicle {
public:
    uint32_t     m_vtableOrWord0;
    uint8_t      m_pad_0004[0xA4C];
    GameVehicle *m_ownerGameVehicle;  // +0x0A50
    uint8_t      m_pad_0A54[0x859];
    bool         m_panelClosePending; // +0x12AD
};

class DynamicVehicleActor {
public:
    // 0x008DAFF0 (000F07C5): ?GetPhysicsVehicle@DynamicVehicleActor@@QBE?AUPhysicsVehicleHandle@@XZ
    PhysicsVehicleHandle GetPhysicsVehicle() const;
    // 0x008DB000 (000F07C5): ?GetOccupantActor@DynamicVehicleActor@@QAEPAVOccupantAnimController@@I@Z
    OccupantAnimController *GetOccupantActor(uint32_t seatIndex);
};

struct OccupantActorRef {
    OccupantAnimController *m_ptr;
    OccupantActorRef() : m_ptr(0) {}
    OccupantActorRef(OccupantAnimController *p) : m_ptr(p) {}
    OccupantActorRef(const OccupantActorRef &other) : m_ptr(other.m_ptr) {}
};

class VehicleSpec {
public:
    uint8_t m_pad_0000[0x35F0];
    AIVec4  m_centerOfMassOffset; // +0x35F0
    uint8_t m_pad_3600[0x52C];
    AIVec4  vector3B2C;
    uint8_t m_pad_3B3C[0x1C];
    AIVec4  vector3B58;
    uint8_t m_pad_3B68[0x48];

    AIVec4 GetVec4_3B2C() const;
    AIVec4 GetVec4_3B58() const;
    AIVec4  m_towHitchPoint;      // +0x3BB0
    AIVec4  m_trailerHitchPoint;  // +0x3BC0
};

class GameVehicle {
public:
    uint8_t              m_pad_000[0x53C];
    DynamicVehicleActor *m_dynamicActor; // +0x53C
    uint8_t              m_pad_540[0x74];
    VehicleSpec         *m_spec;         // +0x5B4

    OccupantActorRef GetOccupantActor(uint32_t seatIndex);
    bool IsPanelClosePendingForDemotion() const;
    VehicleHandle GetChildVehicle() const;
    float GetLength() const;
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    const Mat44f *GetWorldMatrixWithMaxAge(float maxAge);
};

class TowingLink {
public:
    GameVehicle *m_tractor; // +0x00
    GameVehicle *m_trailer; // +0x04

    Mat44f ComputeAlignedTrailerMatrix(Mat44f trailerMat);
};

// ============================================================================
// FelonyVehicleSpawnManager (0x008018B0)
// ============================================================================

struct FelonySpawnModelEntry {
    uint32_t m_modelUid;       // +0x000
    float    m_weight;         // +0x004
    uint8_t  m_pad_008[0x520]; // +0x008..+0x527
};

struct FelonyEntryArray {
    FelonySpawnModelEntry m_data[5]; // +0x0000..+0x19C7
    uint32_t              m_count;   // +0x19C8

    __forceinline FelonySpawnModelEntry *Begin() { return m_data; }
    __forceinline FelonySpawnModelEntry *End() { return m_data + m_count; }
};

class FelonyVehicleSpawnManager {
public:
    LaggedFibRng     m_rng;         // +0x0000..+0x0047
    FelonyEntryArray m_entries;     // +0x0048..+0x1A13
    float            m_totalWeight; // +0x1A14

    uint32_t PickRandomModelUID();
};

// ============================================================================
// GameVehicleManager (0x008C6600)
// ============================================================================

// VehicleHandle included from vehicle/VehicleHandle.h

// Explicit specialization matching 0x00599620 (000F07CF):
// ?PushBack@?$FixedPoolList@PAVGameVehicle@@$0BA@@@QAEXABQAVGameVehicle@@@Z
template <>
struct FixedPoolList<GameVehicle *, 16> {
    IntrusiveNode<GameVehicle *>          *pool_free_head; // +0x000
    uint32_t                               free_count;     // +0x004
    uint32_t                               active_count;   // +0x008
    IntrusiveNode<GameVehicle *>           nodes[16];      // +0x00C..+0x0CB
    IntrusiveListSentinel<GameVehicle *>   sentinel;       // +0x0CC..+0x0D3

    void PushBack(GameVehicle *const &val);
};

class GameVehicleManager {
public:
    uint8_t                          m_pad_0000[0x82E4];
    FixedPoolList<GameVehicle *, 16> m_pulseOverlayVehicles; // +0x82E4

    void AddPulseOverlayVehicle(VehicleHandle veh);
};

typedef FixedPoolList<GameVehicle *, 16> GameVehiclePulseList16;
DSF_LAYOUT_ASSERT(sizeof(Mat44Ex) == 0x40, mat44ex_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44Ex, row3) == 0x30, mat44ex_row3);
DSF_LAYOUT_ASSERT(sizeof(GameVehiclePulseList16) == 0xD4, fpl_gv16_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehiclePulseList16, sentinel) == 0xCC, fpl_gv16_sent);
DSF_LAYOUT_ASSERT(sizeof(RoadLocationTracker) == 0xA0, rlt_size);
DSF_LAYOUT_ASSERT(offsetof(RoadLocationTracker, m_roadBasisMatrix) == 0x28, rlt_basis);
DSF_LAYOUT_ASSERT(offsetof(RoadLocationTracker, m_lastQueryWorldPos) == 0x68, rlt_pos);
DSF_LAYOUT_ASSERT(offsetof(RoadLocationTracker, m_currentRoadSegment) == 0x78, rlt_seg);
DSF_LAYOUT_ASSERT(offsetof(RoadLocationTracker, m_roadZoneId) == 0x9C, rlt_zone);
DSF_LAYOUT_ASSERT(sizeof(VehicleSpatialRoadProxy) == 0xBC, vsrp_size);
DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_panelClosePending) == 0x12AD, pv_panel);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpec, m_centerOfMassOffset) == 0x35F0, vspec_com);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpec, m_towHitchPoint) == 0x3BB0, vspec_tow);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpec, m_trailerHitchPoint) == 0x3BC0, vspec_tr);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_dynamicActor) == 0x53C, gv_dyn);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_spec) == 0x5B4, gv_spec);
DSF_LAYOUT_ASSERT(sizeof(FelonySpawnModelEntry) == 0x528, fsme_size);
DSF_LAYOUT_ASSERT(offsetof(FelonyVehicleSpawnManager, m_entries) == 0x48, fvsm_entries);
DSF_LAYOUT_ASSERT(offsetof(FelonyEntryArray, m_count) == 0x19C8, fea_cnt);
DSF_LAYOUT_ASSERT(offsetof(FelonyVehicleSpawnManager, m_totalWeight) == 0x1A14, fvsm_wt);
DSF_LAYOUT_ASSERT(offsetof(GameVehicleManager, m_pulseOverlayVehicles) == 0x82E4, gvm_pulse);


// ============================================================================
// Consolidated from 000F07F1/resume30 (TU-23 Felony / Spawn / Collision)
// ============================================================================

struct PatrollerEntry {
    uint32_t m_word0;
    uint32_t m_word1;
};

struct PatrollerEntryIter {
    PatrollerEntry *m_ptr;

    PatrollerEntryIter(PatrollerEntry *p) : m_ptr(p) {}
};

struct PatrollerEntryArray {
    PatrollerEntry m_items[20]; // +0x00 .. +0x9F
    uint32_t       m_count;     // +0xA0

    PatrollerEntryIter EraseEntry(PatrollerEntryIter pos);
};

struct ParkedVehicleCandidate {
    uint32_t m_words[23]; // 0x5C bytes
};

struct ParkedVehicleCandidateIter {
    ParkedVehicleCandidate *m_ptr;
};

struct ParkedVehicleZeroVec4 {
    uint32_t m_x;
    uint32_t m_y;
    uint32_t m_z;
    uint32_t m_w;

    ParkedVehicleZeroVec4() {
        memset(this, 0, sizeof(*this));
    }
};

struct ParkedVehicleVec4Array {
    ParkedVehicleZeroVec4 *m_data;     // +0x00
    uint32_t               m_capacity; // +0x04
    uint32_t               m_count;    // +0x08

    void Resize(uint32_t newCount);
};

struct ParkedVehicleModelArray {
    uint32_t m_items[50]; // +0x00 .. +0xC7
    uint32_t m_count;     // +0xC8

    __forceinline void PushBack(const uint32_t &val) {
        uint32_t *pCount = &m_count;
        uint32_t *dst = m_items + *pCount;
        new (dst) uint32_t(val);
        ++(*pCount);
    }
};

struct ConstModelIdIter {
    const uint32_t *m_ptr;
};

struct ParkedVehicleModelBackInserter {
    ParkedVehicleModelArray *m_container;

    ParkedVehicleModelBackInserter(ParkedVehicleModelArray *c) : m_container(c) {}
};

typedef bool (__cdecl *ParkedCandidatePred)(const ParkedVehicleCandidate &, const ParkedVehicleCandidate &);
void __cdecl ParkedVehicleCandidate_PushHeap(ParkedVehicleCandidateIter first, int hole, int top,
                                            ParkedVehicleCandidate val, ParkedCandidatePred pred);

ParkedVehicleCandidateIter __cdecl ParkedVehicleCandidate_CopyBackward(
    ParkedVehicleCandidateIter first,
    ParkedVehicleCandidateIter last,
    ParkedVehicleCandidateIter destEnd);

ParkedVehicleModelBackInserter __cdecl ParkedVehicleModelArray_AppendRange(
    ConstModelIdIter first,
    ConstModelIdIter last,
    ParkedVehicleModelBackInserter dest);

struct VehicleCollisionEvent {
    uint8_t         m_pad_00[0x08];
    PhysicsVehicle *m_primaryVehicle; // +0x08
    PhysicsVehicle *m_otherVehicle;   // +0x0C
    uint8_t         m_pad_10[0x374];  // +0x10 .. +0x383 (matches dsf_VehicleCollisionEvent 0x384)
};

struct VehicleImpactBlock {
    uint32_t m_word0;         // +0x00
    uint32_t m_word1;         // +0x04
    float    m_impactSpeed;   // +0x08
    uint8_t  m_pad_0C[0x128]; // +0x0C .. +0x133
};

VehicleHandle __cdecl CollisionBlame_ResolveFasterVehicle(
    const VehicleCollisionEvent *evt,
    VehicleImpactBlock blockA,
    VehicleImpactBlock blockB);

VehicleHandle __cdecl CollisionBlame_ResolveHeadOnOrFaster(
    const VehicleCollisionEvent *evt,
    VehicleImpactBlock blockA,
    VehicleImpactBlock blockB);

struct VehicleBumperQuery {
    uint8_t      m_pad_00[0x14];
    GameVehicle *m_vehicle; // +0x14

    Vec4Ex GetRearBumperWorldPos();
};

DSF_LAYOUT_ASSERT(offsetof(PhysicsVehicle, m_ownerGameVehicle) == 0xA50, pv_owner_gv);
DSF_LAYOUT_ASSERT(sizeof(PatrollerEntry) == 0x08, tu23_patroller_entry_size);
DSF_LAYOUT_ASSERT(sizeof(PatrollerEntryIter) == 0x04, tu23_patroller_iter_size);
DSF_LAYOUT_ASSERT(sizeof(PatrollerEntryArray) == 0xA4, tu23_patroller_arr_size);
DSF_LAYOUT_ASSERT(offsetof(PatrollerEntryArray, m_count) == 0xA0, tu23_patroller_arr_cnt);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleCandidate) == 0x5C, tu23_pvc_size);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleCandidateIter) == 0x04, tu23_pvc_iter_size);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleZeroVec4) == 0x10, tu23_zero_vec4_size);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleVec4Array) == 0x0C, tu23_pv_vec4_arr_size);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleModelArray) == 0xCC, tu23_pv_model_arr_size);
DSF_LAYOUT_ASSERT(offsetof(ParkedVehicleModelArray, m_count) == 0xC8, tu23_pv_model_arr_cnt);
DSF_LAYOUT_ASSERT(sizeof(ConstModelIdIter) == 0x04, tu23_model_id_iter_size);
DSF_LAYOUT_ASSERT(sizeof(ParkedVehicleModelBackInserter) == 0x04, tu23_pv_back_ins_size);
DSF_LAYOUT_ASSERT(sizeof(VehicleCollisionEvent) == 0x384, tu23_vce_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleCollisionEvent, m_primaryVehicle) == 0x08, tu23_vce_prim);
DSF_LAYOUT_ASSERT(offsetof(VehicleCollisionEvent, m_otherVehicle) == 0x0C, tu23_vce_other);
DSF_LAYOUT_ASSERT(sizeof(VehicleImpactBlock) == 0x134, tu23_impact_block_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleImpactBlock, m_impactSpeed) == 0x08, tu23_impact_speed);
DSF_LAYOUT_ASSERT(offsetof(VehicleBumperQuery, m_vehicle) == 0x14, tu23_vbq_veh);

DSF_LAYOUT_ASSERT(offsetof(VehicleSpec, vector3B2C) == 0x3B2C, VehicleSpec_vector3B2C);
DSF_LAYOUT_ASSERT(offsetof(VehicleSpec, vector3B58) == 0x3B58, VehicleSpec_vector3B58);

#endif // DSF_SPIKE_000F07D2_VEHICLE_1HOP_H
