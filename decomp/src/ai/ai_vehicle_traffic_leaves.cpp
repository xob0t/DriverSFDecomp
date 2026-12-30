#include "ai/AiVehicleTrafficLeaves.h"

#pragma comment(linker, "/alternatename:?SetIndicators@AIVehicleController@@QAEXII@Z=?SetIndicators@AIVehicleController@@QAEX_N0@Z")


static __forceinline Vec4f MakeVec4fLocal(float x, float y, float z, float w) {
    Vec4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

// FUNCTION: DRIVER 0x0064E130
template <>
void FixedPoolList<GameVehicle *, 32>::Remove(GameVehicle *const &val) {
    IntrusiveNode<GameVehicle *> *end = reinterpret_cast<IntrusiveNode<GameVehicle *> *>(&sentinel);
    IntrusiveNode<GameVehicle *> *it = sentinel.next;
    while (it != end) {
        if (it->value == val) {
            IntrusiveNode<GameVehicle *> *prev = it->prev;
            IntrusiveNode<GameVehicle *> *next = it->next;
            next->prev = prev;
            prev->next = next;
            it->prev = pool_free_head;
            ++free_count;
            --active_count;
            pool_free_head = it;
            it = next;
        } else {
            it = it->next;
        }
    }
}

// FUNCTION: DRIVER 0x0040FDC0
void AIVehicleController::SetIndicators(bool left, bool right) {
    m_navState.SetFlag(0x400000, left || right);
    m_gameVehicle->SetLights(3, 8, left);
    m_gameVehicle->SetLights(3, 16, right);
}

// FUNCTION: DRIVER 0x0077D840
bool TrafficLaneTrack::UnlinkVehicleFromActiveList(TrafficSlot *slot) {
    TrafficVehicle *veh = slot->m_trafficVehicle;
    TrafficActiveLink *end = &m_activeVehicles.m_sentinel;
    TrafficActiveLink *it = m_activeVehicles.m_sentinel.m_next;
    while (it != end && static_cast<TrafficActiveNode *>(it)->m_value != veh) {
        it = it->m_next;
    }

    TrafficActiveLink *prev = it->m_prev;
    TrafficActiveLink *next = it->m_next;
    prev->m_next = next;
    next->m_prev = prev;

    TrafficActiveNode *node = static_cast<TrafficActiveNode *>(it);
    node->m_prev = m_activeVehicles.m_poolFreeHead;
    --m_activeVehicles.m_activeCount;
    m_activeVehicles.m_poolFreeHead = node;
    ++m_activeVehicles.m_freeCount;

    veh->m_slot->m_trafficVehicle = 0;
    return true;
}

// FUNCTION: DRIVER 0x00519AB0
void LuaMat44f::SetTransposedScalars(
    float m00, float m01, float m02, float m03,
    float m10, float m11, float m12, float m13,
    float m20, float m21, float m22, float m23,
    float m30, float m31, float m32, float m33)
{
    row0 = MakeVec4fLocal(m00, m10, m20, m30);
    row1 = MakeVec4fLocal(m01, m11, m21, m31);
    row2 = MakeVec4fLocal(m02, m12, m22, m32);
    row3 = MakeVec4fLocal(m03, m13, m23, m33);
}
