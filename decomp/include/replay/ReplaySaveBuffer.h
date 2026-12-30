#ifndef DSF_DECOMP_REPLAY_SAVE_BUFFER_H
#define DSF_DECOMP_REPLAY_SAVE_BUFFER_H

#include "common/dsf_integer_types.h"

struct ReplaySaveBuffer {
    int32_t m_refCount; // +0x00

    void Release();
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(ReplaySaveBuffer, m_refCount) == 0, replay_save_buffer_refcount);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_REPLAY_SAVE_BUFFER_H
