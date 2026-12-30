#ifndef DSF_VEHICLEPOOLROUTELEAVES_H
#define DSF_VEHICLEPOOLROUTELEAVES_H

#include "common/dsf_base.h"
#include "citylock/RaceRoute.h"
#include "minimap/TrafficTypes.h"
#include <stddef.h>
#include <new>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class GameVehicle;
struct VehicleShadowTarget;

struct Vec4fInit {
    float x;
    float y;
    float z;
    float w;

    __forceinline Vec4fInit() {}
    __forceinline Vec4fInit(float vx, float vy, float vz, float vw)
        : x(vx), y(vy), z(vz), w(vw) {}
};

DSF_LAYOUT_ASSERT(sizeof(Vec4fInit) == 0x10, Vec4fInit_size);

struct Mat44 {
    Vec4fInit rows[4]; // +0x00..+0x3F
};

DSF_LAYOUT_ASSERT(sizeof(Mat44) == 0x40, Mat44_size);
DSF_LAYOUT_ASSERT(offsetof(Mat44, rows) == 0x00, Mat44_rows);

extern void __cdecl Mat4_SetZero(Mat44 *mat);

// Explicit specialization of FixedPoolList<GameVehicle *, 32> adding PushBack
template <>
struct FixedPoolList<GameVehicle *, 32> {
    IntrusiveNode<GameVehicle *>        *pool_free_head; // +0x000
    uint32_t                             free_count;     // +0x004
    uint32_t                             active_count;   // +0x008
    IntrusiveNode<GameVehicle *>         nodes[32];      // +0x00C..+0x18B
    IntrusiveListSentinel<GameVehicle *> sentinel;       // +0x18C..+0x193

    void PushBack(GameVehicle * const &val);
};

typedef FixedPoolList<GameVehicle *, 32> GameVehiclePoolList32;
DSF_LAYOUT_ASSERT(sizeof(IntrusiveNode<GameVehicle *>) == 0x0C, IntrusiveNode_GameVehiclePtr_size);
DSF_LAYOUT_ASSERT(offsetof(GameVehiclePoolList32, sentinel) == 0x18C, FixedPoolList32_sentinel);
DSF_LAYOUT_ASSERT(sizeof(GameVehiclePoolList32) == 0x194, FixedPoolList32_size);

struct TrafficReservationPair {
    uint32_t          m_key;   // +0x00
    TrafficSlotHandle m_value; // +0x04..+0x13

    __forceinline TrafficReservationPair() {}
    __forceinline TrafficReservationPair(uint32_t k, const TrafficSlotHandle &v)
        : m_key(k), m_value(v) {}
};

DSF_LAYOUT_ASSERT(sizeof(TrafficReservationPair) == 0x14, TrafficReservationPair_size);

struct TrafficReservationNode {
    TrafficReservationNode *m_bucketNext; // +0x00
    TrafficReservationNode *m_listNext;   // +0x04
    TrafficReservationPair  m_pair;       // +0x08..+0x1B
};

DSF_LAYOUT_ASSERT(sizeof(TrafficReservationNode) == 0x1C, TrafficReservationNode_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficReservationNode, m_pair) == 0x08, TrafficReservationNode_m_pair);

class TrafficReservationMap {
public:
    TrafficReservationNode *m_poolFreeHead;  // +0x000
    uint32_t                m_poolFreeCount; // +0x004
    uint32_t                m_activeCount;   // +0x008
    TrafficReservationNode  m_nodes[32];     // +0x00C..+0x38B
    TrafficReservationNode *m_buckets[37];   // +0x38C..+0x41F
    TrafficReservationNode *m_listHead;      // +0x420
    uint32_t                m_pad_424;       // +0x424

    TrafficReservationNode *AllocAndCopy20(const TrafficReservationPair *pair);
};

DSF_LAYOUT_ASSERT(sizeof(TrafficReservationMap) == 0x428, TrafficReservationMap_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficReservationMap, m_buckets) == 0x38C, TrafficReservationMap_m_buckets);
DSF_LAYOUT_ASSERT(offsetof(TrafficReservationMap, m_listHead) == 0x420, TrafficReservationMap_m_listHead);

struct VehicleModelNode {
    uint32_t m_meshUidHi;      // +0x00
    uint32_t m_meshUidLo;      // +0x04
    uint16_t type;             // +0x08
    uint16_t subType;          // +0x0A
    uint32_t childTypeMask;    // +0x0C
    uint32_t pad_10;           // +0x10
    uint16_t subtreeCount;     // +0x14
    uint16_t directMeshCount;  // +0x16
    uint16_t subtreeMeshCount; // +0x18
    int16_t  attachmentIndex;  // +0x1A
    int16_t  meshIndex;        // +0x1C (-1 = none)
    int16_t  partIndex;        // +0x1E
    uint8_t  pad_20[0x30];     // +0x20..+0x4F (total 0x50)
};

