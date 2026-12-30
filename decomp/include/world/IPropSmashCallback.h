#ifndef DSF_WORLD_I_PROP_SMASH_CALLBACK_H
#define DSF_WORLD_I_PROP_SMASH_CALLBACK_H

struct PropHandle;
struct AnimatedPropInstance;

class IPropSmashCallback {
public:
    virtual ~IPropSmashCallback() {}
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData) = 0; // +0x0C
};

#endif // DSF_WORLD_I_PROP_SMASH_CALLBACK_H
