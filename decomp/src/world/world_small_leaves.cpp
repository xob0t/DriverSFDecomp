#include "world/CreditsChunkLoader.h"
#include "world/CharacterAndTerrainQueries.h"
#include "world/CharacterEntitySpooler.h"
#include "common/MoodManager.h"
#include "world/WorldSmallLeaves.h"
#include "world/SceneModelLeaves.h"

// FUNCTION: DRIVER 0x0059C5A0
bool8_t SpoolSystem::IsPackageReadyForRequests(int32_t packageId) {
    return m_packages[packageId].m_state == 5 ? 1 : 0;
}

// FUNCTION: DRIVER 0x004968B0
void ChunkBatchLoader::SetCompletionCallback(ChunkReader *reader, uint32_t flags) {
    m_callbackReader = reader;
    m_callbackFlags = flags;
}

// FUNCTION: DRIVER 0x00596A00
AnimatedPropInstance::~AnimatedPropInstance() {
}

// FUNCTION: DRIVER 0x00498640
MoodState *EnvironmentLightingState::GetActiveMoodState() {
    return &m_activeMoodState;
}

// =========================================================================
// AlignedByteBuffer / SceneModelType2 (1 function: 0x008585F0)
// =========================================================================

// FUNCTION: DRIVER 0x008585F0
void AlignedByteBuffer::Resize(uint32_t newSize) {
    if (newSize == m_size) {
        return;
    }
    uint8_t *dst = m_data + m_size;
    if (newSize > m_size) {
        for (uint32_t i = 0; i != newSize - m_size; ++i) {
            new (dst++) uint8_t();
        }
    }
    m_size = newSize;
}

// FUNCTION: DRIVER 0x0059C5C0
uint32_t SpoolSystem::GetPackageBucketCapacity(int32_t packageId, int32_t bucketIndex) {
    if (m_state == 2) {
        return m_packages[packageId].GetMaxSpooledVehicles(bucketIndex);
    }
    return 0;
}

// FUNCTION: DRIVER 0x0059C560
bool8_t SpoolSystem::IsEntityBeingEvicted(int32_t packageId, uint16_t entityId) {
    return m_packages[packageId].IsEntityBeingEvicted(entityId);
}

// FUNCTION: DRIVER 0x00498400
Vec4f *EnvironmentLightingState::GetSunDiffuseColor() { return &m_activeMoodState.vec4_params[2]; }

// FUNCTION: DRIVER 0x00498410
Vec4f *EnvironmentLightingState::GetSunDirection() { return &m_activeMoodState.vec4_params[3]; }

// FUNCTION: DRIVER 0x00498420
Vec4f *EnvironmentLightingState::GetSecondaryLightDirection() { return &m_activeMoodState.vec4_params[5]; }

// FUNCTION: DRIVER 0x00498430
Vec4f *EnvironmentLightingState::GetSecondaryLightColor() { return &m_activeMoodState.vec4_params[6]; }

// FUNCTION: DRIVER 0x00498440
Vec4f *EnvironmentLightingState::GetShadowSunDirection() { return &m_activeMoodState.vec4_params[3]; }

// FUNCTION: DRIVER 0x0049F670
bool MoodManager::IsMoodStackEmptyOrFull(int32_t playerIdx) {
    PlayerMoodStack *stack = &m_playerMoodStacks[playerIdx];
    return stack->active_moods.pool_free_head == stack->active_moods.End();
}

