#include "replay/ReplayMemoryManager.h"
#include "common/MspaceTable.h"
#include "core/EngineServiceDirectory.h"

static __forceinline IPlatformHost *ReplayPlatformHost() {
    return static_cast<IPlatformHost *>(GetServiceDirectory()->m_serviceSlots[0x1C / 4]);
}

static __forceinline ReplayMemoryManager *ReplayMemory() {
    return static_cast<ReplayMemoryManager *>(GetServiceDirectory()->m_serviceSlots[0x230 / 4]);
}

// FUNCTION: DRIVER 0x00736B00
void ReplayMemoryManager::ReleaseSaveBufferDirect() {
    g_HeapManager->Free(m_dynamicSaveBuffer, 4);
    m_dynamicSaveBuffer = 0;
}

// FUNCTION: DRIVER 0x00736B70
ReplayMemoryManager::~ReplayMemoryManager() {
    if (!m_allocFlags.m_fullStream && !m_allocFlags.m_halfBuf0 && !m_allocFlags.m_halfBuf1 && !m_allocFlags.m_zlibScratch && !m_dynamicSaveBuffer)
        return;
    if (ReplayPlatformHost()->IsLoggingEnabled())
        ReplayLog_WriteError("", "Memory: Destroying without freeing a buffer.");
    if (m_dynamicSaveBuffer) {
        g_HeapManager->Free(m_dynamicSaveBuffer, 4);
        m_dynamicSaveBuffer = 0;
    }
}

// FUNCTION: DRIVER 0x00736C00
uint8_t *ReplayMemoryManager::AllocFullStreamBuffer() {
    if (!m_allocFlags.m_fullStream && !m_allocFlags.m_halfBuf0 && !m_allocFlags.m_halfBuf1) {
        m_allocFlags.m_fullStream = 1;
        return m_streamRingBuffer;
    }
    if (ReplayPlatformHost()->IsLoggingEnabled())
        ReplayLog_WriteError("", "Memory: Trying to allocate a buffer which is already allocated.");
    return 0;
}

// FUNCTION: DRIVER 0x00736C60
void ReplayMemoryManager::FreeFullStreamBuffer() {
    if (!m_allocFlags.m_fullStream) {
        if (ReplayPlatformHost()->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "Memory: Trying to free a non-allocated buffer.");
        }
    }
    m_allocFlags.m_fullStream = 0;
}

// FUNCTION: DRIVER 0x00736CB0
uint8_t *ReplayMemoryManager::AllocHalfBuffer0() {
    if (!m_allocFlags.m_fullStream && !m_allocFlags.m_halfBuf0) {
        m_allocFlags.m_halfBuf0 = 1;
        return m_streamRingBuffer;
    }
    if (ReplayPlatformHost()->IsLoggingEnabled()) {
        ReplayLog_WriteError("", "Memory: Trying to allocate a buffer which is already allocated.");
    }
    return 0;
}

// FUNCTION: DRIVER 0x00736D10
void ReplayMemoryManager::FreeHalfBuffer0() {
    if (!m_allocFlags.m_halfBuf0) {
        if (ReplayPlatformHost()->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "Memory: Trying to free a non-allocated buffer.");
        }
    }
    m_allocFlags.m_halfBuf0 = 0;
}

// FUNCTION: DRIVER 0x00736D60
uint8_t *ReplayMemoryManager::AllocHalfBuffer1() {
    if (!m_allocFlags.m_fullStream && !m_allocFlags.m_halfBuf1) {
        m_allocFlags.m_halfBuf1 = 1;
        return m_streamRingBuffer + 0x40000;
    }
    if (ReplayPlatformHost()->IsLoggingEnabled())
        ReplayLog_WriteError("", "Memory: Trying to allocate a buffer which is already allocated.");
    return 0;
}

// FUNCTION: DRIVER 0x00736DC0
void ReplayMemoryManager::FreeHalfBuffer1() {
    if (!m_allocFlags.m_halfBuf1) {
        if (ReplayPlatformHost()->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "Memory: Trying to free a non-allocated buffer.");
        }
    }
    m_allocFlags.m_halfBuf1 = 0;
}

// FUNCTION: DRIVER 0x00736E10
uint8_t *ReplayMemoryManager::AllocZLibScratchBuffer() {
    if (m_allocFlags.m_zlibScratch) {
        if (ReplayPlatformHost()->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "Memory: Trying to allocate a buffer which is already allocated.");
        }
        return 0;
    }
    m_allocFlags.m_zlibScratch = 1;
    return m_zlibScratchBuffer;
}

// FUNCTION: DRIVER 0x00736E60
void ReplayMemoryManager::FreeZLibScratchBuffer() {
    if (!m_allocFlags.m_zlibScratch) {
        if (ReplayPlatformHost()->IsLoggingEnabled()) {
            ReplayLog_WriteError("", "Memory: Trying to free a non-allocated buffer.");
        }
    }
    m_allocFlags.m_zlibScratch = 0;
}

// FUNCTION: DRIVER 0x00736EB0
void ReplayMemoryManager::FreeDynamicSaveBuffer() {
    if (!m_dynamicSaveBuffer && ReplayPlatformHost()->IsLoggingEnabled())
        ReplayLog_WriteError("", "Memory: Trying to free a non-allocated buffer.");
    g_HeapManager->Free(m_dynamicSaveBuffer, 4);
    m_dynamicSaveBuffer = 0;
}

// FUNCTION: DRIVER 0x00736F10
void ReplaySaveBuffer::Release() {
    --m_refCount;
    if (m_refCount == 0) {
        ReplayMemory()->FreeDynamicSaveBuffer();
    }
}
