#ifndef DSF_SPIKE_AUDIO_SUBSYSTEMS_H
#define DSF_SPIKE_AUDIO_SUBSYSTEMS_H

#include "dsf_decomp.h"
#include "audio/ChunkSoundBankPtr.h"
#include "audio/AudioEmitterCallback.h"
#include <stddef.h>
#include <math.h>

typedef uint32_t AkUInt32;
typedef int32_t  AkInt32;
typedef uint32_t AkUniqueID;
typedef uint32_t AkBankID;
typedef uint32_t AkSwitchGroupID;
typedef uint32_t AkSwitchStateID;
typedef uint32_t AkTriggerID;
typedef uint32_t AkRtpcID;
typedef float    AkRtpcValue;
typedef uint32_t AkGameObjectID;
typedef uint32_t AkPlayingID;
typedef int32_t  AKRESULT;
typedef uint32_t AkBankContent;

struct AkExternalSourceInfo;
struct AkEnvironmentValue;

typedef void (__cdecl *AkCallbackFunc)(int32_t, void *);
typedef void (__cdecl *AkBankCallbackFunc)(AkBankID, AKRESULT, int32_t, void *);
typedef void (__cdecl *SoundBankUserCallback)(AkBankID, bool, void *);

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

enum AkResultEnum {
    AK_NotImplemented = 0,
    AK_Success = 1,
    AK_Fail = 2
};

inline float MinFloat(float a, float b) {
    return (a > b) ? b : a;
}

inline float MaxFloat(float a, float b) {
    return (a < b) ? b : a;
}

inline float ClampFloat(float val, float minVal, float maxVal) {
    return MaxFloat(MinFloat(val, maxVal), minVal);
}

