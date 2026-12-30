#ifndef DSF_D3D9_BUFFER_VIEWS_H
#define DSF_D3D9_BUFFER_VIEWS_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct IDirect3DBuffer9;
struct IDirect3DSurface9;

struct D3DIndexBuffer {
    uint32_t index_count;             // +0x00
    uint8_t pad_04[0x08];
    uint8_t is_dynamic;               // +0x0C
    uint8_t pad_0d[0x03];
    IDirect3DBuffer9 *d3d_ib;         // +0x10
    void *staging_buffer;             // +0x14
    void *locked_ptr;                 // +0x18
    uint8_t is_locked;                // +0x1C
    uint8_t is_uploaded;              // +0x1D

    D3DIndexBuffer();
    ~D3DIndexBuffer();
    void Lock();
    void *GetWritePtr();
    void Unlock();
};

struct D3DVertexBuffer {
    uint32_t vertex_count;            // +0x00
    void *vertex_decl_info;           // +0x04
    uint8_t pad_08[0x04];
    uint8_t is_dynamic;               // +0x0C
    uint8_t pad_0d[0x03];
    IDirect3DBuffer9 *d3d_vb;         // +0x10
    void *staging_buffer;             // +0x14
    void *locked_ptr;                 // +0x18
    uint8_t is_locked;                // +0x1C
    uint8_t is_uploaded;              // +0x1D
    uint8_t pad_1e[0x02];
    uint32_t vertex_stride;           // +0x20

    D3DVertexBuffer();
    ~D3DVertexBuffer();
    void *GetDeclInfo();
    void Lock();
    void *GetWritePtr();
    void Unlock();
};

struct D3DSurfaceView {
    uint8_t pad_00[0x18];
    uint32_t width;                  // +0x18
    uint32_t height;                 // +0x1C
    IDirect3DSurface9 *d3d_surface;   // +0x20
    int32_t locked_pitch;             // +0x24
    void *locked_bits;                // +0x28

    D3DSurfaceView();
    ~D3DSurfaceView();
    void Lock(int32_t lock_mode);
    uint32_t GetWidth() const;
    uint32_t GetHeight() const;
    int32_t GetLockedPitch() const;
    void Unlock();
    void UploadRows(const void *src_pixels);
};

#define DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(condition, name) typedef char dsf_d3d9_buffer_view_assert_##name[(condition) ? 1 : -1]
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(sizeof(D3DIndexBuffer) == 0x20, ib_size);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, index_count) == 0x00, ib_count);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_dynamic) == 0x0C, ib_dynamic);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, d3d_ib) == 0x10, ib_d3d);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, staging_buffer) == 0x14, ib_staging);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, locked_ptr) == 0x18, ib_ptr);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_locked) == 0x1C, ib_locked);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DIndexBuffer, is_uploaded) == 0x1D, ib_uploaded);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(sizeof(D3DVertexBuffer) == 0x24, vb_size);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_count) == 0x00, vb_count);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_decl_info) == 0x04, vb_decl);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_dynamic) == 0x0C, vb_dynamic);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, d3d_vb) == 0x10, vb_d3d);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, staging_buffer) == 0x14, vb_staging);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, locked_ptr) == 0x18, vb_ptr);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_locked) == 0x1C, vb_locked);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, is_uploaded) == 0x1D, vb_uploaded);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DVertexBuffer, vertex_stride) == 0x20, vb_stride);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DSurfaceView, width) == 0x18, surface_width);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DSurfaceView, height) == 0x1C, surface_height);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(sizeof(D3DSurfaceView) == 0x2C, surface_size);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DSurfaceView, d3d_surface) == 0x20, surface_d3d);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DSurfaceView, locked_pitch) == 0x24, surface_pitch);
DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT(offsetof(D3DSurfaceView, locked_bits) == 0x28, surface_bits);
#undef DSF_D3D9_BUFFER_VIEW_STATIC_ASSERT

#endif // DSF_D3D9_BUFFER_VIEWS_H
