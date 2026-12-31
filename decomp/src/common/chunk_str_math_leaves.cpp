#include "minimap/RoadLinkFields.h"
#include "common/RoadJunctionArm.h"
#include "common/ChunkStrMathLeaves.h"
#include <intrin.h>
#include <stddef.h>
#include <math.h>
#include <string.h>
#include <wchar.h>

#pragma intrinsic(sqrt, wcslen, _ReadWriteBarrier)

static __forceinline const uint32_t &MaxU32Ref(const uint32_t &a, const uint32_t &b) {
    return (a < b) ? b : a;
}

// =========================================================================
// TrafficAvoidanceManager Containers (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x008FAD10 SIZE 0x49
TrafficAvoidanceOnlineMapRange *TrafficAvoidanceOnlineMap::EqualRange(
    TrafficAvoidanceOnlineMapRange *out,
    const int32_t &playerId) const
{
    TrafficAvoidanceOnlineMapLink *first = m_sentinel.m_next;
    TrafficAvoidanceOnlineMapLink *end =
        const_cast<TrafficAvoidanceOnlineMapLink *>(&m_sentinel);
    while (first != end && static_cast<TrafficAvoidanceOnlineMapNode *>(first)->m_entry.m_playerId < playerId) {
        first = first->m_next;
    }
    TrafficAvoidanceOnlineMapLink *second = first;
    while (second != end && !(playerId < static_cast<TrafficAvoidanceOnlineMapNode *>(second)->m_entry.m_playerId)) {
        second = second->m_next;
    }
    out->first = first;
    out->second = second;
    return out;
}

// FUNCTION: DRIVER 0x008FAD60
LaneObstacleBucket *LaneObstacleTable::AllocNode(const LaneObstacleBucketPayload &initPayload) {
    LaneObstacleBucket *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        LaneObstacleBucket *nextFree = node->m_nextHash;
        new (&node->m_payload) LaneObstacleBucketPayload(initPayload);
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_payload) LaneObstacleBucketPayload(initPayload);
        ++m_poolFreeHead;
        ++m_activeCount;
    }
    return node;
}

// FUNCTION: DRIVER 0x008FAE80 SIZE 0x49
TrafficAvoidanceVehicleMapRange *TrafficAvoidanceVehicleMap::EqualRange(
    TrafficAvoidanceVehicleMapRange *out,
    GameVehicle * const &vehicle) const
{
    TrafficAvoidanceVehicleMapLink *first = m_sentinel.m_next;
    TrafficAvoidanceVehicleMapLink *end =
        const_cast<TrafficAvoidanceVehicleMapLink *>(&m_sentinel);
    while (first != end && reinterpret_cast<uintptr_t>(static_cast<TrafficAvoidanceVehicleMapNode *>(first)->m_entry.m_vehicle) < reinterpret_cast<uintptr_t>(vehicle)) {
        first = first->m_next;
    }
    TrafficAvoidanceVehicleMapLink *second = first;
    while (second != end && !(reinterpret_cast<uintptr_t>(vehicle) < reinterpret_cast<uintptr_t>(static_cast<TrafficAvoidanceVehicleMapNode *>(second)->m_entry.m_vehicle))) {
        second = second->m_next;
    }
    out->first = first;
    out->second = second;
    return out;
}

// =========================================================================
// ChunkReader & ChunkWriter (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x008FB0E0
uint32_t __cdecl ChunkReader_HeaderVersion(const ChunkFileHeader *hdr) {
    if (hdr->m_magic != 0x4B4E4843u) {
        return 0xFFFFFFFFu;
    }
    uint32_t version = hdr->m_version;
    uint32_t masked = version & 0x7FFFFFFFu;
    if (masked < 1u) {
        return 0xFFFFFFFFu;
    }
    if (masked > 3u) {
        return 0xFFFFFFFFu;
    }
    return version;
}

// FUNCTION: DRIVER 0x008FB1C0
void ChunkReader::FillPaddingPattern(void *dst, uint32_t byteCount) const {
    const uint32_t patWord = 0x3E3E3E3Eu;
    const uint8_t *patBytes = reinterpret_cast<const uint8_t *>(&patWord);
    uint8_t *p = static_cast<uint8_t *>(dst);
    uint32_t i = 0;
    for (; i < (byteCount >> 2) * 4u; i += 4u) {
        memcpy(p, &patWord, sizeof(patWord));
        p += 4;
    }
    for (; i < byteCount; ++i, ++p) {
        *p = patBytes[i & 3u];
    }
}

