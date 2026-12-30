#include "network/NetworkSmallLeaves.h"
#include <string.h>

// FUNCTION: DRIVER 0x004CB050
void PartySessionService::ResetReadyList() {
    m_readyPool.Clear();
    m_readyListActive = 0;
}

// FUNCTION: DRIVER 0x00839490
bool8_t ProfileTaskManager::HasPendingTasks() {
    for (uint32_t i = 0; i < 5; ++i) {
        if (m_taskSlots[i].m_activeTask != 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x004EEEB0
ScriptedBufferContainer::ScriptedBufferContainer() {
    memset(m_bufferPoolIndices, -1, sizeof(m_bufferPoolIndices));
}

// FUNCTION: DRIVER 0x004EE960
void ScriptedBuffer::StartReading() {
    m_mode = 2;
}

// FUNCTION: DRIVER 0x004AA870
int32_t OnlineAccountService::GetLoginState() {
    return m_loginState;
}
