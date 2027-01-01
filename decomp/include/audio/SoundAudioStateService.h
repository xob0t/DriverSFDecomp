#ifndef DSF_SOUND_AUDIO_STATE_SERVICE_H
#define DSF_SOUND_AUDIO_STATE_SERVICE_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

// =========================================================================
// SoundAudioStateService (Engine+0x29C)
// =========================================================================

typedef bool (__cdecl *AudioStateEnterFn)(void *userData);
typedef void (__cdecl *AudioStateExitFn)(void *userData);

struct AudioStateSlot {
    AudioStateEnterFn m_enterCallback;     // +0x00
    AudioStateExitFn  m_exitCallback;      // +0x04
    void             *m_userData;          // +0x08
    uint32_t          m_enterEventId;      // +0x0C
    uint32_t          m_exitEventId;       // +0x10
    bool8_t           m_persistInCutscene; // +0x14
    bool8_t           m_ignoreCutscene;    // +0x15
    uint8_t           m_pad16[2];          // +0x16

    __forceinline AudioStateSlot() {
        Clear();
    }

    __forceinline void Clear() {
        m_enterEventId = 0;
        m_exitEventId = 0;
        m_enterCallback = NULL;
        m_exitCallback = NULL;
        m_userData = NULL;
        m_persistInCutscene = 0;
        m_ignoreCutscene = 0;
    }
};

class SoundAudioStateService {
public:
    bool8_t        m_isInitialized;         // +0x000
    bool8_t        m_suppressExitCallbacks; // +0x001
    uint8_t        m_pad_002[2];            // +0x002
    AudioStateSlot m_stateSlots[12];        // +0x004..+0x123 (12 * 0x18)
    uint32_t       m_activeStateMask;       // +0x124

    SoundAudioStateService();
    void NoopStub();
    void Init();
    __declspec(noinline) void ResetAllStates();
    void SuspendForCutscene();
    void ResumeFromCutscene();
    __declspec(noinline) bool IsStateActive(int32_t stateIdx) const;
    void Shutdown();
    bool EnterState(
        int32_t stateIdx,
        AudioStateEnterFn enterCb,
        AudioStateExitFn exitCb,
        void *userData,
        bool8_t persistInCutscene,
        bool8_t ignoreCutscene);
    bool EnterAudioState(
        int32_t stateIdx,
        uint32_t enterEventId,
        uint32_t exitEventId,
        bool8_t persistInCutscene,
        bool8_t ignoreCutscene);
    bool ExitState(int32_t stateIdx);
};

#define AUDIO_STATE_STATIC_ASSERT(cond, name) typedef char assert_audio_state_##name[(cond) ? 1 : -1]
AUDIO_STATE_STATIC_ASSERT(sizeof(AudioStateSlot) == 0x18, slot_stride);
AUDIO_STATE_STATIC_ASSERT(offsetof(SoundAudioStateService, m_stateSlots) == 0x04, slots_begin);
AUDIO_STATE_STATIC_ASSERT(offsetof(SoundAudioStateService, m_activeStateMask) == 0x124, slots_end);
AUDIO_STATE_STATIC_ASSERT(sizeof(SoundAudioStateService) == 0x128, service_size);
#undef AUDIO_STATE_STATIC_ASSERT

#endif
