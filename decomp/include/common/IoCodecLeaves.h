#ifndef DSF_COMMON_IO_CODEC_LEAVES_H
#define DSF_COMMON_IO_CODEC_LEAVES_H

#include "common/dsf_base.h"
#include <stddef.h>

typedef void *HANDLE;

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

// =========================================================================
// Win32AsyncFile (0x0085A970)
// =========================================================================

struct FilesystemIOService;

struct OVERLAPPED {
    uint32_t Internal;
    uint32_t InternalHigh;
    uint32_t Offset;
    uint32_t OffsetHigh;
    HANDLE   hEvent;
};

struct Win32AsyncFile {
    FilesystemIOService *m_ioService;       // +0x00
    int32_t              m_opType;          // +0x04
    void                *m_buffer;          // +0x08
    OVERLAPPED           m_overlapped;      // +0x0C..+0x1F
    uint32_t             m_transferSize;    // +0x20
    HANDLE               m_hFile;           // +0x24
    uint32_t             m_alignedFileSize; // +0x28
    uint32_t             m_rawFileSize;     // +0x2C
    uint32_t             m_filePos;         // +0x30
    uint32_t             m_openMode;        // +0x34
    bool8_t              m_isOpen;          // +0x38
    bool8_t              m_isBusy;          // +0x39
    bool8_t              m_needsIssue;      // +0x3A
    bool8_t              m_retryPending;    // +0x3B

    int32_t SeekInternal(int32_t offset, int32_t origin);
    uint32_t GetAlignedSize() const;
};

DSF_LAYOUT_ASSERT(sizeof(OVERLAPPED) == 0x14, OVERLAPPED_size);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_overlapped) == 0x0C, Win32AsyncFile_overlapped);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_hFile) == 0x24, Win32AsyncFile_hFile);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_alignedFileSize) == 0x28, Win32AsyncFile_alignedFileSize);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_rawFileSize) == 0x2C, Win32AsyncFile_rawFileSize);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_filePos) == 0x30, Win32AsyncFile_filePos);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_openMode) == 0x34, Win32AsyncFile_openMode);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_isOpen) == 0x38, Win32AsyncFile_isOpen);
DSF_LAYOUT_ASSERT(offsetof(Win32AsyncFile, m_isBusy) == 0x39, Win32AsyncFile_isBusy);
DSF_LAYOUT_ASSERT(sizeof(Win32AsyncFile) == 0x3C, Win32AsyncFile_size);

#endif // DSF_COMMON_IO_CODEC_LEAVES_H
