#ifndef DSF_SCORING_EVIDENCE_BOARD_PROMPT_H
#define DSF_SCORING_EVIDENCE_BOARD_PROMPT_H

#include "common/dsf_base.h"

struct EvidenceBoardPrompt {
    uint32_t state;
    bool8_t visible;
    uint8_t pad05[3];
    float alpha;
    bool8_t secondaryVisible;
    uint8_t pad0D[3];
    float secondaryAlpha;
    uint32_t buttonGlyph;
    uint32_t actionLabel;

    __declspec(noinline) EvidenceBoardPrompt();
    ~EvidenceBoardPrompt();
    void Reset();
};

DSF_LAYOUT_ASSERT(sizeof(EvidenceBoardPrompt) == 0x1C, prompt_size);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, state) == 0x0, EvidenceBoardPrompt_state);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, visible) == 0x4, EvidenceBoardPrompt_visible);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, alpha) == 0x8, EvidenceBoardPrompt_alpha);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, secondaryVisible) == 0xC, EvidenceBoardPrompt_secondaryVisible);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, secondaryAlpha) == 0x10, EvidenceBoardPrompt_secondaryAlpha);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, buttonGlyph) == 0x14, EvidenceBoardPrompt_buttonGlyph);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardPrompt, actionLabel) == 0x18, EvidenceBoardPrompt_actionLabel);

#endif
