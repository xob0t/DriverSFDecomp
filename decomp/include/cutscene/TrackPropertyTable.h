#ifndef DSF_CUTSCENE_TRACK_PROPERTY_TABLE_H
#define DSF_CUTSCENE_TRACK_PROPERTY_TABLE_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace cutscene track property metadata table (size 0x08 each).
struct TrackPropertyDesc {
    const char *m_name; // +0x00
    int32_t     m_type; // +0x04
};

struct TrackPropertyTable {
    uint32_t                 m_count;   // +0x00
    const TrackPropertyDesc *m_entries; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(TrackPropertyDesc) == 0x08, TrackPropertyDesc_size);
DSF_LAYOUT_ASSERT(offsetof(TrackPropertyDesc, m_name) == 0x00, TrackPropertyDesc_m_name);
DSF_LAYOUT_ASSERT(offsetof(TrackPropertyDesc, m_type) == 0x04, TrackPropertyDesc_m_type);
DSF_LAYOUT_ASSERT(sizeof(TrackPropertyTable) == 0x08, TrackPropertyTable_size);
DSF_LAYOUT_ASSERT(offsetof(TrackPropertyTable, m_count) == 0x00, TrackPropertyTable_m_count);
DSF_LAYOUT_ASSERT(offsetof(TrackPropertyTable, m_entries) == 0x04, TrackPropertyTable_m_entries);

#endif // DSF_CUTSCENE_TRACK_PROPERTY_TABLE_H
