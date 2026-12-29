#ifndef DSF_WORLD_PROP_MATRIX_H
#define DSF_WORLD_PROP_MATRIX_H

#include "dsf_decomp.h"

struct Mat44Ex : public Mat44f {
};

struct Mat44fEx : public Mat44Ex {
    int32_t ApproxEquals(const Mat44fEx &other) const;
    Mat44fEx Multiply(const Mat44fEx &rhs) const;
    Mat44fEx *MultiplyOut(Mat44fEx *out, const Mat44fEx *rhs) const;
};

#endif
