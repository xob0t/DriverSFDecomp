#include "common/LaggedFibRng.h"
#include "minimap/TrafficLaneMovie.h"
#include "minimap/RoadPavement.h"
#include "common/RoadSplineSpan.h"
#include "common/RoadJunctionArm.h"

uint32_t g_TrafficLaneMetaCount = 0;

// FUNCTION: DRIVER 0x00769220
void __cdecl TrafficLaneTrack_ResetAll() {
    g_TrafficLaneMetaCount = 0;
    TrafficLaneTrackPool_Get()->m_count = 0;
}

// The segment, curve and connector loaders each bind their own table pointers.
RoadSplineSpan *g_RoadSplineSectionTable = 0;                // 0x016DA804
RoadEndpointLink *g_RoadAdjacentLinkTable = 0;               // 0x016DA808
RoadJunctionLink *g_RoadJunctionLinkTable = 0;               // 0x016DA80C
RoadLane *g_RoadSegmentLaneTable = 0;                        // 0x016DA810
RoadJunction *g_RoadJunctionTable = 0;                       // 0x016DA818
TrafficLaneConnector *g_TrafficLaneConnectorTable = 0;       // 0x016DA850
RoadLane *g_TrafficLaneConnectorLaneTable = 0;               // 0x016DA85C
RoadCrossSectionStrip *g_RoadCrossSectionStripTable = 0;     // 0x016DA888

// FUNCTION: DRIVER 0x00906E10
const RoadSplineSpan *RoadSegment::GetSplineSection(uint32_t index) const {
    return &g_RoadSplineSectionTable[m_firstSplineSectionIdx + index];
}

// FUNCTION: DRIVER 0x00906E60
uint32_t RoadSegment::GetIndex() const {
    return this - g_RoadSegmentTable;
}

// FUNCTION: DRIVER 0x00906EF0
RoadEndpointLink *RoadSegment::GetAdjacentLink(int32_t end, uint8_t index) const {
    return &g_RoadAdjacentLinkTable[m_adjLinkStart[end] + index];
}

// FUNCTION: DRIVER 0x00906F80
RoadJunctionLink *RoadSegment::GetJunctionLink(int32_t end, uint8_t index) const {
    return &g_RoadJunctionLinkTable[m_juncLinkStart[end] + index];
}

// FUNCTION: DRIVER 0x00906FA0
void *RoadSegment::GetJunction(int32_t end) {
    uint16_t index = m_junctionIdx[end];
    RoadJunction *junction = 0;
    if (index != 0xFFFF) junction = &g_RoadJunctionTable[index];
    return junction;
}

// FUNCTION: DRIVER 0x00907180
uint8_t RoadSegment::FindLaneIndexInDirection(const RoadLane *lane, int32_t direction) const {
    uint8_t count = m_laneCount[direction];
    const RoadLane *current = &g_RoadSegmentLaneTable[m_laneStart[direction]];
    for (uint8_t i = 0; i < count; ++i, ++current) {
        if (current == lane) return i;
    }
    return 0xFF;
}

// FUNCTION: DRIVER 0x009071D0
bool RoadSegment::IsDirectionDrivable(int32_t direction) const {
    uint32_t mask = m_drivabilityDirMask;
    switch (direction) {
    case 0: return mask == 1 || mask == 3;
    case 1: return mask == 2 || mask == 3;
    default: return false;
    }
}

// FUNCTION: DRIVER 0x00907280
uint8_t RoadSegment::FindLaneAndDirection(const RoadLane *lane, uint32_t *direction) const {
    RoadLane *table = g_RoadSegmentLaneTable;
    for (uint32_t dir = 0; dir < 2; ++dir) {
        RoadLane *current = table + m_laneStart[dir];
        for (uint8_t i = 0; i < m_laneCount[dir]; ++i, ++current) {
            if (current == lane) {
                *direction = dir;
                return i;
            }
        }
    }
    *direction = 0;
    return 0xFF;
}

// FUNCTION: DRIVER 0x0090D990
TrafficLaneConnector *RoadLane::GetConnector(uint8_t index) const {
    return &g_TrafficLaneConnectorTable[m_connectorStartIndex + index];
}

