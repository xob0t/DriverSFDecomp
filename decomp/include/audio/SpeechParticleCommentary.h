#ifndef DSF_SPIKE_SPEECH_PARTICLE_COMMENTARY_H
#define DSF_SPIKE_SPEECH_PARTICLE_COMMENTARY_H

#define _HAS_EXCEPTIONS 0
#include "common/dsf_base.h"
#include "audio/AudioEmitterPtr.h"
#include "audio/CommentaryEvent.h"
#include "audio/SpeechManager.h"
#include "audio/AudioEmitter.h"
#include "audio/ParticleSoundEmitter.h"
#include "fx/ParticleRenderDesc.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <algorithm>
#include <iterator>
#include <intrin.h>

// =========================================================================
// Wwise / AK types and externals
// =========================================================================

typedef int32_t  AkInt32;
typedef int32_t  AKRESULT;

struct AkExternalSourceInfo;
typedef void (__cdecl *AkCallbackFunc)(int32_t, void *);

namespace AK {
namespace SoundEngine {
    extern AkUniqueID __cdecl GetIDFromString(const char *in_pszString);
    extern AKRESULT __cdecl RegisterGameObj(AkGameObjectID in_gameObjectID);
    extern AKRESULT __cdecl RegisterGameObj(AkGameObjectID in_gameObjectID, const char *in_pszObjName);
    extern AKRESULT __cdecl UnregisterGameObj(AkGameObjectID in_gameObjectID);
    extern void __cdecl CancelEventCallbackCookie(void *in_pCookie);
    extern void __cdecl StopPlayingID(AkPlayingID in_playingID);
    extern AkPlayingID __cdecl PostEvent(
        AkUniqueID in_eventID,
        AkGameObjectID in_gameObjectID,
        AkUInt32 in_uFlags,
        AkCallbackFunc in_pfnCallback,
        void *in_pCookie,
        AkUInt32 in_cExternals,
        AkExternalSourceInfo *in_pExternalSources
    );
}
}

// =========================================================================
// Common helpers & external C functions
// =========================================================================

extern int32_t __cdecl Game_Snprintf(char *dst, size_t dstSize, const char *fmt, ...);
extern void __cdecl AudioVoiceStream_SetCallbacks(void *executeCb, void *formatCb, void *cookie);
extern void __cdecl AudioVoiceStream_ExecuteCallback();
extern void __cdecl AudioVoiceStream_FormatCallback();
extern void __cdecl SpeechChannel_WwiseCallback(int32_t callbackType, void *callbackInfo);
extern void __cdecl ParticleSoundEmitter_StopCallback(int32_t callbackType, void *callbackInfo);

extern void __cdecl Vec4_InitUnitX(Vec4f *out);
extern void __cdecl Vec4_MakeZero(Vec4f *out);

// =========================================================================
// AudioEmitter & AudioManager & Engine Services
// =========================================================================

class AudioManager {
public:
    void   *m_vftable;            // +0x00
    uint8_t m_pad04[0x98];        // +0x04..+0x9B
    bool8_t m_pipSpeechFlags[2];  // +0x9C..+0x9D
    uint8_t m_pad9E[2];

    void UpdatePipSpeechRtpc();
    AudioEmitterPtr CreateEmitter(const char *debugName);
    void ReleaseEmitter(AudioEmitter **emitterPtr);
};

class ScheduledTask;

class FrameScheduler {
public:
    void RegisterTask(ScheduledTask *task, float rateHz);
    void UnregisterTask(ScheduledTask *task);
    void RegisterTask(FrameSchedulerTaskBase *task, float priority);
    void UnregisterTask(FrameSchedulerTaskBase *task);
};

class SubtitleManager {
public:
    void Initialize();
    void Shutdown();
    void ClearCompletionCallback(SpeechChannel *channel);
    void Update();
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
    void SetPaused(bool paused);
    void Render(void *renderCtx);
};

struct ParticleSystemDesc {
    uint8_t            m_pad00[0x80];       // +0x000..+0x07F
    Vec4Union          m_worldPos;          // +0x080..+0x08F
    uint8_t            m_pad90[0x210];      // +0x090..+0x29F
    ParticleRenderDesc render;              // +0x2A0..+0x46F
    int32_t            solver_type;         // +0x470
    uint32_t           enable_collisions;   // +0x474
    uint32_t           extra_478;           // +0x478
    AkUniqueID         m_startSoundEventId; // +0x47C
    AkUniqueID         m_stopSoundEventId;  // +0x480
    uint8_t            m_pad484[0x0C];      // +0x484..+0x48F
};

