#ifndef DSF_COMMENTARYLIABLEAVES_H
#define DSF_COMMENTARYLIABLEAVES_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "common/dsf_base.h"
#include "common/SafeString.h"
#include "audio/CommentaryEvent.h"
#include <stddef.h>
#include <string.h>
#include <new>

struct PendingLoadRequestKey {
    uint16_t m_bankId;    // +0x00
    bool8_t  m_isMission; // +0x02
    uint8_t  m_pad03;     // +0x03
};

struct PendingLoadRequest {
    uint32_t              m_a;   // +0x00
    PendingLoadRequestKey m_key; // +0x04

    bool operator==(const PendingLoadRequestKey &rhs) const {
        return rhs.m_bankId == m_key.m_bankId && rhs.m_isMission == m_key.m_isMission;
    }
};

// POD iterator so __cdecl returns it in EAX (matching Driver.exe 0x007360F0).
struct PendingLoadRequestIter {
    IntrusiveNode<PendingLoadRequest> *m_node;

    PendingLoadRequest operator*() const { return m_node->value; }
    PendingLoadRequestIter &operator++() { m_node = m_node->next; return *this; }
    bool operator!=(const PendingLoadRequestIter &rhs) const { return m_node != rhs.m_node; }
};

struct PendingLoadRequestPool {
    IntrusiveNode<PendingLoadRequest>        *m_poolFreeHead; // +0x00
    uint32_t                                  m_freeCount;    // +0x04
    uint32_t                                  m_activeCount;  // +0x08
    IntrusiveNode<PendingLoadRequest>         m_nodes[10];    // +0x0C..+0xAB
    IntrusiveListSentinel<PendingLoadRequest> m_sentinel;     // +0xAC..+0xB3

    void PushBack(const PendingLoadRequest &val);
};

PendingLoadRequestIter __cdecl CommentaryLoadList_FindRequest(
    PendingLoadRequestIter first,
    PendingLoadRequestIter last,
    PendingLoadRequestKey key);

class CommentaryManager {
public:
    uint8_t                m_pad00000[0x1B96C];
    CommentaryEventExtern *m_activeEventCandidates[250]; // +0x1B96C..+0x1BD53
    uint8_t                m_pad1BD54[0x604];
    char                   m_currentCharacterName[17];   // +0x1C358..+0x1C368
    uint8_t                m_pad1C369[0x21F];

    void ClearActiveCandidates();
    CommentaryEventExtern *FindActiveEvent(const char *name, bool8_t requireCurrentLine);
};

class ICommentaryBankPool;

struct CommentaryLIABFlags {
    bool8_t m_isActive;            // +0x00
    bool8_t m_isFinished;          // +0x01
    bool8_t m_singleCharacterMode; // +0x02
    bool8_t m_isMissionMode;       // +0x03
};

struct CommentaryLIABCursor {
    int32_t m_bankIndex;           // +0x00
    int32_t m_eventIndex;          // +0x04
};

struct CommentaryLIABDebugger {
    CommentaryLIABFlags      m_flags;               // +0x00..+0x03
    int32_t                  m_luaCbRef;            // +0x04
    int32_t                  m_mode;                // +0x08
    CommentaryManager       *m_ownerMgr;            // +0x0C
    CommentaryCharacterBank *m_currentBank;         // +0x10
    CommentaryEvent         *m_currentEvent;        // +0x14
    CommentaryEvent         *m_rootEvent;           // +0x18
    ICommentaryBankPool     *m_bankPool;            // +0x1C
    uint8_t                  m_pad20[0x0C];         // +0x20..+0x2B
    CommentaryLIABCursor     m_cursor;              // +0x2C..+0x33
    uint8_t                  m_pad34[0x3C];         // +0x34..+0x6F
    uint32_t                 m_seenSpeechCount;     // +0x70
    uint32_t                 m_seenSpeechIds[20];   // +0x74..+0xC3

    void ResetCurrentEventChain();
    void SelectBank(CommentaryCharacterBank *bank);
    void ClearSeenSpeechIds();
    CommentaryEvent *FindXVariantEvent(CommentaryEvent *ev, CommentaryCharacterBank *bank);
};

DSF_LAYOUT_ASSERT(sizeof(PendingLoadRequest) == 0x08, PendingLoadRequest_size);
DSF_LAYOUT_ASSERT(sizeof(PendingLoadRequestPool) == 0xB4, PendingLoadRequestPool_size);
DSF_LAYOUT_ASSERT(offsetof(PendingLoadRequestPool, m_nodes) == 0x0C, PendingLoadRequestPool_nodes);
DSF_LAYOUT_ASSERT(offsetof(PendingLoadRequestPool, m_sentinel) == 0xAC, PendingLoadRequestPool_sentinel);
DSF_LAYOUT_ASSERT(offsetof(CommentaryManager, m_activeEventCandidates) == 0x1B96C, CommentaryManager_candidates);
DSF_LAYOUT_ASSERT(offsetof(CommentaryManager, m_currentCharacterName) == 0x1C358, CommentaryManager_charName);
DSF_LAYOUT_ASSERT(sizeof(CommentaryManager) == 0x1C588, CommentaryManager_size);
DSF_LAYOUT_ASSERT(sizeof(CommentaryLIABDebugger) == 0xC4, CommentaryLIABDebugger_size);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_ownerMgr) == 0x0C, LIAB_ownerMgr);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_currentBank) == 0x10, LIAB_currentBank);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_currentEvent) == 0x14, LIAB_currentEvent);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_rootEvent) == 0x18, LIAB_rootEvent);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_cursor) == 0x2C, LIAB_cursor);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABCursor, m_eventIndex) == 0x04, LIAB_eventIndex);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_seenSpeechCount) == 0x70, LIAB_seenCount);
DSF_LAYOUT_ASSERT(offsetof(CommentaryLIABDebugger, m_seenSpeechIds) == 0x74, LIAB_seenIds);

#endif // DSF_COMMENTARYLIABLEAVES_H
