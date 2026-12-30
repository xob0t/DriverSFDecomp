#ifndef DSF_SPIKE_000F07D2_ZAP_GAMEPLAY_1HOP_H
#define DSF_SPIKE_000F07D2_ZAP_GAMEPLAY_1HOP_H

#include "dsf_decomp.h"
#include "common/SafeString.h"
#include "ai/AIMat44.h"
#include "common/LaggedFibRng.h"
#include "common/PointerArgHandle.h"
#include "common/Vec4fInit.h"
#include "citylock/RaceRoute.h"
#include "render/Vec4Ex.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// ============================================================================
// Callee declarations (canonical matched & Wave 7/8 COFF signatures)
// ============================================================================

// 0x00408F70 (000F07C4): ?TransformVec4@Mat44Ex@@QBE?AUVec4Ex@@ABU2@@Z
struct Mat44Ex : public AIMat44 {
    Vec4Ex TransformVec4(const Vec4Ex &v) const;
};

class RoadSegment;

struct SpatialRoadProxy {
    uint8_t      m_pad_00[0x78];
    RoadSegment *m_currentRoadSegment; // +0x78
};

#include "ai/PtrHandleArg.h"

class GameVehicle {
public:
    // 0x008CD230 (000F07C5): ?IsActive@GameVehicle@@QBE_NXZ
    bool IsActive() const;
    // 0x008CE490 (000F07C5): ?GetSpatialRoadProxy@GameVehicle@@QBE?AU?$PtrHandleArg@USpatialRoadProxy@@@@XZ
    PtrHandleArg<SpatialRoadProxy> GetSpatialRoadProxy() const;
    // 0x008D3840 (matched): ?RegisterDeletionListener@GameVehicle@@QAEXUPointerArgHandle@@H@Z
    void RegisterDeletionListener(PointerArgHandle listener, int32_t mode);
    // 0x008D5100 (matched): ?GetWorldMatrix@GameVehicle@@QAEPBUMat44f@@XZ
    const Mat44f *GetWorldMatrix();
};

// ============================================================================
// ZapAutoPilot (0x007AF1A0, 0x007AF3A0, 0x007AF910)
// ============================================================================

struct RouteStep {
    RoadSegment *m_roadSegment;
    uint32_t     m_direction;
};

struct ZapAutoPilotRoute {
    RouteStep m_steps[8]; // +0x00
    uint32_t  m_count;    // +0x40
};

template <typename T>
struct VehiclePtrHandle {
    T *m_ptr;
    VehiclePtrHandle() {}
    VehiclePtrHandle(T *p) : m_ptr(p) {}
    VehiclePtrHandle &operator=(T *p) { m_ptr = p; return *this; }
    T *operator->() const { return m_ptr; }
    operator T *() const { return m_ptr; }
};

class ZapAutoPilot {
public:
    LaggedFibRng                  m_rng;                      // +0x00
    int32_t                       m_autopilotMode;            // +0x48
    ZapAutoPilotRoute             m_plannedRoute;             // +0x4C (+0x8C = m_count)
    Vec4f                         m_destinationPos;           // +0x90
    Vec4f                         m_currentPos;               // +0xA0
    Mat44Ex                       m_lookaheadNear;            // +0xB0
    Mat44Ex                       m_lookaheadFar;             // +0xF0
    RoadSegment                  *m_destinationRoadSegment;   // +0x130
    RoadSegment                  *m_currentRoadSegment;       // +0x134
    uint32_t                      m_roadDirection;            // +0x138
    float                         m_distanceAlongRoad;        // +0x13C
    uint16_t                     *m_activeJunctionTurn;       // +0x140
    uint32_t                      m_junctionState[4];         // +0x144..+0x153
    float                         m_lateralOffset;            // +0x154
    float                         m_targetLateralOffset;      // +0x158
    float                         m_lateralSmoother[3];       // +0x15C..+0x167
    int32_t                       m_vehicleFollowTimerTicks;  // +0x168
    VehiclePtrHandle<GameVehicle> m_followedVehicle;          // +0x16C
    float                         m_followedVehicleZapTimer;  // +0x170
    VehiclePtrHandle<GameVehicle> m_targetVehicle;            // +0x174
    uint32_t                      m_filterModelId;            // +0x178
    void                         *m_trafficSettingsTable;     // +0x17C

    void Reset();
    void SyncDestinationFromTargetVehicle();
    void UpdateFollowedVehicleLookAhead();
};

// ============================================================================
// OnlineRaceManager (0x007DF340)
// ============================================================================

struct OnlineRacePlayerLink {
    OnlineRacePlayerLink *prev, *next;
};
struct OnlineRacePlayerNode : OnlineRacePlayerLink {
    uint32_t key;
    GameVehicle *vehicle;
    float route_distance;
    RouteProjectionHint projection_hint;
    uint32_t player_id;
    int32_t rank;
    uint32_t current_checkpoint;
    bool8_t is_local_player;
    bool8_t crossed_finish_line;
    uint8_t warning_states[5];
};
struct OnlineRacePlayerRange { OnlineRacePlayerLink *first, *second; };
struct OnlineRacePlayerList {
    OnlineRacePlayerLink *pool_free_head;
    uint32_t free_count, active_count;
    OnlineRacePlayerNode nodes[8];
    OnlineRacePlayerLink sentinel;
    __declspec(noinline) OnlineRacePlayerRange *EqualRange(OnlineRacePlayerRange *out, const uint32_t &key);
    __forceinline void Clear() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }
};

