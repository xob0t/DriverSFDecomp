#include "zap/ZapAttackShield.h"
#include "audio/SoundTransitionAmbienceService.h"

// FUNCTION: DRIVER 0x0054C5F0
void SoundTransitionAmbienceService::PlayScoringEvent(uint32_t eventId, int32_t channel, uint32_t preventDuplicate, bool8_t forcePlay) {
    if ((forcePlay || m_scoringEnabled[channel]) && eventId) {
        OneShotSoundManager *manager = Engine::Get()->m_oneShotSoundManager;
        manager->PlayGUIByEventId(eventId, preventDuplicate);
    }
}

// FUNCTION: DRIVER 0x0054BF80
void SoundTransitionAmbienceService::PlayZapTransitionEvent(uint32_t eventId, int32_t localPlayerId) {
    if (m_zapBackPlayingId == 0) {
        OneShotSoundManager *manager = Engine::Get()->GetOneShotSoundManager();
        manager->PlayByEventId(eventId, localPlayerId, 0);
    }
}
