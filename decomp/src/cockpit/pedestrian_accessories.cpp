#include "cockpit/PedestrianActors.h"
#include "cockpit/CockpitOccupant.h"

// Keep these bodies separate so VC9 retains the calls in PedestrianPropManager.
// FUNCTION: DRIVER 0x005624F0
DroppedAccessory::~DroppedAccessory() {
}

// FUNCTION: DRIVER 0x00562DC0
CharacterHeldAccessory::~CharacterHeldAccessory() {
}

// FUNCTION: DRIVER 0x00569190
void Pedestrian::SetShaderTintColor(const Vec4f *value) {
    shader_tint_color = *value;
}

// FUNCTION: DRIVER 0x005691C0
void Pedestrian::SetImpostorOrHideFlag(uint8_t value) {
    impostor_or_hide_flag = value;
}

// FUNCTION: DRIVER 0x0057F190
CharacterBase *CutsceneCharacter::GetBase() {
    return &m_base;
}

// FUNCTION: DRIVER 0x00574630
void CharacterUpdateResult::PushEvent(const uint32_t *eventId) {
    uint32_t *dest = &event_hashes[event_count++];
    if (dest != eventId)
        *dest = *eventId;
}

// FUNCTION: DRIVER 0x0085DFE0
void AnimControlInstance::PushEvent(const uint32_t *eventId) {
    if (event_count < 8) {
        uint32_t *dest = &events[event_count];
        if (dest != eventId)
            *dest = *eventId;
        ++event_count;
    }
}

// FUNCTION: DRIVER 0x0085E130
AnimControlParam **AnimControlInstance::FindParam(AnimControlParam **out, const uint32_t *name) {
    for (uint32_t i = 0; i < param_count; ++i) {
        if (params[i].param_id == *name) {
            *out = &params[i];
            return out;
        }
    }
    *out = 0;
    return out;
}

// FUNCTION: DRIVER 0x00571700
uint8_t PedestrianUpdateChannel::PickLeastLoadedSlice() const {
    uint32_t best = ~0u;
    uint32_t result = 0;
    if (slices[0].count <= best) {
        best = slices[0].count;
        result = 0;
    }
    if (slices[1].count <= best) {
        best = slices[1].count;
        result = 1;
    }
    if (slices[2].count <= best) {
        best = slices[2].count;
        result = 2;
    }
    if (slices[3].count <= best) {
        best = slices[3].count;
        result = 3;
    }
    if (slices[4].count <= best) {
        best = slices[4].count;
        result = 4;
    }
    if (slices[5].count <= best) {
        best = slices[5].count;
        result = 5;
    }
    return static_cast<uint8_t>(result);
}

// FUNCTION: DRIVER 0x0056F260
OutdoorCharacter::~OutdoorCharacter() {}

// FUNCTION: DRIVER 0x0056F270
CharacterBase *OutdoorCharacter::GetBase() {
    return &m_base;
}

// FUNCTION: DRIVER 0x0056F290
void OutdoorCharacter::SetStateFlags(uint32_t mask, bool enabled) {
    if (enabled) {
        m_stateFlags |= mask;
    } else {
        m_stateFlags &= ~mask;
    }
}

// FUNCTION: DRIVER 0x0056F2C0
OutdoorCharacter::OutdoorCharacter() {
    m_schedulerTask = 0;
}

// FUNCTION: DRIVER 0x0057F180
CutsceneCharacter::~CutsceneCharacter() {}

// FUNCTION: DRIVER 0x0085DF80 SIZE 1
AnimControlInstance::~AnimControlInstance() {}
