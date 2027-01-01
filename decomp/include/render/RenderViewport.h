#ifndef DSF_RENDER_RENDER_VIEWPORT_H
#define DSF_RENDER_RENDER_VIEWPORT_H

#include "common/dsf_base.h"

class Camera;
class SceneRenderCamera;
struct ViewportPassCallback;

struct RenderViewportContext {
    uint8_t pad00[0x44];
    int32_t registrySlot;
};

struct RenderViewport {
    void **m_vtable;
    ViewportPassCallback *m_renderCallback;
    RenderViewportContext *context;
    uint8_t pad0C[0x114];
    SceneRenderCamera *active;
    Camera *external_camera;

    void SetScaleNearByFov(bool value);
    void ProjectWorldToScreenUV(Vec4f *out, Vec4f position);
    void SetExternalCamera(Camera *camera);
    Camera **GetExternalCamera(Camera **out) const;
    int32_t GetRegistrySlot() const;
    dsf::ObjectHandle<ViewportPassCallback> GetRenderCallback() const;

    void SetRenderTarget(uint32_t rt_key_lo, uint32_t rt_key_hi, int32_t w, int32_t h, uint32_t mip_level, uint32_t cube_face);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif
#include <stddef.h>
DSF_LAYOUT_ASSERT(offsetof(RenderViewportContext, registrySlot) == 0x44, RenderViewportContext_slot);
DSF_LAYOUT_ASSERT(offsetof(RenderViewport, active) == 0x120, RenderViewport_active);
DSF_LAYOUT_ASSERT(offsetof(RenderViewport, external_camera) == 0x124, RenderViewport_ext_cam);
DSF_LAYOUT_ASSERT(sizeof(RenderViewport) == 0x128, RenderViewport_size);

#endif // DSF_RENDER_RENDER_VIEWPORT_H