struct ParticleHandle {
    uint32_t m_id;
};

class ParticleSystemManager {
public:
    bool IsSystemActive(uint32_t handle);
    ParticleSystemDesc GetSystemDesc(uint32_t handle);
    bool IsSystemActiveHandle(ParticleHandle handle);
    ParticleSystemDesc GetSystemDescHandle(ParticleHandle handle);
};

#include "common/ServiceSlotRef.h"

struct EngineDirectory {
    uint8_t                         m_pad00[0x2C];            // +0x000..+0x02B
    FrameScheduler                 *m_frameScheduler;         // +0x02C
    uint8_t                         m_pad30[0x20];            // +0x030..+0x04F
    AudioManager * volatile         m_audioManager;           // +0x050
    uint8_t                         m_pad54[0x194];           // +0x054..+0x1E7
    SubtitleManager                *m_subtitleManager;        // +0x1E8
    uint8_t                         m_pad1EC[0x110];          // +0x1EC..+0x2FB
    ParticleSystemManager          *m_particleSystemManager;  // +0x2FC
};

extern EngineDirectory *g_EngineSingleton;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static inline EngineDirectory *GetEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

static inline ServiceSlotRef<AudioManager> GetAudioManagerRef() {
    ServiceSlotRef<AudioManager> ref;
    ref.ptr = GetEngine()->m_audioManager;
    return ref;
}

static inline ServiceSlotRef<ParticleSystemManager> GetParticleSystemManagerRef() {
    ServiceSlotRef<ParticleSystemManager> ref;
    ref.ptr = GetEngine()->m_particleSystemManager;
    return ref;
}

// =========================================================================
// 1. OneShotSoundManager & OneShotSoundPool
// =========================================================================

struct OneShotSoundEntry {
    AudioEmitter *m_emitter;   // +0x00
    AkPlayingID   m_playingId; // +0x04
    uint32_t      m_category;  // +0x08
};

struct OneShotSoundPool13 {
    IntrusiveNode<OneShotSoundEntry>        *m_poolFreeHead; // +0x000
    uint32_t                                 m_freeCount;    // +0x004
    uint32_t                                 m_activeCount;  // +0x008
    IntrusiveNode<OneShotSoundEntry>         m_nodes[13];    // +0x00C..+0x10F
    IntrusiveListSentinel<OneShotSoundEntry> m_sentinel;     // +0x110..+0x117

    OneShotSoundPool13() {
        m_freeCount = 0;
        m_activeCount = 0;
        m_poolFreeHead = &m_nodes[0];
        IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    IntrusiveNode<OneShotSoundEntry> *AllocNode(const OneShotSoundEntry &entry);
    void PopBack();
    void PushBack(const OneShotSoundEntry &entry);
};

struct OneShotSoundPool4 {
    IntrusiveNode<OneShotSoundEntry>        *m_poolFreeHead; // +0x000
    uint32_t                                 m_freeCount;    // +0x004
    uint32_t                                 m_activeCount;  // +0x008
    IntrusiveNode<OneShotSoundEntry>         m_nodes[4];     // +0x00C..+0x05B
    IntrusiveListSentinel<OneShotSoundEntry> m_sentinel;     // +0x05C..+0x063

    OneShotSoundPool4() {
        m_poolFreeHead = &m_nodes[0];
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<OneShotSoundEntry> *end = reinterpret_cast<IntrusiveNode<OneShotSoundEntry> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }
};

struct ZeroInitFlag {
    bool8_t m_value;
    ZeroInitFlag() : m_value(0) {}
    operator bool8_t() const { return m_value; }
};

class OneShotSoundManager : public FrameSchedulerTaskBase {
public:
    ZeroInitFlag       m_initialized;         // +0x028
    uint8_t            m_pad29[3];            // +0x029..+0x02B
    AudioEmitter      *m_player2dEmitters[2]; // +0x02C..+0x033
    AudioEmitter      *m_guiEmitter;          // +0x034
    AudioEmitter      *m_motionEmitters[2];   // +0x038..+0x03F
    uint8_t            m_pad40[0x40];         // +0x040..+0x07F
    OneShotSoundPool13 m_activeSounds;        // +0x080..+0x197
    OneShotSoundPool4  m_auxSounds;           // +0x198..+0x1FB
    uint8_t            m_pad1FC[0x0C];        // +0x1FC..+0x207 (PC 1.04 0x0072ED20: new(0x208))

