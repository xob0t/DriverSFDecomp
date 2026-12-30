#ifndef DSF_MINIMAPCITYLOCKZAPSMALLLEAVES_H
#define DSF_MINIMAPCITYLOCKZAPSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "citylock/RouteArrowsManager.h"
#include "zap/ZapEventDispatcher.h"
#include <new>
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class RoadSegment;

extern void *ZapEventDispatcher_Vtable[];
extern void *g_AIRouteGoal_vftable[];

struct TrafficPoolSentinel {
    TrafficPoolSentinel *m_next; // +0x00
    TrafficPoolSentinel *m_prev; // +0x04
};

class TrafficSlotPool {
public:
    void                *m_freeHead;          // +0x00000
    uint32_t             m_freeCount;         // +0x00004
    uint32_t             m_activeCount;       // +0x00008
    uint8_t              m_storage[0x69780];  // +0x0000C..+0x6978B
    TrafficPoolSentinel  m_sentinel;          // +0x6978C..+0x69793

    void ResetOnInit();
    void ResetOnShutdown();
};

struct MspaceHeader {
    uint8_t m_flags;      // +0x00
    bool    m_threadSafe; // +0x01
};

extern "C" void __cdecl Mspace_SetThreadSafe(void *mspace, bool threadSafe);

struct RouteGoalFilter {
    RoadSegment *m_targetRoad; // +0x00

    RouteGoalFilter(RoadSegment *targetRoad);
};

struct RoadProjectionQuery {
    void **m_vftable; // +0x00
    float  m_radius;  // +0x04

    ~RoadProjectionQuery();
};

// ---------------------------------------------------------------------------
// Consolidated from 000F07F1 (TU23_p2: Checkpoint / Possessor / Math, 5 funcs)
// ---------------------------------------------------------------------------

class GameVehicle {
public:
    void   *m_vftable;           // +0x000
    uint8_t m_pad_004[0x040];
    Mat44f  m_cachedWorldMatrix; // +0x044 (row3 at +0x074)
};

struct CheckpointTriggeredLink {
    CheckpointTriggeredLink *m_prev; // +0x00
    CheckpointTriggeredLink *m_next; // +0x04
};

struct CheckpointTriggeredNode : public CheckpointTriggeredLink {
    uint32_t m_value; // +0x08
};

struct CheckpointTriggeredPoolStorage {
    CheckpointTriggeredNode *m_poolFreeHead; // +0x00
    uint32_t                 m_freeCount;    // +0x04
    uint32_t                 m_activeCount;  // +0x08
    CheckpointTriggeredNode  m_nodes[20];    // +0x0C .. +0xFC

    __forceinline CheckpointTriggeredPoolStorage()
        : m_poolFreeHead(m_nodes),
          m_freeCount(0),
          m_activeCount(0) {}
};

struct CheckpointTriggeredList : public CheckpointTriggeredPoolStorage,
                                 public CheckpointTriggeredLink {
    __forceinline CheckpointTriggeredList() {
        CheckpointTriggeredLink *end = &static_cast<CheckpointTriggeredLink &>(*this);
        m_next = end;
        m_prev = end;
    }

    __forceinline const CheckpointTriggeredLink *End() const {
        return &static_cast<const CheckpointTriggeredLink &>(*this);
    }

    CheckpointTriggeredList(const CheckpointTriggeredList &src);
};

struct GroupTakedownParams {
    float    m_cooldown;      // +0x00
    float    m_followDist;    // +0x04
    float    m_aggression;    // +0x08
    int32_t  m_maxSlots[3];   // +0x0C .. +0x14
    uint32_t m_mask;          // +0x18
    int32_t  m_profile;       // +0x1C
    uint32_t m_extra[3];      // +0x20 .. +0x28
};

class VehiclePossessor {
public:
    uint8_t             m_pad_00[0x08];
    GroupTakedownParams m_takedownParams; // +0x08 .. +0x34

    void Init();
};

class PossessedVehicleEntry {
public:
    void        *m_vftable;          // +0x00
    GameVehicle *m_gameVehicle;      // +0x04
    uint32_t     m_word08;           // +0x08
    uint32_t     m_word0C;           // +0x0C
    float        m_float10;          // +0x10
    float        m_maxDistSq;        // +0x14
    float        m_innerDistSq;      // +0x18
    bool         m_enteredInnerZone; // +0x1C
    uint8_t      m_pad_1D[3];        // +0x1D .. +0x20

    bool IsWithinRange(Vec4f targetPos);
};

uint32_t __cdecl Hash_ComputeBufferHash32(const uint8_t *data, uint32_t size, uint32_t seed);

