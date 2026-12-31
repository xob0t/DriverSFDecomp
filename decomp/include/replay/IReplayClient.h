#ifndef DSF_REPLAY_I_REPLAY_CLIENT_H
#define DSF_REPLAY_I_REPLAY_CLIENT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

class IReplayClient {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void OnPauseRecording() = 0; // +0x0C (also WriteKeyframe)
    virtual void vslot4() = 0;           // +0x10
    virtual void vslot5() = 0;           // +0x14
    virtual void vslot6() = 0;           // +0x18
    virtual void vslot7() = 0;           // +0x1C
    virtual bool IsSpooling() = 0;       // +0x20
    virtual bool IsPending() = 0;        // +0x24

    __forceinline void WriteKeyframe() { OnPauseRecording(); }
};

struct ReplayClientMapNode {
    ReplayClientMapNode *m_bucketNext; // +0x00
    ReplayClientMapNode *m_iterNext;   // +0x04
    uint32_t             m_clientId;   // +0x08
    IReplayClient       *m_client;     // +0x0C
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_IRC_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ReplayClientMapNode) == 0x10, irc_node_size);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientMapNode, m_iterNext) == 0x04, irc_node_iter);
DSF_LAYOUT_ASSERT(offsetof(ReplayClientMapNode, m_client) == 0x0C, irc_node_client);
#ifdef DSF_LOCAL_IRC_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_IRC_ASSERT
#endif

#endif // DSF_REPLAY_I_REPLAY_CLIENT_H