    OneShotSoundManager();
    virtual ~OneShotSoundManager() {}

    AkPlayingID PlayMotionByEventId(AkUniqueID eventId, int32_t playerIndex, bool8_t preventDuplicate);
    AkPlayingID PlayAtPositionByEventId(AkUniqueID eventId, const Vec4f *pos, const Vec4f *front, const Vec4f *vel, uint32_t category, bool8_t preventDuplicate);

    AkPlayingID PlayGUI(const char *eventName, bool8_t preventDuplicate);
    AkPlayingID PlayUIOrCountdownByEventId(AkUniqueID eventId, bool8_t preventDuplicate);
    AkPlayingID PlayMotionByName(const char *eventName, int32_t playerIndex, bool8_t preventDuplicate);
    AkPlayingID PlayUIOrCountdown(const char *eventName, bool8_t preventDuplicate);
    AkPlayingID PlayAtPosition(const char *eventName, const Vec4f *pos, const Vec4f *front, const Vec4f *vel, uint32_t category, bool8_t preventDuplicate);
};

// =========================================================================
// 3. VoiceAudioStream
// =========================================================================

class VoiceAudioStream {
public:
    bool8_t        m_initialized;           // +0x00000
    uint8_t        m_pad01[3];              // +0x00001..+0x00003
    uint32_t       m_gameObjId;             // +0x00004
    uint32_t       m_playingId;             // +0x00008
    uint8_t        m_pcmRingBuffer[0x18000];// +0x0000C..+0x1800B
    uint32_t       m_writeIndex;            // +0x1800C
    uint32_t       m_readIndex;             // +0x18010
    int32_t        m_availableWriteSamples; // +0x18014

    ~VoiceAudioStream();
    void Initialize();
    void Shutdown();
    void Stop();
    void Start();
};

extern VoiceAudioStream *g_VoiceAudioStream;

// =========================================================================
// 4. ParticleSoundEmitter / ParticleSoundManager & STL Sort Helpers
// =========================================================================

struct ParticleSoundIter {
    typedef std::random_access_iterator_tag iterator_category;
    typedef ParticleSoundEmitter value_type;
    typedef ptrdiff_t difference_type;
    typedef ParticleSoundEmitter *pointer;
    typedef ParticleSoundEmitter &reference;

    ParticleSoundEmitter *m_ptr;

    ParticleSoundEmitter &operator*() const { return *m_ptr; }
    ParticleSoundEmitter *operator->() const { return m_ptr; }
    ParticleSoundEmitter &operator[](ptrdiff_t n) const { return m_ptr[n]; }

    ParticleSoundIter &operator++() { ++m_ptr; return *this; }
    ParticleSoundIter &operator--() { --m_ptr; return *this; }
    ParticleSoundIter &operator+=(ptrdiff_t n) { m_ptr += n; return *this; }
    ParticleSoundIter operator+(ptrdiff_t n) const {
        ParticleSoundIter tmp = *this;
        return (tmp += n);
    }
    ParticleSoundIter &operator-=(ptrdiff_t n) { m_ptr -= n; return *this; }
    ParticleSoundIter operator-(ptrdiff_t n) const {
        ParticleSoundIter tmp = *this;
        return (tmp -= n);
    }
    ptrdiff_t operator-(const ParticleSoundIter &rhs) const {
        return m_ptr - rhs.m_ptr;
    }

    bool operator==(const ParticleSoundIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const ParticleSoundIter &rhs) const { return m_ptr != rhs.m_ptr; }
    bool operator<(const ParticleSoundIter &rhs) const { return m_ptr < rhs.m_ptr; }
};

struct ParticleSoundVector {
    ParticleSoundEmitter m_data[16]; // +0x000..+0x1FF
    uint32_t             m_count;    // +0x200

    ParticleSoundEmitter *Begin() { return m_data; }
    ParticleSoundEmitter *End() { return m_data + m_count; }
    ParticleSoundEmitter &Back() { return m_data[m_count - 1]; }

    void PushBack(const ParticleSoundEmitter &val) {
        ParticleSoundEmitter *slot = m_data + m_count;
        if (slot != 0) {
            *slot = val;
        }
        ++m_count;
    }
};

class ParticleSoundManager {
public:
    uint8_t             m_pad00[0x0C]; // +0x000..+0x00B
    ParticleSoundVector m_emitters;    // +0x00C..+0x20F

