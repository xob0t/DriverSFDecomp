#include "fx/ShiftInputParticleLeaves.h"
#include <algorithm>

// Linker aliases for caller headers using divergent C++ types on the identical PC 1.04 ABI:
// - 0x0051E930 ParticleSystemManager::IsSystemActive(uint32_t) & IsSystemActiveHandle(ParticleHandle)
// - 0x005A8D80 OverlayRenderLayer::RemoveOverlay(OverlayPtrArg) & RemoveOverlay(CopyPtrHandle<IOverlayRenderable>)
// - 0x0084CE70 AudioEmitter_FindPlayingEventById (AudioPlayingEventIterMatch vs AudioPlayingEvent* on identical 3-dword __cdecl ABI)
#pragma comment(linker, "/alternatename:?IsSystemActiveHandle@ParticleSystemManager@@QAE_NUParticleHandle@@@Z=?IsSystemActive@ParticleSystemManager@@QAE_NI@Z")
#pragma comment(linker, "/alternatename:?RemoveOverlay@OverlayRenderLayer@@QAEXU?$CopyPtrHandle@VIOverlayRenderable@@@@@Z=?RemoveOverlay@OverlayRenderLayer@@QAEXUOverlayPtrArg@@@Z")
#pragma comment(linker, "/alternatename:?AudioEmitter_FindPlayingEventById@@YAPAUAudioPlayingEvent@@PAU1@0I@Z=?AudioEmitter_FindPlayingEventById@@YA?AUAudioPlayingEventIterMatch@@U1@0UMatchPlayingIdPred@@@Z")

// FUNCTION: DRIVER 0x005E33E0
void ShiftCoronaRenderer::SetVisible(bool visible) {
    m_isVisible = visible;
}

// FUNCTION: DRIVER 0x00697CF0
int32_t ShiftRenderOwner::GetActiveViewportIndexClamped() {
    int32_t idx = m_activeViewportIndex;
    return idx < 0 ? 0 : idx;
}

// FUNCTION: DRIVER 0x0051E930
bool ParticleSystemManager::IsSystemActive(uint32_t handle) {
    if (handle != 0) {
        for (int32_t i = 0; i < 64; ++i) {
            if (reinterpret_cast<uint32_t>(m_emitters[i]) == handle) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x008502B0
bool InputMgr::CheckControllerStatus(int32_t padIndex, int32_t *outStatus) {
    if (!m_initialized) {
        return false;
    }
    if (padIndex < 2) {
        outStatus[0] = m_activeGamepadMode ? 5 : 2;
        outStatus[1] = 0;
        return true;
    }
    outStatus[0] = 0;
    outStatus[1] = 0;
    return true;
}

// FUNCTION: DRIVER 0x005A8D80
void OverlayRenderLayer::RemoveOverlay(OverlayPtrArg overlay) {
    OverlayPtrArg *it = std::find(m_overlays.Begin(), m_overlays.End(), overlay);
    m_overlays.Erase(it);
}

// FUNCTION: DRIVER 0x0084CE70
AudioPlayingEventIterMatch __cdecl AudioEmitter_FindPlayingEventById(
    AudioPlayingEventIterMatch first,
    AudioPlayingEventIterMatch last,
    MatchPlayingIdPred pred) {
    for (; first != last; ++first) {
        if (pred(*first)) {
            break;
        }
    }
    return first;
}

// FUNCTION: DRIVER 0x006DC090
ProfileStatsDisplay::~ProfileStatsDisplay() {
}

// FUNCTION: DRIVER 0x004B8500
void MatchmakingSearchMgr::EndConnectionTransition() {
}

// FUNCTION: DRIVER 0x00697CD0 SIZE 0x13
int32_t ShiftRenderOwner::SwapActiveViewportIndex(int32_t index) {
    int32_t oldIndex = m_activeViewportIndex;
    m_activeViewportIndex = index;
    return oldIndex;
}

// FUNCTION: DRIVER 0x0051E790 SIZE 27
bool8_t ParticleSystemManager::HasCapacity(uint32_t requested) const {
    return static_cast<uint32_t>(m_releasedCount) - static_cast<uint32_t>(m_allocatedCount)
        + 0x4000u >= requested;
}
