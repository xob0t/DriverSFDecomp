#ifndef DSF_SHIFT_CORONA_RENDERER_H
#define DSF_SHIFT_CORONA_RENDERER_H

#include "common/dsf_base.h"

class ShiftCoronaRenderer {
public:
    uint8_t m_pad_000[0x100];
    Vec4f m_panInputVec;
    uint8_t m_pad_110[0x80];
    float m_transitionProgress;
    float m_invTransitionDuration;
    uint8_t m_pad_198[8];
    int32_t m_prevPresetOrLevel;
    int32_t m_requestedPresetOrLevel;
    int32_t m_coronaMode;
    uint8_t m_pad_1AC[6];
    bool8_t m_renderBackdrop;
    bool8_t m_isVisible;

    void SetPanOffset(Vec4f offset);
    void SetModeTransition(uint32_t targetMode, float duration, bool resetProgress);
    void SetVisible(bool visible);
};

DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_panInputVec) == 0x100, corona_pan);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_transitionProgress) == 0x190, corona_progress);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_invTransitionDuration) == 0x194, corona_duration);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_prevPresetOrLevel) == 0x1A0, corona_previous);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_requestedPresetOrLevel) == 0x1A4, corona_requested);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_coronaMode) == 0x1A8, corona_mode);
DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_isVisible) == 0x1B3, corona_visible);

extern uint32_t g_CityStateZapLevelPresets[9];

#endif