// FUNCTION: DRIVER 0x0090E330
const RoadLane *TrafficLaneConnector::GetSourceLane() const {
    return &g_TrafficLaneConnectorLaneTable[m_srcLaneIndex];
}

// FUNCTION: DRIVER 0x0090FFD0
const RoadCrossSectionStrip *RoadSplineSpan::GetCrossSectionStrip(uint32_t strip, uint32_t profile) const {
    return &g_RoadCrossSectionStripTable[g_RoadCrossSectionTable[m_crossSectionProfileIds[profile]].m_stripStartIndex + strip];
}

// FUNCTION: DRIVER 0x0084EAA0
void BinkPlayer::RequestSeek(int32_t frame, bool8_t keyframe) {
    int32_t target = frame + 1;
    if (m_currentFrame1Based != target) {
        m_seekTargetFrame1Based = target;
        m_seekKeyframeFlag = keyframe;
        if (m_isPlaying && m_playbackState == 5) m_playbackState = 6;
    }
}

// The ramp accessor indexes records at a stride of 0x60.
struct RoadRamp {
    uint8_t data[0x60];
};

DSF_LAYOUT_ASSERT(sizeof(RoadRamp) == 0x60, RoadRamp_size);

RoadPavement *g_RoadSidewalkLaneTable = 0;     // 0x016DA814
RoadRamp *g_RoadRampTable = 0;                 // 0x016DA820
RoadOverlapLink *g_RoadOverlapLinkTable = 0;   // 0x016DA824
RoadJunctionArm *g_RoadJunctionArmTable = 0;   // 0x016DA82C
extern RoadSegment *g_RoadNetworkSegmentTable;
RoadSegment *g_RoadJunctionArmRoadTable = 0;   // 0x016DA838
RoadLane *g_RoadLaneTable = 0;                 // 0x016DA848
RoadLaneLink *g_RoadLaneLinkTable = 0;         // 0x016DA84C
RoadSegment *g_RoadOverlayItemRoadTable = 0;   // 0x016DA878

// FUNCTION: DRIVER 0x00906DF0 SIZE 0x11
const RoadSplineSpan * RoadSegment::GetFirstSplineSection() const {
    return &g_RoadSplineSectionTable[m_firstSplineSectionIdx];
}

// FUNCTION: DRIVER 0x00906E90 SIZE 0x15
RoadEndpointLink * RoadSegment::GetAdjacentLinksBegin(int32_t end) {
    return &g_RoadAdjacentLinkTable[m_adjLinkStart[end]];
}

// FUNCTION: DRIVER 0x00906EB0 SIZE 0x15
const RoadEndpointLink * RoadSegment::GetAdjacentLinksBegin(int32_t end) const {
    return &g_RoadAdjacentLinkTable[m_adjLinkStart[end]];
}

// FUNCTION: DRIVER 0x00906ED0 SIZE 0x1C
const RoadEndpointLink * RoadSegment::GetAdjacentLinksEnd(int32_t end) const {
    return &g_RoadAdjacentLinkTable[m_adjLinkStart[end] + m_adjLinkCount[end]];
}

// FUNCTION: DRIVER 0x00906F20 SIZE 0x15
RoadJunctionLink * RoadSegment::GetJunctionLinksBegin(int32_t end) {
    return &g_RoadJunctionLinkTable[m_juncLinkStart[end]];
}

// FUNCTION: DRIVER 0x00906F40 SIZE 0x15
const RoadJunctionLink * RoadSegment::GetJunctionLinksBegin(int32_t end) const {
    return &g_RoadJunctionLinkTable[m_juncLinkStart[end]];
}

// FUNCTION: DRIVER 0x00906F60 SIZE 0x1C
const RoadJunctionLink * RoadSegment::GetJunctionLinksEnd(int32_t end) const {
    return &g_RoadJunctionLinkTable[m_juncLinkStart[end] + m_juncLinkCount[end]];
}

// FUNCTION: DRIVER 0x00907010 SIZE 0x18
RoadLane * RoadSegment::GetLanesBegin(int32_t direction) const {
    return &g_RoadSegmentLaneTable[m_laneStart[direction]];
}

