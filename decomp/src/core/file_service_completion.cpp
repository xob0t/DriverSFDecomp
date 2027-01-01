#include "core/FileLayerIO.h"

extern "C" __declspec(dllimport) int __stdcall CloseHandle(HANDLE);

// FUNCTION: DRIVER 0x0085AAD0
void Win32AsyncFile::CloseHandleInternal() {
    if (m_hFile != (HANDLE)-1) {
        CloseHandle(m_hFile);
        m_hFile = (HANDLE)-1;
    }
}

// FUNCTION: DRIVER 0x0085ADE0
bool Win32AsyncFile::Close() {
    if (!m_isOpen) return false;
    while (m_isBusy) m_ioService->PollQueue();
    CloseHandleInternal();
    m_isOpen = 0;
    return true;
}

// FUNCTION: DRIVER 0x0085B550
void FilesystemIOService::PollQueue() {
    FileServiceLink *link = m_sentinel.next;
    while (link != &m_sentinel) {
        FileServiceNode *node = static_cast<FileServiceNode *>(link);
        if (!node->file->PollTransfer()) break;
        FileServiceLink *prev = node->prev;
        FileServiceLink *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = m_freeNodes;
        ++m_freeCount;
        --m_usedCount;
        m_freeNodes = node;
        link = next;
    }
    m_hasPending = m_usedCount != 0;
}