struct Vec4fInit : public Vec4f {
    Vec4fInit() {}
    Vec4fInit(float vx, float vy, float vz, float vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
};

struct AkVector {
    float x;
    float y;
    float z;
};

struct AkListenerPosition {
    AkVector orientationFront;
    AkVector orientationTop;
    AkVector position;
};

struct AkEventCallbackInfo {
    void          *pCookie;    // +0x00
    AkGameObjectID gameObjID;  // +0x04
    AkPlayingID    playingID;  // +0x08
    AkUniqueID     eventID;    // +0x0C
};

namespace AK {
namespace SoundEngine {
    extern AKRESULT __cdecl SetListenerPipeline(AkUInt32 in_uIndex, bool in_bAudio, bool in_bMotion);
    extern AkResultEnum __cdecl PrepareEvent(int32_t in_PreparationType, const AkUniqueID *in_pEventID, AkUInt32 in_uNumEvent);
    extern AkResultEnum __cdecl PrepareEvent(int32_t in_PreparationType, const AkUniqueID *in_pEventID, AkUInt32 in_uNumEvent, AkBankCallbackFunc in_pfnBankCallback, void *in_pCookie);
    extern AKRESULT __cdecl PrepareBank(int32_t in_PreparationType, AkBankID in_bankID, AkBankContent in_uFlags);
    extern AKRESULT __cdecl PrepareBank(int32_t in_PreparationType, AkBankID in_bankID, AkBankCallbackFunc in_pfnBankCallback, void *in_pCookie, AkBankContent in_uFlags);
    extern AKRESULT __cdecl LoadBank(const void *in_pInMemoryBankPtr, AkUInt32 in_uInMemoryBankSize, AkBankCallbackFunc in_pfnBankCallback, void *in_pCookie, AkBankID &out_bankID);
    extern AKRESULT __cdecl UnloadBank(AkBankID in_bankID, AkBankCallbackFunc in_pfnBankCallback, void *in_pCookie);
    extern AkUniqueID __cdecl GetIDFromString(const char *in_pszString);
    extern AKRESULT __cdecl SetSwitch(AkSwitchGroupID in_switchGroup, AkSwitchStateID in_switchState, AkGameObjectID in_gameObjectID);
    extern AKRESULT __cdecl SetRTPCValue(AkRtpcID in_rtpcID, AkRtpcValue in_value, AkGameObjectID in_gameObjectID);
    extern AKRESULT __cdecl PostTrigger(AkTriggerID in_triggerID, AkGameObjectID in_gameObjectID);
    extern void __cdecl StopAll(AkGameObjectID in_gameObjectID);
    extern void __cdecl StopPlayingID(AkPlayingID in_playingID);
    extern void __cdecl CancelEventCallbackCookie(void *in_pCookie);
    extern AKRESULT __cdecl UnregisterGameObj(AkGameObjectID in_gameObjectID);
    extern AKRESULT __cdecl SetAttenuationScalingFactor(AkGameObjectID in_GameObjectID, float in_fAttenuationScalingFactor);
    extern AKRESULT __cdecl SetActiveListeners(AkGameObjectID in_GameObjectID, AkUInt32 in_uListenerMask);
    extern AKRESULT __cdecl RegisterGameObj(AkGameObjectID in_gameObjectID);
    extern AKRESULT __cdecl SetGameObjectEnvironmentsValues(AkGameObjectID in_gameObjectID, AkEnvironmentValue *in_aEnvironmentValues, AkUInt32 in_uNumEnvValues);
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
namespace MotionEngine {
    extern void __cdecl RemovePlayerMotionDevice(AkUInt32 in_iPlayerID, AkUInt32 in_companyID, AkUInt32 in_deviceID);
}
}

// =========================================================================
// External engine services & helpers
// =========================================================================

extern void __cdecl AsyncSpoolJobManager_Update();
extern void __cdecl LoadingPump_TickOnce();

class PlatformHost {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot0C() = 0;
    virtual void VSlot10() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot1C() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot28() = 0;
    virtual void VSlot2C() = 0;
    virtual void VSlot30() = 0;
    virtual void VSlot34() = 0;
    virtual void VSlot38() = 0;
    virtual void VSlot3C() = 0;
    virtual void VSlot40() = 0;
    virtual void VSlot44() = 0;
    virtual void VSlot48() = 0;
    virtual void VSlot4C() = 0;
    virtual void VSlot50() = 0;
    virtual void VSlot54() = 0;
    virtual void VSlot58() = 0;
    virtual void VSlot5C() = 0;
    virtual void VSlot60() = 0;
    virtual void VSlot64() = 0;
    virtual void VSlot68() = 0;
    virtual void VSlot6C() = 0;
    virtual void VSlot70() = 0;
    virtual void VSlot74() = 0;
    virtual void VSlot78() = 0;
    virtual void VSlot7C() = 0;
    virtual void VSlot80() = 0;
    virtual void VSlot84() = 0;
    virtual bool8_t GetDefaultVibrationEnabled() = 0; // +0x88
};

struct PadBinding {
    uint32_t m_deviceType;     // +0x00
    int32_t  m_controllerPort; // +0x04
};

class InputManager {
public:
    bool GetPadBindingForUser(uint32_t userIndex, PadBinding *outBinding);
};

struct PlayerProfileSettings {
    bool8_t m_vibrationEnabled; // +0x00
    uint8_t m_pad[0x3F];        // +0x01..+0x3F
};

struct ProfileBlobView {
    uint8_t               m_head[0x28];        // +0x00
    PlayerProfileSettings m_playerSettings[2]; // +0x28..+0xA7
};

class ProfileManager {
public:
    uint8_t         m_pad00[0xA4]; // +0x00..+0xA3
    ProfileBlobView m_activeBlob;  // +0xA4
};

class AudioManager {
public:
    void *AlignedAlloc16(size_t size);
    void AlignedFree(void *ptr);
    AkListenerPosition *GetListenerPosition(int32_t index);
    AkPlayingID PostDefaultEvent(AkUniqueID eventId);
    void RemoveStreamedBank(ChunkSoundBankPtr bank);
    void AppendBank(ChunkSoundBankPtr bank);
};

class SoundBankManager;
class WwiseMotionManager;

struct EngineDirectory {
    uint8_t                  m_pad00[0x1C];       // +0x000
    PlatformHost            *m_platformHost;      // +0x01C
    uint8_t                  m_pad20[0x30];       // +0x020
    AudioManager * volatile  m_audioManager;      // +0x050
    uint8_t                  m_pad54[0x08];       // +0x054
    SoundBankManager        *m_soundBankManager;  // +0x05C
    uint8_t                  m_pad60[0x04];       // +0x060
    WwiseMotionManager      *m_wwiseMotionManager;// +0x064
    InputManager * volatile  m_inputMgr;          // +0x068
    uint8_t                  m_pad6C[0x300];      // +0x06C
    ProfileManager          *m_profileManager;    // +0x36C
};

extern EngineDirectory *g_Engine;
extern EngineDirectory * __cdecl Engine_GetSingleton();

static inline EngineDirectory *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

// =========================================================================
// WwiseMotionManager
// =========================================================================

class WwiseMotionManager {
public:
    bool8_t m_isInitialized;          // +0x00
    bool8_t m_vibrationEnabled[2];    // +0x01..+0x02
    uint8_t m_pad03;                  // +0x03
    int32_t m_deviceDetachedState[2]; // +0x04..+0x0B
    float   m_motionTimers[2];        // +0x0C..+0x13
    bool8_t m_playerSuppressed[2];    // +0x14..+0x15
    uint8_t m_pad16[2];               // +0x16..+0x17
    int32_t m_controllerPort[2];      // +0x18..+0x1F
    bool    m_isDisabled;             // +0x20
    uint8_t m_pad21[3];               // +0x21..+0x23

    WwiseMotionManager();
    ~WwiseMotionManager();

    void Shutdown();
    void Init();
    void SetPlayerVibrationEnabled(bool8_t enabled, uint8_t playerIndex);
    void Disable();
    void Enable();
};

// =========================================================================
// ChunkReader & Chunk-backed audio resources
// =========================================================================

class ChunkReader {
public:
    uint32_t     m_field00;        // +0x0000
    int32_t      m_sourceType;     // +0x0004
    uint8_t      m_pad08[0x55FC];  // +0x0008..+0x5603
    ChunkReader *m_parent;         // +0x5604

    bool RequiresAsyncCopy();
    uint32_t Size(int32_t entryIndex);
    void *Ptr(int32_t entryIndex);
    uint32_t ReadSize(int32_t entryIndex, int32_t sectorSize);
    uint32_t ReadEntry(int32_t entryIndex, void *dst, int32_t flags);
    bool Poll();
};

class ChunkResourceBase {
public:
    virtual ~ChunkResourceBase();
};

class SoundChunkResource : public ChunkResourceBase {
public:
    void    *m_dataPtr;  // +0x04
    uint32_t m_dataSize; // +0x08

    SoundChunkResource();
    void LoadFromChunk(ChunkReader *reader, int32_t entryIndex);
};

class ChunkSoundBank : public ChunkResourceBase {
public:
    void    *m_dataPtr;         // +0x04
    uint32_t m_dataSize;        // +0x08
    AkBankID m_wwiseBankId;     // +0x0C
    void    *m_ownedAlignedBuf; // +0x10
    uint32_t m_loadState;       // +0x14

    ChunkSoundBank();
    bool LoadIntoWwise();
    bool UnloadFromWwise();
    void LoadFromChunk(ChunkReader *reader, int32_t entryIndex);
    void BeginRelease();
    bool PollRelease();