// FUNCTION: DRIVER 0x00907030 SIZE 0x1E
RoadLane * RoadSegment::GetLane(int32_t direction, uint8_t index) const {
    return &g_RoadSegmentLaneTable[m_laneStart[direction] + index];
}

// FUNCTION: DRIVER 0x00907050 SIZE 0x17
RoadPavement * RoadSegment::GetSidewalkLanesBegin() const {
    return &g_RoadSidewalkLaneTable[m_firstSidewalkLaneIdx];
}

// FUNCTION: DRIVER 0x00907070 SIZE 0x1F
RoadPavement * RoadSegment::GetSidewalkLane(uint8_t index) const {
    return &g_RoadSidewalkLaneTable[m_firstSidewalkLaneIdx + index];
}

// FUNCTION: DRIVER 0x00907230 SIZE 0x1A
RoadRamp * RoadSegment::GetRamp(int16_t index) const {
    return &g_RoadRampTable[m_firstRampIdx + index];
}

// FUNCTION: DRIVER 0x00907250 SIZE 0x14
RoadOverlapLink * RoadSegment::GetOverlapLink(int32_t index) const {
    return &g_RoadOverlapLinkTable[m_firstOverlapLinkIdx + index];
}

// FUNCTION: DRIVER 0x00907270 SIZE 0x5
uint16_t RoadSegment::GetOverlapLinkCount() const {
    return m_overlapLinkCount;
}

// FUNCTION: DRIVER 0x009072F0 SIZE 0x5
uint32_t RoadSegment::GetNameOffset() const {
    return m_nameOffset;
}

// FUNCTION: DRIVER 0x00909EA0 SIZE 0xC
void RoadJunctionLink::SetSegmentTable(uint32_t baseOffset, RoadSegment *roads) {
    (void)baseOffset;
    g_RoadNetworkSegmentTable = roads;
}

// FUNCTION: DRIVER 0x00909BC0 SIZE 0xC
void RoadJunction::SetArmTable(RoadJunctionArm *arms) {
    g_RoadJunctionArmTable = arms;
}

// FUNCTION: DRIVER 0x00909BD0 SIZE 0x17
RoadJunctionArm * RoadJunction::GetArm(uint16_t index) {
    return &g_RoadJunctionArmTable[m_armStartIndex + index];
}

// FUNCTION: DRIVER 0x0090B560 SIZE 0xC
void RoadJunctionArm::SetRoadTable(RoadSegment *roads) {
    g_RoadJunctionArmRoadTable = roads;
}

// FUNCTION: DRIVER 0x0090B570 SIZE 0x13
RoadSegment * RoadJunctionArm::GetRoadSegment() {
    return &g_RoadJunctionArmRoadTable[packed_road_end_ref & 0x7FFF];
}

// FUNCTION: DRIVER 0x0090D940 SIZE 0xE
RoadLaneLink * RoadLane::GetOutgoingLinks() const {
    return &g_RoadLaneLinkTable[m_outgoingLinkStartIndex];
}

// FUNCTION: DRIVER 0x0090D950 SIZE 0x17
RoadLaneLink * RoadLane::GetOutgoingLink(uint8_t index) const {
    return &g_RoadLaneLinkTable[m_outgoingLinkStartIndex + index];
}

// FUNCTION: DRIVER 0x0090D970 SIZE 0x11
TrafficLaneConnector * RoadLane::GetConnectors() const {
    return &g_TrafficLaneConnectorTable[m_connectorStartIndex];
}

// FUNCTION: DRIVER 0x0090E350 SIZE 0x11
const RoadLane * TrafficLaneConnector::GetDestLane() const {
    return &g_TrafficLaneConnectorLaneTable[m_dstLaneIndex];
}

// FUNCTION: DRIVER 0x0090D900 SIZE 0x15
RoadLane * RoadLaneLink::GetLane() const {
    return &g_RoadLaneTable[lane_ref & 0x7FFF];
}

// FUNCTION: DRIVER 0x0090FEF0 SIZE 0xC
void RoadOverlapLink::SetSegmentTable(uint32_t baseOffset, RoadSegment *roads) {
    (void)baseOffset;
    g_RoadOverlayItemRoadTable = roads;
}

void *g_TrafficWeightedPairsTable = 0; // 0x016DA940

