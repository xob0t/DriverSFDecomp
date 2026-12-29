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

#endif // DSF_DECOMP_REPLAY_SYSTEM_CALLS_H