// FUNCTION: DRIVER 0x0049F630
bool MoodManager::HasTransitioningMood(int32_t playerIdx) {
    for (TU04PoolNode<MoodEntry> *it = m_playerMoodStacks[playerIdx].active_moods.next;
         it != m_playerMoodStacks[playerIdx].active_moods.End(); it = it->next) {
        if (!it->value.meta.is_fading_out)
            return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x008593D0
AlignedByteBuffer::AlignedByteBuffer(void *allocator) {
    m_allocator = allocator;
    m_data = 0;
    m_capacity = 0;
}

// FUNCTION: DRIVER 0x00558CB0
int32_t *CharacterEntitySpooler::IncInstanceCount(uint16_t entityId) {
    return &++instance_counts[entityId];
}

// FUNCTION: DRIVER 0x00558CD0
int32_t *CharacterEntitySpooler::DecInstanceCount(uint16_t entityId) {
    return &--instance_counts[entityId];
}

// FUNCTION: DRIVER 0x00558CF0
int32_t *CharacterEntitySpooler::IncUpgradedCount(uint16_t entityId) {
    return &++upgraded_counts[entityId];
}

// FUNCTION: DRIVER 0x00558D10
int32_t *CharacterEntitySpooler::DecUpgradedCount(uint16_t entityId) {
    return &--upgraded_counts[entityId];
}

// FUNCTION: DRIVER 0x005592C0
uint64_t CharacterEntityChunk::GetRecordUid(int32_t index) const {
    return records[index].uid;
}

// FUNCTION: DRIVER 0x00558ED0
int32_t CharacterEntitySpooler::GetAvailableUpgradedSlots() const {
    int32_t available = 4;
    for (const CharacterSlotLink *it = entity_slot_end.next; it != &entity_slot_end; it = it->next) {
        const CharacterSlotNode *node = static_cast<const CharacterSlotNode *>(it);
        if (node->status != 1 && upgraded_counts[node->id] > 0) --available;
    }
    return available;
}

// FUNCTION: DRIVER 0x00559450 SIZE 0x47
bool OccupantModelExclusions::IsModelExcluded(int16_t model) const {
    uint32_t i = 0;
    do {
        if (fixedModels[i] == model) return true;
        ++i;
    } while (i < 5);
    for (i = 0; static_cast<int32_t>(i) < count; ++i) {
        if (dynamicModels[i] == model) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0055E3B0
bool PedestrianVoiceList::IsPlaying(const void *pedestrian) const {
    for (const Link *it = sentinel.next; it != &sentinel; it = it->next) {
        const Node *node = static_cast<const Node *>(it);
        if (node->handle && node->pedestrian == pedestrian) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00569CE0
bool PedestrianZoneGrid::HasPendingCornerEdge(const void *a, const void *b) const {
    for (uint32_t i = 0; i < grid_counters_and_area.pending_count; ++i) {
        if ((pending_road_edges[i].a == a && pending_road_edges[i].b == b) ||
            (pending_road_edges[i].a == b && pending_road_edges[i].b == a)) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A0A80
bool SpoolPackageSlot::IsEntityPresent(uint16_t entityId) const {
    if (!m_header || !m_entities) return false;
    for (uint32_t i = 0; i != m_header->m_entityCount; ++i) {
        if (m_entities[i].m_entityId == entityId) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x005A57B0
void ShiftTerrainManager::ForEachGridJob(void (__cdecl *visit)(ShiftGridJob *)) {
    ShiftGridJob *end = detailed_jobs.data + detailed_jobs.count;
    for (ShiftGridJob *it = detailed_jobs.data; it != end; ++it) visit(it);
    visit(&low_detail_job);
}

// FUNCTION: DRIVER 0x0083D530
void CreditsChunkLoader::OnChunkLoaded(void *data) {
    table = data;
    if (listener) {
        listener->Loaded(data);
        listener = 0;
    }
}

// FUNCTION: DRIVER 0x00859300
uint32_t SceneModelType2::HasActiveResources() {
    return HasStreamingWork() || mdxnLoaded || softReleasePending;
}

// FUNCTION: DRIVER 0x005592B0
uint32_t CharacterEntityChunk::GetRecordCount() const {
    return recordCount;
}

// FUNCTION: DRIVER 0x00559410 SIZE 6
uint32_t CharacterEntityChunk::GetFourCC() const {
    return 0x49414843u; // CHAI
}

// FUNCTION: DRIVER 0x00597B30 SIZE 151
SpoolRenderPoolItem *SpoolRenderPool::Allocate() {
    if (freeHead == 0xFFFF) return 0;
    uint16_t index = freeHead;
    SpoolRenderPoolItem *item = &items[freeHead];
    freeHead = item->next;
    if (freeHead != 0xFFFF) items[freeHead].previous = 0xFFFF;
    item->previous = 0xFFFF;
    if (activeHead == 0xFFFF) {
        item->next = 0xFFFF;
    } else {
        items[activeHead].previous = index;
        item->next = activeHead;
    }
    ++count;
    activeHead = index;
    return item;
}

// FUNCTION: DRIVER 0x0055A120 SIZE 6
uint32_t PedestrianModelChunk::GetFourCC() const {
    return 0x444D4450u; // PDMD
}

// FUNCTION: DRIVER 0x0056D270 SIZE 0x2F
void PedSidewalkChain::Reset() {
    road_edge_bindings.road = 0;
    road_edge_bindings.a = 0;
    road_edge_bindings.b = 0;
    road_edge_bindings.ends[0] = 0;
    road_edge_bindings.ends[1] = 0;
    playerIndex = -1;
    graph_links_and_road_meta.previousChain = 0xffff;
    graph_links_and_road_meta.nextChain = 0xffff;
    graph_links_and_road_meta.firstSegment = 0xffff;
    graph_links_and_road_meta.lastSegment = 0xffff;
}

// FUNCTION: DRIVER 0x0056D3C0 SIZE 0x31
PedSidewalkChain::PedSidewalkChain() {
    road_edge_bindings.road = 0;
    road_edge_bindings.a = 0;
    road_edge_bindings.b = 0;
    road_edge_bindings.ends[0] = 0;
    road_edge_bindings.ends[1] = 0;
    playerIndex = -1;
    graph_links_and_road_meta.previousChain = 0xffff;
    graph_links_and_road_meta.nextChain = 0xffff;
    graph_links_and_road_meta.firstSegment = 0xffff;
    graph_links_and_road_meta.lastSegment = 0xffff;
}

// FUNCTION: DRIVER 0x0056D180 SIZE 0x12
void PedestrianZoneGrid::TickJaywalkCooldown() {
    if (grid_counters_and_area.jaywalk_cooldown != 0) {
        --grid_counters_and_area.jaywalk_cooldown;
    }
}

// FUNCTION: DRIVER 0x0056D2A0
void PedSidewalkChain::UnlinkNeighbors(PedestrianZoneGrid *grid) {
    if (playerIndex < 0) return;
    uint16_t index = static_cast<uint16_t>(this - grid->sidewalk_chains);
    if (graph_links_and_road_meta.previousChain != 0xffff) {
        uint16_t i = graph_links_and_road_meta.previousChain;
        if (grid->sidewalk_chains[i].graph_links_and_road_meta.previousChain == index) {
            grid->sidewalk_chains[i].graph_links_and_road_meta.previousChain = 0xffff;
        } else if (grid->sidewalk_chains[i].graph_links_and_road_meta.nextChain == index) {
            grid->sidewalk_chains[i].graph_links_and_road_meta.nextChain = 0xffff;
        }
    }
    if (graph_links_and_road_meta.nextChain != 0xffff) {
        uint16_t i = graph_links_and_road_meta.nextChain;
        if (grid->sidewalk_chains[i].graph_links_and_road_meta.previousChain == index) {
            grid->sidewalk_chains[i].graph_links_and_road_meta.previousChain = 0xffff;
        } else if (grid->sidewalk_chains[i].graph_links_and_road_meta.nextChain == index) {
            grid->sidewalk_chains[i].graph_links_and_road_meta.nextChain = 0xffff;
        }
    }
    graph_links_and_road_meta.previousChain = 0xffff;
    graph_links_and_road_meta.nextChain = 0xffff;
}

// FUNCTION: DRIVER 0x00857850 SIZE 10
bool SceneModelType1::IsStateFour() {
    return state == 4;
}

// FUNCTION: DRIVER 0x00859330 SIZE 7
bool8_t SceneModelType2::GetSoftReleasePending() {
    return softReleasePending;
}

// FUNCTION: DRIVER 0x00859340 SIZE 13
bool SceneModelType2::IsStateFive() {
    return state == 5;
}

// FUNCTION: DRIVER 0x00857A20 SIZE 10
uint8_t *SceneModelType1::GetBufferData() const {
    return buffer->m_data;
}

// FUNCTION: DRIVER 0x00858A60
uint8_t *SceneModelType2::GetBufferData() const {
    return buffer->m_data;
}

template <class FwdIt, class T>
static __forceinline void WorldFillUninitializedRange(FwdIt first, FwdIt last, const T &val) {
    for (; first != last; ++first) {
        new (static_cast<void *>(first)) T(val);
    }
}

// FUNCTION: DRIVER 0x00598490
void __cdecl AmbientPathEntry_FillRange(
    const AmbientPathEntry *prototypeEntry,
    AmbientPathEntry *first,
    AmbientPathEntry *last) {
    WorldFillUninitializedRange(first, last, *prototypeEntry);
}

// FUNCTION: DRIVER 0x00598AF0
uint32_t SpolUidTable32::FindUidIndex(uint32_t lo, uint32_t hi) {
    uint32_t index = 0;
    SpolUid *end = m_entries + m_count;
    SpolUid *entry = m_entries;
    while (entry != end) {
        if (lo == entry->lo && hi == entry->hi) {
            return index;
        }
        ++entry;
        ++index;
    }
    return 0xFFFF;
}

// FUNCTION: DRIVER 0x00599DC0
ShiftGridGrilPair *ShiftGridResourceMap::Find(int32_t cellResourceId) {
    ShiftGridGrilPair *it = m_grilPairs;
    ShiftGridGrilPair *ret = 0;
    uint32_t i = 0;
    while (ret == 0 && i < *m_gilhCountPtr) {
        if (it->m_resourceId == cellResourceId) {
            ret = it;
            break;
        }
        ++i;
        ++it;
    }
    return ret;
}

// FUNCTION: DRIVER 0x00599F50
void ShiftGridResourceMap::AppendActivePollTask(ShiftGridTask *task) {
    void **slot = m_activePollQueue + m_activePollQueueCount;
    if (slot != 0) {
        new (slot) void *(task);
    }
    ++m_activePollQueueCount;
}

// FUNCTION: DRIVER 0x0059B150
bool GuiSpooler::IsInRequestQueue(int16_t entityId) const {
    const void *end = &m_requestQueue.m_sentinel;
    const IntrusiveNode<uint16_t> *it = m_requestQueue.m_sentinel.next;
    while (it != end && it->value != static_cast<uint16_t>(entityId)) {
        it = it->next;
    }
    return it != end;
}

// FUNCTION: DRIVER 0x0059B180
bool GuiSpooler::IsInLoadedList(int16_t entityId) const {
    const void *end = &m_loadedList.m_sentinel;
    const IntrusiveNode<uint16_t> *it = m_loadedList.m_sentinel.next;
    while (it != end && it->value != static_cast<uint16_t>(entityId)) {
        it = it->next;
    }
    return it != end;
}

// FUNCTION: DRIVER 0x0059B1B0
bool GuiSpooler::IsInReleaseQueue(int16_t entityId) const {
    const void *end = &m_releaseQueue.m_sentinel;
    const IntrusiveNode<uint16_t> *it = m_releaseQueue.m_sentinel.next;
    while (it != end && it->value != static_cast<uint16_t>(entityId)) {
        it = it->next;
    }
    return it != end;
}

// FUNCTION: DRIVER 0x0059B5E0
template <>
void VehicleFixedPoolList12<uint16_t, 32>::PopFront() {
    IntrusiveNode<uint16_t> *node = m_sentinel.next;
    IntrusiveNode<uint16_t> *nextNode = node->next;
    node->prev = m_freeHead;
    ++m_freeCount;
    --m_activeCount;
    m_freeHead = node;
    nextNode->prev = End();
    m_sentinel.next = nextNode;
}

// FUNCTION: DRIVER 0x0059DFD0
void PtrVec64::PushBack(void *const &elem) {
    push_back(elem);
}

// FUNCTION: DRIVER 0x0059F830
void __cdecl SpoolCentreSlotArray_FillCopy(
    const SpoolCentreSlot *value,
    SpoolCentreSlot *first,
    SpoolCentreSlot *last) {
    WorldFillUninitializedRange(first, last, *value);
}

// FUNCTION: DRIVER 0x005A0A60
bool SpoolPackageFull::IsIdleOrReady() const {
    switch (m_state) {
    case 0:
        return true;
    case 5:
        if (m_header != 0) {
            return true;
        }
        return false;
    default:
        return false;
    }
}

// FUNCTION: DRIVER 0x005A0C90
SceneModelHandle SpoolPackageFull::PopFreeSlot(uint16_t entityId, int32_t bucketIdx) {
    (void)entityId;
    if (!m_freeStacks[bucketIdx].empty()) {
        SceneModelHandle model = m_freeStacks[bucketIdx].back();
        m_freeStacks[bucketIdx].pop_back();
        return model;
    }
    return SceneModelHandle(0);
}

// FUNCTION: DRIVER 0x005A0EF0
const SpoolEvictionLink *SpoolPackageFull::FindEvictionSwapByVictim(
    uint16_t incomingId,
    int16_t victimEntityId) const {
    (void)incomingId;
    const SpoolEvictionLink *end = &m_evictionSwapMap.m_sentinel;
    const SpoolEvictionLink *it = end->m_next;
    while (it != end &&
           static_cast<const SpoolEvictionNode *>(it)->m_victimId != static_cast<uint16_t>(victimEntityId)) {
        it = it->m_next;
    }
    return it;
}

// FUNCTION: DRIVER 0x005A31A0
void ShiftTerrainManager::AddSpoolCentre(SpoolCentrePos *centre, bool isPrimary) {
    if (isPrimary) {
        m_primarySpoolCentre = centre;
    }
    uint32_t idx = m_spoolCentreCount;
    SpoolCentrePos **slot = &m_spoolCentres[idx];
    if (slot != 0) {
        new (slot) SpoolCentrePos *(centre);
    }
    ++m_spoolCentreCount;
}

// FUNCTION: DRIVER 0x005A5370
FixedPtrVector256::Iterator FixedPtrVector256::EraseAt(Iterator pos) {
    void **dst = pos.m_ptr;
    void **src = dst + 1;
    void **end = m_data + m_count;
    while (src != end) {
        *dst = *src;
        ++dst;
        ++src;
    }
    --m_count;
    return pos;
}

// FUNCTION: DRIVER 0x005A8820
ViewportHandle SceneViewportLayerFull::GetViewportHandle() const {
    return ViewportHandle(m_viewportHandle);
}
