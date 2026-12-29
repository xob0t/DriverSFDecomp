#ifndef DSF_SPIKE_AUDIO_SUBSYSTEMS_H
#define DSF_SPIKE_AUDIO_SUBSYSTEMS_H

#include "dsf_decomp.h"
#include "profile/ProfileManagerRecord.h"
#include "audio/ChunkSoundBankPtr.h"
#include "audio/AudioEmitter.h"
#include "audio/AudioManagerService.h"
#include "audio/WwiseMotionManager.h"
#include <stddef.h>
#include <math.h>
#include <new>

typedef int32_t  AkInt32;
typedef uint32_t AkBankID;
typedef int32_t  AKRESULT;
typedef uint32_t AkBankContent;

struct AkExternalSourceInfo;

typedef void (__cdecl *AkCallbackFunc)(int32_t, void *);
typedef void (__cdecl *AkBankCallbackFunc)(AkBankID, AKRESULT, int32_t, void *);
typedef void (__cdecl *SoundBankUserCallback)(AkBankID, bool, void *);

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

class SoundBankManager;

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

inline void AudioPlayingEventArray::PushBack(const AudioPlayingEvent &val) {
    AudioPlayingEvent *slot = End();
    if (slot != 0) {
        new (slot) AudioPlayingEvent(val);
    }
    ++m_count;
}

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

#endif // DSF_SPIKE_AUDIO_SUBSYSTEMS_H