    inline void *ReadOwnedAlignedBuf() const {
        return *const_cast<void * volatile *>(&m_ownedAlignedBuf);
    }
};

extern void __cdecl ChunkSoundBank_OnLoadCallback(AkBankID, AKRESULT, int32_t, void *);
extern void __cdecl ChunkSoundBank_OnUnloadCallback(AkBankID, AKRESULT, int32_t, void *);

// =========================================================================
// Wwise Prepare helpers & SoundBankManager
// =========================================================================

extern __declspec(noinline) bool __cdecl Wwise_UnprepareEvent(AkUniqueID eventId, AkBankCallbackFunc callback, void *cookie);
extern bool __cdecl Wwise_PrepareBank(AkBankID bankId, AkBankContent flags, AkBankCallbackFunc callback, void *cookie);
extern bool __cdecl Wwise_UnprepareBank(AkBankID bankId, AkBankContent flags, AkBankCallbackFunc callback, void *cookie);

extern void __cdecl SoundBank_OnLoadCallback(AkBankID bankId, AKRESULT result, int32_t memPoolId, void *cookie);
extern void __cdecl SoundBank_OnUnloadCallback(AkBankID bankId, AKRESULT result, int32_t memPoolId, void *cookie);

struct SoundBankEntry {
    AkBankID              m_bankId;   // +0x00 (node +0x08)
    uint32_t              m_state;    // +0x04 (node +0x0C)
    uint32_t              m_category; // +0x08 (node +0x10)
    SoundBankUserCallback m_callback; // +0x0C (node +0x14)
    void                 *m_cookie;   // +0x10 (node +0x18)

    inline AKRESULT UnloadFromWwise() {
        return AK::SoundEngine::UnloadBank(m_bankId, SoundBank_OnUnloadCallback, this);
    }
};

typedef FixedPoolList<SoundBankEntry, 10> SoundBankPoolList;

class SoundBankManager {
public:
    void            **m_vftable; // +0x000
    SoundBankPoolList m_banks;   // +0x004..+0x12F

    bool LoadBankAsync(AkBankID bankId, int32_t category);

    inline IntrusiveNode<SoundBankEntry> *FindBank(AkBankID bankId) {
        IntrusiveNode<SoundBankEntry> *end = reinterpret_cast<IntrusiveNode<SoundBankEntry> *>(&m_banks.sentinel);
        IntrusiveNode<SoundBankEntry> *it = m_banks.sentinel.next;
        while (it != end && bankId != it->value.m_bankId) {
            it = it->next;
        }
        return it;
    }

    bool AreStaticBanksLoaded();
    void UnloadBanksByCategory(uint32_t category);
    void WaitForStaticBanks();
    void UnloadBankById(AkBankID bankId);
    void LoadBankByName(const char *name, int32_t category);
};

// =========================================================================
// AudioEmitter
// =========================================================================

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
    AudioPlayingEventIter() {}
    AudioPlayingEventIter(AudioPlayingEvent *p) : m_ptr(p) {}
};

struct AudioPlayingEventArray {
    uint8_t  m_storage[16 * sizeof(AudioPlayingEvent)]; // +0x000..+0x13F
    uint32_t m_count;                                   // +0x140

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

    inline void PushBack(const AudioPlayingEvent &val) {
        AudioPlayingEvent *slot = End();
        if (slot != 0) {
            new (slot) AudioPlayingEvent(val);
        }
        ++m_count;
    }

    inline AudioPlayingEvent *FindByPlayingId(AkPlayingID playingId);
    AudioPlayingEventIter Erase(AudioPlayingEvent *pos);
};

inline const AudioPlayingEvent *FindPlayingEventByEventId(const AudioPlayingEvent *first, const AudioPlayingEvent *last, AkUniqueID eventId) {
    while (first != last && eventId != first->m_eventId) {
        ++first;
    }
    return first;
}

extern AudioPlayingEvent * __cdecl AudioEmitter_FindPlayingEventById(AudioPlayingEvent *first, AudioPlayingEvent *last, AkPlayingID playingId);

inline AudioPlayingEvent *AudioPlayingEventArray::FindByPlayingId(AkPlayingID playingId) {
    return AudioEmitter_FindPlayingEventById(Begin(), End(), playingId);
}
extern void __cdecl AudioEmitter_WwiseCallbackThunk(int32_t in_eType, void *in_pCallbackInfo);

extern AkEnvironmentValue *g_AudioEmitterDefaultEnvironments;
extern uint32_t            g_AudioEmitterDefaultEnvCount;
extern bool8_t             g_AudioDopplerDisabled;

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
    float GetSquaredDistanceToListener0() const;
};

#endif // DSF_SPIKE_AUDIO_SUBSYSTEMS_H
