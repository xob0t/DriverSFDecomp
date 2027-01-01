#ifndef DSF_REPLAY_MEMORY_MANAGER
#define DSF_REPLAY_MEMORY_MANAGER

#include "replay/ReplaySystem.h"

struct ReplayMemoryAllocFlags {
    bool8_t m_fullStream;  // +0x00
    bool8_t m_halfBuf0;    // +0x01
    bool8_t m_halfBuf1;    // +0x02
    bool8_t m_zlibScratch; // +0x03
};

DSF_LAYOUT_ASSERT(sizeof(ReplayMemoryAllocFlags) == 4, replay_flag_count);
DSF_LAYOUT_ASSERT(offsetof(ReplayMemoryAllocFlags, m_zlibScratch) == 3, replay_scratch_flag);

class ReplayMemoryManager {
public:
    uint8_t                m_streamRingBuffer[0x80000];  // +0x00000..+0x7FFFF
    uint8_t                m_zlibScratchBuffer[0x46000]; // +0x80000..+0xC5FFF
    ReplaySaveBuffer      *m_dynamicSaveBuffer;          // +0xC6000
    ReplayMemoryAllocFlags m_allocFlags;                 // +0xC6004..+0xC6007

    ~ReplayMemoryManager();
    void ReleaseSaveBufferDirect();
    uint8_t *AllocFullStreamBuffer();
    uint8_t *AllocHalfBuffer1();
    void FreeFullStreamBuffer();
    uint8_t *AllocHalfBuffer0();
    void FreeHalfBuffer0();
    void FreeHalfBuffer1();
    uint8_t *AllocZLibScratchBuffer();
    void FreeZLibScratchBuffer();
    void FreeDynamicSaveBuffer();
};

DSF_LAYOUT_ASSERT(offsetof(ReplayMemoryManager, m_streamRingBuffer) == 0x00000, rmm_stream);
DSF_LAYOUT_ASSERT(offsetof(ReplayMemoryManager, m_zlibScratchBuffer) == 0x80000, rmm_zlib);
DSF_LAYOUT_ASSERT(offsetof(ReplayMemoryManager, m_dynamicSaveBuffer) == 0xC6000, rmm_savebuf);
DSF_LAYOUT_ASSERT(offsetof(ReplayMemoryManager, m_allocFlags) == 0xC6004, rmm_flags);
DSF_LAYOUT_ASSERT(sizeof(ReplayMemoryManager) == 0xC6008, rmm_size);

#endif
