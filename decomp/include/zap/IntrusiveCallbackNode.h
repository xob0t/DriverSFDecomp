#ifndef DSF_ZAP_INTRUSIVE_CALLBACK_NODE_H
#define DSF_ZAP_INTRUSIVE_CALLBACK_NODE_H

// Shared global-namespace intrusive callback node preserving VC9 COMDAT mangling.
struct IntrusiveCallbackNode {
    IntrusiveCallbackNode *next;
    IntrusiveCallbackNode *prev;
    void                  *fn;

    ~IntrusiveCallbackNode() {
        prev->next = next;
        next->prev = prev;
    }
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(sizeof(IntrusiveCallbackNode) == 0x0C, intrusive_callback_node_size);
DSF_LAYOUT_ASSERT(offsetof(IntrusiveCallbackNode, next) == 0, intrusive_callback_node_next);
DSF_LAYOUT_ASSERT(offsetof(IntrusiveCallbackNode, prev) == 4, intrusive_callback_node_prev);
DSF_LAYOUT_ASSERT(offsetof(IntrusiveCallbackNode, fn) == 8, intrusive_callback_node_fn);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif
