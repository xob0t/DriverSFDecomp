#include "audio/SubtitleManager.h"
#include "common/PerformanceCounter.h"

// FUNCTION: DRIVER 0x00495D70
bool SubtitleManager::RequestMovieSubtitle(uint32_t id) {
    SubtitleTocEntry *entry = FindCueIndexEntry(id);
    if (entry) {
        m_queuedTrackId = id;
        m_moviePending = 1;
        m_isDisplayActive = 1;
    }
    return entry != 0;
}

// FUNCTION: DRIVER 0x00495E50
bool SubtitleManager::RequestSpeechSubtitle(uint32_t id, bool immediate, SubtitleCompletionCallback callback, SpeechChannel *channel) {
    if (!m_isDisplayActive) {
        m_queuedTrackId = id;
        m_completionCallback = callback;
        m_completionChannel = channel;
        m_moviePending = 0;
        m_immediateStart = immediate;
        if (m_playbackState == 3 || m_playbackState == 5) SubmitCueSpoolRead();
        return true;
    }
    return false;
}

// FUNCTION: DRIVER 0x00495EB0
void SubtitleManager::Update() {
    if ((m_playbackState == 3 || m_playbackState == 5) && m_queuedTrackId != -1)
        SubmitCueSpoolRead();
    if (!m_paused) {
        uint64_t now;
        QueryPerformanceCounter(&now);
        m_lastUnpausedTicks = now;
    }
    if (m_callbackPending) {
        if (m_completionCallback) m_completionCallback(m_activeTrackCrc32, m_completionChannel);
        m_callbackPending = 0;
    }
}
