#ifndef DSF_COMMON_ANIM_CLIP_HANDLE_H
#define DSF_COMMON_ANIM_CLIP_HANDLE_H

#include "common/dsf_base.h"

class AnimClipHandle {
public:
    void *m_clip;

    AnimClipHandle();
    ~AnimClipHandle();
    explicit AnimClipHandle(void *clip);
    float GetZeroFloat() const;
    bool8_t IsValid() const;
};

DSF_LAYOUT_ASSERT(offsetof(AnimClipHandle, m_clip) == 0, clip_handle_ptr);
DSF_LAYOUT_ASSERT(sizeof(AnimClipHandle) == 4, clip_handle_size);

#endif
