#ifndef DSF_SPIKE_AUDIO_SUBSYSTEMS_H
#define DSF_SPIKE_AUDIO_SUBSYSTEMS_H

#include "common/LoadingPump.h"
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

#include "common/Vec4fInit.h"

#include "audio/AkTypes.h"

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
    extern AKRESULT __cdecl RegisterGameObj(AkGameObjectID in_gameObjectID, const char *in_pszObjName);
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

#include "common/PlatformHost.h"

struct PadBinding {
    uint32_t m_deviceType;     // +0x00
    int32_t  m_controllerPort; // +0x04
};

class InputManager {
public:
    void **m_vftable; // +0x00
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
    virtual void LoadFromChunk(ChunkReader *reader, int32_t entryIndex) {}
    ~ChunkResourceBase();
};

class SoundChunkResource : public ChunkResourceBase {
public:
    void    *m_dataPtr;  // +0x04
    uint32_t m_dataSize; // +0x08

    SoundChunkResource();
    virtual void LoadFromChunk(ChunkReader *reader, int32_t entryIndex);
};

class ChunkSoundBank : public ChunkResourceBase {
public:
    void    *m_dataPtr;         // +0x04
    uint32_t m_dataSize;        // +0x08
    AkBankID m_wwiseBankId;     // +0x0C
    void    *m_ownedAlignedBuf; // +0x10
    uint32_t m_loadState;       // +0x14

    ChunkSoundBank();
    bool IsLoaded() const { return m_loadState == 4 && m_wwiseBankId != 0; }
    bool LoadIntoWwise();
    bool UnloadFromWwise();
    virtual void LoadFromChunk(ChunkReader *reader, int32_t entryIndex);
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

#define DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(cond, name) typedef char dsf_audio_subsystems_sa_##name[(cond) ? 1 : -1]
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(sizeof(AkListenerPosition) == 0x24, AkListenerPosition_size);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(AkListenerPosition, orientationFront) == 0, AkListenerPosition_orientationFront);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(AkListenerPosition, orientationTop) == 0x0C, AkListenerPosition_orientationTop);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(AkListenerPosition, position) == 0x18, AkListenerPosition_position);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_platformHost) == 0x1C, EngineDirectory_m_platformHost);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_audioManager) == 0x50, EngineDirectory_m_audioManager);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_soundBankManager) == 0x5C, EngineDirectory_m_soundBankManager);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_wwiseMotionManager) == 0x64, EngineDirectory_m_wwiseMotionManager);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_inputMgr) == 0x68, EngineDirectory_m_inputMgr);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(EngineDirectory, m_profileManager) == 0x36C, EngineDirectory_m_profileManager);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(ChunkReader, m_sourceType) == 0x04, ChunkReader_m_sourceType);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(ChunkReader, m_parent) == 0x5604, ChunkReader_m_parent);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(sizeof(ChunkSoundBank) == 0x18, ChunkSoundBank_size);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(sizeof(SoundBankEntry) == 0x14, SoundBankEntry_size);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(SoundBankEntry, m_bankId) == 0, SoundBankEntry_m_bankId);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(SoundBankEntry, m_state) == 0x04, SoundBankEntry_m_state);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(SoundBankEntry, m_category) == 0x08, SoundBankEntry_m_category);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(SoundBankEntry, m_callback) == 0x0C, SoundBankEntry_m_callback);
DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT(offsetof(SoundBankEntry, m_cookie) == 0x10, SoundBankEntry_m_cookie);
#undef DSF_AUDIO_SUBSYSTEMS_STATIC_ASSERT

struct VehicleBankEntry {
    uint8_t pad00[4];
    int32_t kind;
    int32_t vehicle_model_id;
    ChunkSoundBank bank;
    SoundChunkResource granular;
};

struct VehicleBankLink {
    VehicleBankLink *prev;
    VehicleBankLink *next;
};

struct VehicleBankNode : VehicleBankLink {
    VehicleBankEntry *entry;
};

class VehicleSoundBankProvider {
public:
    uint8_t pad00[0x238];
    VehicleBankLink sentinel;

    SoundChunkResource *FindGranularBank(int32_t id) const;
    bool IsVehicleBankLoaded(int32_t id) const;
};

DSF_LAYOUT_ASSERT(offsetof(VehicleBankEntry, kind) == 4, vehicle_bank_kind);
DSF_LAYOUT_ASSERT(offsetof(VehicleBankEntry, vehicle_model_id) == 8, vehicle_bank_model);
DSF_LAYOUT_ASSERT(offsetof(VehicleBankEntry, bank) == 0xC, vehicle_bank_chunk);
DSF_LAYOUT_ASSERT(offsetof(VehicleBankEntry, granular) == 0x24, vehicle_bank_granular);
DSF_LAYOUT_ASSERT(offsetof(VehicleBankNode, entry) == 8, vehicle_bank_entry);
DSF_LAYOUT_ASSERT(offsetof(VehicleSoundBankProvider, sentinel) == 0x238, vehicle_bank_head);

DSF_LAYOUT_ASSERT(sizeof(VehicleBankLink) == 8, vehicle_bank_link_size);

#endif // DSF_SPIKE_AUDIO_SUBSYSTEMS_H
