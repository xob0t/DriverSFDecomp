#ifndef DSF_RENDER_MDXN_WRAPPER_H
#define DSF_RENDER_MDXN_WRAPPER_H

#include "common/dsf_integer_types.h"

struct MdxnWrapper {
    virtual void Stub0();
    virtual void Stub1();
    virtual void Stub2();
    virtual void Stub3();
    virtual void Stub4();
    virtual ~MdxnWrapper() {} // +0x14
    virtual void Stub6();
    virtual void Stub7();
    virtual void Bind(int32_t param1, uint32_t param2); // +0x20
    virtual void Release();   // +0x24
};

#endif
