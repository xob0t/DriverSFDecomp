#ifndef DSF_SPIKE_AUDIO_MANAGER_H
#define DSF_SPIKE_AUDIO_MANAGER_H

#include "dsf_decomp.h"
#include "common/SafeString.h"
#include "audio/ChunkSoundBankPtr.h"
#include "audio/AudioEmitterPtr.h"
#include "audio/WwiseMotionManager.h"
#include <stddef.h>
#include <string.h>
#include <malloc.h>
#include <wchar.h>

typedef uint32_t AkUInt32;
typedef int32_t  AkInt32;
typedef uint32_t AkUniqueID;
typedef uint32_t AkStateGroupID;
typedef uint32_t AkStateID;
typedef uint32_t AkRtpcID;
typedef float    AkRtpcValue;
typedef uint32_t AkGameObjectID;
typedef uint32_t AkPlayingID;
typedef int32_t  AKRESULT;

struct AkExternalSourceInfo;
struct AkEnvironmentValue;
typedef void (__cdecl *AkCallbackFunc)(int32_t, void *);

#include "audio/AkTypes.h"

namespace AK {
namespace SoundEngine {
    extern AKRESULT __cdecl ClearPreparedEvents();
    extern AKRESULT __cdecl SetState(AkStateGroupID in_stateGroup, AkStateID in_state);
    extern AKRESULT __cdecl SetRTPCValue(AkRtpcID in_rtpcID, AkRtpcValue in_value, AkGameObjectID in_gameObjectID);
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

extern "C" {
    __declspec(dllimport) int __stdcall MultiByteToWideChar(
        uint32_t CodePage,
        uint32_t dwFlags,
        const char *lpMultiByteStr,
        int cbMultiByte,
        wchar_t *lpWideCharStr,
        int cchWideChar
    );
}

extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl WwiseFileLayer_CloseFile(int32_t fileHandle);

// Placement new (standard MSVC form with null-check)
inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

#include "common/PlatformHost.h"

#include "audio/FrameSchedulerTaskBase.h"

class __declspec(novtable) SystemEventListener : public CommonInterfaceBase {
};

class __declspec(novtable) PauseMenuListener : public CommonInterfaceBase {
};

struct SystemEventListenerPtr {
    SystemEventListener *m_ptr;

    SystemEventListenerPtr() {}
    template <typename T>
    SystemEventListenerPtr(T *p) : m_ptr(p) {}
};

class IAsyncSpoolTask;
template <typename T> struct ObjectHandle;

class AsyncSpoolTaskQueue {
public:
    void EnqueueCallback(SystemEventListenerPtr listener, int32_t mode);
    void EnqueueTask(ObjectHandle<IAsyncSpoolTask> task);
};

class ProfileManager;

class Engine {
public:
    void                *m_services[7];          // +0x000..+0x01B
    PlatformHost        *m_platformHost;         // +0x01C
    AsyncSpoolTaskQueue *m_asyncSpoolTaskQueue;  // +0x020
    uint8_t              m_pad_024[0x348];       // +0x024..+0x36B
    ProfileManager      *m_profileManager;       // +0x36C
};

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

static inline Engine *GetEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

#include "audio/AudioEmitter.h"

template <typename T, int Capacity>
struct AudioPoolList {
    void                     *m_freeHead;
    uint32_t                  m_freeCount;
    uint32_t                  m_activeCount;
    uint8_t                   m_storage[Capacity * sizeof(IntrusiveNode<T>)];
    IntrusiveListSentinel<T>  m_sentinel;

    ~AudioPoolList() {
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&m_sentinel);
        for (IntrusiveNode<T> *it = m_sentinel.next; it != end; it = it->next) {
            it->value.~T();
        }
    }

    T &Back() {
        return m_sentinel.prev->value;
    }

    void Clear();
    void PushBack(const T &val);
};

// Pointer pools have live pointer slots. The sentinel contains only the links.
template <typename T, int Capacity>
struct AudioPoolList<T *, Capacity> {
    struct Node;
    struct Link {
        union {
            Link *prev;
            Node *nextFree;
        };
        Link *next;
    };
    struct Node : Link {
        T *value;
    };

    Node     *m_freeHead;
    uint32_t  m_freeCount;
    uint32_t  m_activeCount;
    Node      m_storage[Capacity];
    Link      m_sentinel;

    ~AudioPoolList() {
        typedef T *Pointer;
        for (Link *it = m_sentinel.next; it != &m_sentinel; it = it->next) {
            static_cast<Node *>(it)->value.~Pointer();
        }
    }

    T *&Back() {
        return static_cast<Node *>(m_sentinel.prev)->value;
    }

    void Clear();
    void PushBack(T * const &val);
};

class CAkFilePackageLUT {
public:
    struct StringMap {
        static void __cdecl ToLower(wchar_t *str);
    };

