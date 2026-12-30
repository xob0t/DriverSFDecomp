#ifndef DSF_DECOMP_REPLAY_SYSTEM_CALLS_H
#define DSF_DECOMP_REPLAY_SYSTEM_CALLS_H

#include "common/dsf_integer_types.h"

class ReplaySFXClient;
struct ReplaySaveBufferPtr;

// FX and scoring need only the method declarations.
// Keep this declaration separate from the storage layouts used by replay.
class ReplaySystem {
public:
    void **m_vftable; // +0x00
    ~ReplaySystem();
    void SetPlaybackSourceData(int32_t sourceType, ReplaySaveBufferPtr *bufInOut, const char *fileFormat);
    void SetLoadedFileSource();
    void SetDefaultMemorySource();

    ReplaySFXClient *FindClientById(uint32_t clientId);
    static void __cdecl InvalidateLiveReplayFile();
};

#include <stddef.h>
#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif
DSF_LAYOUT_ASSERT(offsetof(ReplaySystem, m_vftable) == 0, replay_sys_calls_vftable);
#ifdef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_LAYOUT_ASSERT_DEFINED
#endif

#endif // DSF_DECOMP_REPLAY_SYSTEM_CALLS_H
