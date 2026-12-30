#ifndef DSF_DECOMP_CAMERA_PTR_H
#define DSF_DECOMP_CAMERA_PTR_H

class Camera;

// VC9 returns this nontrivial handle via a hidden result pointer.
struct CameraPtr {
    Camera *m_ptr;

    CameraPtr() {}
    CameraPtr(Camera *p) : m_ptr(p) {}
    CameraPtr(const CameraPtr &other) : m_ptr(other.m_ptr) {}

    Camera *operator->() const { return m_ptr; }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(CameraPtr) == 4, camera_ptr_size);
DSF_LAYOUT_ASSERT(offsetof(CameraPtr, m_ptr) == 0, camera_ptr_m_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
