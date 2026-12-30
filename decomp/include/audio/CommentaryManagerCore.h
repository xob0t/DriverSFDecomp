#ifndef DSF_SPIKE_COMMENTARY_MANAGER_CORE_H
#define DSF_SPIKE_COMMENTARY_MANAGER_CORE_H

#define _HAS_EXCEPTIONS 0
#include "common/FastRand.h"
#include "common/SafeString.h"
#include "dsf_decomp.h"
#include "common/LaggedFibRng.h"
#include "audio/CommentaryEvent.h"
#include "audio/SpeechManager.h"
#include "common/PerformanceCounter.h"
#include "minimap/MoviePlayer.h"
#include "minimap/PIPManager.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

// =========================================================================
// External CRT / Engine / Win32 Declarations
// =========================================================================

extern "C" {
    void __cdecl GameAllocator_Free(void *ptr);
    int32_t __cdecl _stricmp(const char *s1, const char *s2);
    char * __cdecl _strlwr(char *s);
}


// =========================================================================
// Engine Singletons & Services (for Commentary_Available)
// =========================================================================

struct CommentaryEngineDirectory {
    uint8_t        m_pad00[0x72C];  // +0x000..+0x72B
    SpeechManager *m_speechManager; // +0x72C
    uint8_t        m_pad730[0x18];  // +0x730..+0x747
    MoviePlayer   *m_moviePlayer;   // +0x748
    PIPManager    *m_pipManager;    // +0x74C
};

extern CommentaryEngineDirectory *g_EngineSingleton;
extern CommentaryEngineDirectory * __cdecl Engine_GetSingleton();

static inline CommentaryEngineDirectory *GetCommentaryEngine() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine_GetSingleton();
    }
    return g_EngineSingleton;
}

// =========================================================================
// Base Classes & Subobjects
// =========================================================================

struct CommentaryIntrusiveLink {
    CommentaryIntrusiveLink *prev;
    CommentaryIntrusiveLink *next;

    CommentaryIntrusiveLink() {
        next = this;
        prev = this;
    }

    ~CommentaryIntrusiveLink() {
        next->prev = prev;
        prev->next = next;
        prev = this;
        next = this;
    }
};

class CommentaryInterfaceBase {
public:
    virtual ~CommentaryInterfaceBase() {}
};

class __declspec(novtable) CommentaryTaskBase : public CommentaryInterfaceBase {
public:
    CommentaryIntrusiveLink m_taskLink; // +0x04..+0x0B

    virtual ~CommentaryTaskBase() {}
};

class IVehicleDeletionListener {
public:
    virtual ~IVehicleDeletionListener() {}
    virtual void OnVehicleDeleted() = 0;
};

class CommentaryVehicleDeletionListener : public IVehicleDeletionListener {
public:
    virtual void OnVehicleDeleted();
};

struct CommentaryVehicleHandle {
    GameVehicle *m_ptr;
    uint32_t     m_slot;

    CommentaryVehicleHandle() : m_ptr(0), m_slot(0) {}
    void Clear() {
        m_ptr = 0;
        m_slot = 0;
    }
};

struct PendingLoadRequest {
    uint32_t m_a;
    uint32_t m_b;
};

struct PendingLoadRequestPool {
    IntrusiveNode<PendingLoadRequest>        *m_poolFreeHead; // +0x00
    uint32_t                                  m_freeCount;    // +0x04
    uint32_t                                  m_activeCount;  // +0x08
    IntrusiveNode<PendingLoadRequest>         m_nodes[10];    // +0x0C..+0xAB
    IntrusiveListSentinel<PendingLoadRequest> m_sentinel;     // +0xAC..+0xB3

    PendingLoadRequestPool() {
        m_poolFreeHead = &m_nodes[0];
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<PendingLoadRequest> *end = reinterpret_cast<IntrusiveNode<PendingLoadRequest> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    void Clear() {
        m_freeCount = 0;
        m_activeCount = 0;
        IntrusiveNode<PendingLoadRequest> *end = reinterpret_cast<IntrusiveNode<PendingLoadRequest> *>(&m_sentinel);
        m_sentinel.next = end;
        m_sentinel.prev = end;
        m_poolFreeHead = &m_nodes[0];
    }
};

struct CommentaryLIABDebugger {
    uint8_t m_data[0xC4];

