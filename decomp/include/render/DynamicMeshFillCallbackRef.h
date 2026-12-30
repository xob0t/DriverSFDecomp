#ifndef DSF_RENDER_DYNAMIC_MESH_FILL_CALLBACK_REF_H
#define DSF_RENDER_DYNAMIC_MESH_FILL_CALLBACK_REF_H

struct DynamicMeshFillCallbackRef {
    void *ptr;

    DynamicMeshFillCallbackRef(void *p) : ptr(p) {}
    DynamicMeshFillCallbackRef(const DynamicMeshFillCallbackRef &o) : ptr(o.ptr) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(DynamicMeshFillCallbackRef) == 4, dyn_mesh_fill_cb_ref_size);
DSF_LAYOUT_ASSERT(offsetof(DynamicMeshFillCallbackRef, ptr) == 0, dyn_mesh_fill_cb_ref_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
