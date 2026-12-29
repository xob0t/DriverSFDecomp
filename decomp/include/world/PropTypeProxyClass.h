#ifndef DSF_WORLD_PROP_TYPE_PROXY_CLASS_H
#define DSF_WORLD_PROP_TYPE_PROXY_CLASS_H

#include "world/PropMatrix.h"
#include "world/PropTypeOverrides.h"

struct PropResourceHeader;
struct PropTypeRecord;

// VC9 decorates the provider and runtime proxy parameters as class pointers.
class PropTypeProxy {
public:
    Mat44fEx          m_invLocalMat;         // +0x00
    void             *m_resource;            // +0x40
    PropTypeRecord   *m_typeRecord;          // +0x44
    PropTypeOverrides m_overrides;           // +0x48
    uint8_t          *m_flagsPtr;            // +0x58
    uint8_t          *m_field5CPtr;          // +0x5C
    float            *m_massPtr;             // +0x60
    float            *m_breakThresholdPtr;   // +0x64
    float            *m_shatterThresholdPtr; // +0x68
    uint8_t           m_smashByPlayerOnly;   // +0x6C
    uint8_t           m_pad6D[3];            // +0x6D (total 0x70)

    __forceinline PropTypeProxy() {
        m_overrides.m_mask = 0;
    }

    __declspec(noinline) void Init(PropResourceHeader *resource, PropTypeRecord *typeRecord);
    __forceinline const Mat44fEx *GetLocalMat() const;
};

#define PROP_PROXY_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
PROP_PROXY_STATIC_ASSERT(sizeof(PropTypeProxy) == 0x70, assert_prop_proxy_size);
PROP_PROXY_STATIC_ASSERT(__alignof(PropTypeProxy) == 4, assert_prop_proxy_alignment);
PROP_PROXY_STATIC_ASSERT(offsetof(PropTypeProxy, m_resource) == 0x40, assert_prop_proxy_resource);
PROP_PROXY_STATIC_ASSERT(offsetof(PropTypeProxy, m_typeRecord) == 0x44, assert_prop_proxy_record);
PROP_PROXY_STATIC_ASSERT(offsetof(PropTypeProxy, m_overrides) == 0x48, assert_prop_proxy_overrides);
PROP_PROXY_STATIC_ASSERT(offsetof(PropTypeProxy, m_flagsPtr) == 0x58, assert_prop_proxy_flags);
PROP_PROXY_STATIC_ASSERT(offsetof(PropTypeProxy, m_smashByPlayerOnly) == 0x6C, assert_prop_proxy_smash);
#undef PROP_PROXY_STATIC_ASSERT

#endif
