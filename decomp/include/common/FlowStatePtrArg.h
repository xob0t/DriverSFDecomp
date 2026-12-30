#ifndef DSF_COMMON_FLOW_STATE_PTR_ARG_H
#define DSF_COMMON_FLOW_STATE_PTR_ARG_H

// Shared global-namespace flow-state pointer argument preserving VC9 COMDAT mangling.
struct FlowStatePtrArg {
    void *ptr;
    FlowStatePtrArg() : ptr(0) {}
    FlowStatePtrArg(void *p) : ptr(p) {}
    FlowStatePtrArg(const FlowStatePtrArg &other) : ptr(other.ptr) {}
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(FlowStatePtrArg) == 4, flow_state_ptr_arg_size);
DSF_LAYOUT_ASSERT(offsetof(FlowStatePtrArg, ptr) == 0, flow_state_ptr_arg_ptr);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
