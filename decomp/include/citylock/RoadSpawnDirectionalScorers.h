#ifndef DSF_ROAD_SPAWN_DIRECTIONAL_SCORERS_H
#define DSF_ROAD_SPAWN_DIRECTIONAL_SCORERS_H
#include "citylock/CityLockBarriers.h"
#include "common/dsf_base.h"


class RoadSpawnScorerVariantA : public RoadSpawnScorerBase {
public:
    GameVehicle *m_targetVehicle;
    float m_targetDistance;
    void SetTargetVehicle(GameVehicle *vehicle);
    void SetTargetDistance(float distance);
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnScorerVariantA) == 0x10, RoadSpawnScorerVariantA_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerVariantA, m_targetVehicle) == 0x08, RoadSpawnScorerVariantA_targetVehicle);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerVariantA, m_targetDistance) == 0x0C, RoadSpawnScorerVariantA_targetDistance);

class RoadSpawnScorerAhead : public RoadSpawnScorerBase {
public:
    GameVehicle *m_targetVehicle;
    float m_targetDistance;
    void SetTargetVehicle(GameVehicle *vehicle);
    void SetTargetDistance(float distance);
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnScorerAhead) == 0x10, RoadSpawnScorerAhead_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerAhead, m_targetVehicle) == 0x08, RoadSpawnScorerAhead_targetVehicle);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerAhead, m_targetDistance) == 0x0C, RoadSpawnScorerAhead_targetDistance);

class RoadSpawnScorerVariantC : public RoadSpawnScorerBase {
public:
    GameVehicle *m_targetVehicle;
    float m_targetDistance;
    void SetTargetVehicle(GameVehicle *vehicle);
    void SetTargetDistance(float distance);
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnScorerVariantC) == 0x10, RoadSpawnScorerVariantC_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerVariantC, m_targetVehicle) == 0x08, RoadSpawnScorerVariantC_targetVehicle);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerVariantC, m_targetDistance) == 0x0C, RoadSpawnScorerVariantC_targetDistance);

class RoadSpawnScorerBehind : public RoadSpawnScorerBase {
public:
    GameVehicle *m_targetVehicle;
    float m_targetDistance;
    void SetTargetVehicle(GameVehicle *vehicle);
    void SetTargetDistance(float distance);
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnScorerBehind) == 0x10, RoadSpawnScorerBehind_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerBehind, m_targetVehicle) == 0x08, RoadSpawnScorerBehind_targetVehicle);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerBehind, m_targetDistance) == 0x0C, RoadSpawnScorerBehind_targetDistance);

class RoadSpawnScorerSide : public RoadSpawnScorerBase {
public:
    GameVehicle *m_targetVehicle;
    float m_targetDistance;
    void SetTargetVehicle(GameVehicle *vehicle);
    void SetTargetDistance(float distance);
};
DSF_LAYOUT_ASSERT(sizeof(RoadSpawnScorerSide) == 0x10, RoadSpawnScorerSide_size);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerSide, m_targetVehicle) == 0x08, RoadSpawnScorerSide_targetVehicle);
DSF_LAYOUT_ASSERT(offsetof(RoadSpawnScorerSide, m_targetDistance) == 0x0C, RoadSpawnScorerSide_targetDistance);

#endif
