#include "cutscene/CutsceneTrackCore.h"

// FUNCTION: DRIVER 0x00820DD0 SIZE 8
void CutsceneChannelInterpolated::Activate() {
    m_lastKeyIndex = 0;
}

// FUNCTION: DRIVER 0x00820FE0 SIZE 10
void CutsceneEventChannel::Reset() {
    m_unk28 = -1;
    m_unk2C = -1;
}

// FUNCTION: DRIVER 0x00820F40 SIZE 0x13
PtrHandle<CutsceneChannelTypeA> CreateChannelTypeA() {
    return PtrHandle<CutsceneChannelTypeA>(CutsceneChannelTypeA::PoolAlloc(0x34));
}

// FUNCTION: DRIVER 0x00820F60 SIZE 0x13
PtrHandle<CutsceneChannelTypeB> CreateChannelTypeB() {
    return PtrHandle<CutsceneChannelTypeB>(CutsceneChannelTypeB::PoolAlloc(0x34));
}
