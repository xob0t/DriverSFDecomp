#include "vehicle/GameVehicleCore.h"

// FUNCTION: DRIVER 0x008CEA60
void GameVehicle::ClearInCarArms() {
    if (m_dynamicActor != 0) {
        m_dynamicActor->ClearPlayerInCarArms();
    }
}

// FUNCTION: DRIVER 0x008CEA70
void GameVehicle::RefreshInCarArmsModel() {
    if (m_dynamicActor != 0) {
        m_dynamicActor->RefreshPlayerInCarArmsModel();
    }
}

// FUNCTION: DRIVER 0x008CEC50
bool GameVehicle::IsPhysicsSubstepDue() const {
    if (m_dynamicActor != 0) {
        return m_dynamicActor->WillStepPhysicsSubstep();
    }
    return false;
}