// FUNCTION: DRIVER 0x008FB500
uint32_t ChunkReader::MaxEntryAlignment() const {
    uint32_t maxAlign = 1u;
    for (uint32_t i = 0; i != m_entryCount; ++i) {
        uint32_t entryAlign = 1u << m_entries[i].m_alignShift;
        maxAlign = MaxU32Ref(entryAlign, maxAlign);
    }
    return maxAlign;
}

// FUNCTION: DRIVER 0x008FB570
void ChunkReader::SetEntry(uint32_t entryIndex, uint32_t size, uint8_t isBorrowed, int32_t alignment) {
    m_entries[entryIndex].m_size = size;
    m_entries[entryIndex].m_isBorrowed = isBorrowed;

    uint8_t alignShift = 0;
    if (alignment > 0xFFFF) {
        alignShift = 16;
        alignment >>= 16;
    }
    if (alignment > 0xFF) {
        alignShift += 8;
        alignment >>= 8;
    }
    if (alignment > 0x0F) {
        alignShift += 4;
        alignment >>= 4;
    }
    if (alignment > 3) {
        alignShift += 2;
        alignment >>= 2;
    }
    if (alignment > 1) {
        ++alignShift;
    }
    m_entries[entryIndex].m_alignShift = alignShift;
    m_payloadPtrs.m_data[entryIndex] = 0;
}

// FUNCTION: DRIVER 0x008FB6F0
uint32_t ChunkReader::AlignedSize(uint32_t entryIndex) const {
    uint32_t align = 1u << m_entries[entryIndex].m_alignShift;
    return (m_entries[entryIndex].m_size + align - 1u) & ~(align - 1u);
}

// FUNCTION: DRIVER 0x008FC7A0
template <>
void ChunkPtrArray::Resize(uint32_t newCount, void * const &fillValue) {
    if (newCount < m_count) {
    } else if (newCount > m_count) {
        void **it = m_data + m_count;
        void **end = m_data + newCount;
        while (it != end) {
            new (it) (void *)(fillValue);
            ++it;
        }
    }
    m_count = newCount;
}

// FUNCTION: DRIVER 0x008FC7E0
template <>
void ChunkByteArray::Resize(uint32_t newCount, const uint8_t &fillValue) {
    if (newCount < m_count) {
    } else if (newCount > m_count) {
        uint8_t *it = m_data + m_count;
        uint8_t *end = m_data + newCount;
        while (it != end) {
            new (it) uint8_t(fillValue);
            ++it;
        }
    }
    m_count = newCount;
}

// =========================================================================
// Wide String Utilities (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x00903DA0
int32_t __cdecl WStr_CatSafe(uint16_t *dst, uint32_t dstCount, const uint16_t *src) {
    if (dst == 0 || dstCount == 0) {
        return -1;
    }
    uint32_t len = static_cast<uint32_t>(wcslen(reinterpret_cast<const wchar_t *>(dst)));
    if (len >= dstCount - 1u) {
        return -1;
    }
    return WStr_CopySafe(dst + len, dstCount - len, src);
}

// =========================================================================
// Vector & Quaternion Math Utilities (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x009040D0
void __cdecl Quat_FromEulerHalfAngles(Vec4f *outQuat, float halfX, float halfY, float halfZ) {
    float sx = Math_FastSin(halfX);
    float cx = Math_FastSin(halfX + 1.5707963705062866f);
    float sy = Math_FastSin(halfY);
    float cy = Math_FastSin(halfY + 1.5707963705062866f);
    float sz = Math_FastSin(halfZ);
    float cz = Math_FastSin(halfZ + 1.5707963705062866f);

    Vec4f result;
    result.x = cz * cy * sx - sz * sy * cx;
    result.y = sz * cy * sx + cz * sy * cx;
    result.z = sz * cy * cx - cz * sy * sx;
    result.w = sz * sy * sx + cz * cy * cx;
    *outQuat = result;
}

static __forceinline float GuardedSqrt(float v) {
    return (v > 1.0e-5f) ? sqrtf(v) : 0.0f;
}

static __forceinline float GuardedInv(float v) {
    return (v > 1.0e-5f) ? (1.0f / v) : 0.0f;
}

static __forceinline float GuardedSqrtRef(const float &v) {
    return (v > 1.0e-5f) ? sqrtf(v) : 0.0f;
}

