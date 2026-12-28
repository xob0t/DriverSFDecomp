#ifndef DSF_CHUNK_SOUND_BANK_PTR_H
#define DSF_CHUNK_SOUND_BANK_PTR_H

class ChunkSoundBank;

struct ChunkSoundBankPtr {
    ChunkSoundBank *m_ptr;

    ChunkSoundBankPtr() {}
    ChunkSoundBankPtr(ChunkSoundBank *p) : m_ptr(p) {}
    ChunkSoundBankPtr(const ChunkSoundBankPtr &other) : m_ptr(other.m_ptr) {}
};

typedef char assert_chunk_sound_bank_handle[sizeof(ChunkSoundBankPtr) == 4 ? 1 : -1];

#endif
