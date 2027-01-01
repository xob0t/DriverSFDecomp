#include <string.h>
#include "replay/ReplayGameState.h"

// ============================================================================
// Group A: ReplayVehicleManager containers (0x0074B070..0x0074B520)
// ============================================================================

// FUNCTION: DRIVER 0x0074B070
template <>
ReplayVehiclePendingMap::Iterator
ReplayVehiclePendingMap::EraseNode(ReplayVehiclePendingMap::Iterator it) {
    uint32_t k = it.m_node->m_entry.first;
    uint32_t bucketIdx = k % 769u;
    Node *cur = m_index.m_buckets[bucketIdx];
    if (it.m_node == cur) {
        Node *iter = m_index.m_iterHead;
        if (it.m_node != iter) {
            Node *prev = iter;
            for (cur = prev->m_iterNext; cur != it.m_node; cur = cur->m_iterNext) {
                prev = cur;
            }
            prev->m_iterNext = cur->m_iterNext;
        } else {
            m_index.m_iterHead = cur->m_iterNext;
        }
        m_index.m_buckets[bucketIdx] = cur->m_bucketNext;
    } else {
        Node *prev = cur;
        for (cur = prev->m_bucketNext; cur != it.m_node; cur = cur->m_bucketNext) {
            prev = cur;
        }
        prev->m_bucketNext = cur->m_bucketNext;
        prev->m_iterNext = cur->m_iterNext;
    }
    it.m_node = it.m_node->m_iterNext;
    cur->m_bucketNext = reinterpret_cast<Node *>(m_poolFreeHead);
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = cur;
    return it;
}