    void       *m_vftable;     // +0x00
    uint16_t    m_curLangID;   // +0x04
    uint16_t    m_pad06;       // +0x06
    const void *m_pLangMap;    // +0x08
    const void *m_pSoundBanks; // +0x0C
    const void *m_pStmFiles;   // +0x10

    ~CAkFilePackageLUT();
    AKRESULT Setup(const void *headerData, uint32_t headerSize);
};

class CAkFilePackage {
public:
    CAkFilePackage    *pNextItem;       // +0x04
    CAkFilePackageLUT  m_lut;           // +0x08..+0x1B
    int32_t            m_fileHandle;    // +0x1C
    uint32_t           m_packageId;     // +0x20
    int32_t            m_poolId;        // +0x24
    void              *m_pToRelease;    // +0x28
    bool8_t            m_bIsSharedPool; // +0x2C
    uint8_t            m_pad2D[3];

    virtual ~CAkFilePackage() {}
    CAkFilePackage *ScalarDeletingDtor(uint32_t flags);
    void Destroy();
};

class CAkLowLevelIOHookBase {
public:
    virtual ~CAkLowLevelIOHookBase() {}
};

class CAkIOHookBlockingBase {
public:
    virtual ~CAkIOHookBlockingBase() {}
};

class CAkFileLocationBase {
public:
    wchar_t m_szBasePath[260];            // +0x004
    wchar_t m_szBankPath[260];            // +0x20C
    wchar_t m_szAudioSrcPath[260];        // +0x414
    wchar_t m_szLangSpecificDirName[260]; // +0x61C

    virtual ~CAkFileLocationBase();
    AKRESULT SetLangSpecificDirName(const wchar_t *in_pszDirName);
};

class CAkDefaultIOHookBlocking : public CAkLowLevelIOHookBase, public CAkIOHookBlockingBase, public CAkFileLocationBase {
public:
    uint32_t m_pad82C;     // +0x82C
    uint32_t m_deviceID;   // +0x830
    bool8_t  m_bAsyncOpen; // +0x834
    uint8_t  m_pad835[3];

    virtual ~CAkDefaultIOHookBlocking();
    CAkDefaultIOHookBlocking *ScalarDeletingDtor(uint32_t flags);
};

struct AkListBarePackages {
    CAkFilePackage *m_pFirst;

    struct IteratorEx {
        CAkFilePackage *pItem;
        CAkFilePackage *pPrevItem;

        bool operator!=(const IteratorEx &in_rOp) const {
            return pItem != in_rOp.pItem;
        }
        CAkFilePackage *operator*() const {
            return pItem;
        }
    };

    IteratorEx BeginEx() {
        IteratorEx it;
        it.pItem = m_pFirst;
        it.pPrevItem = 0;
        return it;
    }

    IteratorEx End() {
        IteratorEx it;
        it.pItem = 0;
        it.pPrevItem = 0;
        return it;
    }

    void RemoveItem(CAkFilePackage *in_pItem, CAkFilePackage *in_pPrevItem) {
        if (in_pItem == m_pFirst) {
            m_pFirst = in_pItem->pNextItem;
        } else {
            in_pPrevItem->pNextItem = in_pItem->pNextItem;
        }
    }

    IteratorEx Erase(const IteratorEx &in_rIter) {
        IteratorEx returnedIt;
        returnedIt.pItem = in_rIter.pItem->pNextItem;
        returnedIt.pPrevItem = in_rIter.pPrevItem;
        RemoveItem(in_rIter.pItem, in_rIter.pPrevItem);
        return returnedIt;
    }

    void AddFirst(CAkFilePackage *in_pItem);
};

struct AkFilePackageHeader {
    uint32_t m_tag;              // +0x00 ("AKPK")
    uint32_t m_headerSize;       // +0x04
    uint32_t m_version;          // +0x08
    uint32_t m_languageMapSize;  // +0x0C
    uint32_t m_soundBanksLutSize;// +0x10
    uint32_t m_stmFilesLutSize;  // +0x14
};

// CAkFilePackageLUT defined above CAkFilePackage

class CAkFilePackageLowLevelIO : public CAkDefaultIOHookBlocking {
public:
    AkListBarePackages m_packages; // +0x838

    virtual ~CAkFilePackageLowLevelIO() {}
    CAkFilePackageLowLevelIO *ScalarDeletingDtor(uint32_t flags);

