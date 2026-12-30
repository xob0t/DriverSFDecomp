#ifndef DSF_SCORING_EVIDENCE_BOARD_SUB_B_H
#define DSF_SCORING_EVIDENCE_BOARD_SUB_B_H

#include "common/dsf_base.h"

extern const int32_t g_InvalidBoardIndex;

struct EvidenceBoardSubB {
    uint32_t m_field00;    // +0x00
    uint32_t m_field04;    // +0x04
    uint32_t m_field08;    // +0x08
    uint32_t m_field0C;    // +0x0C
    int32_t  m_boardIndex; // +0x10
    uint32_t m_field14;    // +0x14

    EvidenceBoardSubB();
    ~EvidenceBoardSubB();
};

DSF_LAYOUT_ASSERT(sizeof(EvidenceBoardSubB) == 0x18, EvidenceBoardSubB_size);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardSubB, m_field00) == 0x00, EvidenceBoardSubB_field00);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardSubB, m_field04) == 0x04, EvidenceBoardSubB_field04);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardSubB, m_field08) == 0x08, EvidenceBoardSubB_field08);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardSubB, m_boardIndex) == 0x10, EvidenceBoardSubB_boardIndex);
#endif
