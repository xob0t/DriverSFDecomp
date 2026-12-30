#ifndef DSF_DIRECTOR_SHOT_H
#define DSF_DIRECTOR_SHOT_H

#include "dsf_decomp.h"
#include <stddef.h>

struct DirectorShot {
    float   m_startTime;        // +0x00
    float   m_duration;         // +0x04
    int32_t m_cameraMode;       // +0x08
    int32_t m_speedPreset;      // +0x0C
    Vec4f   m_position;         // +0x10
    Vec4f   m_orientation;      // +0x20
    float   m_fov;              // +0x30
    bool8_t m_lookAtPlayer;     // +0x34
    bool8_t m_cameraOptionFlag; // +0x35
    uint8_t m_pad_36[2];        // +0x36
};

struct DirectorShotRef {
    DirectorShot *m_ptr;

    DirectorShotRef() {}
    DirectorShotRef(DirectorShot *p) : m_ptr(p) {}
    DirectorShotRef(const DirectorShotRef &o) : m_ptr(o.m_ptr) {}
    bool operator==(const DirectorShotRef &o) const { return m_ptr == o.m_ptr; }
    DirectorShot *operator->() const { return m_ptr; }
};

#define DSF_DIRECTOR_SHOT_STATIC_ASSERT(cond, name) typedef char dsf_director_shot_assert_##name[(cond) ? 1 : -1]
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_startTime) == 0x0, m_startTime);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_duration) == 0x4, m_duration);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_cameraMode) == 0x8, m_cameraMode);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_speedPreset) == 0xC, m_speedPreset);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_position) == 0x10, m_position);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_orientation) == 0x20, m_orientation);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_fov) == 0x30, m_fov);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_lookAtPlayer) == 0x34, m_lookAtPlayer);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_cameraOptionFlag) == 0x35, m_cameraOptionFlag);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShot, m_pad_36) == 0x36, m_pad_36);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(sizeof(DirectorShot) == 0x38, size);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(offsetof(DirectorShotRef, m_ptr) == 0, ref_ptr);
DSF_DIRECTOR_SHOT_STATIC_ASSERT(sizeof(DirectorShotRef) == 0x04, ref_size);
#undef DSF_DIRECTOR_SHOT_STATIC_ASSERT

#endif // DSF_DIRECTOR_SHOT_H
