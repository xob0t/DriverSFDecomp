#ifndef DSF_ZAP_PLAYER_ZAP_STATE_H
#define DSF_ZAP_PLAYER_ZAP_STATE_H

#include "zap/ZapComponentBase.h"
#include "zap/ZapLevel.h"
#include <stddef.h>

class PlayerZapController;

class PlayerZapState : public ZapComponentBase {
public:
    ZapLevel m_currentLevel;       // +0x14
    ZapLevel m_requestedLevel;     // +0x18
    ZapLevel m_level1C;            // +0x1C
    float    m_cameraLevelFloat;   // +0x20
    ZapLevel m_committedLevel;     // +0x24
    float    m_transitionProgress; // +0x28
    bool8_t  m_flag2C;             // +0x2C
    bool8_t  m_overrideAltitude;   // +0x2D
    uint8_t  m_pad_2E[2];          // +0x2E..+0x2F

    PlayerZapState();
    virtual void Init(PlayerZapController *owner);
    virtual ~PlayerZapState();
    virtual void Update();

    ZapLevel GetCurrentLevel() const;
    ZapLevel GetRequestedLevel() const;
    float    GetTransitionProgress() const;
    ZapLevel GetLevel1C() const { return m_level1C; }
    bool     IsAtOrBelowLevel1() const { return m_level1C.value <= g_ZapLevel_One; }

    bool StepRequestedLevelUp();
    bool StepRequestedLevelDown();
    void ProcessZoomInput();
    void UpdateTransitionMetrics();
    void ForceLevelAndProgress(ZapLevel current, ZapLevel requested, float progress, bool abortTransition);
    void ForceLevelsExact(ZapLevel current, ZapLevel requested, float progress, float cameraLevelFloat, bool abortTransition);
    void SnapToLevel(ZapLevel level, bool emitArriveEvent, bool abortTransition);
    void SetCurrentLevel(ZapLevel level);
    void RequestLevel(ZapLevel level);
    PlayerZapState *ScalarDeletingDtor(uint8_t flags);
};

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#define DSF_LOCAL_PZS_ASSERT
#endif
DSF_LAYOUT_ASSERT(sizeof(PlayerZapState) == 0x30, pzs_size);
#if defined(_MSC_VER) && !defined(__clang__)
DSF_LAYOUT_ASSERT(offsetof(PlayerZapState, m_currentLevel) == 0x14, pzs_cur);
DSF_LAYOUT_ASSERT(offsetof(PlayerZapState, m_transitionProgress) == 0x28, pzs_prog);
#endif
#ifdef DSF_LOCAL_PZS_ASSERT
#undef DSF_LAYOUT_ASSERT
#undef DSF_LOCAL_PZS_ASSERT
#endif

#endif // DSF_ZAP_PLAYER_ZAP_STATE_H