    void UpdateEmitterPosition(uint32_t handle, const Vec4Union *pos);
    void RegisterParticle(ParticleHandle handle);
    void UnregisterParticle(uint32_t handle);
};

typedef bool (__cdecl *ParticleSoundPredFn)(const ParticleSoundEmitter &);

extern void __cdecl StdSort_ParticleSound_PushHeap(
    ParticleSoundIter first,
    ptrdiff_t hole,
    ptrdiff_t top,
    ParticleSoundEmitter val,
    ParticleSoundDistanceLess pred);

// VC9 <algorithm> overload used by std::pop_heap with a predicate.
namespace std {
    template<class RanIt, class Diff, class Value, class Pred>
    inline void _Adjust_heap(RanIt, Diff, Diff, Value, Pred);
}

template <>
void __cdecl std::_Adjust_heap(
    ParticleSoundIter first,
    ptrdiff_t hole,
    ptrdiff_t bottom,
    ParticleSoundEmitter val,
    ParticleSoundDistanceLess pred);

extern ParticleSoundIter __cdecl StdCopyBackward_ParticleSound_Ext(
    ParticleSoundIter first,
    ParticleSoundIter last,
    ParticleSoundIter dest,
    std::forward_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag);

#define DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(cond, name) typedef char dsf_speech_particle_comm_sa_##name[(cond) ? 1 : -1]
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(AudioManager, m_pipSpeechFlags) == 0x9C, AudioManager_m_pipSpeechFlags);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(ParticleSystemDesc) == 0x490, ParticleSystemDesc_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSystemDesc, m_worldPos) == 0x80, ParticleSystemDesc_m_worldPos);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSystemDesc, render) == 0x2A0, ParticleSystemDesc_render);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSystemDesc, solver_type) == 0x470, ParticleSystemDesc_solver_type);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSystemDesc, m_startSoundEventId) == 0x47C, ParticleSystemDesc_m_startSoundEventId);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSystemDesc, m_stopSoundEventId) == 0x480, ParticleSystemDesc_m_stopSoundEventId);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(EngineDirectory, m_frameScheduler) == 0x2C, EngineDirectory_m_frameScheduler);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(EngineDirectory, m_audioManager) == 0x50, EngineDirectory_m_audioManager);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(EngineDirectory, m_subtitleManager) == 0x1E8, EngineDirectory_m_subtitleManager);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(EngineDirectory, m_particleSystemManager) == 0x2FC, EngineDirectory_m_particleSystemManager);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(OneShotSoundPool13) == 0x118, OneShotSoundPool13_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(OneShotSoundPool13, m_nodes) == 0x0C, OneShotSoundPool13_m_nodes);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(OneShotSoundPool13, m_sentinel) == 0x110, OneShotSoundPool13_m_sentinel);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(OneShotSoundPool4) == 0x64, OneShotSoundPool4_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(OneShotSoundPool4, m_nodes) == 0x0C, OneShotSoundPool4_m_nodes);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(OneShotSoundPool4, m_sentinel) == 0x5C, OneShotSoundPool4_m_sentinel);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(VoiceAudioStream) == 0x18018, VoiceAudioStream_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(VoiceAudioStream, m_gameObjId) == 0x04, VoiceAudioStream_m_gameObjId);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(VoiceAudioStream, m_playingId) == 0x08, VoiceAudioStream_m_playingId);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(VoiceAudioStream, m_pcmRingBuffer) == 0x0C, VoiceAudioStream_m_pcmRingBuffer);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(VoiceAudioStream, m_writeIndex) == 0x1800C, VoiceAudioStream_m_writeIndex);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(VoiceAudioStream, m_availableWriteSamples) == 0x18014, VoiceAudioStream_m_availableWriteSamples);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(ParticleSoundVector) == 0x204, ParticleSoundVector_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSoundVector, m_data) == 0, ParticleSoundVector_m_data);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSoundVector, m_count) == 0x200, ParticleSoundVector_m_count);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(ParticleSoundManager) == 0x210, ParticleSoundManager_size);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(offsetof(ParticleSoundManager, m_emitters) == 0x0C, ParticleSoundManager_m_emitters);
DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT(sizeof(OneShotSoundManager) == 0x208, OneShotSoundManager_size);
#undef DSF_SPEECH_PARTICLE_COMM_STATIC_ASSERT

#endif // DSF_SPIKE_SPEECH_PARTICLE_COMMENTARY_H
