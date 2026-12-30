#ifndef DSF_DECOMP_CAMERA_ACCESSORS_H
#define DSF_DECOMP_CAMERA_ACCESSORS_H

#include "common/dsf_integer_types.h"

struct Mat44f;

// Pointer-only callers. Camera and replay retain their own object layouts.
class Camera {
public:
    void **m_vftable; // +0x00
    const Mat44f &GetMatrix() const;
    uint32_t GetHandle() const;
    const Mat44f &GetRenderWorldMatrix() const;
    const Mat44f &GetViewProjMatrix();
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(Camera, m_vftable) == 0, camera_accessors_vftable);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_CAMERA_ACCESSORS_H
