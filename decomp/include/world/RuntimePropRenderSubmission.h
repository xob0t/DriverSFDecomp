#ifndef DSF_WORLD_RUNTIME_PROP_RENDER_SUBMISSION_H
#define DSF_WORLD_RUNTIME_PROP_RENDER_SUBMISSION_H

#include "world/RenderBoundsBox.h"
#include <stddef.h>

struct RuntimeProp;
struct RuntimePropRenderSubmission {
    RenderBoundsBox m_bounds; // +0x00
    uint32_t m_flags;         // +0x40
    RuntimeProp * volatile m_prop; // +0x44
    uint32_t m_pad48[2];
};

typedef char assert_runtime_prop_submission_size[sizeof(RuntimePropRenderSubmission) == 0x50 ? 1 : -1];
typedef char assert_runtime_prop_submission_flags[offsetof(RuntimePropRenderSubmission, m_flags) == 0x40 ? 1 : -1];
typedef char assert_runtime_prop_submission_prop[offsetof(RuntimePropRenderSubmission, m_prop) == 0x44 ? 1 : -1];
#endif
