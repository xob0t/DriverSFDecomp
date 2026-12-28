#include "citylock/CityLockBarriers.h"

// FUNCTION: DRIVER 0x007D3D40
CityLockActiveBarrier::~CityLockActiveBarrier() {
    m_visualSlotIndex = 0xFFFFFF;
    m_segment = 0;
}
