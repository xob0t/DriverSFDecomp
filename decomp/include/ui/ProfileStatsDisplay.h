#ifndef DSF_PROFILE_STATS_DISPLAY_H
#define DSF_PROFILE_STATS_DISPLAY_H

#include "common/dsf_base.h"

struct ProfileStatsDisplay {
    char m_entries[71][45];
    bool8_t m_isInitialized;

    ProfileStatsDisplay();
    ~ProfileStatsDisplay();
    void PopulateMmDkList(void *listObj);
};

DSF_LAYOUT_ASSERT(sizeof(ProfileStatsDisplay) == 0xC7C, profile_display_size);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatsDisplay, m_entries) == 0, profile_display_entries);
DSF_LAYOUT_ASSERT(offsetof(ProfileStatsDisplay, m_isInitialized) == 0xC7B, profile_display_initialized);

#endif
