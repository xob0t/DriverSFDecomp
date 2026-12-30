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
