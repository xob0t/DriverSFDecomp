#ifndef DSF_RENDER_D3D9_INTERFACES_H
#define DSF_RENDER_D3D9_INTERFACES_H
#include "common/dsf_base.h"
#include <stddef.h>
struct IDirect3D9Stub;
struct IDirect3D9Vtbl {
    void *slots_00_01[2];
    uint32_t (__stdcall *Release)(IDirect3D9Stub *self);
    void *slot_03;
    uint32_t (__stdcall *GetAdapterCount)(IDirect3D9Stub *self);
};
struct IDirect3D9Stub { const IDirect3D9Vtbl *lpVtbl; };
struct IDirect3DQuery9Stub;
struct IDirect3DQuery9Vtbl {
    void *slots_00_05[6];
    int32_t (__stdcall *Issue)(IDirect3DQuery9Stub *self, uint32_t flags);
};
struct IDirect3DQuery9Stub { const IDirect3DQuery9Vtbl *lpVtbl; };
DSF_LAYOUT_ASSERT(offsetof(IDirect3D9Vtbl, GetAdapterCount) == 0x10, D3D9Interfaces_count);
DSF_LAYOUT_ASSERT(offsetof(IDirect3DQuery9Vtbl, Issue) == 0x18, D3D9Interfaces_issue);
DSF_LAYOUT_ASSERT(sizeof(IDirect3D9Stub) == 4, d3d9_stub);
DSF_LAYOUT_ASSERT(sizeof(IDirect3DQuery9Stub) == 4, d3d9_query_stub);
#endif
