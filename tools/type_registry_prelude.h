// Parser-only declarations for libclang's i686 MS ABI. Never include in a TU.
// Layouts of VC9 STL fields are documented in ProfileManager.h and ProfileExt.h.
#pragma once
typedef unsigned int size_t;
typedef int ptrdiff_t;
#define offsetof(T, m) __builtin_offsetof(T, m)
#define NULL 0
typedef char *va_list;
struct FILE;
namespace stdext { template<class T> struct checked_array_iterator {}; }
namespace std {
    struct bidirectional_iterator_tag {};
    struct random_access_iterator_tag {};
    struct forward_iterator_tag {};
    struct _Nonscalar_ptr_iterator_tag {};
    struct _Range_checked_iterator_tag {};
    template<class T> struct allocator {};
    template<class T> struct binder2nd {};
    template<class T, class U> struct const_mem_fun_ref_t {};
    template<class T, class U, class V> struct const_mem_fun1_ref_t;
    template<class T, class U> struct pair { T first; U second; };
    template<class T> void swap(T &, T &);
    template<unsigned N> struct bitset { unsigned words[N == 0 ? 1 : (N + 31) / 32]; };
    template<class T> struct vector {
        typedef unsigned size_type;
        typedef T *iterator, *pointer;
        typedef const T *const_iterator;
        unsigned data[6];
        iterator insert(const_iterator, const T &);
    };
    template<class C> struct char_traits {};
    template<class C, class Traits = char_traits<C>, class A = allocator<C> >
    class basic_string {
    public:
        typedef unsigned size_type;
        typedef C *iterator;
        typedef const C *const_iterator;
        unsigned data[7];
        iterator erase(const_iterator, const_iterator);
        basic_string &append(size_type, C);
        template<class It> void _Construct(It, It, forward_iterator_tag);
    protected:
        void _Chassign(size_type, size_type, C);
        void _Copy(size_type, size_type);
        bool _Grow(size_type, bool = false);
    };
    typedef basic_string<char> string;
    typedef basic_string<wchar_t> wstring;
    struct ifstream { unsigned data[35]; }; // 140 bytes, align 4 on VC9 /MT.
}
