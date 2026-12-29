#ifndef DSF_CITYLOCK_ROUTE_ARROWS_MANAGER_H
#define DSF_CITYLOCK_ROUTE_ARROWS_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class GameVehicle;
struct GameVehicleHandle;
struct Vec4f;

struct RaceRouteSegment {
    void     *m_roadSegment;       // +0x00
    uint16_t *m_junctionLinkEntry; // +0x04
    void     *m_prevRoadSegment;   // +0x08
    float     m_length;            // +0x0C
    float     m_startDistance;     // +0x10
    int32_t   m_segmentIndex;      // +0x14
    uint32_t  m_flags;             // +0x18
};

struct RouteProjectionHint {
    int32_t m_unk00; // +0x00
    int32_t m_unk04; // +0x04
    int32_t m_unk08; // +0x08
    int32_t m_unk0C; // +0x0C
    int32_t m_unk10; // +0x10

    RouteProjectionHint() {
        m_unk04 = 0;
        m_unk0C = 0;
        m_unk00 = 0;
        m_unk08 = 0;
        m_unk10 = -1;
    }
};

class RaceRoute {
public:
    RaceRouteSegment m_segments[256]; // +0x0000
    int32_t          m_segmentCount;  // +0x1C00
    float            m_totalLength;   // +0x1C04
    bool8_t          m_isLoop;        // +0x1C08
    uint8_t          m_pad_1C09[3];

    RaceRoute();
    ~RaceRoute();
    void Clear();
    bool IsEmpty() const;
    float ProjectPointGlobalOriented(
        const Vec4f *worldPos,
        const Vec4f *forwardDir,
        float *outDistSq,
        RouteProjectionHint *inoutHint);
};

struct RouteArrowEntry {
    uint32_t m_words[9]; // 0x24 bytes
};

struct RouteArrowMarkerSlot {
    int32_t m_markerHandle; // +0x00
    bool8_t m_visible;      // +0x04
    uint8_t m_pad_05[3];

    RouteArrowMarkerSlot() : m_markerHandle(-1), m_visible(0) {}
    int32_t ReadHandleVolatile() const {
        return *static_cast<const volatile int32_t *>(&m_markerHandle);
    }
};

struct RouteArrowsPlayerSlot {
    RaceRoute            m_route;                // +0x0000 (0x1C0C)
    GameVehicle         *m_targetVehicle;        // +0x1C0C
    int32_t              m_targetTrackerId;      // +0x1C10
    RouteArrowEntry      m_arrows[50];           // +0x1C14 (0x708)
    int32_t              m_arrowCount;           // +0x231C
    RouteArrowMarkerSlot m_markerSlots[10];      // +0x2320 (0x50)
    uint32_t             m_activeArrowColour;    // +0x2370
    uint32_t             m_inactiveArrowColour;  // +0x2374
    float                m_distanceInFront;      // +0x2378
    float                m_distanceBehind;       // +0x237C
    bool8_t              m_isHidden;             // +0x2380
    bool8_t              m_simpleDrawMode;       // +0x2381
    uint8_t              m_pad_2382[2];
    float                m_currentRouteDistance; // +0x2384
    RouteProjectionHint  m_projectionHint;       // +0x2388 (0x14)
    uint8_t              m_updateThrottleTicks;  // +0x239C
    uint8_t              m_pad_239D[3];

    RouteArrowsPlayerSlot();
};

class RouteArrowsManager {
public:
    RouteArrowsPlayerSlot m_slots[2]; // +0x0000 (0x4740)

    RouteArrowsManager();
    ~RouteArrowsManager();

    void SetTargetCheckpointTrackerId(int32_t playerIdx, int32_t trackerId);
    void SetTargetVehicle(int32_t playerIdx, GameVehicleHandle vehicle);
    void HideArrows(int32_t playerIdx);
    void ClearArrows(int32_t playerIdx);
    void SetHidden(int32_t playerIdx, bool8_t hidden);
    void SetSimpleDrawMode(int32_t playerIdx, bool8_t enabled);
    void SetActiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
    void SetInactiveArrowColour(int32_t playerIdx, uint32_t rgbaPacked);
    void SetDistanceToShowArrowsInFront(int32_t playerIdx, float distanceM);
    void SetDistanceToShowArrowsBehind(int32_t playerIdx, float distanceM);
    void Update();

    void UpdateForVehicle(int32_t playerIdx, GameVehicle *vehicle);
    void UpdateForCheckpointTracker(int32_t playerIdx, int32_t trackerId);
};

#define ROUTE_ARROWS_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
ROUTE_ARROWS_STATIC_ASSERT(sizeof(RouteArrowsPlayerSlot) == 0x23A0, assert_route_arrows_slot_size);
ROUTE_ARROWS_STATIC_ASSERT(offsetof(RouteArrowsPlayerSlot, m_activeArrowColour) == 0x2370, assert_route_arrows_active);
ROUTE_ARROWS_STATIC_ASSERT(offsetof(RouteArrowsPlayerSlot, m_inactiveArrowColour) == 0x2374, assert_route_arrows_inactive);
ROUTE_ARROWS_STATIC_ASSERT(offsetof(RouteArrowsPlayerSlot, m_simpleDrawMode) == 0x2381, assert_route_arrows_simple);
ROUTE_ARROWS_STATIC_ASSERT(offsetof(RouteArrowsPlayerSlot, m_updateThrottleTicks) == 0x239C, assert_route_arrows_ticks);
ROUTE_ARROWS_STATIC_ASSERT(offsetof(RouteArrowsManager, m_slots) == 0, assert_route_arrows_slots);
ROUTE_ARROWS_STATIC_ASSERT(sizeof(RouteArrowsManager) == 0x4740, assert_route_arrows_size);
ROUTE_ARROWS_STATIC_ASSERT(__alignof(RouteArrowsManager) == 4, assert_route_arrows_align);
#undef ROUTE_ARROWS_STATIC_ASSERT

#define DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(cond, name) typedef char dsf_route_arrows_sub_sa_##name[(cond) ? 1 : -1]
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(sizeof(RaceRouteSegment) == 0x1C, RaceRouteSegment_size);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRouteSegment, m_roadSegment) == 0, RaceRouteSegment_m_roadSegment);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRouteSegment, m_length) == 12, RaceRouteSegment_m_length);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRouteSegment, m_flags) == 0x18, RaceRouteSegment_m_flags);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(sizeof(RouteProjectionHint) == 0x14, RouteProjectionHint_size);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(sizeof(RaceRoute) == 0x1C0C, RaceRoute_size);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRoute, m_segments) == 0, RaceRoute_m_segments);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRoute, m_segmentCount) == 0x1C00, RaceRoute_m_segmentCount);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RaceRoute, m_isLoop) == 0x1C08, RaceRoute_m_isLoop);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(sizeof(RouteArrowMarkerSlot) == 8, RouteArrowMarkerSlot_size);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RouteArrowMarkerSlot, m_markerHandle) == 0, RouteArrowMarkerSlot_m_markerHandle);
DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT(offsetof(RouteArrowMarkerSlot, m_visible) == 4, RouteArrowMarkerSlot_m_visible);
#undef DSF_ROUTE_ARROWS_SUB_STATIC_ASSERT

#endif // DSF_CITYLOCK_ROUTE_ARROWS_MANAGER_H