// FUNCTION: DRIVER 0x00910000 SIZE 0x17
bool RoadSplineSpan::IsSpecialCrossSectionProfile() const {
    return g_RoadCrossSectionTable[m_crossSectionProfileIds[0]].m_profileType == 2;
}

// FUNCTION: DRIVER 0x00916860 SIZE 0xA
void __cdecl TrafficWeightedModelSet_SetPairsTable(void *pairs) {
    g_TrafficWeightedPairsTable = pairs;
}

// FUNCTION: DRIVER 0x009066E0
const RoadSegment *RoadAtlas::FindClosestConnectedRoad(
    const LuaVec4f *pos,
    float *outDistAlong,
    float *outDistAcross,
    RoadSampleHint *outHint,
    float maxDist) const
{
    return FindClosestRoad(
        pos,
        reinterpret_cast<RoadAtlasFilterFn>(&RoadSegment_HasAnyEndpointLinks),
        outDistAlong,
        outDistAcross,
        outHint,
        maxDist);
}

// FUNCTION: DRIVER 0x009070C0
Mat44f RoadSegment::GetEndpointMatrix(uint32_t endpointIdx) const {
    if (endpointIdx == 0) {
        return g_RoadSplineSectionTable[m_firstSplineSectionIdx].EvaluateEndpointMatrix(0);
    }
    return g_RoadSplineSectionTable[m_splineSectionCount + m_firstSplineSectionIdx - 1].EvaluateEndpointMatrix(1);
}

// FUNCTION: DRIVER 0x00907120
Vec4f RoadSegment::GetEndpointPosition(uint32_t endpointIdx) const {
    if (endpointIdx == 0) {
        return g_RoadSplineSectionTable[m_firstSplineSectionIdx].EvaluateEndpointPosition(0);
    }
    return g_RoadSplineSectionTable[m_splineSectionCount + m_firstSplineSectionIdx - 1].EvaluateEndpointPosition(1);
}

// FUNCTION: DRIVER 0x00907760
float RoadSegment::GetEndpointEdgeOffset(uint8_t side, int32_t endIndex) const {
    const RoadSplineSpan *span;
    if (endIndex == 0) {
        span = &g_RoadSplineSectionTable[m_firstSplineSectionIdx];
    } else {
        span = &g_RoadSplineSectionTable[m_splineSectionCount + m_firstSplineSectionIdx - 1];
    }
    return span->GetOuterEdgeAtEnd(side, endIndex).x;
}

// FUNCTION: DRIVER 0x009077B0
float RoadSegment::GetEndpointCurbOffset(uint8_t side, int32_t endIndex) const {
    const RoadSplineSpan *span;
    if (endIndex == 0) {
        span = &g_RoadSplineSectionTable[m_firstSplineSectionIdx];
    } else {
        span = &g_RoadSplineSectionTable[m_splineSectionCount + m_firstSplineSectionIdx - 1];
    }
    return span->GetCarriagewayEdgeAtEnd(side, endIndex).x;
}

// FUNCTION: DRIVER 0x00908360
Mat44f RoadSegment::GetTransformAtDistanceAndLateral(
    float distAlong,
    float distAcross,
    RoadSampleHint *hint) const
{
    return GetTransformAtDistanceAndLateralEx(distAlong, distAcross, hint, hint);
}

// FUNCTION: DRIVER 0x0090C280
Vec4f RoadOffsetCurve::EvaluateEndpointPosition(uint32_t endIndex, int32_t direction) const {
    Mat44f mat = EvaluateEndpointMatrix(endIndex, direction);
    return mat.row3;
}

// FUNCTION: DRIVER 0x0090D9C0
float RoadLane::GetSpeedLimitForZone(uint32_t zoneHash) const {
    const RoadAtlasTrafficSetEntry *entry = g_TrafficSettingsTable->FindTrafficSet(zoneHash);
    if (entry != 0) {
        return static_cast<float>(
            g_TrafficSettingsTable->m_laneSpeedLimits[entry->m_zoneIndex + m_speedLimitProfileOffset]);
    }
    return static_cast<float>(
        g_TrafficSettingsTable->m_laneSpeedLimits[m_speedLimitProfileOffset]);
}

