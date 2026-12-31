#include "citylock/CityLockBarriers.h"

// FUNCTION: DRIVER 0x007D3D40
CityLockActiveBarrier::~CityLockActiveBarrier() {
    m_visualSlotIndex = 0xFFFFFF;
    m_segment = 0;
}

// FUNCTION: DRIVER 0x00494F10
bool CityLockRoadMask::IsRoadAllowed(uint32_t roadId) const {
    return (GetBits()[roadId >> 5] & (1u << (roadId & 31u))) != 0;
}
