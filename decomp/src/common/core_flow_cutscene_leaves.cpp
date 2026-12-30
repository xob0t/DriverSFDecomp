#include "common/CoreFlowCutsceneLeaves.h"
#include <string.h>

#pragma intrinsic(memcpy)

// Ubisoft Gear 3.16.00 (TU-01) was compiled with /Oy- (frame pointers preserved).
#pragma optimize("y", off)

// FUNCTION: DRIVER 0x00407000 SIZE 0x52
extern "C" uint32_t __cdecl Gear_StrLen(const char *str) {
    const char *p = str;
    while ((reinterpret_cast<uintptr_t>(p) & 3u) != 0) {
        if (*p == '\0') {
            return static_cast<uint32_t>(p - str);
        }
        ++p;
    }
    for (;;) {
        uint32_t word;
        memcpy(&word, p, sizeof(word));
        if ((((word + 0x7EFEFEFFu) ^ ~word) & 0x81010100u) == 0) {
            p += 4;
            continue;
        }
        for (int32_t i = 4; i != 0; --i) {
            if (*p == '\0') {
                return static_cast<uint32_t>(p - str);
            }
            ++p;
        }
    }
}

#pragma optimize("y", on)

// FUNCTION: DRIVER 0x0085C990
FlowStateMachine::FlowStateMachine()
    : m_currentState(0),
      m_stateList(),
      m_serviceList(),
      m_pendingTransitionCmd(0),
      m_pendingTargetNode(m_stateList.End()),
      m_wrapFallbackNode(m_stateList.End()) {
}

// FUNCTION: DRIVER 0x0085DC50
AnimClipHandle::AnimClipHandle() {
}

// FUNCTION: DRIVER 0x0063EA00
LuaBindingManager::~LuaBindingManager() {
}

// FUNCTION: DRIVER 0x00846F20
AnimAssetHandle<AnimClipAsset> AnimClipBank::FindClipByIdAndRig(uint32_t clipId, const AnimRigAsset *rigAsset) const {
    for (AnimClipAsset *const *it = m_clips.Begin(); it != m_clips.End(); ++it) {
        if ((*it)->GetRigId().m_id == rigAsset->GetRigId().m_id && (*it)->GetClipId().m_id == clipId) {
            return AnimAssetHandle<AnimClipAsset>(*it);
        }
    }
    return AnimAssetHandle<AnimClipAsset>(0);
}

// FUNCTION: DRIVER 0x00847340
AnimAssetHandle<AnimRigAsset> AnimSkeletonBank::FindById(uint32_t rigId) const {
    AnimRigAsset *const *end = m_skeletons.End();
    for (AnimRigAsset *const *it = m_skeletons.Begin(); it != end; ++it) {
        if ((*it)->m_rigId == rigId) {
            return AnimAssetHandle<AnimRigAsset>(*it);
        }
    }
    return AnimAssetHandle<AnimRigAsset>(0);
}