// FUNCTION: DRIVER 0x0090E410
Vec4f TrafficLaneConnector::EvaluatePosition(float distAlong) const {
    return JunctionLaneBezier::EvaluatePosition(
        distAlong,
        m_length,
        &g_TrafficLaneConnectorLaneTable[m_srcLaneIndex],
        endpoint_flags & 1u,
        &g_TrafficLaneConnectorLaneTable[m_dstLaneIndex],
        (endpoint_flags >> 1) & 1u);
}

// FUNCTION: DRIVER 0x0090E460
Vec4f TrafficLaneConnector::EvaluateEndpointPosition(int32_t endSelector) const {
    return JunctionLaneBezier::EvaluateEndpointPosition(
        endSelector,
        &g_TrafficLaneConnectorLaneTable[m_srcLaneIndex],
        endpoint_flags & 1u,
        &g_TrafficLaneConnectorLaneTable[m_dstLaneIndex],
        (endpoint_flags >> 1) & 1u);
}

static __forceinline const RoadLane *Connector_GetSrcLane(const TrafficLaneConnector *self) {
    return &g_TrafficLaneConnectorLaneTable[self->m_srcLaneIndex];
}

static __forceinline const RoadLane *Connector_GetDstLane(const TrafficLaneConnector *self) {
    return &g_TrafficLaneConnectorLaneTable[self->m_dstLaneIndex];
}

// FUNCTION: DRIVER 0x0090E4B0
float TrafficLaneConnector::ProjectPointToDistance(const Vec4f *worldPos) const {
    int32_t dstEnd = (endpoint_flags >> 1) & 1;
    int32_t srcEnd = endpoint_flags & 1;
    return JunctionLaneBezier::ProjectPointToDistance(
        worldPos,
        m_length,
        Connector_GetSrcLane(this),
        srcEnd,
        Connector_GetDstLane(this),
        dstEnd);
}

// FUNCTION: DRIVER 0x00911510
int32_t RoadSplineSpan::UpdateSubsegmentCache(
    Vec4f distSplat,
    RoadSplineSubsegCache *inoutCache) const
{
    return FindSubsegmentForDistance(distSplat, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00911700
void RoadSplineSpan::EvaluateMatrixAtDistance(
    Mat44f *outMat,
    Vec4f distSplat,
    const RoadSplineSubsegCache *inCache) const
{
    RoadSplineSubsegCache dummyCache;
    EvaluateMatrixAtDistanceEx(outMat, distSplat, inCache, &dummyCache);
}

// FUNCTION: DRIVER 0x00911940
Vec4f RoadSplineSpan::EvaluatePositionAtDistanceCached(
    Vec4f distSplat,
    RoadSplineSubsegCache *inoutCache) const
{
    return EvaluatePositionAtDistanceEx(distSplat, inoutCache, inoutCache);
}

// FUNCTION: DRIVER 0x00911980
Vec4f RoadSplineSpan::EvaluatePositionAtDistance(
    Vec4f distSplat,
    const RoadSplineSubsegCache *inCache) const
{
    RoadSplineSubsegCache dummyCache;
    return EvaluatePositionAtDistanceEx(distSplat, inCache, &dummyCache);
}

// FUNCTION: DRIVER 0x00916510
TrafficZoneSettings *TrafficZoneProfile::GetSettingsForZone(uint32_t zoneHash) const {
    const RoadAtlasTrafficSetEntry *entry = g_TrafficSettingsTable->FindTrafficSet(zoneHash);
    if (entry != 0) {
        return &g_TrafficSettingsTable->m_zoneSettings[entry->m_zoneIndex + m_zoneSettingsBaseIndex];
    }
    return 0;
}

// FUNCTION: DRIVER 0x00916770
float TrafficRngRange::SampleFloat(uint32_t seed) const {
    LaggedFibRng rng(seed | 1u);
    float minVal = m_minVal;
    return minVal + rng.NextFloat01() * (m_maxVal - minVal);
}

// FUNCTION: DRIVER 0x009167B0
bool TrafficRngRange::RollProbability(uint32_t seed) const {
    if (m_itemCount == 0) {
        return false;
    }
    LaggedFibRng rng(seed | 1u);
    return rng.NextFloat01() < m_probability;
}
