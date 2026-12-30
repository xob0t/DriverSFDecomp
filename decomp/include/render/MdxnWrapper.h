#ifndef DSF_RENDER_MDXN_WRAPPER_H
#define DSF_RENDER_MDXN_WRAPPER_H

#include "common/dsf_integer_types.h"

struct MdxnWrapper {
    virtual void SetDeferredLoadSpec(uint32_t specA, uint32_t specB) {}
    virtual void ApplyFormatAndDispatch(uint32_t a, uint32_t b, uint32_t c) {}
    virtual void BeginDelayedRelease() {}
    virtual bool PollDelayedRelease() { return false; }
    virtual uint32_t GetType() { return 0; }
    virtual ~MdxnWrapper() {} // +0x14
    virtual void SetDirectLoadSpec(uint32_t spec) {}
    virtual void Stub7();
    virtual void Bind(int32_t param1, uint32_t param2); // +0x20
    virtual void Release();   // +0x24
};

#endif
