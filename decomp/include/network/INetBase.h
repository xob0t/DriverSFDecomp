#ifndef DSF_NETWORK_I_NET_BASE_H
#define DSF_NETWORK_I_NET_BASE_H

// Shared global-namespace virtual network base preserving VC9 COMDAT mangling.
class INetBase {
public:
    virtual ~INetBase() = 0;
};

inline INetBase::~INetBase() {}

#endif
