#ifndef DSF_COMMON_IO_CODEC_LEAVES_H
#define DSF_COMMON_IO_CODEC_LEAVES_H

#include "common/dsf_base.h"
#include <stddef.h>

#include "core/FileLayerIO.h"

// =========================================================================
// ByteSwap Helpers (0x00859560, 0x00859580, 0x008595A0)
// =========================================================================

uint32_t __cdecl ByteSwap_U32(uint32_t value);
uint32_t __cdecl ByteSwap_U32_Alt(uint32_t value);
uint64_t __cdecl ByteSwap_U64(uint64_t value);

// =========================================================================
// LzDict12Decoder (0x00859D20)
// =========================================================================

struct LzDict12Decoder {
    const uint8_t  *m_inPtr;           // +0x00
    uint8_t        *m_outPtr;          // +0x04
    const uint8_t  *m_inEnd;           // +0x08
    const uint8_t  *m_inSafeEnd;       // +0x0C
    uint8_t       **m_dict;            // +0x10
    uint32_t        m_bitBuf;          // +0x14
    uint32_t        m_pendingLiterals; // +0x18
    uint32_t        m_slotCursor;      // +0x1C

    int32_t DecompressChunk(
        const uint8_t *inBase,
        uint32_t inLen,
        uint8_t *outBase,
        int32_t *outWritten,
        bool8_t isFinal);
};

DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_inPtr) == 0x00, LzDict12_inPtr);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_outPtr) == 0x04, LzDict12_outPtr);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_inEnd) == 0x08, LzDict12_inEnd);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_inSafeEnd) == 0x0C, LzDict12_inSafeEnd);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_dict) == 0x10, LzDict12_dict);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_bitBuf) == 0x14, LzDict12_bitBuf);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_pendingLiterals) == 0x18, LzDict12_pendingLiterals);
DSF_LAYOUT_ASSERT(offsetof(LzDict12Decoder, m_slotCursor) == 0x1C, LzDict12_slotCursor);
DSF_LAYOUT_ASSERT(sizeof(LzDict12Decoder) == 0x20, LzDict12_size);


#endif
