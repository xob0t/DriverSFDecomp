#ifndef DSF_WORLD_NON_TRIVIAL_PTR_ARG_H
#define DSF_WORLD_NON_TRIVIAL_PTR_ARG_H

#include <stddef.h>

class SceneResource;

template <typename T>
struct NonTrivialPtrArg {
    T *m_ptr;
    NonTrivialPtrArg(T *p) : m_ptr(p) {}
    NonTrivialPtrArg(const NonTrivialPtrArg &o) : m_ptr(o.m_ptr) {}
};

typedef char assert_sector_arg_size[sizeof(NonTrivialPtrArg<SceneResource>) == 4 ? 1 : -1];
typedef char assert_sector_arg_ptr[offsetof(NonTrivialPtrArg<SceneResource>, m_ptr) == 0 ? 1 : -1];
typedef char assert_listener_arg_size[sizeof(NonTrivialPtrArg<void>) == 4 ? 1 : -1];

#endif
