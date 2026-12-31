#ifndef DSF_CORE_FILE_LAYER_IO_H
#define DSF_CORE_FILE_LAYER_IO_H

#include "common/dsf_base.h"
#include "common/FileLayer.h"
#include <stddef.h>

typedef void *HANDLE;

#include "common/CriticalSection.h"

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

    uint32_t GetAlignedSize() const;
    bool IsIdle();
    uint32_t BeginRead(void *dst, int32_t byteCount);
};
DSF_LAYOUT_ASSERT(sizeof(OVERLAPPED) == 0x14, OVERLAPPED_size);
DSF_LAYOUT_ASSERT(sizeof(Win32AsyncFile) == 0x3C, Win32AsyncFile_size);

struct FileLayerSlotTable {
    Win32AsyncFile *m_slots[32];   // +0x00..+0x7F
    uint8_t         m_pad80[0x24]; // +0x80..+0xA3

    FileLayerSlotTable();
    int32_t Open(const char *path, int32_t mode);
    void Close(int32_t handle);

    __forceinline bool8_t IsSlotIdle(int32_t handle) {
        if (handle >= 0 && handle < 32) {
            return m_slots[handle]->IsIdle();
        }
        return 0;
    }
};
DSF_LAYOUT_ASSERT(sizeof(FileLayerSlotTable) == 0xA4, FileLayerSlotTable_size);

extern FileLayerSlotTable *g_FileLayerSlotTable;

struct AsyncSpoolJobManager {
    virtual void Reserved00() = 0;
    virtual void Reserved04() = 0;
    virtual void Reserved08() = 0;
    virtual void Reserved0C() = 0;
    virtual void FlushAllJobs() = 0; // +0x10
};

extern AsyncSpoolJobManager *g_AsyncSpoolJobManager;
extern bool8_t               g_AsyncSpoolInUpdateGuard;
extern CriticalSection       g_AsyncSpoolCriticalSection;

void __cdecl AsyncSpoolJobManager_FlushAll();

class ApplicationBase {
public:
    virtual ~ApplicationBase();
    ApplicationBase *ScalarDeletingDtor(uint32_t flags);
};

class Win32Application : public ApplicationBase {
public:
    virtual ~Win32Application() {}
    Win32Application *ScalarDeletingDtor(uint32_t flags);
};

#endif // DSF_CORE_FILE_LAYER_IO_H
