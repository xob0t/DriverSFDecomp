#include "audio/CommentaryManagerCore.h"

// FUNCTION: DRIVER 0x00732C40
void CommentaryManager::ZapBackBegin() {
    if (!m_overrideZapTransition) {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        g_Engine->m_speechManager->Stop();
        PruneEventQueue();
        m_disableFlags.m_disabledAll = 1;
    }
}

// FUNCTION: DRIVER 0x007363F0
bool CommentaryLIABDebugger::IsFollowUpEvent(const char *eventName, CommentaryCharacterBank *bank) {
    for (int32_t i = 0; i < bank->m_eventCount; ++i) {
        CommentaryEvent *ev = bank->GetEnabledEvent(i);
        if (ev != 0) {
            const char *followUp = ev->GetFollowUpEventName();
            if (followUp != 0 && _stricmp(eventName, followUp) == 0) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00736540
void CommentaryLIABDebugger::Finish() {
    if (m_luaCbRef != -1) {
        LuaCallback_InvokeVoid(g_lua_State, m_luaCbRef);
        LuaCallback_ReleaseRef(g_lua_State, m_luaCbRef);
        m_luaCbRef = -1;
    }
    m_flags.m_isFinished = 1;
}

// FUNCTION: DRIVER 0x007366F0 SIZE 0x4B
void CommentaryLIABDebugger::AdvanceNextBank() {
    if (m_flags.m_singleCharacterMode) {
        m_currentBank = 0;
        m_cursor.m_eventIndex = 0;
        return;
    }
    CommentaryCharacterBank *bank = 0;
    do {
        bank = m_bankPool->GetBank(m_cursor.m_bankIndex++);
    } while (bank != 0 && bank->m_bankId == -1);
    SelectBank(bank);
}

// FUNCTION: DRIVER 0x00736740
void CommentaryLIABDebugger::AdvancePrevBank() {
    --m_cursor.m_bankIndex;
    if (m_flags.m_singleCharacterMode || m_cursor.m_bankIndex == 0) {
        m_currentBank = 0;
        m_cursor.m_eventIndex = 0;
        return;
    }
    CommentaryCharacterBank *bank = 0;
    do {
        bank = m_bankPool->GetBank(--m_cursor.m_bankIndex);
    } while (bank != 0 && bank->m_bankId == -1);
    SelectBank(bank);
}

// FUNCTION: DRIVER 0x007369A0
uint32_t CommentaryLIABDebugger::SkipPrev() {
    m_rootEvent = AdvancePrevRootEvent();
    m_currentEvent = m_rootEvent;
    ResetCurrentEventChain();
    return 0;
}

// FUNCTION: DRIVER 0x007369C0
uint32_t CommentaryLIABDebugger::SkipNext() {
    m_rootEvent = AdvanceNextRootEvent();
    m_currentEvent = m_rootEvent;
    ResetCurrentEventChain();
    return 0;
}

// FUNCTION: DRIVER 0x00736A70
uint32_t CommentaryLIABDebugger::SkipNextBank() {
    AdvanceNextBank();
    m_rootEvent = AdvanceNextRootEvent();
    m_currentEvent = m_rootEvent;
    return 0;
}
