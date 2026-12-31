#ifndef DSF_RENDER_SHIFT_REQUEST_MANAGER_H
#define DSF_RENDER_SHIFT_REQUEST_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class ShiftRequestManager {
public:
    uint8_t m_pad00[0x40];

    void SubmitDynamicObject(const void *renderSubmission, void *ownerCallback);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_SRM_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ShiftRequestManager) == 0x40, shift_request_manager_size);
#ifdef DSF_LOCAL_SRM_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_SRM_ASSERT
#endif

#endif // DSF_RENDER_SHIFT_REQUEST_MANAGER_H