    CommentaryLIABDebugger();
    ~CommentaryLIABDebugger();
};

// =========================================================================
// CommentaryEventData
// =========================================================================

struct CommentaryEventData {
    char     m_eventName[64];          // +0x00..+0x3F
    char     m_followUpEvent[32];      // +0x40..+0x5F
    uint32_t m_wwiseEventIds[3];       // +0x60..+0x6B
    uint32_t m_subtitleIds[3];         // +0x6C..+0x77
    uint32_t m_fallbackWwiseIds[2];    // +0x78..+0x7F
    union {
        uint16_t m_flags;
        struct {
            uint16_t m_stickyQueue     : 1; // +0x80 bit 0
            uint16_t m_flagBit1        : 1; // +0x80 bit 1
            uint16_t m_interruptible   : 1; // +0x80 bit 2
            uint16_t m_exhausted       : 1; // +0x80 bit 3
            uint16_t m_forcePriority1  : 1; // +0x80 bit 4
            uint16_t m_loop            : 1; // +0x80 bit 5
            uint16_t m_flagsRest       : 10;// +0x80 bits 6..15
        };
    };
    __forceinline bool8_t HasForcePriority1() const {
        return static_cast<bool8_t>(m_forcePriority1);
    }

    __forceinline bool8_t HasLoopFlag() const {
        return static_cast<bool8_t>(m_loop);
    }

    uint8_t  m_pad82[2];               // +0x82..+0x83
    uint8_t  m_basePriority;           // +0x84
    uint8_t  m_currentPriority;        // +0x85
    uint8_t  m_currentVariationIdx;    // +0x86
    uint8_t  m_playCount;              // +0x87
    uint8_t  m_speakerRole;            // +0x88
    uint8_t  m_field89;                // +0x89
    uint8_t  m_field8A;                // +0x8A
    uint8_t  m_field8B;                // +0x8B
    uint8_t  m_pad8C[2];               // +0x8C..+0x8D
    uint8_t  m_lastVariationIdx;       // +0x8E
    uint8_t  m_pad8F;                  // +0x8F
};

// =========================================================================
// CommentaryBankPool<N>
// =========================================================================

class ICommentaryBankPool {
public:
    virtual ~ICommentaryBankPool() {}
    virtual void ResetAllBanks() = 0;
    virtual void ReleaseSlot(int32_t index) = 0;
    virtual int32_t AddBankEntry(uint32_t id, uint32_t flags, uint32_t priority) = 0;
    virtual CommentaryCharacterBank *FindById(int32_t id) = 0;
    virtual CommentaryCharacterBank *GetBank(int32_t index) = 0;
    virtual void ReleaseByCharacterId(int32_t characterId) = 0;
};

template <int Capacity>
class CommentaryBankPool : public ICommentaryBankPool {
public:
    CommentaryCharacterBank m_banks[Capacity]; // +0x0004
    int32_t                 m_count;           // +0x4834 (20) / +0xD894 (60)

    CommentaryBankPool();
    __declspec(noinline) virtual ~CommentaryBankPool();
    virtual void ResetAllBanks() {}
    virtual void ReleaseSlot(int32_t index);
    virtual int32_t AddBankEntry(uint32_t id, uint32_t flags, uint32_t priority) { return -1; }
    virtual CommentaryCharacterBank *FindById(int32_t id);
    virtual CommentaryCharacterBank *GetBank(int32_t index);
    virtual void ReleaseByCharacterId(int32_t characterId) {}

    void *ScalarDeletingDtor(uint8_t flags);
};

// =========================================================================
// CommentaryEventHistory3 & CommentaryQueueEntry
// =========================================================================

struct CommentaryEventHistory3 {
    CommentaryEventExtern *m_events[3]; // +0x00..+0x0B
    float                  m_timer;     // +0x0C

