#include "audio/CommentaryManagerCore.h"

// FUNCTION: DRIVER 0x007360F0
PendingLoadRequestIter __cdecl CommentaryLoadList_FindRequest(
    PendingLoadRequestIter first,
    PendingLoadRequestIter last,
    PendingLoadRequestKey key) {
    for (; first != last; ++first) {
        if (*first == key) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x00736140
void PendingLoadRequestPool::PushBack(const PendingLoadRequest &val) {
    IntrusiveNode<PendingLoadRequest> *node = m_poolFreeHead;
    if (m_freeCount != 0) {
        IntrusiveNode<PendingLoadRequest> *nextFree = node->prev;
        new (&node->value) PendingLoadRequest(val);
        --m_freeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->value) PendingLoadRequest(val);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    node->prev = m_sentinel.prev;
    node->next = reinterpret_cast<IntrusiveNode<PendingLoadRequest> *>(&m_sentinel);
    m_sentinel.prev->next = node;
    m_sentinel.prev = node;
}

// FUNCTION: DRIVER 0x00736230
void CommentaryLIABDebugger::ResetCurrentEventChain() {
    if (m_rootEvent != 0) {
        m_rootEvent->ResetRuntimeState();
        CommentaryEvent *cur = m_rootEvent;
        bool hasFollowUp = true;
        while (hasFollowUp) {
            const char *followUp = cur->GetFollowUpEventName();
            if (followUp != 0 && strlen(followUp) != 0) {
                cur = static_cast<CommentaryEvent *>(m_ownerMgr->FindActiveEvent(followUp, 0));
                if (cur != 0) {
                    cur->ResetRuntimeState();
                } else {
                    hasFollowUp = false;
                }
            } else {
                hasFollowUp = false;
            }
        }
        m_currentEvent = m_rootEvent;
    }
}

// FUNCTION: DRIVER 0x00736290
void CommentaryLIABDebugger::SelectBank(CommentaryCharacterBank *bank) {
    m_currentBank = bank;
    if (bank != 0) {
        Str_CopySafe(m_ownerMgr->m_currentCharacterName, sizeof(m_ownerMgr->m_currentCharacterName), bank->m_bankName);
        m_ownerMgr->ClearActiveCandidates();
        int32_t outIdx = 0;
        for (int32_t i = 0; i < m_currentBank->m_eventCount; ++i) {
            CommentaryEvent *ev = m_currentBank->GetEnabledEvent(i);
            if (ev != 0) {
                m_ownerMgr->m_activeEventCandidates[outIdx++] = ev;
            }
        }
    }
    m_cursor.m_eventIndex = 0;
}

// FUNCTION: DRIVER 0x00736370
void CommentaryLIABDebugger::ClearSeenSpeechIds() {
    for (int32_t i = 0; i < 20; ++i) {
        m_seenSpeechIds[i] = 0;
    }
    m_seenSpeechCount = 0;
}

// FUNCTION: DRIVER 0x00736470
CommentaryEvent *CommentaryLIABDebugger::FindXVariantEvent(CommentaryEvent *ev, CommentaryCharacterBank *bank) {
    char altName[32];
    Str_CopySafe(altName, sizeof(altName), ev->GetName());
    altName[0] = 'X';
    for (int32_t i = 0; i < bank->m_eventCount; ++i) {
        CommentaryEvent *cand = bank->GetEnabledEvent(i);
        if (strcmp(cand->GetName(), altName) == 0) {
            return cand;
        }
    }
    return 0;
}

// FUNCTION: DRIVER 0x00736200
void CommentaryLIABDebugger::Stop() {
    m_ownerMgr = 0;
    m_flags.m_isActive = 0;
}

// FUNCTION: DRIVER 0x00736530 SIZE 13
CommentaryLIABDebugger::CommentaryLIABDebugger() {
    m_flags.m_isActive = 0;
    m_ownerMgr = 0;
}