    AKRESULT SetPackageLanguage(CAkFilePackage *pkg);
    AKRESULT SetCurrentLanguage(const wchar_t *in_pszLanguageName);
    void UnloadAllFilePackages();
};

#include "common/LocalePackageManager.h"

struct MixDuckFadeRamp {
    float step;
    float target;
};

class AudioManager : public FrameSchedulerTaskBase, public PauseMenuListener, public SystemEventListener {
public:
    bool8_t              m_isWwiseInitialized;          // +0x0030
    uint8_t              m_pad31[3];                    // +0x0031
    uint32_t             m_activeListenerMask;          // +0x0034
    void                *m_platformServicePtr;          // +0x0038
    uint32_t             m_initialLocaleId;             // +0x003C
    int32_t              m_channelMuteRefcounts[3];     // +0x0040..+0x004B
    uint8_t              m_pad4C[4];                    // +0x004C
    float                m_userVolumes[4];              // +0x0050..+0x005F
    float                m_mixDuckVolumes[3];           // +0x0060..+0x006B
    uint32_t             m_pendingDuckRtpcHashes[3];    // +0x006C..+0x0077
    uint8_t              m_pad78[4];                    // +0x0078
    MixDuckFadeRamp      m_mixDuckFadeRamps[3];         // +0x007C..+0x0093
    uint8_t              m_pad94[8];                    // +0x0094..+0x009B
    bool8_t              m_pipSpeechFlags[2];           // +0x009C..+0x009D
    uint8_t              m_pad9E[2];                    // +0x009E
    Vec4f                m_defaultTransformVecs[2];     // +0x00A0..+0x00BF
    Mat44f               m_cachedListenerMatrix;        // +0x00C0..+0x00FF
    float                m_masterScale;                 // +0x0100
    CAkFilePackageLowLevelIO m_localePackageIO;         // +0x0104..+0x093F
    uint8_t              m_pad940[8];                   // +0x0940..+0x0947
    LocalePackageManager m_localePackageMgr;            // +0x0948..+0x09E3
    AkListenerPosition   m_listenerPositions[2];        // +0x09E4..+0x0A2B
    int32_t              m_filePackagesPoolId;          // +0x0A2C
    int32_t              m_prepareEventPoolId;          // +0x0A30
    int32_t              m_staticBanksPoolId;           // +0x0A34
    int32_t              m_reservedPoolIds[2];          // +0x0A38..+0x0A3F
    uint32_t             m_defaultGameObjId;            // +0x0A40
    AkEnvironmentValue  *m_cachedEnvironments;          // +0x0A44
    uint32_t             m_cachedEnvironmentCount;      // +0x0A48
    AudioPoolList<AudioEmitter *, 90>   m_deferredEmitterPool; // +0x0A4C..+0x0E97
    AudioPoolList<AudioEmitter, 90>     m_emitterPool;         // +0x0E98..+0x92DB
    AudioPoolList<ChunkSoundBank *, 50> m_streamedBankPool;    // +0x92DC..+0x9547
    bool8_t              m_soundEngineInitialized;      // +0x9548
    bool8_t              m_musicEngineInitialized;      // +0x9549
    uint8_t              m_pad954A[6];                  // +0x954A..+0x954F (PC 1.04 0x0084AF90: new(0x9550))

    virtual ~AudioManager();
    AudioManager *ScalarDeletingDtor(uint32_t flags);

