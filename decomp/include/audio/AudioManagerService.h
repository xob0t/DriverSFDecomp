#ifndef DSF_AUDIO_MANAGER_SERVICE_H
#define DSF_AUDIO_MANAGER_SERVICE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct AkListenerPosition;
struct AudioEmitter;
struct AudioEmitterPtr;
struct ChunkSoundBankPtr;

// Engine +0x050. These callers use only methods, never the manager layout.
// The subsystem passes a bank handle by value. AudioManager.h takes a raw pointer.
class AudioManager {
public:
    void **m_vftable; // +0x00
    void *AlignedAlloc16(size_t size);
    void AlignedFree(void *ptr);
    AkListenerPosition *GetListenerPosition(int32_t index);
    uint32_t PostDefaultEvent(uint32_t eventId);
    void RemoveStreamedBank(ChunkSoundBankPtr bank);
    void AppendBank(ChunkSoundBankPtr bank);
    AudioEmitterPtr CreateEmitter(const char *debugName);
    void ReleaseEmitter(AudioEmitter **emitter);
    void SetGlobalRTPC(uint32_t rtpcId, float value);
    void SetLoadingScreen(bool active);
};

#endif
