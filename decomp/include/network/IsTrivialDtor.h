#ifndef DSF_NETWORK_IS_TRIVIAL_DTOR_H
#define DSF_NETWORK_IS_TRIVIAL_DTOR_H

// Shared global-namespace trivial-destructor trait preserving VC9 COMDAT mangling.
template <typename T>
struct IsTrivialDtor {
    static const bool value = __has_trivial_destructor(T);
};

template <typename T>
struct IsTrivialDtor<T *> {
    static const bool value = true;
};

#endif
