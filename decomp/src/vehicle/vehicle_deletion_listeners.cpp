#include "vehicle/GameVehicleKinematics.h"
#include "vehicle/VehicleControlAndCallbacks.h"

// FUNCTION: DRIVER 0x008C4B20 SIZE 0x56
int32_t VehicleDeletionCallbackMap::CountForVehicle(GameVehicle *vehicle) const {
    ListenerMapConstIter it = Find(vehicle);
    if (it != End()) {
        const VehicleDeletionCallbackNode *node = it->value;
        int32_t count = 0;
        while (node != 0) {
            node = node->next;
            ++count;
        }
        return count;
    }
    return 0;
}

// FUNCTION: DRIVER 0x008C50A0
void GameVehicleManager::UnregisterLuaDeletionListener(VehicleHandle veh, uint32_t luaRef) {
    VehicleDeletionCallbackNode keyNode;
    keyNode.InitLuaRef(static_cast<int32_t>(luaRef));
    m_deletionCallbacks.RemoveMatching(veh.ptr, &keyNode);
    keyNode.ReleaseLuaRef();
}

// FUNCTION: DRIVER 0x008C50F0
void GameVehicleManager::UnregisterNativeDeletionListener(VehicleHandle veh, void *listener) {
    VehicleDeletionCallbackNode keyNode;
    keyNode.InitNativeListener(listener);
    m_deletionCallbacks.RemoveMatching(veh.ptr, &keyNode);
    keyNode.ReleaseLuaRef();
}
