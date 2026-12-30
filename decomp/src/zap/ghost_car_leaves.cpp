#include "zap/GhostCarLeaves.h"

// FUNCTION: DRIVER 0x007AC120
GhostCarSettings::GhostCarSettings() {
    m_field00 = GhostCarVec4(0.0f, 0.0f, 0.0f, 0.0f);
    m_flashColor = GhostCarVec4(1.0f, 1.0f, 1.0f, 1.0f);
    m_bboxPadding = 20.0f;
    m_releaseDistanceMargin = 25.0f;
    m_flashParamA = 30;
    m_flashParamB = 5;
    m_flashParamC = 1;
    m_luaOnAddCallbackRef = -1;
    m_excludedModelId = 0x114u;
}

// FUNCTION: DRIVER 0x007AC1E0
void GhostCarManager::ClearAllGhostVehicles() {
    ActiveGhostVehicleList::Node *end = m_activeGhostList.End();
    ActiveGhostVehicleList::Node *it = m_activeGhostList.Begin();
    while (it != end) {
        it->value.m_vehicle->SetHideFlagBit2(false);
        it->value.m_vehicle->ClearTrailerSyncFlags(1);
        it->value.m_vehicle->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
        it = m_activeGhostList.EraseNode(it);
    }
}

// FUNCTION: DRIVER 0x007AC240
void GhostCarManager::ClearCandidateVehicleToOverriddenLogicList() {
    CandidateOverrideVehicleList::Node *end = m_overriddenCandidateList.End();
    for (CandidateOverrideVehicleList::Node *it = m_overriddenCandidateList.Begin(); it != end; it = it->next) {
        it->value->UnregisterDeletionListener(DeletionListenerPtr(this), 0);
    }
    m_overriddenCandidateList.ClearStorage();
}

// FUNCTION: DRIVER 0x007ACDA0
template <>
void CandidateQueryVehicleList::CopyVehicleNodeList(Iter firstNode, Iter sentinelNode) {
    Node *end = End();
    Node *tail = end;
    while (firstNode.node != sentinelNode.node) {
        Node *node = this->pool_free_head;
        GameVehicle **slot = &node->value;
        if (this->free_count != 0) {
            Node *nextFree = node->prev;
            if (slot != 0) {
                new (slot) GameVehicle *(firstNode.node->value);
            }
            --this->free_count;
            this->pool_free_head = nextFree;
        } else {
            if (slot != 0) {
                new (slot) GameVehicle *(firstNode.node->value);
            }
            ++this->pool_free_head;
        }
        ++this->active_count;
        firstNode.node = firstNode.node->next;
        node->prev = tail;
        node->next = end;
        tail->next = node;
        end->prev = node;
        tail = node;
    }
}

// FUNCTION: DRIVER 0x007ACE10
template <>
CandidateQueryVehicleList::GhostFixedPoolList(const CandidateQueryVehicleList &src)
    : PoolStorageBase<GameVehicle *, 64>()
    , PoolListBase<GameVehicle *>(src) {
    Node *end = End();
    this->next = end;
    this->prev = end;
    Node *tail = end;
    for (const Node *it = src.Begin(); it != src.End(); it = it->next) {
        PushBackWithTail(tail, end, it->value);
    }
}
