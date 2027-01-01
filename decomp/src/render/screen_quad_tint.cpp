#include "render/SceneRenderView.h"

// FUNCTION: DRIVER 0x006C10B0
void ScreenQuadRenderer::DrawTintedQuad(void *p1, const void *p2, float p3, void *p4, void *p5) {
    ScreenQuadBlendState state;
    SubmitQuad(p1, 0, p2, p3, p4, 0, &state, p5);
}
