#include "audio/AudioSmallLeaves.h"
#include "audio/AudioEmitter.h"

// FUNCTION: DRIVER 0x00543C30
void GameSoundManager::SetSimTimeScale(float scale) {
    if (m_isInitialized != 0 && m_simTimeScale != scale) {
        m_simTimeScale = scale;
    }
}

// FUNCTION: DRIVER 0x005445A0
void GameSoundManager::StopFrontendEvent() {
    if (m_frontendStopEventId != 0) {
        m_audioManager->PostDefaultEvent(m_frontendStopEventId);
        m_frontendStopEventId = 0;
    }
}

// FUNCTION: DRIVER 0x00495AD0
void SubtitleManager::ClearCompletionCallback(SpeechChannel *channel) {
    if (m_completionChannel == channel) {
        m_completionCallback = 0;
        m_completionChannel = 0;
    }
}

// FUNCTION: DRIVER 0x00495740
bool SubtitleManager::IsMovieTrackPlaying(uint32_t trackCrc32) {
    return (m_playbackState == 3) && (m_activeTrackCrc32 == trackCrc32);
}

// FUNCTION: DRIVER 0x00697C80
RenderTargetHandle ShiftRenderOwner::GetPrimaryColorTarget() {
    return m_primaryColorTarget;
}

// FUNCTION: DRIVER 0x0084EA70
void MusicSubController::SetCutsceneDuck(int32_t enable) {
    (void)enable;
}

// FUNCTION: DRIVER 0x0084E400
void MusicManager::Pause(bool8_t pauseSecondary) {
    if (m_wwiseMusicEmitter != 0) {
        m_wwiseMusicEmitter->PostEventSimple(0xBC727D72u);
        if (pauseSecondary != 0) {
            m_wwiseMusicEmitter->PostEventSimple(0x7AC4ED39u);
        }
    }
}

// FUNCTION: DRIVER 0x0084E430
void MusicManager::Resume(bool8_t resumeSecondary) {
    if (m_wwiseMusicEmitter != 0) {
        m_wwiseMusicEmitter->PostEventSimple(0x979FDF25u);
        if (resumeSecondary != 0) {
            m_wwiseMusicEmitter->PostEventSimple(0xE78200FDu);
        }
    }
}
