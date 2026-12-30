#ifndef DSF_AISMALLLEAVES_H
#define DSF_AISMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "ai/AIRoute.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Mirror of AIVehicleController (decomp/include/ai/AIVehicleController.h)
// exposing AIDrivingParams::m_accidentProbability (+0xCA8 + 0xBC = +0xD64)
// and AIVehicleNavState::m_tacticalActionTimer (+0xD7C + 0xC4 = +0xE40).
struct AIVehicleDrivingParamsView {
    uint8_t m_pad_00[0xBC];          // +0x00..+0xBB
    float   m_accidentProbability;   // +0xBC (Controller +0xD64)
    uint8_t m_pad_C0[0x14];          // +0xC0..+0xD3
};

struct AIVehicleNavStateView {
    uint8_t m_pad_00[0xC4];          // +0x00..+0xC3
    float   m_tacticalActionTimer;   // +0xC4 (Controller +0xE40)
    uint8_t m_pad_C8[0x118];         // +0xC8..+0x1DF
};

class AIVehicleController {
public:
    uint8_t                    m_pad_0000[0x0CA8]; // +0x0000..+0x0CA7
    AIVehicleDrivingParamsView m_drivingParams;    // +0x0CA8..+0x0D7B
    AIVehicleNavStateView      m_navState;         // +0x0D7C..+0x0F5B

    void SetTacticalAction(float duration);
};

DSF_LAYOUT_ASSERT(sizeof(AIVehicleDrivingParamsView) == 0xD4, AIVehicleDrivingParamsView_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleDrivingParamsView, m_accidentProbability) == 0xBC, AIVehicleDrivingParamsView_accidentProb);
DSF_LAYOUT_ASSERT(sizeof(AIVehicleNavStateView) == 0x1E0, AIVehicleNavStateView_size);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleNavStateView, m_tacticalActionTimer) == 0xC4, AIVehicleNavStateView_tacticalTimer);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_drivingParams) == 0xCA8, AIVehicleController_drivingParams);
DSF_LAYOUT_ASSERT(offsetof(AIVehicleController, m_navState) == 0xD7C, AIVehicleController_navState);

#endif // DSF_AISMALLLEAVES_H
