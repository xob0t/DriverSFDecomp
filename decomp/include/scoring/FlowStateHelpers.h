#ifndef DSF_SCORING_FLOW_STATE_HELPERS_H
#define DSF_SCORING_FLOW_STATE_HELPERS_H

#include "dsf_decomp.h"
#include "common/IActiveLifeBehaviour.h"
#include "common/CoreFlowCutsceneLeaves.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

// Shared global-namespace FlowState owner, state machine, and world pause guard types.
class IFlowOwner {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void OnChildTransition24() = 0;      // +0x24
    virtual void OnChildFinishExit28() = 0;      // +0x28
    virtual void ChangeSubState(int32_t id) = 0; // +0x2C
};

// Flow-state behaviour interface layered on the 1-slot IActiveLifeBehaviour
// root (0x00EA5C30). __declspec(novtable) suppresses intermediate vtable stores
// so ctors write only the concrete vtable and dtors unwind to 0x00EA5C30.
class __declspec(novtable) FlowStateBehaviourBase : public IActiveLifeBehaviour {
public:
    IFlowOwner *m_flowOwner; // +0x04

    virtual void SetFlowOwner(IFlowOwner *owner) { m_flowOwner = owner; }
    virtual void Update() {}
    virtual void OnEnter() {}
    virtual void OnExit() {}
    virtual void RequestShutdown() {}
    virtual bool CanPause() { return false; }
};

class WorldPauseGuard {
public:
    uint8_t m_flags[5];

    WorldPauseGuard();
    ~WorldPauseGuard();
};

DSF_LAYOUT_ASSERT(offsetof(FlowStateBehaviourBase, m_flowOwner) == 4, flow_owner_offset);
DSF_LAYOUT_ASSERT(sizeof(FlowStateBehaviourBase) == 8, flow_behaviour_base_size);
DSF_LAYOUT_ASSERT(sizeof(IFlowOwner) == 0x04, IFlowOwner_size);
DSF_LAYOUT_ASSERT(sizeof(FlowStateMachine) == 0x158, FlowStateMachine_size);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_currentState) == 0x00, FlowStateMachine_m_currentState);
DSF_LAYOUT_ASSERT(sizeof(WorldPauseGuard) == 0x05, WorldPauseGuard_size);
DSF_LAYOUT_ASSERT(offsetof(WorldPauseGuard, m_flags) == 0x00, WorldPauseGuard_m_flags);

#endif // DSF_SCORING_FLOW_STATE_HELPERS_H
