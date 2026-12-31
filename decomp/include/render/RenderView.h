#ifndef DSF_RENDER_RENDER_VIEW_H
#define DSF_RENDER_RENDER_VIEW_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct GraphicsManager;
struct RenderTarget;

// Shared global-namespace RenderView (size 0x48).
struct RenderView {
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50(); // +0x50
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5C();
    virtual void vslot60();
    virtual void vslot64();
    virtual uint32_t GetRenderTargetHandle(); // +0x68

    uint8_t          pad_04[0x34];
    GraphicsManager *graphics_manager; // +0x38
    uint8_t          layer_flag;       // +0x3C
    uint8_t          pad_3d[3];        // +0x3D
    uint32_t         field_40;         // +0x40
    int32_t          slot_id;          // +0x44

    RenderView *Initialize(RenderTarget *target, uint32_t param3, uint8_t param4);
    void SetDimensions(float w, float h);
    void Unregister();
    void BindRenderPass(uint32_t pass_key, const void *pass_desc);
};

DSF_LAYOUT_ASSERT(sizeof(RenderView) == 0x48, RenderView_size);

#endif // DSF_RENDER_RENDER_VIEW_H
