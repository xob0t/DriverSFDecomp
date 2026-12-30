#ifndef DSF_SHIFTINPUTPARTICLELEAVES_H
#define DSF_SHIFTINPUTPARTICLELEAVES_H

#include "common/dsf_base.h"
#include "audio/AudioEmitter.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ShiftCoronaRenderer {
public:
    uint8_t m_pad_000[0x1B2]; // +0x000..+0x1B1
    bool8_t m_renderBackdrop; // +0x1B2
    bool    m_isVisible;      // +0x1B3

    void SetVisible(bool visible);
};

DSF_LAYOUT_ASSERT(offsetof(ShiftCoronaRenderer, m_isVisible) == 0x1B3, ShiftCoronaRenderer_m_isVisible);

class ShiftRenderOwner {
public:
    uint8_t m_pad_000000[0x46B204]; // +0x000000..+0x46B203
    int32_t m_activeViewportIndex;  // +0x46B204

    int32_t GetActiveViewportIndexClamped();
};

DSF_LAYOUT_ASSERT(offsetof(ShiftRenderOwner, m_activeViewportIndex) == 0x46B204, ShiftRenderOwner_m_activeViewportIndex);

struct ParticleHandle {
    uint32_t value;
    ParticleHandle() : value(0) {}
    ParticleHandle(uint32_t v) : value(v) {}
};

DSF_LAYOUT_ASSERT(sizeof(ParticleHandle) == 0x04, ParticleHandle_size);

class ParticleSystemManager {
public:
    uint8_t  m_pad_00000[0x9D110]; // +0x00000..+0x9D10F
    uint32_t m_emitters[64];       // +0x9D110..+0x9D20F

    bool IsSystemActive(uint32_t handle);
};

DSF_LAYOUT_ASSERT(offsetof(ParticleSystemManager, m_emitters) == 0x9D110, ParticleSystemManager_m_emitters);

class InputMgr {
public:
    uint32_t m_pad_000;          // +0x000..+0x003
    bool8_t  m_initialized;      // +0x004
    uint8_t  m_pad_005[0x659];   // +0x005..+0x65D
    bool8_t  m_activeGamepadMode;// +0x65E
    uint8_t  m_pad_65F;          // +0x65F

    bool CheckControllerStatus(int32_t padIndex, int32_t *outStatus);
};

DSF_LAYOUT_ASSERT(offsetof(InputMgr, m_initialized) == 0x004, InputMgr_m_initialized);
DSF_LAYOUT_ASSERT(offsetof(InputMgr, m_activeGamepadMode) == 0x65E, InputMgr_m_activeGamepadMode);

struct OverlayPtrArg {
    void *ptr;
    OverlayPtrArg() {}
    OverlayPtrArg(void *p) : ptr(p) {}
    OverlayPtrArg(const OverlayPtrArg &rhs) : ptr(rhs.ptr) {}
    bool operator==(const OverlayPtrArg &rhs) const { return ptr == rhs.ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(OverlayPtrArg) == 0x04, OverlayPtrArg_size);

struct OverlayArray8 {
    OverlayPtrArg m_items[8]; // +0x00..+0x1F
    int32_t       m_count;    // +0x20

    __forceinline OverlayPtrArg *Begin() { return m_items; }
    __forceinline OverlayPtrArg *End() {
        return m_items + *static_cast<const volatile int32_t *>(&m_count);
    }
    __forceinline void Erase(OverlayPtrArg *it) {
        if (it != End()) {
            OverlayPtrArg *src = it + 1;
            OverlayPtrArg *end = End();
            for (; src != end; ++src, ++it) {
                *it = *src;
            }
            --m_count;
        }
    }
};

DSF_LAYOUT_ASSERT(sizeof(OverlayArray8) == 0x24, OverlayArray8_size);
DSF_LAYOUT_ASSERT(offsetof(OverlayArray8, m_count) == 0x20, OverlayArray8_m_count);

class OverlayRenderLayer {
public:
    uint8_t       m_pad_00[0x98]; // +0x00..+0x97
    OverlayArray8 m_overlays;     // +0x98..+0xBB

    void RemoveOverlay(OverlayPtrArg overlay);
};

DSF_LAYOUT_ASSERT(offsetof(OverlayRenderLayer, m_overlays) == 0x98, OverlayRenderLayer_m_overlays);

struct AudioPlayingEventIterMatch {
    AudioPlayingEvent *m_ptr;

    __forceinline AudioPlayingEvent &operator*() const { return *m_ptr; }
    __forceinline AudioPlayingEventIterMatch &operator++() { ++m_ptr; return *this; }
    __forceinline bool operator!=(const AudioPlayingEventIterMatch &rhs) const { return m_ptr != rhs.m_ptr; }
};

DSF_LAYOUT_ASSERT(sizeof(AudioPlayingEventIterMatch) == 0x04, AudioPlayingEventIterMatch_size);

struct MatchPlayingIdPred {
    AkPlayingID m_id;

    __forceinline MatchPlayingIdPred(AkPlayingID id) : m_id(id) {}
    __forceinline bool operator()(AudioPlayingEvent ev) const {
        return m_id == ev.m_playingId;
    }
};

DSF_LAYOUT_ASSERT(sizeof(MatchPlayingIdPred) == 0x04, MatchPlayingIdPred_size);

extern AudioPlayingEventIterMatch __cdecl AudioEmitter_FindPlayingEventById(
    AudioPlayingEventIterMatch first,
    AudioPlayingEventIterMatch last,
    MatchPlayingIdPred pred);

DSF_LAYOUT_ASSERT(sizeof(AudioPlayingEvent) == 0x14, AudioPlayingEvent_size);
DSF_LAYOUT_ASSERT(offsetof(AudioPlayingEvent, m_playingId) == 0x04, AudioPlayingEvent_m_playingId);

struct ProfileStatsDisplay {
    uint8_t m_pad_00[0xC7C]; // +0x000..+0xC7B (PC 1.04 FrontendSingleplayerHud.h)

    ProfileStatsDisplay();
    ~ProfileStatsDisplay();
};

DSF_LAYOUT_ASSERT(sizeof(ProfileStatsDisplay) == 0xC7C, ProfileStatsDisplay_size);

class MatchmakingSearchMgr {
public:
    uint8_t  m_pad_000[0x488];    // +0x000..+0x487
    int32_t  m_opState;           // +0x488
    uint8_t  m_pad_48C[0x64];     // +0x48C..+0x4EF
    int32_t  m_searchResultCount; // +0x4F0

    void EndConnectionTransition();
};

DSF_LAYOUT_ASSERT(offsetof(MatchmakingSearchMgr, m_opState) == 0x488, MatchmakingSearchMgr_m_opState);
DSF_LAYOUT_ASSERT(offsetof(MatchmakingSearchMgr, m_searchResultCount) == 0x4F0, MatchmakingSearchMgr_m_searchResultCount);

#endif // DSF_SHIFTINPUTPARTICLELEAVES_H
