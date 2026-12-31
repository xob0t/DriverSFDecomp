#ifndef DSF_AUDIO_COMMENTARY_EVENT_H
#define DSF_AUDIO_COMMENTARY_EVENT_H

#include "common/dsf_integer_types.h"
#include <stddef.h>

struct CommentaryEventData;

// The manager reads the bank event through this one-pointer view. Model it
// as a nonvirtual base so conversion preserves the event address. The two
// GetName declarations still have separate external references.
struct CommentaryEventExtern {
    CommentaryEventData *m_data;

    const char *GetName() const;
    int32_t GetField8A() const;
    uint32_t GetCurrentLine(uint32_t *outSubtitleId) const;
};

struct CommentaryEvent : public CommentaryEventExtern {
    CommentaryEvent();
    ~CommentaryEvent();

    const char *GetName() const;
    int32_t GetField89() const;
    void Reset();
    uint32_t GetFallbackLine(int32_t index, uint32_t *outSubtitleId) const;
    void SetCurrentPriority(uint8_t priority);
    bool HasStickyQueueFlag() const;
    bool IsInterruptible() const;
    const char *GetFollowUpEventName() const;
    void AdvanceVariation(bool8_t allowLoop, int32_t forcedIndex);
    bool HasPlayed() const;
    void IncrementPlayCount();
    void ResetPlayProgress();
    void SetSpeakerRole(uint8_t role);
    bool IsExhausted() const;
    void ClearExhausted();
    void DisableLoopFlag();
    void ResetRuntimeState();
    uint8_t GetEffectivePriority() const;
    void BindData(CommentaryEventData *data);
    const char *GetNameSuffix() const;
    uint32_t GetLine(int32_t index, uint32_t *outSubtitleId) const;
    int32_t GetFallbackIndex(int32_t index) const;
    uint8_t FindFallbackIndex(uint32_t id) const;
    uint8_t GetField8B() const;
    void SetField8B(uint8_t value);
    bool HasFlagBit1() const;
    bool HasForcePriority1() const;
    void ClearLastVariation();
    uint8_t GetLastVariation() const;
};

class CommentaryCharacterBank {
public:
    CommentaryEvent m_events[210];  // +0x000..+0x347
    char            m_bankName[64]; // +0x348..+0x387
    int32_t         m_bankId;       // +0x388
    int32_t         m_field38C;     // +0x38C
    uint32_t        m_field390;     // +0x390
    int32_t         m_eventCount;   // +0x394
    int32_t         m_field398;     // +0x398

    CommentaryCharacterBank();
    __declspec(noinline) ~CommentaryCharacterBank();

    CommentaryEvent *FindEventByName(const char *name);
    CommentaryEvent *GetEnabledEvent(int32_t index);
    CommentaryEvent *AllocEventSlot();
    __declspec(noinline) void ResetEvents();
    void Clear();
};

#define COMMENTARY_STATIC_ASSERT(cond, name) typedef char commentary_check_##name[(cond) ? 1 : -1]
COMMENTARY_STATIC_ASSERT(sizeof(CommentaryEventExtern) == 4, view_size);
COMMENTARY_STATIC_ASSERT(offsetof(CommentaryEventExtern, m_data) == 0, view_data);
COMMENTARY_STATIC_ASSERT(sizeof(CommentaryEvent) == 4, event_size);
COMMENTARY_STATIC_ASSERT(offsetof(CommentaryEvent, m_data) == 0, event_data);
COMMENTARY_STATIC_ASSERT(sizeof(CommentaryCharacterBank) == 0x39C, bank_size);
COMMENTARY_STATIC_ASSERT(offsetof(CommentaryCharacterBank, m_events) == 0, bank_events);
COMMENTARY_STATIC_ASSERT(offsetof(CommentaryCharacterBank, m_eventCount) == 0x394, bank_count);
#undef COMMENTARY_STATIC_ASSERT

#endif // DSF_AUDIO_COMMENTARY_EVENT_H
