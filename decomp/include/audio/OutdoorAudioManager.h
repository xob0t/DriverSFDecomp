#ifndef DSF_OUTDOOR_AUDIO_MANAGER_H
#define DSF_OUTDOOR_AUDIO_MANAGER_H

#include "common/dsf_base.h"

struct OutdoorAudioEmitterSlot {
    uint32_t m_wwiseObj;
    int16_t  m_groupId;
    int16_t  m_pad06;
};

struct OutdoorAudioSource {
    uint32_t m_unk00[4];
    int16_t  m_groupId;
    int16_t  m_pad12;
    uint32_t m_unk14;
};

struct OutdoorAudioSourceGroupPred {
    int16_t m_groupId;
    bool operator()(OutdoorAudioSource elem) const {
        return m_groupId == elem.m_groupId;
    }
};

struct OutdoorAudioEmitterGroupPred {
    int16_t m_groupId;
    bool operator()(OutdoorAudioEmitterSlot elem) const {
        return m_groupId == elem.m_groupId;
    }
};

struct OutdoorAudioSourceIter {
    OutdoorAudioSource *m_ptr;
    OutdoorAudioSource &operator*() const { return *m_ptr; }
    OutdoorAudioSourceIter &operator++() { ++m_ptr; return *this; }
    bool operator!=(const OutdoorAudioSourceIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

struct OutdoorAudioEmitterIter {
    OutdoorAudioEmitterSlot *m_ptr;
    OutdoorAudioEmitterSlot &operator*() const { return *m_ptr; }
    OutdoorAudioEmitterIter &operator++() { ++m_ptr; return *this; }
    bool operator!=(const OutdoorAudioEmitterIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

OutdoorAudioSourceIter __cdecl OutdoorAudioSource_FindByGroupId(
    OutdoorAudioSourceIter first, OutdoorAudioSourceIter last, OutdoorAudioSourceGroupPred pred);
OutdoorAudioEmitterIter __cdecl OutdoorAudioEmitter_FindByGroupId(
    OutdoorAudioEmitterIter first, OutdoorAudioEmitterIter last, OutdoorAudioEmitterGroupPred pred);

DSF_LAYOUT_ASSERT(sizeof(OutdoorAudioEmitterSlot) == 0x08, OutdoorAudioEmitterSlot_size);
DSF_LAYOUT_ASSERT(sizeof(OutdoorAudioSource) == 0x18, OutdoorAudioSource_size);

class OutdoorAudioManager {
public:
    bool8_t is_initialized;                     // +0x00
    uint8_t opaque_01[0x3];                     // +0x01
    OutdoorAudioEmitterSlot active_emitters[3]; // +0x04
    int32_t active_emitter_count;               // +0x1C
    OutdoorAudioSource sources[16];             // +0x20
    int32_t source_count;                       // +0x1A0

    ~OutdoorAudioManager();
    void Init();
};

DSF_LAYOUT_ASSERT(offsetof(OutdoorAudioManager, is_initialized) == 0x00, OutdoorAudioManager_is_initialized);
DSF_LAYOUT_ASSERT(offsetof(OutdoorAudioManager, active_emitters) == 0x04, OutdoorAudioManager_active_emitters);
DSF_LAYOUT_ASSERT(offsetof(OutdoorAudioManager, active_emitter_count) == 0x1C, OutdoorAudioManager_active_emitter_count);
DSF_LAYOUT_ASSERT(offsetof(OutdoorAudioManager, sources) == 0x20, OutdoorAudioManager_sources);
DSF_LAYOUT_ASSERT(offsetof(OutdoorAudioManager, source_count) == 0x1A0, OutdoorAudioManager_source_count);
DSF_LAYOUT_ASSERT(sizeof(OutdoorAudioManager) == 0x1A4, OutdoorAudioManager_size);

#endif
