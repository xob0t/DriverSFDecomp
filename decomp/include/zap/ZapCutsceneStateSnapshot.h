#ifndef DSF_ZAP_CUTSCENE_STATE_SNAPSHOT_H
#define DSF_ZAP_CUTSCENE_STATE_SNAPSHOT_H

#include "common/dsf_integer_types.h"
#include "zap/ZapLevel.h"
#include <stddef.h>

class ZapCutsceneStateSnapshot {
public:
    bool8_t  m_componentEnabled00;  // +0x00
    bool8_t  m_componentEnabled01;  // +0x01
    bool8_t  m_componentEnabled02;  // +0x02
    bool8_t  m_componentEnabled03;  // +0x03
    bool8_t  m_componentEnabled04;  // +0x04
    bool8_t  m_componentEnabled05;  // +0x05
    bool8_t  m_componentEnabled06;  // +0x06
    bool8_t  m_componentEnabled07;  // +0x07
    bool8_t  m_componentEnabled08;  // +0x08
    bool8_t  m_componentEnabled09;  // +0x09
    bool8_t  m_componentEnabled10;  // +0x0A
    bool8_t  m_componentEnabled11;  // +0x0B
    bool8_t  m_componentEnabled12;  // +0x0C
    bool8_t  m_componentEnabled13;  // +0x0D
    bool8_t  m_componentEnabled14;  // +0x0E
    bool8_t  m_timeControlDisabled; // +0x0F
    bool8_t  m_selectionSuppressed; // +0x10
    uint8_t  m_pad_11[3];           // +0x11..+0x13
    ZapLevel m_savedCurrentLevel;   // +0x14
    ZapLevel m_savedRequestedLevel; // +0x18

    ZapCutsceneStateSnapshot();
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_ZCSS_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(ZapCutsceneStateSnapshot) == 0x1C, zcss_size);
DSF_LAYOUT_ASSERT(offsetof(ZapCutsceneStateSnapshot, m_savedCurrentLevel) == 0x14, zcss_cur);
#ifdef DSF_LOCAL_ZCSS_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_ZCSS_ASSERT
#endif

#endif // DSF_ZAP_CUTSCENE_STATE_SNAPSHOT_H