DSF_LAYOUT_ASSERT(sizeof(VehicleModelNode) == 0x50, VehicleModelNode_size);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, type) == 0x08, VehicleModelNode_type);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, childTypeMask) == 0x0C, VehicleModelNode_childTypeMask);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, subtreeCount) == 0x14, VehicleModelNode_subtreeCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, directMeshCount) == 0x16, VehicleModelNode_directMeshCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, subtreeMeshCount) == 0x18, VehicleModelNode_subtreeMeshCount);
DSF_LAYOUT_ASSERT(offsetof(VehicleModelNode, meshIndex) == 0x1C, VehicleModelNode_meshIndex);

struct VehicleLodRenderEntry {
    uint32_t nodeIndex;    // +0x00
    uint32_t submeshCount; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(VehicleLodRenderEntry) == 0x08, VehicleLodRenderEntry_size);

struct VehicleLodRenderList {
    VehicleLodRenderEntry entries[64];  // +0x000..+0x1FF
    uint8_t               pad_200[0x100]; // +0x200..+0x2FF (total 0x300)
};

DSF_LAYOUT_ASSERT(sizeof(VehicleLodRenderList) == 0x300, VehicleLodRenderList_size);

class CVehicleSpecification {
public:
    uint8_t              m_pad_0000[0x3BE0];   // +0x0000..+0x3BDF
    VehicleLodRenderList m_lodRenderLists[3];  // +0x3BE0..+0x44DF
    uint8_t              m_pad_44E0[0x380];    // +0x44E0..+0x485F
    VehicleModelNode    *m_modelNodes;         // +0x4860
    uint8_t              m_pad_4864[0x15C];    // +0x4864..+0x49BF

    void BuildLodRenderList(uint32_t lodIndex);
};

DSF_LAYOUT_ASSERT(offsetof(CVehicleSpecification, m_lodRenderLists) == 0x3BE0, CVehicleSpecification_m_lodRenderLists);
DSF_LAYOUT_ASSERT(offsetof(CVehicleSpecification, m_modelNodes) == 0x4860, CVehicleSpecification_m_modelNodes);
DSF_LAYOUT_ASSERT(sizeof(CVehicleSpecification) == 0x49C0, CVehicleSpecification_size);

class VehicleShadowInstance {
public:
    uint8_t              m_pad_00[0x88];     // +0x00..+0x87
    VehicleShadowTarget *m_heightGridTarget; // +0x88
    GameVehicle         *m_vehicle;          // +0x8C
    uint8_t              m_pad_90[0x18];     // +0x90..+0xA7 (total 0xA8)

    ~VehicleShadowInstance();
};

DSF_LAYOUT_ASSERT(offsetof(VehicleShadowInstance, m_heightGridTarget) == 0x88, VehicleShadowInstance_m_heightGridTarget);
DSF_LAYOUT_ASSERT(offsetof(VehicleShadowInstance, m_vehicle) == 0x8C, VehicleShadowInstance_m_vehicle);
DSF_LAYOUT_ASSERT(sizeof(VehicleShadowInstance) == 0xA8, VehicleShadowInstance_size);

struct RoadProjectionQuery {
    virtual void OnQueryStub() {} // +0x00 vftable (PC 1.04 0x00DD7AF4)
    float m_radius;               // +0x04

    RoadProjectionQuery(float r);
    ~RoadProjectionQuery();
};

DSF_LAYOUT_ASSERT(sizeof(RoadProjectionQuery) == 0x08, RoadProjectionQuery_size);
DSF_LAYOUT_ASSERT(offsetof(RoadProjectionQuery, m_radius) == 0x04, RoadProjectionQuery_m_radius);

class TrafficSlotPool {
public:
    IntrusiveNode<TrafficSlot>         *m_poolFreeHead; // +0x00000
    uint32_t                            m_freeCount;    // +0x00004
    uint32_t                            m_activeCount;  // +0x00008
    IntrusiveNode<TrafficSlot>          m_nodes[12000]; // +0x0000C..+0x6978B (12000 * 0x24 = 0x69780)
    IntrusiveListSentinel<TrafficSlot>  m_sentinel;     // +0x6978C..+0x69793

    ~TrafficSlotPool();
};

DSF_LAYOUT_ASSERT(sizeof(IntrusiveNode<TrafficSlot>) == 0x24, IntrusiveNode_TrafficSlot_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotPool, m_nodes) == 0x0000C, TrafficSlotPool_m_nodes);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotPool, m_sentinel) == 0x6978C, TrafficSlotPool_m_sentinel);
DSF_LAYOUT_ASSERT(sizeof(TrafficSlotPool) == 0x69794, TrafficSlotPool_size);

class RoadLocationTracker {
public:
    uint8_t m_pad_00[0xA0]; // +0x00..+0x9F (PC 1.04 LaneTrackDataService.h)

    RoadLocationTracker();
    ~RoadLocationTracker();
};

DSF_LAYOUT_ASSERT(sizeof(RoadLocationTracker) == 0xA0, RoadLocationTracker_size);

class GameplayPositionTracker {
public:
    uint8_t m_pad_000[0x24C]; // +0x000..+0x24B (PC 1.04 GameplayTracking.h)

    ~GameplayPositionTracker();
};

DSF_LAYOUT_ASSERT(sizeof(GameplayPositionTracker) == 0x24C, GameplayPositionTracker_size);

#endif // DSF_VEHICLEPOOLROUTELEAVES_H