struct ColorRGBA8 {
    uint8_t r; // +0x00
    uint8_t g; // +0x01
    uint8_t b; // +0x02
    uint8_t a; // +0x03

    void SetAlphaConditionally(uint8_t alpha, const uint32_t *flags);
};

DSF_LAYOUT_ASSERT(sizeof(TrafficSlotPool) == 0x69794, TrafficSlotPool_size);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotPool, m_storage) == 0x0000C, TrafficSlotPool_storage);
DSF_LAYOUT_ASSERT(offsetof(TrafficSlotPool, m_sentinel) == 0x6978C, TrafficSlotPool_sentinel);
DSF_LAYOUT_ASSERT(offsetof(MspaceHeader, m_threadSafe) == 0x01, MspaceHeader_threadSafe);
DSF_LAYOUT_ASSERT(offsetof(RaceRoute, m_segmentCount) == 0x1C00, RaceRoute_segmentCount);
DSF_LAYOUT_ASSERT(offsetof(RaceRoute, m_totalLength) == 0x1C04, RaceRoute_totalLength);
DSF_LAYOUT_ASSERT(offsetof(RaceRoute, m_isLoop) == 0x1C08, RaceRoute_isLoop);
DSF_LAYOUT_ASSERT(sizeof(RouteGoalFilter) == 0x04, RouteGoalFilter_size);
DSF_LAYOUT_ASSERT(offsetof(RouteGoalFilter, m_targetRoad) == 0x00, RouteGoalFilter_targetRoad);
DSF_LAYOUT_ASSERT(sizeof(RoadProjectionQuery) == 0x08, RoadProjectionQuery_size);
DSF_LAYOUT_ASSERT(offsetof(RoadProjectionQuery, m_vftable) == 0x00, RoadProjectionQuery_vftable);
DSF_LAYOUT_ASSERT(offsetof(RoadProjectionQuery, m_radius) == 0x04, RoadProjectionQuery_radius);
DSF_LAYOUT_ASSERT(offsetof(GameVehicle, m_cachedWorldMatrix) == 0x044, GameVehicle_m_cachedWorldMatrix);
DSF_LAYOUT_ASSERT(sizeof(CheckpointTriggeredLink) == 0x08, CheckpointTriggeredLink_size);
DSF_LAYOUT_ASSERT(sizeof(CheckpointTriggeredNode) == 0x0C, CheckpointTriggeredNode_size);
DSF_LAYOUT_ASSERT(offsetof(CheckpointTriggeredNode, m_value) == 0x08, CheckpointTriggeredNode_value);
DSF_LAYOUT_ASSERT(sizeof(CheckpointTriggeredPoolStorage) == 0xFC, CheckpointTriggeredPoolStorage_size);
DSF_LAYOUT_ASSERT(sizeof(CheckpointTriggeredList) == 0x104, CheckpointTriggeredList_size);
DSF_LAYOUT_ASSERT(offsetof(CheckpointTriggeredList, m_prev) == 0xFC, CheckpointTriggeredList_prev);
DSF_LAYOUT_ASSERT(offsetof(CheckpointTriggeredList, m_next) == 0x100, CheckpointTriggeredList_next);
DSF_LAYOUT_ASSERT(sizeof(GroupTakedownParams) == 0x2C, GroupTakedownParams_size);
DSF_LAYOUT_ASSERT(offsetof(GroupTakedownParams, m_profile) == 0x1C, GroupTakedownParams_profile);
DSF_LAYOUT_ASSERT(offsetof(VehiclePossessor, m_takedownParams) == 0x08, VehiclePossessor_params);
DSF_LAYOUT_ASSERT(sizeof(PossessedVehicleEntry) == 0x20, PossessedVehicleEntry_size);
DSF_LAYOUT_ASSERT(offsetof(PossessedVehicleEntry, m_gameVehicle) == 0x04, PossessedVehicleEntry_veh);
DSF_LAYOUT_ASSERT(offsetof(PossessedVehicleEntry, m_maxDistSq) == 0x14, PossessedVehicleEntry_max);
DSF_LAYOUT_ASSERT(offsetof(PossessedVehicleEntry, m_innerDistSq) == 0x18, PossessedVehicleEntry_inner);
DSF_LAYOUT_ASSERT(offsetof(PossessedVehicleEntry, m_enteredInnerZone) == 0x1C, PossessedVehicleEntry_entered);
DSF_LAYOUT_ASSERT(sizeof(ColorRGBA8) == 0x04, ColorRGBA8_size);
DSF_LAYOUT_ASSERT(offsetof(ColorRGBA8, a) == 0x03, ColorRGBA8_a);

#endif // DSF_MINIMAPCITYLOCKZAPSMALLLEAVES_H
