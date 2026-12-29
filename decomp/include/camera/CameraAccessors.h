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

#endif // DSF_DECOMP_CAMERA_ACCESSORS_H
