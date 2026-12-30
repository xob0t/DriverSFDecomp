#include "minimap/MinimapCitylockZapSmallLeaves.h"

// FUNCTION: DRIVER 0x0077BC20
void TrafficSlotPool::ResetOnInit() {
    m_freeHead = m_storage;
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.m_prev = &m_sentinel;
    m_sentinel.m_next = &m_sentinel;
}

// FUNCTION: DRIVER 0x0077BC40
void TrafficSlotPool::ResetOnShutdown() {
    m_freeHead = m_storage;
    m_freeCount = 0;
    m_activeCount = 0;
    m_sentinel.m_prev = &m_sentinel;
    m_sentinel.m_next = &m_sentinel;
}

// FUNCTION: DRIVER 0x007588D0
extern "C" void __cdecl Mspace_SetThreadSafe(void *mspace, bool threadSafe) {
    static_cast<MspaceHeader *>(mspace)->m_threadSafe = threadSafe;
}

// FUNCTION: DRIVER 0x007E0470
RaceRoute::RaceRoute() {
    m_totalLength = 0.0f;
    m_segmentCount = 0;
    m_isLoop = 0;
}

// FUNCTION: DRIVER 0x007E0170
void RaceRoute::Clear() {
    m_totalLength = 0.0f;
    m_segmentCount = 0;
    m_isLoop = 0;
}

// FUNCTION: DRIVER 0x007DFB40
bool RaceRoute::IsEmpty() const {
    return m_segmentCount == 0;
}

// FUNCTION: DRIVER 0x0079E950
RouteGoalFilter::RouteGoalFilter(RoadSegment *targetRoad)
    : m_targetRoad(targetRoad) {
}

// ===========================================================================
// Consolidated from 000F07F1 (TU23_p2: Checkpoint / Possessor / Math, 5 funcs)
// ===========================================================================

// FUNCTION: DRIVER 0x0080B2E0
CheckpointTriggeredList::CheckpointTriggeredList(const CheckpointTriggeredList &src)
    : CheckpointTriggeredPoolStorage(),
      CheckpointTriggeredLink(src) {
    CheckpointTriggeredLink *end = &static_cast<CheckpointTriggeredLink &>(*this);
    m_next = end;
    m_prev = end;

    CheckpointTriggeredLink *tail = end;
    CheckpointTriggeredLink *it = src.m_next;
    if (it != src.End()) {
        do {
            CheckpointTriggeredNode *srcNode = static_cast<CheckpointTriggeredNode *>(it);
            CheckpointTriggeredNode *node = m_poolFreeHead;
            if (m_freeCount != 0) {
                CheckpointTriggeredNode *nextFree = static_cast<CheckpointTriggeredNode *>(node->m_prev);
                new (&node->m_value) uint32_t(srcNode->m_value);
                --m_freeCount;
                m_poolFreeHead = nextFree;
            } else {
                new (&node->m_value) uint32_t(srcNode->m_value);
                ++m_poolFreeHead;
            }
            ++m_activeCount;
            node->m_prev = tail;
            node->m_next = end;
            tail->m_next = node;
            end->m_prev = node;
            tail = node;
            it = it->m_next;
        } while (it != src.End());
    }
}

// FUNCTION: DRIVER 0x0080B900
void VehiclePossessor::Init() {
    m_takedownParams.m_cooldown = 0.01f;
    m_takedownParams.m_followDist = 0.0f;
    m_takedownParams.m_aggression = 1.25f;
    m_takedownParams.m_maxSlots[0] = 100;
    m_takedownParams.m_maxSlots[1] = 100;
    m_takedownParams.m_maxSlots[2] = 100;
    m_takedownParams.m_mask = 0xFFFFFFFFu;
    m_takedownParams.m_profile = 5;
}

// FUNCTION: DRIVER 0x0080B9A0
bool PossessedVehicleEntry::IsWithinRange(Vec4f targetPos) {
    const Vec4f &pos = m_gameVehicle->m_cachedWorldMatrix.row3;
    float dx = pos.x - targetPos.x;
    float dy = pos.y - targetPos.y;
    float dz = pos.z - targetPos.z;
    float dw = pos.w - targetPos.w;
    float distSq = ((dx * dx + dw * dw) + dy * dy) + dz * dz;
    if (m_innerDistSq > 0.0f) {
        bool inInner = (distSq < m_innerDistSq);
        if (!m_enteredInnerZone) {
            if (inInner == true) {
                m_enteredInnerZone = inInner;
            }
        } else {
            if (!inInner) {
                return false;
            }
        }
    }
    return distSq < m_maxDistSq;
}

// FUNCTION: DRIVER 0x0080C730
uint32_t __cdecl Hash_ComputeBufferHash32(const uint8_t *data, uint32_t size, uint32_t seed) {
    uint32_t crc = seed;
    const uint8_t *p = data;
    while (size != 0) {
        uint32_t c = static_cast<uint8_t>(~(*p ^ static_cast<uint8_t>(crc)));
        --size;
        ++p;
        for (int bit = 0; bit < 8; ++bit) {
            c = (c >> 1) ^ ((c & 1u) ? 0xEDB88320u : 0u);
        }
        crc = (crc >> 8) ^ c ^ 0xFF000000u;
    }
    return crc;
}

// FUNCTION: DRIVER 0x0080C970
void ColorRGBA8::SetAlphaConditionally(uint8_t alpha, const uint32_t *flags) {
    if (flags != 0) {
        if ((*flags & 0xF000u) != 0) {
            a = alpha;
        }
    } else {
        a = alpha;
    }
}

// FUNCTION: DRIVER 0x007DFA50
uint32_t RaceRouteSegment::GetKind() {
    if (m_roadSegment) return (static_cast<uint8_t>(m_flags) >> 3) & 2;
    return 1;
}

// FUNCTION: DRIVER 0x007DFA70
float RaceRoute::GetTotalLength() { return m_totalLength; }

// FUNCTION: DRIVER 0x007DFA80
bool8_t RaceRoute::IsLoop() { return m_isLoop; }

// FUNCTION: DRIVER 0x007DFA90
uint8_t __stdcall RaceRoute_UpdateOffRouteTimer(uint8_t enabled, float routeS, float distanceSquared, uint8_t threshold, uint8_t *counter) {
    if (enabled == 1 && distanceSquared >= 10000.0f) {
        if (*counter != threshold) { ++*counter; return 0; }
        return 1;
    }
    *counter = 0;
    return 0;
}

// FUNCTION: DRIVER 0x007DFAD0
uint8_t __stdcall RaceRoute_UpdateWrongWayTimer(uint8_t enabled, float deltaS, float speed, uint8_t threshold, uint8_t *counter) {
    if (enabled == 1 && deltaS <= 0.0f && speed >= 1.0f) {
        if (*counter != threshold) { ++*counter; return 0; }
        return 1;
    }
    *counter = 0;
    return 0;
}

// FUNCTION: DRIVER 0x007E00E0
RaceRouteSegment *RaceRoute::GetNextSegment(RaceRouteSegment *segment) {
    unsigned index = segment->m_segmentIndex + 1;
    unsigned count = m_segmentCount;
    if (m_isLoop) { if (index >= count) index = 0; }
    else if (index >= count) return segment;
    return m_segments + index;
}

// FUNCTION: DRIVER 0x007E0130
RaceRouteSegment *RaceRoute::GetPrevSegment(RaceRouteSegment *segment) {
    int index = segment->m_segmentIndex - 1;
    if (m_isLoop) { if (index < 0) index = m_segmentCount - 1; }
    else if (index < 0) return segment;
    return m_segments + index;
}
