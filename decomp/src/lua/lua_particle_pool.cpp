#include "audio/SpeechParticleCommentary.h"
#include "lua/LuaParticleSystemPool.h"

// FUNCTION: DRIVER 0x0061D2C0
ParticleSystemDesc LuaParticleSystemPool::GetSlotDesc(int32_t index) const {
    if (active_handles[index])
        return GetParticleSystemManagerRef().ptr->GetSystemDesc(active_handles[index]);
    ParticleSystemDesc defaults;
    return defaults;
}

// FUNCTION: DRIVER 0x0061D340
void LuaParticleSystemPool::ApplySlotDesc(int32_t index, const ParticleSystemDesc *desc) {
    if (active_handles[index]) {
        GetParticleSystemManagerRef().ptr->ApplySystemDesc(active_handles[index], desc);
        GetParticleSystemManagerRef().ptr->OverwriteEffectDescByUid(effect_uids[index], desc);
    }
}

extern void __cdecl ParticleSystem_StopEffectHandle(int32_t *handle);

// FUNCTION: DRIVER 0x0061D260
void LuaParticleSystemPool::RemoveSlot(int32_t index) {
    if (active_handles[index])
        ParticleSystem_StopEffectHandle(&active_handles[index]);
}
