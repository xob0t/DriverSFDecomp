#ifndef DSF_AUDIO_EMITTER_H
#define DSF_AUDIO_EMITTER_H

#include "dsf_decomp.h"
#include <stddef.h>
#include <string.h>
#include "audio/AudioEmitterCallback.h"

typedef uint32_t AkUInt32;
typedef uint32_t AkUniqueID;
typedef uint32_t AkSwitchGroupID;
typedef uint32_t AkSwitchStateID;
typedef uint32_t AkTriggerID;
typedef uint32_t AkRtpcID;
typedef float    AkRtpcValue;
typedef uint32_t AkGameObjectID;
typedef uint32_t AkPlayingID;

struct AkEnvironmentValue;
struct AkEventCallbackInfo;

struct AudioEmitterCallbackPayload {
    int32_t type;
    AkEventCallbackInfo *info;
};
typedef char audio_callback_payload_size[sizeof(AudioEmitterCallbackPayload) == 8 ? 1 : -1];
typedef char audio_callback_payload_info[offsetof(AudioEmitterCallbackPayload, info) == 4 ? 1 : -1];

struct AudioPlayingEvent {
    AkUniqueID               m_eventId;   // +0x00
    AkPlayingID              m_playingId; // +0x04
    AudioEmitterUserCallback m_callback;  // +0x08
    void                    *m_cookie;    // +0x0C
    uint32_t                 m_state;     // +0x10

    AudioPlayingEvent()
        : m_eventId(0), m_callback(0), m_cookie(0) {}
};

struct AudioPlayingEventIter {
    AudioPlayingEvent *m_ptr;
};

struct AudioPlayingEventArray {
    uint8_t  m_storage[16 * sizeof(AudioPlayingEvent)]; // +0x000..+0x13F
    uint32_t m_count;                                   // +0x140

    AudioPlayingEventArray() {}
    AudioPlayingEventArray(const AudioPlayingEventArray &rhs) {
        uint32_t count = rhs.m_count;
        m_count = count;
        const AudioPlayingEvent *begin = rhs.Begin();
        const AudioPlayingEvent *end = begin + count;
        if (begin != end) {
            memcpy(m_storage, begin, reinterpret_cast<const char *>(end) - reinterpret_cast<const char *>(begin));
        }
    }

    inline AudioPlayingEvent *Begin() {
        return reinterpret_cast<AudioPlayingEvent *>(m_storage);
    }
    inline AudioPlayingEvent *End() {
        return reinterpret_cast<AudioPlayingEvent *>(m_storage) + m_count;
    }
    inline const AudioPlayingEvent *Begin() const {
        return reinterpret_cast<const AudioPlayingEvent *>(m_storage);
    }
    inline const AudioPlayingEvent *End() const {
        return reinterpret_cast<const AudioPlayingEvent *>(m_storage) + m_count;
    }

    inline void PushBack(const AudioPlayingEvent &val);
    inline AudioPlayingEvent *FindByPlayingId(AkPlayingID playingId);
    AudioPlayingEventIter Erase(AudioPlayingEventIter iter);
};

struct AudioEmitter {
    AkGameObjectID         m_gameObjId;      // +0x000
    bool8_t                m_dopplerEnabled; // +0x004
    uint8_t                m_pad05[3];       // +0x005
    Vec4f                  m_velocity;       // +0x008
    Vec4f                  m_position;       // +0x018
    bool8_t                m_pendingDestroy; // +0x028
    uint8_t                m_pad29[3];       // +0x029
    AudioPlayingEventArray m_activeEvents;   // +0x02C..+0x16F

    AudioEmitter();
    AudioEmitter(const AudioEmitter &rhs);

    bool SetSwitch(AkSwitchGroupID switchGroup, AkSwitchStateID switchState);
    bool SetRTPC(AkRtpcID rtpcId, AkRtpcValue value);
    bool PostTrigger(AkTriggerID triggerId);
    void StopAll();
    void StopPlayingID(AkPlayingID playingId);
    void Unregister();
    void SetDopplerEnabled(bool8_t enabled);
    void SetAttenuationScalingFactor(float factor);
    void SetActiveListeners(uint32_t mask);
    void Register(const char *debugName);
    bool HasActiveEvents() const;
    void ClearEventCallbacks();
    void SetEnvironments(AkEnvironmentValue *envs, uint32_t count);
    ~AudioEmitter();
    void UpdateDopplerAndSpeedRTPCs(const Vec4f *listenerVel, const Vec4f *listenerPos);
    void UpdateListenerDistanceAndDoppler(const Vec4f *listenerVel, const Vec4f *listenerPos);
    bool IsPlayingEventId(AkUniqueID eventId) const;
    bool IsPlayingID(AkPlayingID playingId) const;
    void OnWwiseEventCallback(int32_t callbackType, AkEventCallbackInfo *callbackInfo);
    AkPlayingID PostEvent(AkUniqueID eventId, AudioEmitterUserCallback callback, void *cookie, AkUInt32 flags);
    AkPlayingID PostEventSimple(AkUniqueID eventId);
    void SetTransform(const Vec4f *pos, const Vec4f *front, const Vec4f *vel, uint32_t mask);
    float GetSquaredDistanceToListener0() const;
};

#define EMITTER_STATIC_ASSERT(cond, name) typedef char assert_emitter_##name[(cond) ? 1 : -1]
EMITTER_STATIC_ASSERT(sizeof(AudioPlayingEvent) == 0x14, event_size);
EMITTER_STATIC_ASSERT(offsetof(AudioPlayingEventArray, m_count) == 0x140, count);
EMITTER_STATIC_ASSERT(sizeof(AudioPlayingEventArray) == 0x144, array_size);
EMITTER_STATIC_ASSERT(offsetof(AudioEmitter, m_activeEvents) == 0x2C, events);
EMITTER_STATIC_ASSERT(sizeof(AudioEmitter) == 0x170, size);
#undef EMITTER_STATIC_ASSERT

#endif
