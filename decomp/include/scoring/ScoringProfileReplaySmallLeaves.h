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

#include "scoring/EvidenceBoardSubB.h"

DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_buffer) == 0x00, TextFileReader_buffer);
DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_length) == 0x04, TextFileReader_length);
DSF_LAYOUT_ASSERT(offsetof(TextFileReader, m_fileHandle) == 0x08, TextFileReader_fileHandle);
DSF_LAYOUT_ASSERT(offsetof(ReplayEventClient, m_clientState) == 0x04, ReplayEventClient_clientState);

#endif // DSF_SCORINGPROFILEREPLAYSMALLLEAVES_H