// FUNCTION: DRIVER 0x0074B120
template <>
ReplayVehicleActiveMap::Node *
ReplayVehicleActiveMap::AllocNode(const ReplayVehicleActiveMap::ValuePair &val) {
    Node *node = reinterpret_cast<Node *>(m_poolFreeHead);
    ValuePair *dst = &node->m_entry;
    if (m_poolFreeCount != 0) {
        Node *nextFree = node->m_bucketNext;
        if (dst != 0) {
            *dst = val;
        }
        --m_poolFreeCount;
        ++m_activeCount;
        m_poolFreeHead = nextFree;
        return node;
    }
    if (dst != 0) {
        *dst = val;
    }
    m_poolFreeHead = reinterpret_cast<uint8_t *>(m_poolFreeHead) + sizeof(Node);
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x0074B170
template <>
ReplayDestroyedSamplesVec::Iterator
ReplayDestroyedSamplesVec::Erase(ReplayDestroyedSamplesVec::Iterator pos) {
    ReplayVehicleSample *dst = pos.m_ptr;
    ReplayVectorCopyShift(dst, end(), dst + 1);
    --m_count;
    return pos;
}

// FUNCTION: DRIVER 0x0074B360
template <>
ReplayVehicleActiveMap::InsertResult
ReplayVehicleActiveMap::Insert(const ReplayVehicleActiveMap::ValuePair &val) {
    uint32_t k = val.first;
    uint32_t bucketIdx = k % 769u;
    Node **bucket = &m_index.m_buckets[bucketIdx];
    for (Node *cur = *bucket; cur != 0; cur = cur->m_bucketNext) {
        if (cur->m_entry.first == k) {
            return InsertResult(Iterator(cur), false);
        }
    }
    Node *node = AllocNode(val);
    if (*bucket != 0) {
        node->m_iterNext = (*bucket)->m_iterNext;
        node->m_bucketNext = (*bucket)->m_bucketNext;
        (*bucket)->m_iterNext = node;
        (*bucket)->m_bucketNext = node;
    } else {
        node->m_iterNext = m_index.m_iterHead;
        node->m_bucketNext = 0;
        *bucket = node;
        m_index.m_iterHead = node;
    }
    return InsertResult(Iterator(node), true);
}

// FUNCTION: DRIVER 0x0074B410
ReplayEffectsPoolList::Link *ReplayEffectsPoolList::PushBack(const ReplayVehicleEffect &val) {
    Node *node = m_poolFreeHead;
    ReplayVehicleEffect *dst = &node->value;
    if (m_poolFreeCount != 0) {
        Node *nextFree = node->nextFree;
        if (dst != 0) {
            *dst = val;
        }
        --m_poolFreeCount;
        m_poolFreeHead = nextFree;
    } else {
        if (dst != 0) {
            *dst = val;
        }
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    Link *sentinel = &m_sentinel;
    node->prev = sentinel->prev;
    node->next = sentinel;
    sentinel->prev->next = node;
    sentinel->prev = node;
    return node;
}

// FUNCTION: DRIVER 0x0074B470
template <>
ReplayVehicleIdMap::InsertResult
ReplayVehicleIdMap::Insert(const ReplayVehicleIdMap::ValuePair &val) {
    uint32_t k = val.first;
    uint32_t bucketIdx = k % 769u;
    Node **bucket = &m_index.m_buckets[bucketIdx];
    for (Node *cur = *bucket; cur != 0; cur = cur->m_bucketNext) {
        if (cur->m_entry.first == k) {
            return InsertResult(Iterator(cur), false);
        }
    }
    Node *node = AllocNode(val);
    if (*bucket != 0) {
        node->m_iterNext = (*bucket)->m_iterNext;
        node->m_bucketNext = (*bucket)->m_bucketNext;
        (*bucket)->m_iterNext = node;
        (*bucket)->m_bucketNext = node;
    } else {
        node->m_iterNext = m_index.m_iterHead;
        node->m_bucketNext = 0;
        *bucket = node;
        m_index.m_iterHead = node;
    }
    return InsertResult(Iterator(node), true);
}

// FUNCTION: DRIVER 0x0074B520
template <>
ReplayVehiclePendingMap::InsertResult
ReplayVehiclePendingMap::Insert(const ReplayVehiclePendingMap::ValuePair &val) {
    uint32_t k = val.first;
    uint32_t bucketIdx = k % 769u;
    Node **bucket = &m_index.m_buckets[bucketIdx];
    for (Node *cur = *bucket; cur != 0; cur = cur->m_bucketNext) {
        if (cur->m_entry.first == k) {
            return InsertResult(Iterator(cur), false);
        }
    }
    Node *node = AllocNode(val);
    if (*bucket != 0) {
        node->m_iterNext = (*bucket)->m_iterNext;
        node->m_bucketNext = (*bucket)->m_bucketNext;
        (*bucket)->m_iterNext = node;
        (*bucket)->m_bucketNext = node;
    } else {
        node->m_iterNext = m_index.m_iterHead;
        node->m_bucketNext = 0;
        *bucket = node;
        m_index.m_iterHead = node;
    }
    return InsertResult(Iterator(node), true);
}

// ============================================================================
// Group B: Format providers, snapshot head, getters (0x0074BE80..0x0074BF30)
// ============================================================================

// FUNCTION: DRIVER 0x0074BE80
const char *__cdecl ReplayFmt_GetCityPropSnapshotFormat() {
    return "ss vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv";
}

// FUNCTION: DRIVER 0x0074BE90
const char *__cdecl ReplayFmt_GetBlastCloudSnapshotFormat() {
    return "tvvvtttttttbbb";
}

// FUNCTION: DRIVER 0x0074BEA0
const char *__cdecl ReplayFmt_GetMultiplayerSlotFormat() {
    return "tvb";
}

// FUNCTION: DRIVER 0x0074BEB0
ReplayVehicleSnapshotDeformHead::ReplayVehicleSnapshotDeformHead()
    : m_word4(0), m_word5(0) {
}

// FUNCTION: DRIVER 0x0074BEE0
uint8_t *ReplaySystemTail::GetMultiplayerState() {
    return m_system.m_multiplayerStateSlots;
}

// FUNCTION: DRIVER 0x0074BEF0
ReplayTrafficSpoolerTracker *ReplaySystemTail::GetTrafficSpoolerTracker() {
    return &m_system.m_trafficSpoolerTracker;
}

// FUNCTION: DRIVER 0x0074BF00
ReplayStream *ReplaySystemTail::GetActiveStream() {
    return m_system.m_activeStream;
}

// FUNCTION: DRIVER 0x0074BF10
float CharacterManagerSubobj::GetPedDensityMultiplier() const {
    return m_pedDensityMultiplier;
}

// FUNCTION: DRIVER 0x0074BF20
uint8_t CharacterManagerSubobj::GetPedFlag_22420() const {
    return m_pedFlag22420;
}

// FUNCTION: DRIVER 0x0074BF30
SkyDomeId SkyManager::GetCurrentSkyDomeId() const {
    return m_currentSkyDomeId;
}

// ============================================================================
// Group C: ReplayGameStateClient, ReplayPropMap, ByteSwap (0x0074BF40..0x0074F8F0)
// Original TU was compiled with #pragma optimize("", off).
// ============================================================================
#pragma optimize("", off)

// FUNCTION: DRIVER 0x0074BF40
ReplayGameStateClient::ReplayGameStateClient()
    : ReplayEventClient()
    , m_keyframeTimer(5.0f)
    , m_seekSpoolPending(0)
    , m_flag24(0) {
    ReplayCtorUnusedScope8 unusedScope;
    (void)unusedScope;
}

// FUNCTION: DRIVER 0x0074BF90
ReplayGameStateClient::~ReplayGameStateClient() {
}

// FUNCTION: DRIVER 0x0074BFB0
void ReplayGameStateClient::ResetKeyframeTimer() {
    m_keyframeTimer.Reset(true);
}

// FUNCTION: DRIVER 0x0074C300
bool __cdecl ReplayGameStateClient::IsEndMarkerEvent(const ReplayEventEnvelope *env) {
    return static_cast<const ReplayGameStateEvent *>(env)->m_eventType == 1;
}

// FUNCTION: DRIVER 0x0074D600
void ReplayGameStateClient::WriteEndMarker() {
    ReplaySystemPodRef sys;
    sys.Init();
    sys->TruncateSeekPointsFromTime(sys->m_system.GetCurrentTime());
    {
        uint32_t marker = 1;
        sys->GetActiveStream()->WriteEvent(0, true, sys->m_system.GetCurrentTime(), &marker, 4);
    }
}

// FUNCTION: DRIVER 0x0074DD80
void ReplayGameStateClient::StepRecord() {
    if (m_keyframeTimer.Tick()) {
        CaptureWorldKeyframe();
        ReplaySystemRef().m_ptr->WriteAllClientKeyframes();
        ReplaySystemRef().m_ptr->m_system.WriteSyncMarkerEvent();
    }
}

// FUNCTION: DRIVER 0x0074F520
ReplayPropMapIter ReplayPropHandleToIdPool::End() const {
    ReplayPropMapIter it;
    it.m_node = 0;
    return it;
}

// FUNCTION: DRIVER 0x0074F550
PropHandleToIdEntry &ReplayPropMapIter::operator*() {
    return m_node->m_entry;
}

// FUNCTION: DRIVER 0x0074F570
PropIdToHandleNode *ReplayPropIdToHandlePool::AllocNode(const PropIdToHandleEntry &val) {
    PropIdToHandleNode *node = reinterpret_cast<PropIdToHandleNode *>(m_poolFreeHead);
    if (m_poolFreeCount != 0) {
        void *nextFree = *reinterpret_cast<void **>(m_poolFreeHead);
        new (&node->m_entry) PropIdToHandleEntry(val);
        --m_poolFreeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_entry) PropIdToHandleEntry(val);
        m_poolFreeHead = reinterpret_cast<uint8_t *>(m_poolFreeHead) + sizeof(PropIdToHandleNode);
    }
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x0074F650
PropHandleToIdNode *ReplayPropHandleToIdPool::AllocNode(const PropHandleToIdEntry &val) {
    PropHandleToIdNode *node = reinterpret_cast<PropHandleToIdNode *>(m_poolFreeHead);
    if (m_poolFreeCount != 0) {
        void *nextFree = *reinterpret_cast<void **>(m_poolFreeHead);
        new (&node->m_entry) PropHandleToIdEntry(val);
        --m_poolFreeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_entry) PropHandleToIdEntry(val);
        m_poolFreeHead = reinterpret_cast<uint8_t *>(m_poolFreeHead) + sizeof(PropHandleToIdNode);
    }
    ++m_activeCount;
    return node;
}

// FUNCTION: DRIVER 0x0074F730
PropIdToHandleEntry &PropIdToHandleEntry::CopyFrom(const PropIdToHandleEntry &rhs) {
    m_id = rhs.m_id;
    m_handle = rhs.m_handle;
    return *this;
}

// FUNCTION: DRIVER 0x0074F760
PropHandleToIdEntry &PropHandleToIdEntry::CopyFrom(const PropHandleToIdEntry &rhs) {
    m_handle = rhs.m_handle;
    m_id = rhs.m_id;
    return *this;
}

// FUNCTION: DRIVER 0x0074F790
bool __cdecl ReplayPropMapIter_NotEqual(ReplayPropMapIter lhs, ReplayPropMapIter rhs) {
    return lhs.m_node != rhs.m_node;
}

// FUNCTION: DRIVER 0x0074F7B0
void __cdecl ReplaySwap_GameStateFooter(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetGameStateFooterFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F7D0
void __cdecl ReplaySwap_VehicleSnapshotHead(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetVehicleSnapshotHeadFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F7F0
void __cdecl ReplaySwap_VehicleKinematicsSample(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetVehicleSampleFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F810
void __cdecl ReplaySwap_VehicleDeformationGrid(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetVehicleDeformationGridFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F830
void __cdecl ReplaySwap_VehicleGunTargetEntry(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetVehicleGunTargetFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F850
void __cdecl ReplaySwap_VehicleMapExtraEntry(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetVehicleEffectFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F870
void __cdecl ReplaySwap_SoundReplaceEntry(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetSoundReplaceFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F890
void __cdecl ReplaySwap_RuntimePropSnapshot(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetRuntimePropSnapshotFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F8B0
void __cdecl ReplaySwap_CityPropSnapshot(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetCityPropSnapshotFormat(), repeat);
}

// FUNCTION: DRIVER 0x0074F8D0
void __cdecl ReplaySwap_MoodLayerPrimary(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayMoodLayer_GetEndianSwapDescriptor(), repeat);
}

// FUNCTION: DRIVER 0x0074F8F0
void __cdecl ReplaySwap_MoodLayerTail(void *data, uint32_t count, uint32_t repeat) {
    ByteSwap_StructByFormat(data, count, ReplayFmt_GetMoodTailFormat(), repeat);
}

#pragma optimize("", on)

static __forceinline uint16_t SwapU16(uint16_t v) {
    return static_cast<uint16_t>((v >> 8) | (v << 8));
}

static __forceinline uint32_t SwapU32(uint32_t v) {
    return (static_cast<uint32_t>(SwapU16(static_cast<uint16_t>(v))) << 16) |
           static_cast<uint32_t>(SwapU16(static_cast<uint16_t>(v >> 16)));
}

static __forceinline uint64_t SwapU64(uint64_t v) {
    return (static_cast<uint64_t>(SwapU32(static_cast<uint32_t>(v))) << 32) |
           static_cast<uint64_t>(SwapU32(static_cast<uint32_t>(v >> 32)));
}

// FUNCTION: DRIVER 0x00859640 SIZE 0x175
void __cdecl ByteSwap_StructByFormat(void *data, uint32_t count, const char *fmt, uint32_t repeat) {
    (void)count;
    uint8_t *p = static_cast<uint8_t *>(data);
    for (uint32_t r = 0; r != repeat; ++r) {
        for (const char *f = fmt; *f != '\0'; ++f) {
            switch (*f) {
            case 'b':
                p += 1;
                break;
            case 'c':
                p += 4;
                break;
            case 's': {
                uint16_t v;
                memcpy(&v, p, sizeof(v));
                v = SwapU16(v);
                memcpy(p, &v, sizeof(v));
                p += 2;
                break;
            }
            case 't': {
                uint32_t v;
                memcpy(&v, p, sizeof(v));
                v = SwapU32(v);
                memcpy(p, &v, sizeof(v));
                p += 4;
                break;
            }
            case 'd': {
                uint64_t v;
                memcpy(&v, p, sizeof(v));
                v = SwapU64(v);
                memcpy(p, &v, sizeof(v));
                p += 8;
                break;
            }
            case 'v': {
                int32_t n = 4;
                do {
                    uint32_t v;
                    memcpy(&v, p, sizeof(v));
                    v = SwapU32(v);
                    memcpy(p, &v, sizeof(v));
                    p += 4;
                    --n;
                } while (n != 0);
                break;
            }
            case 'm': {
                int32_t n = 16;
                do {
                    uint32_t v;
                    memcpy(&v, p, sizeof(v));
                    v = SwapU32(v);
                    memcpy(p, &v, sizeof(v));
                    p += 4;
                    --n;
                } while (n != 0);
                break;
            }
            default:
                break;
            }
        }
    }
}

// FUNCTION: DRIVER 0x00569170
bool8_t CharacterManagerSubobj::GetFreezePedsFlag() const {
    return m_pedStateFlag22422;
}

// FUNCTION: DRIVER 0x00569180
bool8_t CharacterManagerSubobj::GetPedsEnabledFlag() const {
    return m_pedsEnabled;
}

// FUNCTION: DRIVER 0x0055E220
void CharacterManagerSubobj::SetDensityCap(float cap) {
    pedestrian_density_cap = cap;
}

// FUNCTION: DRIVER 0x0055E250
void *CharacterManagerSubobj::GetPlayerGrid(int32_t index) {
    return player_grids[index];
}

// FUNCTION: DRIVER 0x00757A60
void __cdecl ReplaySwap_VehOpcode02_SetTrail(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "ttvtttb", count);
}

// FUNCTION: DRIVER 0x00757A80
void __cdecl ReplaySwap_VehOpcode05_1C_U32Vec4(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "tttv", count);
}

// FUNCTION: DRIVER 0x00757AA0
void __cdecl ReplaySwap_VehOpcode07_ApplyDamage(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "tttttt", count);
}

// FUNCTION: DRIVER 0x00757AC0
void __cdecl ReplaySwap_VehOpcode09_ForceOpenPanels(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "tttttb", count);
}

// FUNCTION: DRIVER 0x00757AE0
void __cdecl ReplaySwap_VehOpcode0B_ZapFlash(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "ttvssss", count);
}

// FUNCTION: DRIVER 0x00757B00
void __cdecl ReplaySwap_VehOpcode_3Dwords(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "ttt", count);
}

// FUNCTION: DRIVER 0x00757B20
void __cdecl ReplaySwap_VehOpcode0E_FlashColour(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "ttvt", count);
}

