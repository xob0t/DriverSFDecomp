#ifndef DSF_LUA_MODULE_NAME_BUF_H
#define DSF_LUA_MODULE_NAME_BUF_H

// Shared global-namespace fixed Lua module name buffer preserving VC9 COMDAT mangling.
struct ModuleNameBuf {
    char data[33];

    ModuleNameBuf() {}
    ModuleNameBuf(const char *s) {
        int i = 0;
        char c;
        do {
            c = s[i];
            data[i] = c;
            ++i;
        } while (c != '\0');
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(ModuleNameBuf) == 33, module_name_buf_size);
DSF_LAYOUT_ASSERT(offsetof(ModuleNameBuf, data) == 0, module_name_buf_data);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
