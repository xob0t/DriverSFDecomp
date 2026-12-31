#include "vehicle/VehicleManagerLeaves.h"
#include "ai/AIVec4.h"

#pragma intrinsic(memcpy)

namespace {

static __forceinline AIVec4 GetScrapeAxisVal(int32_t partId) {
    switch (partId) {
    case 0x23:
    case 0x24:
        return AIVec4(1.0f, 0.0f, 0.0f, 0.0f);
    case 4:
    case 5:
        return AIVec4(0.0f, 1.0f, 0.0f, 0.0f);
    default:
        return AIVec4(0.0f, 0.0f, 1.0f, 0.0f);
    }
}

} // namespace

// FUNCTION: DRIVER 0x008C5030
void GameVehicleManager::RemoveVehicleSimAnchor(PodVehicleHandle vehicle, int32_t anchorType) {
    m_simArbiter.RemoveVehicleTargetAnchor(vehicle, anchorType);
}

// FUNCTION: DRIVER 0x008C59D0
void GameVehicleManager::InvalidateDynamicVehicleCaches() {
    ActiveVehicleListNode *it = m_activeDynamicHead;
    while (it != 0) {
        GameVehicle *veh = it->m_vehicle;
        veh->m_lastMatrixTime = FLT_MAX;
        veh->m_lastVelocityTime = FLT_MAX;
        veh->m_lastSpeedTime = FLT_MAX;
        veh->m_lastAngularVelocityTime = FLT_MAX;
        _ReadWriteBarrier();
        it = it->m_next;
    }
}

// FUNCTION: DRIVER 0x008C5B80
void GameVehicleManager::AddSpawnListener(void *listener) {
    m_spawnListeners.PushBack(listener);
}

// FUNCTION: DRIVER 0x008C5BA0
void GameVehicleManager::AddDespawnListener(void *listener) {
    m_despawnListeners.PushBack(listener);
}

// FUNCTION: DRIVER 0x008C5BC0
void GameVehicleManager::RemoveSpawnListener(void *listener) {
    for (void **it = m_spawnListeners.Begin(); it != m_spawnListeners.End(); ++it) {
        if (*it == listener) {
            m_spawnListeners.Erase(it);
            break;
        }
    }
}

// FUNCTION: DRIVER 0x008C5C20
void GameVehicleManager::RemoveDespawnListener(void *listener) {
    for (void **it = m_despawnListeners.Begin(); it != m_despawnListeners.End(); ++it) {
        if (*it == listener) {
            m_despawnListeners.Erase(it);
            break;
        }
    }
}

// FUNCTION: DRIVER 0x008C5DA0
VehiclePoolListIter GameVehicleManager::RemovePulseOverlayVehicle(GameVehicle *vehicle) {
    IntrusiveNode<GameVehicle *> *end = m_pulseOverlayVehicles.End();
    IntrusiveNode<GameVehicle *> *it = m_pulseOverlayVehicles.sentinel.next;
    while (it != end && it->value != vehicle) {
        it = it->next;
    }
    VehiclePoolListIter out;
    out.m_node = m_pulseOverlayVehicles.EraseNode(it);
    return out;
}

// FUNCTION: DRIVER 0x008C5DF0
VehiclePoolListIter GameVehicleManager::RemoveZapFlashVehicle(GameVehicle *vehicle) {
    IntrusiveNode<GameVehicle *> *end = m_zapFlashVehicles.End();
    IntrusiveNode<GameVehicle *> *it = m_zapFlashVehicles.sentinel.next;
    while (it != end && it->value != vehicle) {
        it = it->next;
    }
    VehiclePoolListIter out;
    out.m_node = m_zapFlashVehicles.EraseNode(it);
    return out;
}

// FUNCTION: DRIVER 0x008C6030
bool8_t GameVehicleManager::RemoveFromAmbientPoolList(GameVehicle *vehicle) {
    IntrusiveNode<GameVehicle *> *end = m_ambientPoolVehicles.End();
    IntrusiveNode<GameVehicle *> *it = m_ambientPoolVehicles.sentinel.next;
    bool8_t removed = 0;
    while (it != end) {
        if (it->value == vehicle) {
            if (it != end) {
                m_ambientPoolVehicles.EraseNode(it);
                removed = 1;
            }
            break;
        }
        it = it->next;
    }
    return removed;
}

// FUNCTION: DRIVER 0x00887640 SIZE 0xC5
void __cdecl VehiclePart_GetScrapeReferenceAxis(int32_t partId, Vec4f *outAxis) {
    AIVec4 axis = GetScrapeAxisVal(partId);
    memcpy(outAxis, &axis, sizeof(axis));
}

// FUNCTION: DRIVER 0x008C6620
void GameVehicleManager::AddZapFlashVehicle(GameVehicle *vehicle) {
    if (m_zapFlashVehicles.active_count < 16)
        m_zapFlashVehicles.PushBack(vehicle);
}
