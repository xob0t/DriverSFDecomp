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

#endif
