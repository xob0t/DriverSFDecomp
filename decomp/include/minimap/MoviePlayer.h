#ifndef DSF_MINIMAP_MOVIE_PLAYER_H
#define DSF_MINIMAP_MOVIE_PLAYER_H

#include <stddef.h>
#include "dsf_decomp.h"
#include "common/IActiveLifeBehaviour.h"
#include "minimap/QuadBatcher.h"

class BinkPlayer;

// Engine +0x748. Play (0x0076BF30) stores the parameter and requests playback.
// CommentaryManager::Available (0x007328A0) tests bit 0 when pending or playing.
class MoviePlayer : public IActiveLifeBehaviour {
public:
    uint32_t    m_pad_04;             // +0x04
    QuadBatcher m_quadBatcher;        // +0x08 .. +0x90
    BinkPlayer *m_binkPlayer;         // +0x90
    uint32_t    m_pad_94;             // +0x94
    uint32_t    m_syncedTrackCrc32;   // +0x98
    float       m_frameRateOrTime;    // +0x9C
    int32_t     m_currentFrame;       // +0xA0
    uint32_t    m_playParam;          // +0xA4
    bool8_t     m_isOpen;             // +0xA8
    bool8_t     m_pendingPlay;        // +0xA9
    bool8_t     m_isPlaying;          // +0xAA
    bool8_t     m_loopFlag;           // +0xAB
    bool8_t     m_completedNaturally; // +0xAC
    bool8_t     m_hasSubtitles;       // +0xAD
    bool8_t     m_subtitleStarted;    // +0xAE
    bool8_t     m_isPaused;           // +0xAF
    bool8_t     m_fieldB0;            // +0xB0

    virtual ~MoviePlayer();

    bool Play(bool8_t loopFlag, uint32_t param);
    int32_t GetCurrentFrame() const;
    float GetFrameRateOrTime() const;
    void SetShaderUID(uint64_t uid);
    void Pause();
    void Resume();
    int32_t IsPaused() const;
    void SetVideoEnabled(bool8_t enabled);
    void SetEndFrame(uint32_t endFrame);
    void RequestSeek(int32_t frame, bool8_t keyframe);
    bool OpenFromHandle(void *handle);
    __declspec(noinline) void StopAndClose();
    bool Update();

    void MovieDraw(void *param1, float x, float y, float w, float h, const Mat44f *mat, uint32_t param7, uint32_t param8);

    void DrawWithIdentity(void *param1, float x, float y, float w, float h, uint32_t param7, uint32_t param8);
    void DrawCenteredUnitQuad(void *param1, const Mat44f *mat, uint32_t param4, uint32_t param5);
    void *ScalarDeletingDtor(uint8_t flags);
};

#define MOVIE_STATIC_ASSERT(expr, name) typedef char name[(expr) ? 1 : -1]
MOVIE_STATIC_ASSERT(sizeof(MoviePlayer) == 0xB8, assert_movie_player_size);
MOVIE_STATIC_ASSERT(__alignof(MoviePlayer) == 8, assert_movie_player_alignment);
// VC9 supports offsetof on these non-standard-layout types.
#if defined(_MSC_VER) && !defined(__clang__)
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_quadBatcher) == 0x08, assert_movie_quadBatcher);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_binkPlayer) == 0x90, assert_movie_binkPlayer);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_currentFrame) == 0xA0, assert_movie_currentFrame);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_playParam) == 0xA4, assert_movie_playParam);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_isOpen) == 0xA8, assert_movie_isOpen);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_pendingPlay) == 0xA9, assert_movie_pendingPlay);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_isPlaying) == 0xAA, assert_movie_isPlaying);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_loopFlag) == 0xAB, assert_movie_loopFlag);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_completedNaturally) == 0xAC, assert_movie_completedNaturally);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_hasSubtitles) == 0xAD, assert_movie_hasSubtitles);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_subtitleStarted) == 0xAE, assert_movie_subtitleStarted);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_isPaused) == 0xAF, assert_movie_isPaused);
MOVIE_STATIC_ASSERT(offsetof(MoviePlayer, m_fieldB0) == 0xB0, assert_movie_fieldB0);
#endif
#undef MOVIE_STATIC_ASSERT

#endif
