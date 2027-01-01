#include "core/FileLayerIO.h"

// FUNCTION: DRIVER 0x0085AB10
bool Win32AsyncFile::IsIdle() {
    m_ioService->PollQueue();
    return m_isBusy == 0;
}

// FUNCTION: DRIVER 0x0085AB30
void Win32AsyncFile::EnqueueTransfer() {
    m_needsIssue = 1;
    m_isBusy = 1;
    m_ioService->EnqueueFile(this);
}

// FUNCTION: DRIVER 0x0085AD80
bool Win32AsyncFile::BeginWrite(void *src, int count) {
    if (!m_isOpen || m_openMode == 0 || m_isBusy) return false;
    uint32_t size = (count + 0x7ffU) & ~0x7ffU;
    if (size) {
        m_buffer = src;
        m_opType = 1;
        m_overlapped.Offset = m_filePos & ~0x7ffU;
        m_overlapped.OffsetHigh = 0;
        m_transferSize = size;
        m_needsIssue = 1;
        m_isBusy = 1;
        m_ioService->EnqueueFile(this);
    }
    return true;
}

// FUNCTION: DRIVER 0x0085AF10
bool Win32AsyncFile::TryCancel() {
    if (m_needsIssue) m_needsIssue = 0;
    else if (PollOverlapped()) return false;
    m_isBusy = 0;
    return true;
}

// FUNCTION: DRIVER 0x0085AF40
void Win32AsyncFile::Destruct() {
    if (m_isOpen) Close();
}

// FUNCTION: DRIVER 0x0085B010
void FilesystemIOService::Shutdown() { if (m_active) m_active = 0; }

// FUNCTION: DRIVER 0x0085B490
void FilesystemIOService::Destruct() { if (m_active) m_active = 0; }

// FUNCTION: DRIVER 0x0085B5B0 SIZE 120
bool FilesystemIOService::CancelFile(Win32AsyncFile *file) {
    bool result = false;
    for (FileServiceLink *link = m_sentinel.next; link != &m_sentinel; link = link->next) {
        FileServiceNode *node = static_cast<FileServiceNode *>(link);
        if (node->file == file) {
            if (file->TryCancel()) {
                FileServiceLink *prev = node->prev;
                FileServiceLink *next = node->next;
                prev->next = next;
                next->prev = prev;
                node->prev = m_freeNodes;
                ++m_freeCount;
                --m_usedCount;
                m_freeNodes = node;
                result = true;
            }
            break;
        }
    }
    m_hasPending = m_usedCount != 0;
    return result;
}
