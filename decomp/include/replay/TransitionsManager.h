#ifndef DSF_TRANSITIONSMANAGER_H
#define DSF_TRANSITIONSMANAGER_H

#include "common/Color4f.h"

class TransitionsManager {
public:
    void ReleaseBuffers_Thunk();
    void StartTransition(int32_t slotType, const Color4f *color, int32_t audioMode,
                         float fadeTime, float holdTime, int32_t param7,
                         uint32_t flags, int32_t param9, int32_t viewportIdx,
                         int32_t param11);

    void StartTransitionColor(int32_t slotType, Color4f color, int32_t audioMode,
                              float fadeTime, float holdTime, int32_t param7,
                              uint32_t flags, int32_t param9, int32_t viewportIdx,
                              int32_t param11) {
        StartTransition(slotType, &color, audioMode, fadeTime, holdTime, param7, flags, param9, viewportIdx, param11);
    }
    void RenderLayer(void *renderCtx, int32_t layer);
};

#endif
