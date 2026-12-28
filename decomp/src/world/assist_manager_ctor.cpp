#include "world/OrphanageAssist.h"

// FUNCTION: DRIVER 0x00487AA0
AssistManager::AssistManager()
    : m_trackedVehicles()
    , m_settings()
    , m_prevZappedVehicle(0)
    , m_isEnabled(1)
{
}
