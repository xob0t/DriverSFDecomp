#ifndef DSF_RE_TYPES_H
#define DSF_RE_TYPES_H

/*
 * Portable 32-bit target layout primitives for Driver: San Francisco (PC 1.04, x86).
 * Uses explicit uint32_t target pointers (ptr32_t) so static_assert offset/size
 * checks compile and pass identically on both 32-bit and 64-bit host compilers.
 */

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
  #define DSF_STATIC_ASSERT(cond, msg) static_assert(cond, msg)
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
  #define DSF_STATIC_ASSERT(cond, msg) _Static_assert(cond, msg)
#else
  #define DSF_STATIC_ASSERT(cond, msg) typedef char dsf_static_assert_##__LINE__[(cond) ? 1 : -1]
#endif

typedef uint32_t ptr32_t;   /* 32-bit x86 virtual address / pointer in Driver.exe */
typedef uint32_t dsf_uid_t; /* 32-bit FNV/CRC or sequential entity/resource UID */
typedef uint8_t  bool8_t;

typedef struct dsf_vec3f {
    float x;
    float y;
    float z;
} dsf_vec3f;

typedef struct dsf_vec4f {
    float x;
    float y;
    float z;
    float w;
} dsf_vec4f;

typedef struct dsf_mat44f {
    dsf_vec4f row[4];
} dsf_mat44f;

typedef struct dsf_ZapLevel {
    int32_t m_value;
} dsf_ZapLevel;

DSF_STATIC_ASSERT(sizeof(ptr32_t) == 4, "ptr32_t must be 4 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_vec3f) == 12, "dsf_vec3f must be 12 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_vec4f) == 16, "dsf_vec4f must be 16 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_mat44f) == 64, "dsf_mat44f must be 64 bytes");
DSF_STATIC_ASSERT(sizeof(dsf_ZapLevel) == 4, "dsf_ZapLevel must be 4 bytes");

#endif /* DSF_RE_TYPES_H */
