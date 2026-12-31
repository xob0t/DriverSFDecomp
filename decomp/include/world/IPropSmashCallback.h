#ifndef DSF_WORLD_I_PROP_SMASH_CALLBACK_H
#define DSF_WORLD_I_PROP_SMASH_CALLBACK_H

#include "world/RuntimePropLinks.h"

struct AnimatedPropInstance;

class IPropSmashCallback {
public:
    virtual ~IPropSmashCallback() {}
    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData) {} // +0x0C
};

#endif // DSF_WORLD_I_PROP_SMASH_CALLBACK_H
