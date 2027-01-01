#ifndef DSF_AUDIO_FRAME_SCHEDULER_TASK_BASE_H
#define DSF_AUDIO_FRAME_SCHEDULER_TASK_BASE_H

#include "dsf_decomp.h"

// Shared global-namespace intrusive task link & scheduler base preserving VC9 COMDAT mangling.
struct IntrusiveTaskLink {
    IntrusiveTaskLink *prev;
    IntrusiveTaskLink *next;

    IntrusiveTaskLink() {
        next = this;
        prev = this;
    }

    ~IntrusiveTaskLink() {
        next->prev = prev;
        prev->next = next;
        prev = this;
        next = this;
    }
};

class CommonInterfaceBase {
public:
    virtual ~CommonInterfaceBase() = 0;
};

inline CommonInterfaceBase::~CommonInterfaceBase() {}

class __declspec(novtable) FrameSchedulerTaskBase : public CommonInterfaceBase {
public:
    IntrusiveTaskLink m_taskLink;      // +0x04..+0x0B
    uint8_t           m_basePad[0x1C]; // +0x0C..+0x27
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(IntrusiveTaskLink) == 8, intrusive_task_link_size);
DSF_LAYOUT_ASSERT(offsetof(IntrusiveTaskLink, prev) == 0, intrusive_task_link_prev);
DSF_LAYOUT_ASSERT(offsetof(IntrusiveTaskLink, next) == 4, intrusive_task_link_next);
DSF_LAYOUT_ASSERT(sizeof(FrameSchedulerTaskBase) == 0x28, frame_scheduler_task_base_size);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
