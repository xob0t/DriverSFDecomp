#include "profile/ProfileManager.h"

// FUNCTION: DRIVER 0x00837A50
void SelectSaveDeviceTask::BeginDeviceOperation(ProfileManager **profileMgrSlot) {
    if (m_flag6F != 0) {
        (*profileMgrSlot)->BeginMountOrCheckDevice(m_deviceParam, m_flag6C);
    } else {
        (*profileMgrSlot)->SelectSaveDevice(m_flag6C);
    }
}
