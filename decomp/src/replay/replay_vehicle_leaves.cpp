#include "replay/ReplayCollisionSubstruct.h"
#include "replay/ReplayVehicleLeaves.h"

// FUNCTION: DRIVER 0x00749980
GameVehicleHandle ReplayVehicleManager::FindVehicleById(uint32_t replayVehicleId) const {
    LeafActiveMap::Node *node = m_activeVehicles.find_inline(replayVehicleId).m_node;
    if (node != 0) {
        return GameVehicleHandle(node->m_entry.second.m_gameVehicle);
    }
    return GameVehicleHandle(0);
}

// FUNCTION: DRIVER 0x0074A600
ReplayVehicleManager::LeafActiveMap::Iterator
ReplayVehicleManager::InsertMappings(uint32_t replayVehicleId, GameVehicle *veh) {
    uint32_t uid = veh->m_uid;
    ReplayVehicleRecord rec;
    m_uidToRvid.Insert(LeafIdMap::ValuePair(uid, replayVehicleId));
    m_rvidToUid.Insert(LeafIdMap::ValuePair(replayVehicleId, uid));
    rec.m_prevSample.m_replayVehicleId = replayVehicleId;
    rec.m_currSample.m_replayVehicleId = replayVehicleId;
    rec.m_gameVehicle = veh;
    rec.m_teleported = 0;
    return m_activeVehicles.Insert(LeafActiveMap::ValuePair(replayVehicleId, rec)).first;
}

// FUNCTION: DRIVER 0x0074A940
void ReplayVehicleManager::AddOrReplaceEffect(
    uint32_t replayVehicleId,
    uint32_t effectId,
    float param,
    const Vec4f *vec4Val,
    uint32_t paramA,
    bool8_t flag) {
    RemoveEffectEntry(replayVehicleId, effectId);
    if (m_effectsList.m_activeCount < 64u) {
        ReplayVehicleEffect eff;
        eff.m_replayVehicleId = replayVehicleId;
        eff.m_vec4 = PackVec4(*vec4Val);
        eff.m_effectId = effectId;
        eff.m_unk18 = paramA;
        eff.m_param = param;
        eff.m_flag20 = flag;
        m_effectsList.PushBack(eff);
    }
}

// FUNCTION: DRIVER 0x0074AED0
template <>
ReplayVehicleActiveMap::Iterator
ReplayVehicleActiveMap::EraseNode(ReplayVehicleActiveMap::Iterator it) {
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

// FUNCTION: DRIVER 0x0074AF80
template <>
ReplayVehicleIdMap::Iterator
ReplayVehicleIdMap::EraseNode(ReplayVehicleIdMap::Iterator it) {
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

static Vec4f CopyCollisionBlock(float x, float y, float z, float w) {
    Vec4f result;
    result.x = x;
    result.y = y;
    result.z = z;
    result.w = w;
    return result;
}

// FUNCTION: DRIVER 0x00754E90
ReplayCollisionSubstruct *ReplayCollisionSubstruct::Copy(const ReplayCollisionSubstruct &other) {
    blocks[0] = CopyCollisionBlock(other.blocks[0].x, other.blocks[0].y, other.blocks[0].z, other.blocks[0].w);
    blocks[1] = CopyCollisionBlock(other.blocks[1].x, other.blocks[1].y, other.blocks[1].z, other.blocks[1].w);
    blocks[2] = CopyCollisionBlock(other.blocks[2].x, other.blocks[2].y, other.blocks[2].z, other.blocks[2].w);
    return this;
}