class RaceCheckpointList {
public:
    uint8_t m_data[0xB88];

    ~RaceCheckpointList(); // 0x007F3D00 (matched)
    void Clear();          // 0x007F3CD0 (matched)
};

class OnlineRaceManager {
public:
    RaceRoute            m_route;       // +0x0000..+0x1C0B
    OnlineRacePlayerList m_players;     // +0x1C0C..+0x1DFF
    uint32_t             m_field1E00;   // +0x1E00
    RaceCheckpointList   m_checkpoints; // +0x1E04..+0x298B
    bool8_t              m_isActive;    // +0x298C
    uint8_t              m_pad298D[3];

    ~OnlineRaceManager();
    void RemovePlayer(uint32_t id);
};

// ============================================================================
// GameplayMissionTracker (0x007D7690)
// ============================================================================

struct MissionVehicleList {
    void                         *pool_free_head; // +0x000
    uint32_t                      free_count;     // +0x004
    uint32_t                      active_count;   // +0x008
    IntrusiveNode<GameVehicle *>  nodes[20];      // +0x00C..+0x0FB
    IntrusiveListSentinel<GameVehicle *> sentinel; // +0x0FC..+0x103

    __forceinline void Clear() {
        pool_free_head = nodes;
        free_count = 0;
        active_count = 0;
        IntrusiveNode<GameVehicle *> *end =
            reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }
};

class GameplayMissionTracker {
public:
    void               *m_vftable;       // +0x00
    float               m_elapsedTime;   // +0x04
    float               m_field08;       // +0x08
    uint32_t            m_field0C;       // +0x0C
    bool8_t             m_isActive;      // +0x10
    char                m_missionName[0x40]; // +0x11..+0x50
    uint8_t             m_pad51[0x23];   // +0x51..+0x73
    MissionVehicleList  m_vehicles;      // +0x74..+0x177

    void Reset();
};

DSF_LAYOUT_ASSERT(offsetof(SpatialRoadProxy, m_currentRoadSegment) == 0x78, srp_seg);
DSF_LAYOUT_ASSERT(sizeof(ZapAutoPilotRoute) == 0x44, zapr_size);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilotRoute, m_count) == 0x40, zapr_cnt);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_autopilotMode) == 0x48, zap_mode);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_plannedRoute) == 0x4C, zap_route);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_destinationPos) == 0x90, zap_dst_pos);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_currentPos) == 0xA0, zap_cur_pos);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_lookaheadNear) == 0xB0, zap_near);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_lookaheadFar) == 0xF0, zap_far);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_destinationRoadSegment) == 0x130, zap_dst_seg);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_followedVehicle) == 0x16C, zap_followed);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_targetVehicle) == 0x174, zap_target);
DSF_LAYOUT_ASSERT(offsetof(ZapAutoPilot, m_filterModelId) == 0x178, zap_filter);

DSF_LAYOUT_ASSERT(offsetof(OnlineRaceManager, m_players) == 0x1C0C, orm_players);
DSF_LAYOUT_ASSERT(offsetof(OnlineRaceManager, m_checkpoints) == 0x1E04, orm_cp);
DSF_LAYOUT_ASSERT(offsetof(OnlineRaceManager, m_isActive) == 0x298C, orm_active);
DSF_LAYOUT_ASSERT(sizeof(OnlineRacePlayerRange) == 8, orm_range_size);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, key) == 8, orm_node_key);
DSF_LAYOUT_ASSERT(sizeof(RouteProjectionHint) == 0x14, orm_hint_size);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, vehicle) == 0x0C, orm_node_vehicle);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, route_distance) == 0x10, orm_node_route_distance);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, projection_hint) == 0x14, orm_node_projection_hint);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, player_id) == 0x28, orm_node_player_id);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, rank) == 0x2C, orm_node_rank);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, current_checkpoint) == 0x30, orm_node_current_checkpoint);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, is_local_player) == 0x34, orm_node_is_local_player);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, crossed_finish_line) == 0x35, orm_node_crossed_finish_line);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerNode, warning_states) == 0x36, orm_node_warning_states);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerList, nodes) == 0x0C, orm_nodes);
DSF_LAYOUT_ASSERT(sizeof(OnlineRacePlayerLink) == 8, orm_link_size);
DSF_LAYOUT_ASSERT(sizeof(OnlineRacePlayerNode) == 0x3C, orm_node_size);
DSF_LAYOUT_ASSERT(sizeof(OnlineRacePlayerList) == 0x1F4, orm_list_size);
DSF_LAYOUT_ASSERT(offsetof(OnlineRacePlayerList, sentinel) == 0x1EC, orm_list_sent);

DSF_LAYOUT_ASSERT(sizeof(GameplayMissionTracker) == 0x178, gmt_size);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_missionName) == 0x11, gmt_name);
DSF_LAYOUT_ASSERT(offsetof(GameplayMissionTracker, m_vehicles) == 0x74, gmt_vehicles);
DSF_LAYOUT_ASSERT(offsetof(MissionVehicleList, sentinel) == 0xFC, gmt_list_sent);

#endif // DSF_SPIKE_000F07D2_ZAP_GAMEPLAY_1HOP_H
