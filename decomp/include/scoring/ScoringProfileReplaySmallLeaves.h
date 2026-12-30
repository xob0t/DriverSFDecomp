#ifndef DSF_SCORINGPROFILEREPLAYSMALLLEAVES_H
#define DSF_SCORINGPROFILEREPLAYSMALLLEAVES_H

#include "common/dsf_integer_types.h"
#include "scoring/FlowStateHelpers.h"
#include "profile/InputControlSetTypes.h"
#include "replay/ReplaySystem.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

extern int32_t g_InvalidBoardIndex;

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
DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_buffer) == 0x00, TextFileReader_buffer);
DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_length) == 0x04, TextFileReader_length);
DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_fileHandle) == 0x08, TextFileReader_fileHandle);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventClient, m_clientState) == 0x04, ReplayEventClient_clientState);

#endif // DSF_SCORINGPROFILEREPLAYSMALLLEAVES_H