// FUNCTION: DRIVER 0x00904310
void __cdecl Vec4_NormalizeWithMetrics(
    Vec4f *outUnit,
    const Vec4f *inVec,
    float *outLenSq,
    float *outLen,
    float *outInvLen)
{
    union {
        Vec4f v;
        volatile float sq;
    } slot;
    float lenSq = inVec->x * inVec->x + inVec->y * inVec->y + inVec->z * inVec->z + inVec->w * inVec->w;
    slot.sq = lenSq;
    *outLenSq = lenSq;
    float len = (lenSq > 1.0e-5f) ? sqrtf(slot.sq) : 0.0f;
    *outLen = len;
    float invLen = (len > 1.0e-5f) ? (1.0f / len) : 0.0f;
    *outInvLen = invLen;

    slot.v.x = inVec->x * invLen;
    slot.v.y = inVec->y * invLen;
    slot.v.z = inVec->z * invLen;
    slot.v.w = inVec->w * invLen;
    *outUnit = slot.v;
}

// FUNCTION: DRIVER 0x00904400
Vec2fAligned * __cdecl Vec2_NormalizeWithMetrics(
    Vec2fAligned * volatile outUnit,
    const Vec2fAligned *inVec,
    float *outLenSq,
    float *outLen,
    float *outInvLen)
{
    Vec2fAligned stackAlignSlot;
    (void)stackAlignSlot;
    float lenSq = inVec->y * inVec->y;
    lenSq += inVec->x * inVec->x;
    *outLenSq = lenSq;
    float len = GuardedSqrt(lenSq);
    *outLen = len;
    float invLen = GuardedInv(len);
    *outInvLen = invLen;

    float rx = inVec->x * invLen;
    Vec2fAligned *dst = outUnit;
    float ry = inVec->y * invLen;
    _ReadWriteBarrier();
    dst->x = rx;
    dst->y = ry;
    return dst;
}

// FUNCTION: DRIVER 0x00904530
Vec2fAligned __cdecl Vec2_DirectionWithMetrics(
    const Vec2fAligned *from,
    const Vec2fAligned *to,
    Vec2fAligned *outDelta,
    float *outLenSq,
    float *outLen,
    float *outInvLen)
{
    Vec2fAligned delta(to->x - from->x, to->y - from->y);
    *outDelta = delta;

    float x = outDelta->x;
    float y = outDelta->y;
    float lenSq = y * y + x * x;
    *outLenSq = lenSq;
    float len = GuardedSqrt(lenSq);
    *outLen = len;
    float invLen = GuardedInv(len);
    *outInvLen = invLen;

    return Vec2fAligned(outDelta->x * invLen, outDelta->y * invLen);
}

// =========================================================================
// RoadAtlas & RoadSegment (TU-28)
// =========================================================================

// FUNCTION: DRIVER 0x00905E80
int32_t RoadAtlas::GetGridCellIndex(int32_t cellX, int32_t cellZ) const {
    return (cellZ - m_gridMinZ) * m_gridWidth + (cellX - m_gridMinX);
}

// FUNCTION: DRIVER 0x00905EA0
bool8_t RoadAtlas::IsGridCellInBounds(int32_t cellX, int32_t cellZ) const {
    if (cellX < m_gridMinX) {
        return 0;
    }
    if (cellZ < m_gridMinZ) {
        return 0;
    }
    if (cellX > m_gridMinX + m_gridWidth - 1) {
        return 0;
    }
    return static_cast<bool8_t>(cellZ <= m_gridMinZ + m_gridHeight - 1);
}

// FUNCTION: DRIVER 0x00905FB0
int32_t __cdecl RoadSegment_HasAnyEndpointLinks(const RoadSegment *road) {
    if (road->GetAdjacentLinkCount(0) != 0 ||
        road->GetJunctionLinkCount(0) != 0 ||
        road->GetAdjacentLinkCount(1) != 0 ||
        road->GetJunctionLinkCount(1) != 0) {
        return 1;
    }
    return 0;
}

// FUNCTION: DRIVER 0x0090B5A0
uint16_t RoadJunctionArm::GetRoadEnd() {
    return packed_road_end_ref >> 15;
}

// FUNCTION: DRIVER 0x0090B5B0
Vec4f RoadJunctionArm::GetPosition() const {
    return position;
}

// FUNCTION: DRIVER 0x0090B5D0
float RoadJunctionArm::Green() const {
    return signal_green_duration;
}

// FUNCTION: DRIVER 0x0090B5E0
float RoadJunctionArm::Amber() const {
    return signal_amber_duration;
}

// FUNCTION: DRIVER 0x0090B5F0
float RoadJunctionArm::Red() const {
    return signal_red_duration;
}

