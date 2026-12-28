#ifndef DSF_RENDER_SHIFT_SCENE_SNAPSHOT_H
#define DSF_RENDER_SHIFT_SCENE_SNAPSHOT_H

#include "dsf_decomp.h"

struct Vec4Precise : public Vec4f {
    Vec4Precise() {}
    Vec4Precise(float ix, float iy, float iz, float iw) {
        x = ix; y = iy; z = iz; w = iw;
    }
};

extern void __cdecl ShiftSceneSnapshot_BuildCellUvTransform(Vec4f *outTransform, const Vec4Precise *cellRect);

#endif
