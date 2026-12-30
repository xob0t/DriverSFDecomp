#ifndef DSF_DECOMP_LUA_SCRIPT_BINDING_MANAGER_H
#define DSF_DECOMP_LUA_SCRIPT_BINDING_MANAGER_H

#include "common/dsf_base.h"
#include <stddef.h>

class ILuaReflectionModule;

// Modules register with Engine slot 0xF5 (+0x3D4). The separate reflection
// service occupies slot 0xF6 (+0x3D8).
class LuaScriptBindingManager {
public:
    ILuaReflectionModule *m_modules[256]; // +0x000..+0x3FF
    uint32_t              m_count;        // +0x400

    void AddModule(ILuaReflectionModule *mod);
    void RemoveModule(ILuaReflectionModule *mod);
};

DSF_LAYOUT_ASSERT(offsetof(LuaScriptBindingManager, m_modules) == 0x000, lsbm_modules);
DSF_LAYOUT_ASSERT(offsetof(LuaScriptBindingManager, m_count) == 0x400, lsbm_count);
DSF_LAYOUT_ASSERT(sizeof(LuaScriptBindingManager) == 0x404, lsbm_size);

#endif
