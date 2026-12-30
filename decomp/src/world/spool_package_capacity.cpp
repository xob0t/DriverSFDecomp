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
