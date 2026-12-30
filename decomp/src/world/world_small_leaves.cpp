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
