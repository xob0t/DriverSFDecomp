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
