#ifndef DSF_COMMON_FIXED_STRING_68_H
#define DSF_COMMON_FIXED_STRING_68_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>

#ifndef DSF_STATIC_ASSERT
#define DSF_STATIC_ASSERT(cond, msg) typedef char dsf_static_assert_##msg[(cond) ? 1 : -1]
#endif

// Shared global-namespace fixed 68-byte profile name string (stride 0x48).
struct FixedString68 {
    char     m_buf[68]; // +0x00
    uint32_t m_len;     // +0x44

    const char *c_str() {
        m_buf[m_len] = '\0';
        return m_buf;
    }

    FixedString68() : m_len(0) {}

    FixedString68(const FixedString68 &rhs) {
        m_len = rhs.m_len;
        memcpy_s(m_buf, m_len, rhs.m_buf, m_len);
    }

    FixedString68 &operator=(const FixedString68 &rhs) {
        memcpy_s(m_buf, rhs.m_len, rhs.m_buf, rhs.m_len);
        m_len = rhs.m_len;
        return *this;
    }
};

DSF_STATIC_ASSERT(sizeof(FixedString68) == 0x48, fixed_string68_size);
DSF_STATIC_ASSERT(offsetof(FixedString68, m_len) == 0x44, fixed_string68_len);

#endif
