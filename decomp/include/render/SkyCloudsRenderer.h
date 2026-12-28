#ifndef DSF_RENDER_SKY_CLOUDS_RENDERER_H
#define DSF_RENDER_SKY_CLOUDS_RENDERER_H

#include "dsf_decomp.h"
#include <stddef.h>

class Camera;

class SkyCloudsRenderer {
public:
    Mat44f   m_worldMatrix;        // +0x00
    uint64_t m_unrequestFrame;     // +0x40
    uint64_t m_cloudTextureUid;    // +0x48
    uint32_t m_upperCloudModelUid; // +0x50
    uint32_t m_baseCloudModelUid;  // +0x54
    bool8_t  m_isPackageReady;     // +0x58
    bool8_t  m_isRequested;        // +0x59

    ~SkyCloudsRenderer();
    void RequestSpoolPackage();
    void UnrequestSpoolPackage();
    bool IsTransitionPending();
    void UpdateSpooling();
    void SubmitDraw(void *renderCtx, void *paramStack, const Mat44f &viewProj, void *arg5);
    void RenderWithCamera(void *renderCtx, void *paramStack, Camera *camera, void *arg5);
};

#define SKY_STATIC_ASSERT(cond, name) typedef char assert_sky_##name[(cond) ? 1 : -1]
SKY_STATIC_ASSERT(offsetof(SkyCloudsRenderer, m_unrequestFrame) == 0x40, frame);
SKY_STATIC_ASSERT(offsetof(SkyCloudsRenderer, m_cloudTextureUid) == 0x48, texture);
SKY_STATIC_ASSERT(offsetof(SkyCloudsRenderer, m_isPackageReady) == 0x58, ready);
SKY_STATIC_ASSERT(offsetof(SkyCloudsRenderer, m_isRequested) == 0x59, requested);
#undef SKY_STATIC_ASSERT

#endif // DSF_RENDER_SKY_CLOUDS_RENDERER_H