    void PushShortAmbient(CommentaryEventExtern *ev);
    bool Contains(const char *name) const;
    void PushFelonyEvent(CommentaryEventExtern *ev);
};

struct CommentaryQueueEntry {
    char                   m_name[64];     // +0x00..+0x3F
    float                  m_timestamp;    // +0x40
    CommentaryEvent       *m_event;        // +0x44
    bool8_t                m_flag48;       // +0x48
    uint8_t                m_pad49[3];     // +0x49..+0x4B
    int32_t                m_luaCbRef;     // +0x4C
    uint32_t               m_luaCbArg;     // +0x50
};

struct CommentaryLuaCallback {
    int32_t  m_ref;
    uint32_t m_arg;
};

struct CommentaryLIABDebugState {
    char    m_characterName[17]; // +0x00..+0x10
    bool8_t m_enabled;           // +0x11
};

struct CommentaryLIABAutoCycleState {
    int32_t  m_bankIdx;     // +0x00
    int32_t  m_eventIdx;    // +0x04
    uint32_t m_lastSpeechId;// +0x08
    uint32_t m_seenIds[20]; // +0x0C..+0x5B
    int32_t  m_seenCount;   // +0x5C
    float    m_waitTimer;   // +0x60
};

struct CommentaryDisableFlags {
    bool8_t m_disabledAll;     // +0x00
    bool8_t m_disabledTrigger; // +0x01

    // The manager clears m_disabledTrigger later, after resetting its histories.
    CommentaryDisableFlags() : m_disabledAll(0) {}
};

// OnVehicleCollision schedules the event. TickPendingCollision consumes it.
struct CommentaryPendingCollision {
    uint32_t m_eventType;   // +0x00
    uint32_t m_delayFrames; // +0x04
};

// =========================================================================
// CommentaryManager
// =========================================================================

class CommentaryManager : public CommentaryTaskBase {
public:
    uint8_t                           m_pad0C[0x81C];                // +0x0000C..+0x00827
    uint32_t                          m_field828;                    // +0x00828
    CommentaryBankPool<60>            m_genericEventBanks;           // +0x0082C..+0x0E0C3
    CommentaryBankPool<20>            m_bankPools[3];                // +0x0E0C4..+0x1B96B
    CommentaryEventExtern            *m_activeEventCandidates[250];  // +0x1B96C..+0x1BD53
    CommentaryQueueEntry              m_eventQueue[11];              // +0x1BD54..+0x1C0EF
    CommentaryEvent                  *m_eventHistory[3];             // +0x1C0F0..+0x1C0FB
    CommentaryLuaCallback             m_activeLuaCallback;           // +0x1C0FC..+0x1C103
    CommentaryEventHistory3           m_shortNameHistory;            // +0x1C104..+0x1C113
    CommentaryEventHistory3           m_felonyEventHistory;          // +0x1C114..+0x1C123
    char                              m_failedTriggerHistory[5][64]; // +0x1C124..+0x1C263
    float                             m_field1C264;                  // +0x1C264
    float                             m_field1C268;                  // +0x1C268
    float                             m_timeInCurrentVehicle;        // +0x1C26C
    float                             m_vehicleEnterCommentaryTimer; // +0x1C270
    float                             m_stationaryTimer;             // +0x1C274
    float                             m_field1C278;                  // +0x1C278
    float                             m_field1C27C;                  // +0x1C27C
    float                             m_timeSinceLastCollision;      // +0x1C280
    float                             m_sustainedActionTimer;        // +0x1C284
    float                             m_field1C288;                  // +0x1C288
    int32_t                           m_offroadWheelCount;           // +0x1C28C
    int32_t                           m_airborneWheelCount;          // +0x1C290
    bool8_t                           m_isAirborneJump;              // +0x1C294
    bool8_t                           m_jumpTriggered;               // +0x1C295
    bool8_t                           m_highDamageTriggered;         // +0x1C296
    bool8_t                           m_pendingLanding;              // +0x1C297
    bool8_t                           m_surfaceEvent;                // +0x1C298
    uint8_t                           m_pad1C299[3];                 // +0x1C299..+0x1C29B
    CommentaryVehicleHandle           m_playerVehicle;               // +0x1C29C..+0x1C2A3
    PendingLoadRequestPool            m_pendingLoadRequests;         // +0x1C2A4..+0x1C357
    char                              m_currentCharacterName[17];    // +0x1C358..+0x1C368
    uint8_t                           m_pad1C369[3];                 // +0x1C369..+0x1C36B
    LaggedFibRng                      m_rng;                         // +0x1C36C..+0x1C3B3
    float                             m_field1C3B4;                  // +0x1C3B4
    float                             m_ambientCooldownTimer;        // +0x1C3B8
    float                             m_currentTimestamp;            // +0x1C3BC
    int32_t                           m_queueHead;                   // +0x1C3C0
    int32_t                           m_queueTail;                   // +0x1C3C4
    int32_t                           m_queueCount;                  // +0x1C3C8
    int32_t                           m_field1C3CC;                  // +0x1C3CC
    int32_t                           m_charMatchedEventCount;       // +0x1C3D0
    int32_t                           m_currentMissionId;            // +0x1C3D4
    int32_t                           m_currentPotId;                // +0x1C3D8
    CommentaryDisableFlags            m_disableFlags;                // +0x1C3DC..+0x1C3DD
    bool8_t                           m_showDebugText;               // +0x1C3DE
    bool8_t                           m_disablePips;                 // +0x1C3DF
    bool8_t                           m_playerVehicleOverridden;     // +0x1C3E0
    uint8_t                           m_pad1C3E1[3];                 // +0x1C3E1..+0x1C3E3
    CommentaryVehicleDeletionListener m_vehicleDeletionListener;     // +0x1C3E4..+0x1C3E7
    CommentaryLIABDebugState          m_liabDebugState;              // +0x1C3E8..+0x1C3F9
    uint8_t                           m_pad1C3FA[2];                 // +0x1C3FA..+0x1C3FB
    int32_t                           m_liabDebugMode;               // +0x1C3FC
    CommentaryLIABAutoCycleState      m_liabAutoCycleState;          // +0x1C400..+0x1C463
    CommentaryLIABDebugger            m_liabDebugger;                // +0x1C464..+0x1C527
    bool8_t                           m_tannerInMission;             // +0x1C528
    bool8_t                           m_overrideZapTransition;       // +0x1C529
    bool8_t                           m_blockAi;                     // +0x1C52A
    uint8_t                           m_pad1C52B;                    // +0x1C52B
    CommentaryPendingCollision        m_pendingCollision;            // +0x1C52C..+0x1C533
    CommentaryQueueEntry              m_deferredSlot;                // +0x1C534..+0x1C587

