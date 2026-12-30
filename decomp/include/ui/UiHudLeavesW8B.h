#ifndef DSF_UIHUDLEAVESW8B_H
#define DSF_UIHUDLEAVESW8B_H

#include "dsf_decomp.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

#ifndef DSF_LAYOUT_ASSERT
    typedef char dsf_000f07cd_ui_sa_##name[(cond) ? 1 : -1]
#endif

// =========================================================================
// ZapVehiclePreviewInfo::Reset (0x007AD5F0)
// Matches sizeof(ZapVehiclePreviewInfo) == 0x14 in decomp/include/ui/ZapVehiclePreviewInfo.h
// =========================================================================

struct ZapVehiclePreviewInfo {
    void    *m_textureResource; // +0x00
    bool8_t  m_isBound;         // +0x04
    uint8_t  m_pad_05[3];       // +0x05..+0x07
    int32_t  m_iconSlotId;      // +0x08
    bool8_t  m_needsRefresh;    // +0x0C
    uint8_t  m_pad_0D[3];       // +0x0D..+0x0F
    float    m_alphaScale;      // +0x10

    void Reset();
};

DSF_LAYOUT_ASSERT(sizeof(ZapVehiclePreviewInfo) == 0x14, zap_preview_size);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_isBound) == 0x04, zap_preview_bound);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_iconSlotId) == 0x08, zap_preview_slot);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_needsRefresh) == 0x0C, zap_preview_refresh);
DSF_LAYOUT_ASSERT(offsetof(ZapVehiclePreviewInfo, m_alphaScale) == 0x10, zap_preview_alpha);

// =========================================================================
// OnlineIconSpooler::FindIconIdForPlayer (0x00839C10)
// =========================================================================

struct OnlineIconLink {
    OnlineIconLink *m_prev; // +0x00
    OnlineIconLink *m_next; // +0x04
};

struct OnlineIconEntry {
    uint32_t m_field00;   // +0x00 (node +0x08)
    uint32_t m_iconId;    // +0x04 (node +0x0C)
    uint8_t  m_pad08[8];  // +0x08..+0x0F (node +0x10..+0x17)
    uint8_t  m_playerIdx; // +0x10 (node +0x18)
    uint8_t  m_pad11[3];  // +0x11..+0x13
};

struct OnlineIconNode : public OnlineIconLink {
    OnlineIconEntry m_value; // +0x08
};

class OnlineIconSpooler {
public:
    uint8_t        m_pad_00[0xEC];
    OnlineIconLink m_playerIconSentinel; // +0xEC (head/next at +0xF0)

    uint32_t FindIconIdForPlayer(uint8_t playerIdx);
};

DSF_LAYOUT_ASSERT(offsetof(OnlineIconNode, m_value) == 0x08, icon_node_val);
DSF_LAYOUT_ASSERT(offsetof(OnlineIconEntry, m_iconId) == 0x04, icon_entry_id);
DSF_LAYOUT_ASSERT(offsetof(OnlineIconEntry, m_playerIdx) == 0x10, icon_entry_player);
DSF_LAYOUT_ASSERT(offsetof(OnlineIconSpooler, m_playerIconSentinel) == 0xEC, icon_spooler_sent);

// =========================================================================
// EvidenceBoardScene::StartFade (0x0083E570) & ~EvidenceBoardScene (0x0083E670)
// Matches sizeof(EvidenceBoardScene) == 0x2B00 in decomp/include/scoring/FlowStatesTail.h
// =========================================================================

struct EvidenceBoardDef;

struct EvidenceBoardScene {
    EvidenceBoardDef *m_boardDef;        // +0x0000
    uint8_t           m_pad_0004[0x2AE4];
    float             m_fadeAlpha;       // +0x2AE8
    float             m_fadeStartAlpha;  // +0x2AEC
    float             m_fadeTargetAlpha; // +0x2AF0
    float             m_fadeDuration;    // +0x2AF4
    float             m_fadeElapsed;     // +0x2AF8
    bool8_t           m_fadeActive;      // +0x2AFC
    uint8_t           m_pad_2AFD[3];     // +0x2AFD..+0x2AFF

    ~EvidenceBoardScene();
    void StartFade(float targetAlpha, float duration);
};

DSF_LAYOUT_ASSERT(sizeof(EvidenceBoardScene) == 0x2B00, eb_scene_size);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardScene, m_fadeAlpha) == 0x2AE8, eb_fade_alpha);
DSF_LAYOUT_ASSERT(offsetof(EvidenceBoardScene, m_fadeActive) == 0x2AFC, eb_fade_active);

#endif // DSF_UIHUDLEAVESW8B_H
