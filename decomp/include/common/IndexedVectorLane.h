#ifndef DSF_COMMON_INDEXEDVECTORLANE_H
#define DSF_COMMON_INDEXEDVECTORLANE_H

#include "common/dsf_base.h"

struct FloatLanes {
    float values[4];
};

struct IndexedVectorLane {
    const FloatLanes *value;
    int32_t index;
};

struct IndexedScaleVector {
    float x, y, z, w;

    IndexedScaleVector *ScaleByIndexedFloatRef(IndexedScaleVector *out, const IndexedVectorLane *ref) const;
};

DSF_LAYOUT_ASSERT(sizeof(FloatLanes) == 16, float_lanes_size);
DSF_LAYOUT_ASSERT(sizeof(IndexedScaleVector) == 16, indexed_scale_size);
DSF_LAYOUT_ASSERT(offsetof(IndexedVectorLane, index) == 4, indexed_float_index);

#endif
