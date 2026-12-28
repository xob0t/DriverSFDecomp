#include "network/SnoSnvManagers.h"

// FUNCTION: DRIVER 0x007A4290
ObjPtrHandle<GameVehicle> SNV::GetGameVehicle() {
    return ObjPtrHandle<GameVehicle>(m_gameVehicle);
}
