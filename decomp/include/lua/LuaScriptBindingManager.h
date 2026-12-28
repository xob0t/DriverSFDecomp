#ifndef DSF_DECOMP_LUA_SCRIPT_BINDING_MANAGER_H
#define DSF_DECOMP_LUA_SCRIPT_BINDING_MANAGER_H

class ILuaReflectionModule;

// Modules register with Engine slot 0xF5 (+0x3D4). The separate reflection
// service occupies slot 0xF6 (+0x3D8).
class LuaScriptBindingManager {
public:
    void AddModule(ILuaReflectionModule *mod);
    void RemoveModule(ILuaReflectionModule *mod);
};

#endif
