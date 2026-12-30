#ifndef DSF_RENDER_SHADER_PARAM_KEY_H
#define DSF_RENDER_SHADER_PARAM_KEY_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace 8-byte shader parameter lookup key (type, id).
struct ShaderParamKey {
    uint32_t type;
    uint32_t id;
};

DSF_LAYOUT_ASSERT(sizeof(ShaderParamKey) == 0x08, ShaderParamKey_size);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamKey, type) == 0x00, ShaderParamKey_type);
DSF_LAYOUT_ASSERT(offsetof(ShaderParamKey, id) == 0x04, ShaderParamKey_id);

#endif // DSF_RENDER_SHADER_PARAM_KEY_H
