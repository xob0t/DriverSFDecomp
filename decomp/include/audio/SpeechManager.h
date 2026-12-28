#ifndef DSF_AUDIO_SPEECH_MANAGER_H
#define DSF_AUDIO_SPEECH_MANAGER_H

#include <stddef.h>
#include "common/dsf_integer_types.h"
#include "audio/ParticleSoundEmitter.h" // AkPlayingID

typedef uint32_t AkUniqueID;
typedef uint32_t AkGameObjectID;

extern void *g_lua_State;
extern void __cdecl LuaCallback_InvokeInt(void *luaState, int32_t cbRef, uint32_t arg);
extern void __cdecl LuaCallback_ReleaseRef(void *luaState, int32_t cbRef);

// =========================================================================
// IntrusiveTaskLink & FrameSchedulerTaskBase
// =========================================================================

struct IntrusiveTaskLink {
    IntrusiveTaskLink *prev;
    IntrusiveTaskLink *next;

    IntrusiveTaskLink() {
        next = this;
        prev = this;
    }
};

class __declspec(novtable) CommonInterfaceBase {
public:
    virtual ~CommonInterfaceBase() {}
};

class __declspec(novtable) FrameSchedulerTaskBase : public CommonInterfaceBase {
public:
    IntrusiveTaskLink m_taskLink;      // +0x04..+0x0B
    uint8_t           m_basePad[0x1C]; // +0x0C..+0x27
};

// =========================================================================
// SpeechChannel & SpeechManager
// =========================================================================

typedef void (__cdecl *SubtitleMarkerCallbackFn)(bool8_t flag, uint32_t subtitleId, float duration, void *userData);

struct SpeechLuaCallback {
    int32_t  m_ref; // +0x00
    uint32_t m_arg; // +0x04

    __forceinline void InvokeAndClear() {
        int32_t cbRef = m_ref;
        if (cbRef != -1) {
            uint32_t cbArg = m_arg;
            m_ref = -1;
            m_arg = 0;
            LuaCallback_InvokeInt(g_lua_State, cbRef, cbArg);
            LuaCallback_ReleaseRef(g_lua_State, cbRef);
        }
    }
};

struct SpeechChannel {
    AkUniqueID        m_eventId;          // +0x00
    AkPlayingID       m_playingId;        // +0x04
    AkGameObjectID    m_gameObjId;        // +0x08
    int32_t           m_state;            // +0x0C
    SpeechLuaCallback m_luaCb;            // +0x10..+0x17
    bool8_t           m_cbPending;        // +0x18
    uint8_t           m_pad19[3];         // +0x19..+0x1B
    uint32_t          m_subtitleId;       // +0x1C
    bool8_t           m_subtitlePending;  // +0x20
    bool8_t           m_subtitleFlag;     // +0x21
    uint8_t           m_pad22[2];         // +0x22..+0x23
    float             m_subtitleDuration; // +0x24

    SpeechChannel() {
        m_eventId = 0;
        m_playingId = 0;
        m_gameObjId = 0xFFFFFFFFu;
        m_state = 0;
        m_luaCb.m_ref = -1;
        m_luaCb.m_arg = 0;
        m_cbPending = 0;
        m_subtitleId = 0;
        m_subtitleFlag = 0;
        m_subtitlePending = 0;
        m_subtitleDuration = 0.0f;
    }

    void Reset();
    void ParseSubtitleIdFromMarker(const char *marker);
    __declspec(noinline) void StopOrCancel();
};

class SpeechManager : public FrameSchedulerTaskBase {
public:
    int32_t                  m_nextChannelIndex;       // +0x28
    AkGameObjectID           m_gameObjIds[2];          // +0x2C..+0x33
    SpeechChannel            m_channels[2];            // +0x34..+0x83
    bool8_t                  m_isStopped;              // +0x84
    uint8_t                  m_pad85[3];               // +0x85..+0x87
    SubtitleMarkerCallbackFn m_subtitleMarkerCb;       // +0x88
    void                    *m_subtitleMarkerUserData; // +0x8C

    SpeechManager();
    virtual ~SpeechManager() {}

    void SetSubtitleCallback(SubtitleMarkerCallbackFn cb, void *userData);
    bool IsPlaying();
    SpeechChannel *GetActiveChannel();
    void Initialize();
    void Shutdown();
    __declspec(noinline) void PostChannelEvent(SpeechChannel *channel);
    void Stop();
    void Update();
    int32_t PlayByEventId(AkUniqueID eventId, int32_t a, int32_t b, int32_t c);
    int32_t Play(const char *eventName, int32_t a, int32_t b, int32_t c);
};

#define SPEECH_STATIC_ASSERT(cond, name) typedef char assert_speech_##name[(cond) ? 1 : -1]
SPEECH_STATIC_ASSERT(offsetof(SpeechChannel, m_state) == 0x0C, state);
SPEECH_STATIC_ASSERT(sizeof(SpeechChannel) == 0x28, stride);
SPEECH_STATIC_ASSERT(sizeof(SpeechManager) == 0x90, manager);
#undef SPEECH_STATIC_ASSERT

#endif // DSF_AUDIO_SPEECH_MANAGER_H
