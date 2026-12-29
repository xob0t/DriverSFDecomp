#ifndef DSF_LUA_RUNTIME_PROP_H
#define DSF_LUA_RUNTIME_PROP_H

#include "world/PropMatrix.h"
#include <stddef.h>

class RuntimeProp {
public:
    uint8_t  m_pad_000[0x194];
    uint32_t m_generation; // +0x194
    uint8_t  m_pad_198[0x18];

    Mat44fEx GetTransformReturnOut();
};

#define RUNTIMEPROP_STATIC_ASSERT(cond, field) typedef char assert_RuntimeProp_##field[(cond) ? 1 : -1]
RUNTIMEPROP_STATIC_ASSERT(sizeof(RuntimeProp) == 0x1B0, size);
RUNTIMEPROP_STATIC_ASSERT(offsetof(RuntimeProp, m_generation) == 0x194, m_generation);
#undef RUNTIMEPROP_STATIC_ASSERT

#endif
