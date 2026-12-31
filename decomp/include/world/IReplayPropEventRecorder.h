#ifndef DSF_WORLD_I_REPLAY_PROP_EVENT_RECORDER_H
#define DSF_WORLD_I_REPLAY_PROP_EVENT_RECORDER_H

#include "common/dsf_integer_types.h"

struct RuntimeProp;

class IReplayPropEventRecorder {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroyProp(RuntimeProp *prop, int32_t generation) = 0;                     // +0x0C
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void OnDetachProp(RuntimeProp *prop, int32_t generation, uint32_t impulseArg) = 0; // +0x1C
    virtual void OnSetIndestructible(RuntimeProp *prop, int32_t generation, uint32_t value) = 0; // +0x20
    virtual void OnSetSmashByPlayerOnly(RuntimeProp *prop, int32_t generation, uint32_t value) = 0; // +0x24
    virtual void OnSetBreakThreshold(RuntimeProp *prop, int32_t generation, int32_t tier) = 0; // +0x28
    virtual void OnDisablePropType(uint64_t propTypeHash) = 0;                                 // +0x2C
    virtual void OnClearDisabledPropTypes() = 0;                                               // +0x30
};

#endif // DSF_WORLD_I_REPLAY_PROP_EVENT_RECORDER_H