// FUNCTION: DRIVER 0x0090B600
float RoadJunctionArm::Clearance() const {
    return signal_clearance_duration;
}

// FUNCTION: DRIVER 0x008FC860
uint32_t __cdecl SpoolBuffer_GetDefaultCapacity() {
    return 0x280000;
}

// FUNCTION: DRIVER 0x00904030
float __cdecl Math_RadiansToRightAngles(float radians) {
    return radians * 0.63661975f;
}

// FUNCTION: DRIVER 0x009044A0
Vec4f __cdecl Vec4_DirectionWithMetrics(const Vec4f *from, const Vec4f *to, Vec4f *delta,
                                      float *lenSq, float *len, float *invLen) {
    Vec4f temp;
    temp.x = to->x - from->x;
    temp.y = to->y - from->y;
    temp.z = to->z - from->z;
    temp.w = to->w - from->w;
    *delta = temp;
    Vec4f result;
    Vec4_NormalizeWithMetrics(&result, delta, lenSq, len, invLen);
    return result;
}

TrafficSettingsTable *g_TrafficSettingsTable = 0; // 0x00FE7AC0

// FUNCTION: DRIVER 0x0090C420
void JunctionLaneBezier::UnpackControlPoint1(Vec4f *out) const {
    uint32_t x = words[0] & 0xFFFFFF;
    uint32_t y = ((words[0] >> 16) & 0xFF00) | bytes[7];
    uint32_t z = words[1] & 0xFFFFFF;
    Vec4f point;
    point.x = float(int(x) - 0x800000) * 0.01f;
    point.y = float(int(y) - 0x8000) * 0.01f;
    point.z = float(int(z) - 0x800000) * 0.01f;
    point.w = 1.0f;
    *out = point;
}

// FUNCTION: DRIVER 0x0069A350 SIZE 280
void __cdecl Box3_GetFaceCornerIndices(uint32_t *out, int32_t face) {
    uint32_t corners[24] = {
        0, 1, 2, 3, 4, 5, 6, 7, 0, 1, 5, 4,
        3, 2, 6, 7, 1, 2, 6, 5, 0, 3, 7, 4
    };
    uint32_t i = 1;
    switch (face) {
    case 0: i = 0; break;
    case 1: i = 2; break;
    case 2: i = 3; break;
    case 4: i = 4; break;
    case 5: break;
    default: i = 5;
    }
    out[0] = corners[i * 4];
    out[1] = corners[i * 4 + 1];
    out[2] = corners[i * 4 + 2];
    out[3] = corners[i * 4 + 3];
}

RoadSegment *g_RoadGridRoadsTable = 0; // 0x016DA7F4
uint16_t *g_RoadGridRoadIndices = 0;   // 0x016DA7F8

// FUNCTION: DRIVER 0x00905BB0 SIZE 0x1E
RoadSegment * RoadGridCell::GetRoad(uint32_t index) const {
    return &g_RoadGridRoadsTable[g_RoadGridRoadIndices[m_firstRoadIndex + index]];
}

// Each input must belong to the corresponding spatial array of the live atlas.
// Traffic road keys use the separate array at +4.

// FUNCTION: DRIVER 0x00916BD0
uint16_t __cdecl RoadSpatial_GetIdForRoadSegment(RoadSegment *road) {
    return static_cast<uint16_t>(road - g_TrafficSettingsTable->m_spatialRoads);
}

// FUNCTION: DRIVER 0x00916BF0
uint16_t __cdecl RoadSpatial_GetIdForJunction(void *junction) {
    uint16_t index = static_cast<uint16_t>(static_cast<RoadJunction *>(junction) - g_TrafficSettingsTable->m_spatialJunctions);
    return index | 0x8000;
}

// FUNCTION: DRIVER 0x00909BF0
RoadJunctionArm *RoadJunction::FindArmForRoad(const RoadSegment *road) {
    for (uint16_t i = 0; i < m_armCount; ++i) {
        RoadJunctionArm *arm = &g_RoadJunctionArmTable[m_armStartIndex + i];
        if (arm->GetRoadSegment() == road) return arm;
    }
    return 0;
}

// FUNCTION: DRIVER 0x00909C40
uint16_t RoadJunction::FindArmIndexForRoad(const RoadSegment *road) {
    for (uint16_t i = 0; i < m_armCount; ++i) {
        RoadJunctionArm *arm = &g_RoadJunctionArmTable[m_armStartIndex + i];
        if (arm->GetRoadSegment() == road) return i;
    }
    return 0xffff;
}
