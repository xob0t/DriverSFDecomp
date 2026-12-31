#include "world/CharacterAndTerrainQueries.h"
#include "world/WorldSmallLeaves.h"

// FUNCTION: DRIVER 0x005A0AD0
uint32_t SpoolPackageSlot::GetMaxSpooledVehicles(int32_t bucketIndex) {
    return m_header->m_bucketMaxCounts[bucketIndex];
}

// FUNCTION: DRIVER 0x005A0F60
bool8_t SpoolPackageSlot::IsEntityBeingEvicted(uint16_t entityId) const {
    const SpoolEvictionLink *node = m_evictionSwapMap.m_sentinel.m_next;
    while (node != &m_evictionSwapMap.m_sentinel) {
        if (static_cast<const SpoolEvictionNode *>(node)->m_victimId == entityId) return 1;
        node = node->m_next;
    }
    return 0;
}

// FUNCTION: DRIVER 0x005A0CD0
uint32_t SpoolPackageSlot::GetFreeSlotCount(int32_t bucket) const {
    return m_freeStacks[bucket].m_count;
}

// FUNCTION: DRIVER 0x005A0F90
bool SpoolPackageSlot::IsEntityEvictionVictim(int16_t entityId) const {
    const SpoolEvictionLink *end = &m_evictionSwapMap.m_sentinel;
    for (const SpoolEvictionLink *it = end->m_next; it != end; it = it->m_next) {
        if (static_cast<const SpoolEvictionNode *>(it)->m_victimId == static_cast<uint16_t>(entityId)) return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x0059C4F0
void SpoolSystem::SetPackageHandler(int32_t id, void *handler) {
    m_packages[id].m_handler = handler;
}

// FUNCTION: DRIVER 0x00597F80
void AmbientPathObjectManager::InitSelfRef(AmbientPathObjectManager **outSelf) {
    *outSelf = this;
}

// FUNCTION: DRIVER 0x0059B5A0
uint32_t SpolList::FindUid(uint32_t lo, uint32_t hi) {
    uint32_t index = 0;
    SpolUid *end = m_entries + m_count;
    SpolUid *entry = m_entries;
    while (entry != end) {
        if (lo == entry->lo && hi == entry->hi) return index;
        ++entry;
        ++index;
    }
    return 0xFFFF;
}

// FUNCTION: DRIVER 0x0059C620
bool SpoolSystem::IsEntityPresent(int32_t packageId, uint16_t entityId) const {
    return m_packages[packageId].IsEntityPresent(entityId);
}

// FUNCTION: DRIVER 0x00736080
void OccupantModelExclusions::RecordRecentVoiceId(int16_t model) {
    if (IsModelExcluded(model)) {
        for (uint32_t i = 0; i < 5; ++i)
            if (fixedModels[i] == model)
                return;
        for (int j = 4; j > 0; --j)
            fixedModels[j] = fixedModels[j - 1];
        fixedModels[0] = model;
    }
}

// FUNCTION: DRIVER 0x005A2600
SpoolMapRange *SpoolEvictionSwapMap::EqualRange(SpoolMapRange *out, const uint16_t *key) const {
    const SpoolEvictionLink *first = m_sentinel.m_next;
    while (first != &m_sentinel && static_cast<const SpoolEvictionNode *>(first)->m_incomingId < *key)
        first = first->m_next;
    const SpoolEvictionLink *last = first;
    while (last != &m_sentinel && *key >= static_cast<const SpoolEvictionNode *>(last)->m_incomingId)
        last = last->m_next;
    out->first = first;
    out->last = last;
    return out;
}

// FUNCTION: DRIVER 0x005A26F0
SpoolMapRange *SpoolSlotMap::EqualRange(SpoolMapRange *out, const uint16_t *key) const {
    const SpoolEvictionLink *first = m_sentinel.m_next;
    while (first != &m_sentinel && static_cast<const SpoolSlotNode *>(first)->m_key < *key)
        first = first->m_next;
    const SpoolEvictionLink *last = first;
    while (last != &m_sentinel && *key >= static_cast<const SpoolSlotNode *>(last)->m_key)
        last = last->m_next;
    out->first = first;
    out->last = last;
    return out;
}

// FUNCTION: DRIVER 0x005A1000
uint32_t SpoolPackageSlot::IsEntityEvictionClaimed(uint16_t id) const {
    SpoolMapRange range;
    m_claimed.EqualRange(&range, &id);
    return static_cast<uint32_t>(range.first != range.last) > 0;
}

// FUNCTION: DRIVER 0x005A1040
uint32_t SpoolPackageSlot::IsEntityInEvictionSwap(uint16_t id) const {
    SpoolMapRange range;
    m_inSwap.EqualRange(&range, &id);
    return static_cast<uint32_t>(range.first != range.last) > 0;
}

// FUNCTION: DRIVER 0x005A1080
uint32_t SpoolPackageSlot::IsEntityLoading(uint16_t id) const {
    SpoolMapRange range;
    m_loading.EqualRange(&range, &id);
    return static_cast<uint32_t>(range.first != range.last) > 0;
}

// FUNCTION: DRIVER 0x005A1AB0
uint32_t SpoolPackageSlot::ContainsSlotKey(uint16_t id) const {
    SpoolMapRange range;
    m_slotKeys.EqualRange(&range, &id);
    return static_cast<uint32_t>(range.first != range.last) > 0;
}
