#include "cockpit/CharacterManager.h"
#include "replay/ReplaySystem.h"

// FUNCTION: DRIVER 0x0055E0A0
void CharacterManagerSubobj::EnableFlag3() {
    if (!m_pedFlag22420) {
        m_pedFlag22420 = 1;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetBoolFlag3(1);
    }
}

// FUNCTION: DRIVER 0x0055E0D0
void CharacterManagerSubobj::DisableFlag3() {
    if (m_pedFlag22420) {
        m_pedFlag22420 = 0;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetBoolFlag3(0);
    }
}

// FUNCTION: DRIVER 0x0055E100
void CharacterManagerSubobj::SetEnabled(bool8_t value) {
    if (m_pedsEnabled != value) {
        m_pedsEnabled = value;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetBoolFlag1(value);
    }
}

// FUNCTION: DRIVER 0x0055E130
void CharacterManagerSubobj::SetFlag4(bool8_t value) {
    if (m_pedStateFlag22422 != value) {
        m_pedStateFlag22422 = value;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetBoolFlag4(value);
    }
}

// FUNCTION: DRIVER 0x0055E270
void CharacterManagerSubobj::SetWorldActive(bool8_t value) {
    if (m_worldActiveFlag != value) {
        m_worldActiveFlag = value;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetBoolFlag2(value);
    }
}

// FUNCTION: DRIVER 0x0055E1E0
void CharacterManagerSubobj::SetDensity(float value) {
    if (m_pedDensityMultiplier != value) {
        m_pedDensityMultiplier = value;
        if (m_replayPedestrianClient)
            m_replayPedestrianClient->RecordSetDensityMultiplier(value);
    }
}
