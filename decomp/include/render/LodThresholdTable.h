#ifndef DSF_LOD_THRESHOLD_TABLE_H
#define DSF_LOD_THRESHOLD_TABLE_H
#include "common/dsf_base.h"

struct LodLevelEntry {
    float threshold;
    float fade_range;
    uint32_t lod_mask;
    int32_t scale_slot;
    int32_t sub_lod_id;
};
DSF_LAYOUT_ASSERT(sizeof(LodLevelEntry) == 0x14, LodLevelEntry_size);
DSF_LAYOUT_ASSERT(offsetof(LodLevelEntry, threshold) == 0x00, LodLevelEntry_threshold);
DSF_LAYOUT_ASSERT(offsetof(LodLevelEntry, fade_range) == 0x04, LodLevelEntry_fade_range);
DSF_LAYOUT_ASSERT(offsetof(LodLevelEntry, lod_mask) == 0x08, LodLevelEntry_lod_mask);
DSF_LAYOUT_ASSERT(offsetof(LodLevelEntry, scale_slot) == 0x0c, LodLevelEntry_scale_slot);
DSF_LAYOUT_ASSERT(offsetof(LodLevelEntry, sub_lod_id) == 0x10, LodLevelEntry_sub_lod_id);
struct LodScaleContext {
    uint8_t reserved[0x50];
    float scales[4];
};
DSF_LAYOUT_ASSERT(offsetof(LodScaleContext, scales) == 0x50, LodScaleContext_scales);

class LodThresholdTable {
public:
    LodLevelEntry categories[10][5];
    LodThresholdTable();
    ~LodThresholdTable();
    void CopyTo(LodThresholdTable *dst) const;
};
DSF_LAYOUT_ASSERT(offsetof(LodThresholdTable, categories) == 0, LodThresholdTable_categories);
DSF_LAYOUT_ASSERT(sizeof(LodThresholdTable) == 0x3e8, LodThresholdTable_size);

uint32_t __cdecl LodThresholdTable_EvaluateCategory(const LodThresholdTable *table, int category,
        float metric, float *fade, int32_t *sub, const LodScaleContext *scale);

#endif
