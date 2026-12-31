#ifndef DSF_AUDIO_MUSIC_MANAGER_H
#define DSF_AUDIO_MUSIC_MANAGER_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

struct AudioEmitter;

struct MusicSubController {
    bool8_t m_flags[3]; // +0x00..+0x02

    MusicSubController();
    void Init();
    void Shutdown();
    void SetCutsceneDuck(int32_t enable);
};

struct MusicBankLink {
    MusicBankLink *prev, *next;
};

struct MusicBankNode : MusicBankLink {
    uint32_t id, state, reserved[3];
};

struct MusicBankPool {
    MusicBankNode *freeHead;
    uint32_t freeCount, activeCount;
    MusicBankNode nodes[2];
    MusicBankLink sentinel;
};

DSF_LAYOUT_ASSERT(offsetof(MusicBankNode, state) == 12, music_bank_state);
DSF_LAYOUT_ASSERT(sizeof(MusicBankNode) == 28, music_bank_stride);
DSF_LAYOUT_ASSERT(offsetof(MusicBankPool, sentinel) == 0x44, music_bank_sentinel);
DSF_LAYOUT_ASSERT(sizeof(MusicBankPool) == 0x4C, music_bank_pool);

class MusicManager {
public:
    uint8_t            m_pad_00[0x28];          // +0x00..+0x27
    bool8_t            m_isInitialized;         // +0x28
    uint8_t            m_pad_29[3];             // +0x29..+0x2B
    int32_t            m_musicBankPoolId;       // +0x2C
    AudioEmitter      *m_wwiseMusicEmitter;     // +0x30
    MusicSubController m_subController;         // +0x34..+0x36 (embedded)
    uint8_t            m_pad_37;                // +0x37
    void              *m_eventCallbackFn;       // +0x38
    void              *m_eventCallbackUserdata; // +0x3C
    MusicBankPool      m_musicBankPool;   // +0x40..+0x8B
    uint32_t           m_pad_8C;                // +0x8C

    void PruneUnloadedBanks();
    uint32_t PostEvent(uint32_t eventId);
    void PostTrigger(uint32_t triggerId);
    void StopPlayingID(uint32_t playingId);
    void Pause(bool8_t pauseSecondary);
    void Resume(bool8_t resumeSecondary);
    void SetEventCallback(void *callback, void *userData);
};

DSF_LAYOUT_ASSERT(sizeof(MusicSubController) == 0x03, MusicSubController_size);
DSF_LAYOUT_ASSERT(sizeof(MusicManager) == 0x90, MusicManager_size);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_isInitialized) == 0x28, MusicManager_isInitialized);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_musicBankPoolId) == 0x2C, MusicManager_musicBankPoolId);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_wwiseMusicEmitter) == 0x30, MusicManager_wwiseMusicEmitter);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_subController) == 0x34, MusicManager_subController);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_eventCallbackFn) == 0x38, MusicManager_eventCallbackFn);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_eventCallbackUserdata) == 0x3C, MusicManager_eventCallbackUserdata);
DSF_LAYOUT_ASSERT(offsetof(MusicManager, m_musicBankPool) == 0x40, MusicManager_musicBankPool);

#endif // DSF_AUDIO_MUSIC_MANAGER_H
