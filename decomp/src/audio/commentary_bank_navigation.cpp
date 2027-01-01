#include "audio/CommentaryManagerCore.h"

// FUNCTION: DRIVER 0x007367F0
CommentaryEvent *CommentaryLIABDebugger::AdvanceNextRootEvent() {
    CommentaryEvent *event = 0;
    do {
        CommentaryCharacterBank *current = m_currentBank;
        if (current) {
            event = current->GetEnabledEvent(m_cursor.m_eventIndex++);
            if (!event) AdvanceNextBank();
            else {
                const char *name = event->GetName();
                if (IsFollowUpEvent(name, current) || *name == 'X' || *name == 'x') event = 0;
            }
        }
        if (event || !current) break;
    } while (true);
    if (event) event->DisableLoopFlag();
    return event;
}
