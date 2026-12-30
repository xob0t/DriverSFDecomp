#ifndef DSF_PLANE_SET6_H
#define DSF_PLANE_SET6_H

#include "common/dsf_base.h"

struct PlaneSet6 {
    Vec4f planes[6];

    void Copy(PlaneSet6 *dst) const;
};

DSF_LAYOUT_ASSERT(sizeof(PlaneSet6) == 0x60, plane_set_size);
DSF_LAYOUT_ASSERT(offsetof(PlaneSet6, planes) == 0, plane_set_data);

struct PlaneSet8 {
    Vec4f planes[8];

    void Copy(PlaneSet8 *dst) const;
};

struct ShadowPolyhedron {
    uint8_t opaque00[0xF4];
    Vec4f planes[6];

    void Copy6Planes(Vec4f *dst) const;
};

DSF_LAYOUT_ASSERT(sizeof(PlaneSet8) == 0x80, plane_set8_size);
DSF_LAYOUT_ASSERT(offsetof(PlaneSet8, planes) == 0, plane_set8_data);
DSF_LAYOUT_ASSERT(offsetof(ShadowPolyhedron, planes) == 0xF4, shadow_polyhedron_planes);
DSF_LAYOUT_ASSERT(sizeof(ShadowPolyhedron) == 0x154, shadow_polyhedron_extent);

void __cdecl Vec4_Min(Vec4f *out, const Vec4f *a, const Vec4f *b);
void __cdecl Vec4Array_FillRange(const Vec4f *value, Vec4f *begin, Vec4f *end);

#endif
