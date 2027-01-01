#ifndef DSF_ZAP_I_ZAP_TRANSITION_TASK_BASE_H
#define DSF_ZAP_I_ZAP_TRANSITION_TASK_BASE_H

class PlayerZapController;

// Shared global-namespace Zap transition task base preserving VC9 COMDAT mangling.
class IZapTransitionTaskBase {
public:
    PlayerZapController *m_owner; // +0x04

    IZapTransitionTaskBase() : m_owner(0) {}
    virtual ~IZapTransitionTaskBase() = 0;
};

inline IZapTransitionTaskBase::~IZapTransitionTaskBase() {}

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(IZapTransitionTaskBase) == 8, izap_transition_task_base_size);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
