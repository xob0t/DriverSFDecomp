#ifndef DSF_RENDER_DYNAMIC_MESH_FILL_CALLBACK_REF_H
#define DSF_RENDER_DYNAMIC_MESH_FILL_CALLBACK_REF_H

struct DynamicMeshFillCallbackRef {
    void *ptr;

    DynamicMeshFillCallbackRef(void *p) : ptr(p) {}
    DynamicMeshFillCallbackRef(const DynamicMeshFillCallbackRef &o) : ptr(o.ptr) {}
};

#endif