    CommentaryManager();
    virtual ~CommentaryManager();

    void PruneEventQueue();
    __declspec(noinline) void FlushEvents();
    void ExpireNonCriticalQueueEntries();
    void StartMission();
    void ClearActiveCandidates();
    CommentaryEventExtern *FindActiveEvent(const char *name, bool8_t requireCurrentLine);
    void DisableCommentary(bool8_t disable, bool8_t flush);
    void SelectGenericBankByName(const char *name);
    void SetTannerInMission(bool8_t value);
    void OverrideZapTransition(bool8_t value);
    void NotifySurfaceEvent();
    void ClearPlayerVehicle();
    void TryFlushDeferredEvent();
    bool Available(bool8_t ignoreFollowUp);
};

// =========================================================================
// Compile-time Layout Verification
// =========================================================================

#define DSF_CHECK_SIZE(T, sz) typedef char dsf_chk_sz_##T[(sizeof(T) == (sz)) ? 1 : -1]
#define DSF_CHECK_OFF(T, f, off) typedef char dsf_chk_off_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

DSF_CHECK_OFF(CommentaryEngineDirectory, m_speechManager, 0x72C);
DSF_CHECK_OFF(CommentaryEngineDirectory, m_moviePlayer, 0x748);
DSF_CHECK_OFF(CommentaryEngineDirectory, m_pipManager, 0x74C);
DSF_CHECK_SIZE(CommentaryEventData, 0x90);
DSF_CHECK_OFF(CommentaryEventData, m_flags, 0x80);
DSF_CHECK_SIZE(CommentaryQueueEntry, 0x54);
DSF_CHECK_SIZE(PendingLoadRequestPool, 0xB4);
DSF_CHECK_SIZE(CommentaryDisableFlags, 0x02);
DSF_CHECK_OFF(CommentaryDisableFlags, m_disabledAll, 0x00);
DSF_CHECK_OFF(CommentaryDisableFlags, m_disabledTrigger, 0x01);
DSF_CHECK_SIZE(CommentaryPendingCollision, 0x08);
DSF_CHECK_OFF(CommentaryPendingCollision, m_eventType, 0x00);
DSF_CHECK_OFF(CommentaryPendingCollision, m_delayFrames, 0x04);
DSF_CHECK_OFF(CommentaryManager, m_genericEventBanks, 0x0082C);
DSF_CHECK_OFF(CommentaryManager, m_bankPools, 0x0E0C4);
DSF_CHECK_OFF(CommentaryManager, m_activeEventCandidates, 0x1B96C);
DSF_CHECK_OFF(CommentaryManager, m_eventQueue, 0x1BD54);
DSF_CHECK_OFF(CommentaryManager, m_eventHistory, 0x1C0F0);
DSF_CHECK_OFF(CommentaryManager, m_shortNameHistory, 0x1C104);
DSF_CHECK_OFF(CommentaryManager, m_failedTriggerHistory, 0x1C124);
DSF_CHECK_OFF(CommentaryManager, m_playerVehicle, 0x1C29C);
DSF_CHECK_OFF(CommentaryManager, m_pendingLoadRequests, 0x1C2A4);
DSF_CHECK_OFF(CommentaryManager, m_currentCharacterName, 0x1C358);
DSF_CHECK_OFF(CommentaryManager, m_rng, 0x1C36C);
DSF_CHECK_OFF(CommentaryManager, m_queueHead, 0x1C3C0);
DSF_CHECK_OFF(CommentaryManager, m_disableFlags, 0x1C3DC);
DSF_CHECK_OFF(CommentaryManager, m_vehicleDeletionListener, 0x1C3E4);
DSF_CHECK_OFF(CommentaryManager, m_liabDebugState, 0x1C3E8);
DSF_CHECK_OFF(CommentaryManager, m_liabAutoCycleState, 0x1C400);
DSF_CHECK_OFF(CommentaryManager, m_liabDebugger, 0x1C464);
DSF_CHECK_OFF(CommentaryManager, m_tannerInMission, 0x1C528);
DSF_CHECK_OFF(CommentaryManager, m_deferredSlot, 0x1C534);
DSF_CHECK_SIZE(CommentaryManager, 0x1C588);

#define DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(cond, name) typedef char dsf_commentary_mgr_core_sa_##name[(cond) ? 1 : -1]
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(PendingLoadRequestPool) == 0xB4, PendingLoadRequestPool_size);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(PendingLoadRequestPool, m_nodes) == 12, PendingLoadRequestPool_m_nodes);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(PendingLoadRequestPool, m_sentinel) == 0xAC, PendingLoadRequestPool_m_sentinel);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(CommentaryEventData) == 0x90, CommentaryEventData_size);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEventData, m_eventName) == 0, CommentaryEventData_m_eventName);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEventData, m_basePriority) == 0x84, CommentaryEventData_m_basePriority);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEventData, m_lastVariationIdx) == 0x8E, CommentaryEventData_m_lastVariationIdx);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(CommentaryQueueEntry) == 0x54, CommentaryQueueEntry_size);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryQueueEntry, m_name) == 0, CommentaryQueueEntry_m_name);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryQueueEntry, m_timestamp) == 0x40, CommentaryQueueEntry_m_timestamp);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryQueueEntry, m_luaCbArg) == 0x50, CommentaryQueueEntry_m_luaCbArg);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(CommentaryLIABDebugState) == 0x12, CommentaryLIABDebugState_size);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryLIABDebugState, m_characterName) == 0, CommentaryLIABDebugState_m_characterName);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryLIABDebugState, m_enabled) == 0x11, CommentaryLIABDebugState_m_enabled);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(CommentaryLIABAutoCycleState) == 0x64, CommentaryLIABAutoCycleState_size);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryLIABAutoCycleState, m_bankIdx) == 0, CommentaryLIABAutoCycleState_m_bankIdx);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryLIABAutoCycleState, m_seenCount) == 0x5C, CommentaryLIABAutoCycleState_m_seenCount);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryLIABAutoCycleState, m_waitTimer) == 0x60, CommentaryLIABAutoCycleState_m_waitTimer);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEngineDirectory, m_speechManager) == 0x72C, CommentaryEngineDirectory_m_speechManager);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEngineDirectory, m_moviePlayer) == 0x748, CommentaryEngineDirectory_m_moviePlayer);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(offsetof(CommentaryEngineDirectory, m_pipManager) == 0x74C, CommentaryEngineDirectory_m_pipManager);
DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT(sizeof(CommentaryManager) == 0x1C588, CommentaryManager_size);
#undef DSF_COMMENTARY_MGR_CORE_STATIC_ASSERT

#endif // DSF_SPIKE_COMMENTARY_MANAGER_CORE_H