// FUNCTION: DRIVER 0x00757B40
void __cdecl ReplaySwap_VehOpcode10_Softness(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "tttt", count);
}

// FUNCTION: DRIVER 0x00757B60
void __cdecl ReplaySwap_VehOpcode16_SetOccupantModel(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "tttsb", count);
}

// FUNCTION: DRIVER 0x00757B80
void __cdecl ReplaySwap_VehOpcode11_CollisionBody(void *data, uint32_t flags, uint32_t count) {
    ByteSwap_StructByFormat(data, flags, "vvvvvv vvvvvvvvvvvvvvvvvvttt vvvvvvvvvvvvvvvvvvttt vvvttbb", count);
}

// FUNCTION: DRIVER 0x0055A220
CharacterManagerSubobj *CharacterManager::GetPedestrianManager() {
    return &m_pedestrianManager;
}

// FUNCTION: DRIVER 0x0055A390
uint32_t CharacterManager::GetActivePedestrianCount() const {
    return m_pedestrianPool.active_count;
}

// FUNCTION: DRIVER 0x0055E2A0
bool8_t CharacterManagerSubobj::GetWorldActiveFlag() const {
    return m_worldActiveFlag;
}

// FUNCTION: DRIVER 0x0055E160
float CharacterManagerSubobj::ScaleByEffectiveDensity(float value) const {
    float density = m_sampledZoneDensity * m_pedDensityMultiplier;
    if (pedestrian_density_cap < density) density = pedestrian_density_cap;
    return density * value * 0.063f;
}

// FUNCTION: DRIVER 0x0055E1A0
float CharacterManagerSubobj::DivideByEffectiveDensity(float value) const {
    float density = m_sampledZoneDensity * m_pedDensityMultiplier;
    if (pedestrian_density_cap < density) density = pedestrian_density_cap;
    return (1.0f / (density * 0.063f)) * value;
}

// FUNCTION: DRIVER 0x0055A200 SIZE 0x7
uint32_t CharacterManager::GetSimUpdateSliceIndex() const {
    return m_simUpdateSliceIndex;
}

// FUNCTION: DRIVER 0x0055A210 SIZE 0x7
uint32_t CharacterManager::GetSecondaryUpdateSliceIndex() const {
    return m_secondaryUpdateSliceIndex;
}

// FUNCTION: DRIVER 0x0055A230
SkinningJobInput *CharacterManager::GetNextSkinningJobInput() {
    if (m_activeSkinningJobCount < 128) return &m_skinningJobInputs[m_activeSkinningJobCount];
    return 0;
}

EngineSlotRegistry g_EngineSlotRegistry; // 0x0144984C