    void RequestLocalePackage(int32_t chapterId, void (__cdecl *cb)(void *), void *userData);
    void RequestGlobalLocalePackage(void (__cdecl *cb)(void *), void *userData);
    void *AlignedAlloc16(size_t size);
    void AlignedFree(void *ptr);
    float GetMixDuckVolume(int32_t channel) const;
    float GetBinkSpeechVolume() const;
    float GetBinkMainVolume() const;
    void UpdatePipSpeechRtpc();
    AkListenerPosition *GetListenerPosition(int32_t index);
    bool IsChannelMuted(int32_t channel) const;
    void SetState(AkStateGroupID stateGroup, AkStateID state);
    void SetGlobalRTPC(AkRtpcID rtpcId, AkRtpcValue value);
    AkPlayingID PostDefaultEvent(AkUniqueID eventId);
    void SetLoadingScreen(bool active);
    void SetGlobalRtpc1853F633(float value);
    bool ContainsEmitter(const AudioEmitter *emitter) const;
    void FadeMixDuckToUnity(float duration);
    bool PauseAudio(AkUniqueID eventId);
    bool ResumeAudio(AkUniqueID eventId);
    void PostStopAllEvent();
    bool MuteChannel(int32_t channel);
    bool UnmuteChannel(int32_t channel);
    void SetGlobalEnvironments(AkEnvironmentValue *envs, uint32_t count);
    void SetActiveListenerMask(uint32_t mask);
    void SetListenerCount(uint32_t count);
    void RemoveStreamedBank(ChunkSoundBankPtr bank);
    void ReleaseEmitter(AudioEmitter **emitterPtr);
    void AppendBank(ChunkSoundBankPtr bank);
    void RegisterAsyncSpoolCallbacks();
    __declspec(noinline) void FormatLanguageSubdir(int32_t langId, char *outBuf);
    void ShutdownWwise();
    void SetCurrentLanguage();
    void SetMixDuckVolume(int32_t channel, float volume);
    void SetMixDuckVolumesMasked(uint32_t mask, const float *volumes);
    void SetAllMixDuckVolumes(float volume);
    AudioEmitterPtr CreateEmitter(const char *debugName);
    void GetListenerBasis(Vec4f *outPos, Vec4f *outFwd, Vec4f *outVel, int32_t listenerIdx);
};

// Wrapper helper for AudioEmitterPool_DestroyEmitter (0x0084AC20)
struct AudioEmitterPoolRef {
    AudioPoolList<AudioEmitter, 90> *m_pool;
    void DestroyEmitter(AudioEmitter *emitter);
};

#define DSF_AUDIO_MANAGER_STATIC_ASSERT(cond, name) typedef char dsf_audio_manager_sa_##name[(cond) ? 1 : -1]
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AkListenerPosition) == 0x24, AkListenerPosition_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkListenerPosition, orientationFront) == 0, AkListenerPosition_orientationFront);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkListenerPosition, orientationTop) == 12, AkListenerPosition_orientationTop);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkListenerPosition, position) == 0x18, AkListenerPosition_position);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AudioPlayingEvent) == 0x14, AudioPlayingEvent_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioPlayingEvent, m_eventId) == 0, AudioPlayingEvent_m_eventId);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioPlayingEvent, m_playingId) == 4, AudioPlayingEvent_m_playingId);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioPlayingEvent, m_state) == 0x10, AudioPlayingEvent_m_state);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AudioPlayingEventArray) == 0x144, AudioPlayingEventArray_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioPlayingEventArray, m_storage) == 0, AudioPlayingEventArray_m_storage);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioPlayingEventArray, m_count) == 0x140, AudioPlayingEventArray_m_count);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AudioEmitter) == 0x170, AudioEmitter_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioEmitter, m_gameObjId) == 0, AudioEmitter_m_gameObjId);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioEmitter, m_position) == 0x18, AudioEmitter_m_position);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AudioEmitter, m_activeEvents) == 0x2C, AudioEmitter_m_activeEvents);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(CAkFileLocationBase) == 0x824, CAkFileLocationBase_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(CAkDefaultIOHookBlocking) == 0x838, CAkDefaultIOHookBlocking_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(CAkFilePackageLowLevelIO) == 0x83C, CAkFilePackageLowLevelIO_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, AudioEngineDirectory_m_platformHost);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(Engine, m_asyncSpoolTaskQueue) == 0x20, AudioEngineDirectory_m_asyncSpoolTaskQueue);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(Engine, m_profileManager) == 0x36C, AudioEngineDirectory_m_profileManager);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(CAkFilePackage) == 0x30, CAkFilePackage_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, pNextItem) == 4, CAkFilePackage_pNextItem);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, m_fileHandle) == 0x1C, CAkFilePackage_m_fileHandle);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, m_packageId) == 0x20, CAkFilePackage_m_packageId);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, m_poolId) == 0x24, CAkFilePackage_m_poolId);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, m_pToRelease) == 0x28, CAkFilePackage_m_pToRelease);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackage, m_bIsSharedPool) == 0x2C, CAkFilePackage_m_bIsSharedPool);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AudioManager) == 0x9550, AudioManager_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(AkFilePackageHeader) == 0x18, AkFilePackageHeader_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkFilePackageHeader, m_version) == 0x08, AkFilePackageHeader_version);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkFilePackageHeader, m_languageMapSize) == 0x0C, AkFilePackageHeader_langSize);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkFilePackageHeader, m_soundBanksLutSize) == 0x10, AkFilePackageHeader_banksSize);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(AkFilePackageHeader, m_stmFilesLutSize) == 0x14, AkFilePackageHeader_stmSize);
DSF_AUDIO_MANAGER_STATIC_ASSERT(sizeof(CAkFilePackageLUT) == 0x14, CAkFilePackageLUT_size);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackageLUT, m_curLangID) == 0x04, CAkFilePackageLUT_curLangID);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackageLUT, m_pLangMap) == 0x08, CAkFilePackageLUT_pLangMap);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackageLUT, m_pSoundBanks) == 0x0C, CAkFilePackageLUT_pSoundBanks);
DSF_AUDIO_MANAGER_STATIC_ASSERT(offsetof(CAkFilePackageLUT, m_pStmFiles) == 0x10, CAkFilePackageLUT_pStmFiles);
#undef DSF_AUDIO_MANAGER_STATIC_ASSERT

#endif // DSF_SPIKE_AUDIO_MANAGER_H
