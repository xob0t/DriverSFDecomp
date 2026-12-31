#ifndef DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H
#define DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H

#define _HAS_EXCEPTIONS 0
#include "vehicle/GameVehicleHandle.h"
#include "common/dsf_base.h"
#include "common/GameWorldCoordinator.h"
#include "common/LocalPlayerCountService.h"
#include "common/PerformanceCounter.h"
#include "ui/FrontendOverlayManager.h"
#include "ui/HudUnlockItems.h"
#include "ui/TextureSlot.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>

#pragma intrinsic(strcmp)

// =========================================================================
// Vtable Padding Helpers
// =========================================================================

#define DSF_VSLOT_PAD_4(p) \
    virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3()
#define DSF_VSLOT_PAD_16(p) \
    DSF_VSLOT_PAD_4(p##_a); DSF_VSLOT_PAD_4(p##_b); DSF_VSLOT_PAD_4(p##_c); DSF_VSLOT_PAD_4(p##_d)

// =========================================================================
// Forward Declarations & External Symbols
// =========================================================================

class Engine;
class PlatformHost;
class ProfileManager;
class ZapController;
class GamerTagManager;
class MinimapManager;
class RenderTarget;
class UiTextRenderer;
class OnlineSessionService;

class MmDkCResText;
class MmDkCResSprite;
class MmDkPage;
class MmDkMenu;

class MenuController;
class MenuDescriptor;
class MenuScreen;
class MenuScreenListProvider;
class SingleplayerHUD;
class LoadingScreenMenuController;
class SocialOverlayMenuController;
class LoadingHintScreenBase;
class LoadingHintScreenRotating;
class OverlayMenuController;
class OnlineMenuController;

extern Engine *g_Engine;
struct lua_State;
extern lua_State *g_lua_State;
extern const char *g_VoiceChatVarPrefix;

extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);
extern int __cdecl Game_Snprintf(char *buf, size_t count, const char *fmt, ...);
extern const char * __cdecl TempFormatString(const char *fmt, ...);
extern void __cdecl LuaCallback_ReleaseRef(void *L, int32_t ref);
extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
extern MenuController * __cdecl MenuRegistry_GetControllerByName(const char *name);
extern OnlineSessionService * __cdecl OnlineSessionService_Get();

// =========================================================================
// Basic Value Types
// =========================================================================

struct ColorRGBA {
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    __forceinline ColorRGBA(uint8_t r_, uint8_t g_, uint8_t b_, uint8_t a_) {
        a = a_;
        b = b_;
        g = g_;
        r = r_;
    }
};

static __forceinline uint32_t ReadVolatileU32(const volatile uint32_t &v) {
    return v;
}

static __forceinline int32_t ReadVolatileI32(const int32_t &v) {
    return *reinterpret_cast<const volatile int32_t *>(&v);
}

template <typename T>
static __forceinline T *ReadVolatilePtr(T * const &p) {
    return *reinterpret_cast<T * const volatile *>(&p);
}

#include "common/ServiceSlotRef.h"

#include "common/ServiceProxy.h"

struct WorldNumericMarker {
    Mat44f  m_transform; // +0x00 (size 0x40)
    int32_t m_value;     // +0x40
}; // size = 0x44

template <typename T, uint32_t Capacity>
struct FixedVector {
    uint8_t  m_storage[Capacity * sizeof(T)];
    uint32_t m_count;

    __forceinline T *Data() { return reinterpret_cast<T *>(m_storage); }

    __forceinline void PushBack(const T &val) {
        T *slot = &Data()[m_count];
        if (slot != 0) {
            new (slot) T(val);
        }
        m_count += 1;
    }

    __forceinline T *Begin() { return Data(); }
    __forceinline T *End() { return Data() + m_count; }
    __forceinline void Clear() { m_count = 0; }
};

// =========================================================================
// Engine & Subsystem Services
// =========================================================================

#include "common/PlatformHost.h"

class __declspec(align(8)) ProfileManager {
public:
    uint8_t _pad_00[0x14C];
    int32_t m_activeWillpower; // +0x14C
};

class GameVehicle;
template <typename T> class WeakHandle;

class ZapController {
public:
    ~ZapController();
    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
    GameVehicleHandle GetTargetedGameVehicle(int32_t localId) const;
    void InjectAutoPilotInput(int32_t localId, float steer, float accel, uint32_t triggerZapIn);
};

class OnlineSessionService {
public:
    bool8_t IsOfflineMode();
};

class UiTextRenderer {
public:
    void ClearCache();
    void DrawWorldAsciiText(
        const Mat44f *transform,
        float scaleX,
        float scaleY,
        void *font,
        const char *text,
        ColorRGBA color,
        int32_t a7,
        float a8,
        int32_t a9);
    void DrawWorldUtf16Text(
        const Mat44f *transform,
        float scaleX,
        float scaleY,
        void *font,
        const uint16_t *text,
        ColorRGBA color,
        int32_t a7,
        float a8,
        int32_t a9);
};

#include "common/GamerTagManager.h"

class RenderTarget {
public:
    virtual void r0();
    virtual void r1();
    virtual void r2();
    virtual uint64_t GetTextureUid(int32_t a1, int32_t a2); // +0x0C (slot 3)
};

class __declspec(align(8)) MinimapManager {
public:
    void **m_vftable; // +0x00
    RenderTarget **GetActiveRenderTarget(RenderTarget **outRt, int32_t playerIdx);
};

class Engine {
public:
    uint8_t                         _pad_000[0x01C];
    PlatformHost                   *m_platformHost;           // +0x01C
    uint8_t                         _pad_020[0x34C];
    ProfileManager * volatile       m_profileManager;         // +0x36C
    uint8_t                         _pad_370[0x044];
    GameWorldCoordinator * volatile m_gameWorldCoordinator;   // +0x3B4
    uint8_t                         _pad_3B8[0x2C0];
    ZapController                  *m_zapController;          // +0x678
    uint8_t                         _pad_67C[0x09C];
    GamerTagManager                *m_gamerTagManager;        // +0x718
    FrontendOverlayManager         *m_frontendOverlayManager; // +0x71C
    uint8_t                         _pad_720[0x024];
    uint32_t                        m_localPlayerCount;  // +0x744, service address
    uint8_t                         _pad_748[0x018];
    MinimapManager                 *m_minimapManager;         // +0x760

    static Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    static ServiceProxy<ProfileManager> GetProfileManagerProxy() {
        return ServiceProxy<ProfileManager>(Get()->m_profileManager);
    }

    static ServiceProxy<GameWorldCoordinator> GetGameWorldCoordinatorProxy() {
        return ServiceProxy<GameWorldCoordinator>(Get()->m_gameWorldCoordinator);
    }

    static ServiceProxy<MinimapManager> GetMinimapManagerProxy() {
        return ServiceProxy<MinimapManager>(ReadVolatilePtr(Get()->m_minimapManager));
    }

    __forceinline int32_t GetLocalPlayerCount() const {
        LocalPlayerCountService *lp = LocalPlayerCountService::FromSlot(m_localPlayerCount);
        if (lp != 0) {
            return lp->m_count;
        }
        return 1;
    }

    static inline ServiceSlotRef<LocalPlayerCountService> GetLocalPlayerCountRef() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        ServiceSlotRef<LocalPlayerCountService> ref;
        ref.ptr = LocalPlayerCountService::FromSlot(g_Engine->m_localPlayerCount);
        return ref;
    }

    template <typename T>
    static __forceinline ServiceSlotRef<T> GetServiceRef(T * Engine::*member) {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        ServiceSlotRef<T> ref;
        ref.ptr = g_Engine->*member;
        return ref;
    }
};

typedef char assert_player_count_slot[offsetof(Engine, m_localPlayerCount) == 0x744 ? 1 : -1];

// =========================================================================
// MmDk Types
// =========================================================================

class MmDkCResText {
public:
    DSF_VSLOT_PAD_16(t0);
    DSF_VSLOT_PAD_16(t1);
    DSF_VSLOT_PAD_4(t2);
    DSF_VSLOT_PAD_4(t3);
    DSF_VSLOT_PAD_4(t4);
    virtual void t5_0(); // +0xB0 (44)
    virtual void t5_1(); // +0xB4 (45)
    virtual void t5_2(); // +0xB8 (46)
    virtual void SetString(const char *text); // +0xBC (47)
};

class MmDkCResSprite {
public:
    void **m_vftable; // +0x00
    TextureSlot *GetTextureSlot();
};

class MmDkVarStore {
public:
    int32_t *FindVariable(const char *name, int32_t flags);
};

class MmDkMenu {
public:
    uint32_t     _pad_00[0x50 / 4];
    MmDkVarStore m_varStore; // +0x50

    void TriggerEvent(const char *eventName, int32_t a2, int32_t a3, int32_t a4);
};

// =========================================================================
// Menu Base Types (MenuController, MenuDescriptor, MenuScreen)
// =========================================================================

class MenuController {
public:
    void                   *m_binaryDataPtr;      // +0x04
    MmDkMenu               *m_mmdkMenu;           // +0x08
    int32_t                 m_menuId;             // +0x0C
    MenuScreenListProvider *m_screenListProvider; // +0x10
    void                   *m_callbackTable;      // +0x14
    uint32_t                m_field18;            // +0x18
    bool8_t                 m_isLoaded;           // +0x1C
    bool8_t                 m_isActive;           // +0x1D
    uint8_t                 m_pad1E;              // +0x1E
    bool8_t                 m_wantsInputEnabled;  // +0x1F
    int32_t                 m_screenCount;        // +0x20
    uint16_t                m_buttonStates[2][2]; // +0x24
    uint8_t                 m_inputBufferIndex;   // +0x2C
    uint8_t                 m_inputFlags;         // +0x2D
    uint8_t                 m_pad2E[2];           // +0x2E

    MenuController(MenuScreenListProvider *provider, int32_t menuId);

    virtual void ResetState();                                   // +0x00 (slot 0)
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlay);// +0x04 (slot 1)
    virtual void VSlot02();                                      // +0x08 (slot 2)
    virtual void OnLoaded();                                     // +0x0C (slot 3)
    virtual void OnPreUnload();                                  // +0x10 (slot 4)
    virtual ~MenuController();                                   // +0x14 (slot 5)
    virtual void SetMasterVar(const char *name, int32_t value);  // +0x18 (slot 6)

    int32_t GetTextLength(const char *resName) const;

    static __forceinline void * __cdecl operator new(size_t sz) {
        return GameAllocator_Allocate(sz);
    }
    static __forceinline void __cdecl operator delete(void *ptr) {
        GameAllocator_Free(ptr);
    }
}; // sizeof = 0x30

class MenuScreenDescriptor;

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

class MenuDescriptor : public MenuScreenListProvider {
public:
    uint32_t        m_menuId;      // +0x04
    char            m_menuName[32];// +0x08
    MenuController *m_controller;  // +0x28

    virtual void VSlot00();

    MenuController *GetController();
    void DestroyController();
    MenuController *GetOrCreateSingleplayerHUD();
};

struct WidgetEventInfo {
    uint32_t    m_unk00; // +0x00
    const char *m_name;  // +0x04
};

class MenuScreen {
public:
    MenuController *m_menuController; // +0x04
    MmDkPage       *m_mmdkPage;       // +0x08
    const char     *m_pageName;       // +0x0C

    MenuScreen(MenuController *ctrl, const char *pageName);

    virtual void VSlot00(); // +0x00
    virtual void VSlot01(); // +0x04
    virtual void VSlot02(); // +0x08
    virtual void OnEvent2(uint32_t argA, uint32_t argB) {} // +0x0C
    virtual void VSlot04(); // +0x10
    virtual void VSlot05(); // +0x14
    virtual void VSlot06(); // +0x18
    virtual void Update() {} // +0x1C
    virtual void VSlot08(); // +0x20
    virtual void OnBackEvent(uint32_t a1, uint32_t a2, WidgetEventInfo *info, uint32_t a4); // +0x24 (slot 9)

    void ForwardMatchedWidgetEvent(uint32_t a1, uint32_t a2, WidgetEventInfo *info, uint32_t a4);

    static __forceinline void * __cdecl operator new(size_t sz) {
        return GameAllocator_Allocate(sz);
    }
    static __forceinline void __cdecl operator delete(void *ptr) {
        GameAllocator_Free(ptr);
    }
}; // sizeof = 0x10

// =========================================================================
// FixedPoolHashMap & FixedPoolList Containers
// =========================================================================

template <typename K, typename V>
struct MapPair {
    K first;
    V second;
};

template <typename K, typename V, uint32_t Capacity, uint32_t Buckets, bool HasDtor>
struct FixedPoolHashMapBase {
    struct Node {
        Node         *bucketNext; // +0x00
        Node         *listNext;   // +0x04
        MapPair<K, V> pair;       // +0x08
    };

    struct ConstIterator {
        Node *m_node;
    };

    struct Iterator : public ConstIterator {
        __forceinline Iterator &operator++() {
            this->m_node = this->m_node->listNext;
            return *this;
        }
    };

    static __forceinline Iterator MakeIter(Node *n) {
        Iterator it;
        it.m_node = n;
        return it;
    }

    struct InsertResult {
        Iterator first;
        bool8_t  second;
        uint8_t  pad[3];

        InsertResult() {}
        InsertResult(Iterator it, bool8_t s) : first(it), second(s) {}
    };

    struct BucketTable {
        Node *buckets[Buckets];
        Node *head;

        __forceinline BucketTable() {
            for (uint32_t i = 0; i < Buckets; ++i) {
                buckets[i] = 0;
            }
            head = 0;
        }
    };

    void       *m_freeHead;                       // +0x00
    uint32_t    m_freeCount;                      // +0x04
    uint32_t    m_activeCount;                    // +0x08
    uint8_t     m_nodeStorage[Capacity * sizeof(Node)]; // +0x0C
    BucketTable m_table;                          // +0x0C + Capacity * sizeof(Node)

    static __forceinline uint32_t BucketIndex(uint32_t key) {
        return key - (key / Buckets) * Buckets;
    }

    __forceinline Iterator Find(const K &key) const {
        Node *n = m_table.buckets[BucketIndex(key)];
        while (n != 0 && n->pair.first != key) {
            n = n->bucketNext;
        }
        return MakeIter(n);
    }

    __forceinline Node *UnlinkNode(Node *target) {
        uint32_t bucket = BucketIndex(target->pair.first);
        Node *curr = m_table.buckets[bucket];
        if (target == curr) {
            Node *prev = m_table.head;
            if (target != prev) {
                curr = prev->listNext;
                while (curr != target) {
                    prev = curr;
                    curr = curr->listNext;
                }
                prev->listNext = curr->listNext;
            } else {
                m_table.head = curr->listNext;
            }
            m_table.buckets[bucket] = curr->bucketNext;
        } else {
            Node *prev = curr;
            curr = curr->bucketNext;
            while (curr != target) {
                prev = curr;
                curr = curr->bucketNext;
            }
            prev->bucketNext = curr->bucketNext;
            prev->listNext = curr->listNext;
        }
        return curr;
    }

    __forceinline Iterator EraseImpl(Iterator &it) {
        Node *curr = UnlinkNode(it.m_node);
        ++it;
        curr->pair.~MapPair<K, V>();
        curr->bucketNext = static_cast<Node *>(m_freeHead);
        m_freeCount += 1;
        m_activeCount -= 1;
        m_freeHead = curr;
        return it;
    }

    __forceinline void DestroyEntries() {
        for (Node *it = m_table.head; it != 0; it = it->listNext) {
            it->pair.~MapPair<K, V>();
        }
    }

    __forceinline void ClearImpl() {
        for (Node *it = m_table.head; it != 0; it = it->listNext) {
            it->pair.~MapPair<K, V>();
        }
        m_freeHead = m_nodeStorage;
        m_freeCount = 0;
        m_activeCount = 0;
        new (&m_table) BucketTable();
    }

    __forceinline Node *AllocNodeImpl(const MapPair<K, V> &val) {
        Node *node = static_cast<Node *>(m_freeHead);
        if (m_freeCount != 0) {
            void *nextFree = node->bucketNext;
            new (&node->pair) MapPair<K, V>(val);
            m_freeCount -= 1;
            m_activeCount += 1;
            m_freeHead = nextFree;
            return node;
        }
        new (&node->pair) MapPair<K, V>(val);
        m_freeHead = static_cast<uint8_t *>(m_freeHead) + sizeof(Node);
        m_activeCount += 1;
        return node;
    }

    __forceinline InsertResult InsertImpl(const MapPair<K, V> &val) {
        Node **bucketPtr = &m_table.buckets[BucketIndex(val.first)];
        for (Node *curr = *bucketPtr; curr != 0; curr = curr->bucketNext) {
            if (curr->pair.first == val.first) {
                return InsertResult(MakeIter(curr), 0);
            }
        }
        Node *node = AllocNode(val);
        if (*bucketPtr != 0) {
            node->listNext = (*bucketPtr)->listNext;
            node->bucketNext = (*bucketPtr)->bucketNext;
            (*bucketPtr)->listNext = node;
            (*bucketPtr)->bucketNext = node;
        } else {
            node->listNext = m_table.head;
            node->bucketNext = 0;
            *bucketPtr = node;
            m_table.head = node;
        }
        return InsertResult(MakeIter(node), 1);
    }

    __declspec(noinline) Node *AllocNode(const MapPair<K, V> &val);
    __declspec(noinline) Iterator Erase(Iterator it);
    __declspec(noinline) InsertResult Insert(const MapPair<K, V> &val);
    __declspec(noinline) void Clear();
};

template <typename K, typename V, uint32_t Capacity, uint32_t Buckets, bool HasDtor = false>
struct FixedPoolHashMap : public FixedPoolHashMapBase<K, V, Capacity, Buckets, HasDtor> {
};

template <typename K, typename V, uint32_t Capacity, uint32_t Buckets>
struct FixedPoolHashMap<K, V, Capacity, Buckets, true> : public FixedPoolHashMapBase<K, V, Capacity, Buckets, true> {
};

// =========================================================================
// SingleplayerHUD Element Structs
// =========================================================================

#include "ui/HudMenuVars.h"

struct HudMinimapSlot {
    bool8_t         m_textureBound; // +0x00
    uint8_t         _pad_01[3];     // +0x01
    MmDkCResSprite *m_sprite;       // +0x04
    uint8_t         _pad_08[0x10];  // +0x08
}; // size = 0x18

struct LuaCallbackHandle {
    int32_t m_ref;

    __forceinline ~LuaCallbackHandle() {
        LuaCallback_ReleaseRef(g_lua_State, m_ref);
    }
};

struct DareEntry {
    uint8_t           _pad_00[0x2C]; // +0x00..+0x2B (node +0x0C..+0x37)
    LuaCallbackHandle m_callback;    // +0x2C (node +0x38)
    uint32_t          m_unk30;       // +0x30 (node +0x3C)
}; // size = 0x34 -> MapPair<uint32_t, DareEntry> = 0x38, Node = 0x40

struct CreditEntry {
    uint8_t _pad_00[0x10]; // +0x00..+0x0F (node +0x0C..+0x1B)
    int32_t m_slotIndex;   // +0x10 (node +0x1C)
    uint32_t m_unk14;      // +0x14 (node +0x20)
    int32_t m_amount;      // +0x18 (node +0x24)
    uint8_t _pad_1C[0x0C]; // +0x1C..+0x27 (node +0x28..+0x33)
}; // size = 0x28 -> MapPair<uint32_t, CreditEntry> = 0x2C, Node = 0x34

struct CreditLineSlot {
    void         *m_titleTextObj;  // +0x00
    MmDkCResText *m_amountTextObj; // +0x04
    uint8_t       _pad_08[0x0C];   // +0x08
}; // size = 0x14

typedef FixedPoolHashMap<uint32_t, DareEntry, 5, 5, true>      DareHashMap;
typedef FixedPoolHashMap<uint32_t, CreditEntry, 10, 11, false> CreditHashMap;
typedef FixedPoolHashMapBase<uint32_t, DareEntry, 5, 5, true>  DareHashMapBase;
typedef FixedPoolHashMapBase<uint32_t, CreditEntry, 10, 11, false> CreditHashMapBase;

// =========================================================================
// SingleplayerHUD (sizeof = 0x15B0)
// =========================================================================

class SingleplayerHUD : public MenuController {
public:
    HudMenuVars           m_menuVars;                    // +0x0030..+0x0097
    uint8_t               _pad_0098[0x064];              // +0x0098..+0x00FB
    HudMinimapSlot        m_minimapSlots[2];             // +0x00FC..+0x012B
    int32_t               m_boundLocalPlayerCount;       // +0x012C
    uint8_t               _pad_0130[0x008];              // +0x0130..+0x0137
    FixedVector<WorldNumericMarker, 10> m_worldNumericMarkers; // +0x0138..+0x03E3
    FixedVector<Mat44f, 1>              m_worldIconMarkers;    // +0x03E4..+0x0427
    uint8_t               _pad_0428[0x3BC];              // +0x0428..+0x07E3
    int32_t               m_newVehicleBannerExpiryMs;    // +0x07E4
    MmDkPage             *m_masterPage;                  // +0x07E8
    uint8_t               _pad_07EC[0x028];              // +0x07EC..+0x0813
    DareHashMap           m_dareMap;                     // +0x0814..+0x0977
    uint8_t               _pad_0978[0x09C];              // +0x0978..+0x0A13
    CreditHashMap         m_creditMap;                   // +0x0A14..+0x0C57
    uint8_t               _pad_0C58[0x004];              // +0x0C58..+0x0C5B
    CreditLineSlot        m_creditLineSlots[6];          // +0x0C5C..+0x0CD3
    uint8_t               _pad_0CD4[0x010];              // +0x0CD4..+0x0CE3
    float                 m_creditsBankHideDelaySec;     // +0x0CE4
    float                 m_creditsHideStartTime;        // +0x0CE8
    bool8_t               m_creditsHideTimerActive;      // +0x0CEC
    uint8_t               _pad_0CED[0x003];              // +0x0CED..+0x0CEF
    MmDkCResText         *m_creditsBankTextObj;          // +0x0CF0
    int32_t               m_displayedCreditsBank;        // +0x0CF4
    int32_t               m_activeCreditLineCount;       // +0x0CF8
    bool8_t               m_creditsTransferActive;       // +0x0CFC
    bool8_t               m_creditsDisplayEnabled;       // +0x0CFD
    uint8_t               _pad_0CFE[0x002];              // +0x0CFE..+0x0CFF
    int32_t              *m_varUnlocksDisplay;           // +0x0D00
    int32_t              *m_varUnlocksDisplayStopped;    // +0x0D04
    int32_t              *m_varUnlockProgressType;       // +0x0D08
    uint32_t              _pad_0D0C;                     // +0x0D0C
    int32_t              *m_varUnlockProgressState;      // +0x0D10
    uint8_t               _pad_0D14[0x00C];              // +0x0D14..+0x0D1F
    MmDkCResText         *m_unlockProgressCurrentText;   // +0x0D20
    MmDkCResText         *m_unlockProgressTargetText;    // +0x0D24
    MmDkCResText         *m_unlockProgressSlashText;     // +0x0D28
    void                 *m_unlocksImageSprite;          // +0x0D2C
    uint8_t               _pad_0D30;                     // +0x0D30
    bool8_t               m_unlockTextureSpoolPending;   // +0x0D31
    uint8_t               _pad_0D32[0x006];              // +0x0D32..+0x0D37
    uint64_t              m_pendingUnlockTextureUid;     // +0x0D38
    HudUnlockItemList     m_unlockItemList;              // +0x0D40..+0x0E93
    HudUnlockBatchList    m_unlockBatchList;             // +0x0E94..+0x146F
    HudUnlockProgressList m_unlockProgressList;          // +0x1470..+0x15AF

    SingleplayerHUD(MenuDescriptor *desc);
    __declspec(noinline) void Destroy();

    // External sibling methods in same class
    void BindMinimapSprites();
    void SyncMinimapViewportRects(bool8_t forceUpdate);
    void DismissOrStartCreditBankAnim(CreditHashMap::Iterator it, bool8_t flag);
    void TickCreditEntryTransferAnim(CreditHashMap::Iterator *itPtr, bool *anyActive, float *deltaCredits, float simTime);

    // Target methods
    void QueueWorldIconMarker(Mat44f marker);
    __declspec(noinline) void ShowProgressUnlockBanner(HudUnlockProgressList::Iterator it);
    void FindAndShowProgressUnlock(HudUnlockProgressItem *item);
    void EnqueueUnlockItem(const HudUnlockItem &item);
    void EnqueueUnlockBatch(const HudUnlockBatchItem &batch);
    HudUnlockProgressItem *EnqueueProgressUnlock(const HudUnlockProgressItem &item);
    void InitMetricAndOfflineVars();
    void UpdateSpeedometers();
    void UpdateCreditsBankIdleAndHide();
    __forceinline void SetSplitScreenZapReticule(bool visible, bool blocked, int32_t playerIdx) {
        if (m_menuVars.iSS_zap_blocked[playerIdx] != 0) {
            bool isBlocked = visible && blocked;
            if (m_menuVars.m_flags64[playerIdx] != static_cast<bool8_t>(isBlocked)) {
                *m_menuVars.iSS_zap_blocked[playerIdx] = isBlocked ? 1 : 0;
                m_menuVars.m_flags64[playerIdx] = static_cast<bool8_t>(isBlocked);
            }
        }
        if (playerIdx == 0) {
            if (m_menuVars.iSS_p1_zap_cursor != 0) {
                *m_menuVars.iSS_p1_zap_cursor = (visible && !blocked) ? 1 : 0;
            }
        } else if (playerIdx == 1) {
            if (m_menuVars.iSS_p2_zap_cursor != 0) {
                *m_menuVars.iSS_p2_zap_cursor = (visible && !blocked) ? 1 : 0;
            }
        }
        if (m_menuVars.iZap_Reticule != 0) {
            *m_menuVars.iZap_Reticule = 0;
        }
    }

    void SetZapReticuleState(bool visible, bool blocked, int32_t playerIdx);
    void RemoveCreditEntryAndArmHideTimer(CreditHashMap::Iterator it);
    void UpdateCreditEntryAmount(uint32_t id, int32_t amount);
    void FlushWorldNumericMarkers();
    void FlushWorldIconMarkers();
    void NotifyNewVehicleUnlocked();
    void RequestUnlockImageTexture(uint64_t textureUid);
    void UpdateMinimap();
    void CompleteCreditEntryById(uint32_t id, bool8_t flag);
    void UpdateCreditTransfers();
    SingleplayerHUD *ScalarDeletingDtor(uint8_t flags);
};

// GetOrCreateSingleplayerHUD (0x006D2A00) allocates 0x15B0 bytes.
#define SP_HUD_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
SP_HUD_STATIC_ASSERT(sizeof(SingleplayerHUD) == 0x15B0, assert_sp_hud_size);
SP_HUD_STATIC_ASSERT(__alignof(SingleplayerHUD) == 8, assert_sp_hud_alignment);
#undef SP_HUD_STATIC_ASSERT

// =========================================================================
// LoadingScreenMenuController & SocialOverlayMenuController
// =========================================================================

class LoadingScreenMenuController : public MenuController {
public:
    int32_t *m_varPercentLoaded; // +0x30

    void OnMenuLoaded();
};

class SocialOverlayMenuController : public MenuController {
public:
    int32_t *m_varCharacterCheck;     // +0x30
    int32_t *m_varNumberOfCharacters; // +0x34
    int32_t *m_varFromSPorMP;         // +0x38

    void OnMenuLoaded();
    void UpdateCharacterCount();
    void SetFromSPorMP(int32_t val);
};

class OverlayMenuController : public MenuController {
public:
    void ClearVisibleFlag();
};

// =========================================================================
// LoadingHintScreenBase & LoadingHintScreenRotating + Descriptors
// =========================================================================

class LoadingHintScreenBase : public MenuScreen {
public:
    int64_t m_lastHintQpc; // +0x10
    bool8_t m_hintShown;   // +0x18
    bool8_t m_field19;     // +0x19
    uint8_t _pad_1A[6];    // +0x1A

    __declspec(noinline) LoadingHintScreenBase(MenuController *ctrl, const char *pageName);
    virtual void OnEvent2(uint32_t argA, uint32_t argB) {}
    virtual void Update() {}
}; // sizeof = 0x20

static __forceinline float GetQpcFrequencyFloat() {
    LargeInteger freq;
    QueryPerformanceFrequency(&freq);
    return static_cast<float>(freq.QuadPart);
}

struct __declspec(align(8)) QpcTimer {
    struct CounterWords {
        uint32_t low;
        int32_t high;
    } m_start;
    typedef char assert_counter_size[sizeof(CounterWords) == sizeof(int64_t) ? 1 : -1];

    __forceinline float GetElapsedSeconds() const {
        LargeInteger now;
        QueryPerformanceCounter(&now.Ticks);
        // VC9 needs the low word loaded separately before the 64-bit subtraction.
        CounterWords words = { ReadVolatileU32(m_start.low), m_start.high };
        int64_t start;
        memcpy(&start, &words, sizeof(start));
        int64_t delta = now.QuadPart - start;
        if (!(g_QpcFreqInitGuard & 1)) {
            g_QpcFreqInitGuard |= 1;
            g_QpcFreqFloat = GetQpcFrequencyFloat();
        }
        return static_cast<float>(delta) / g_QpcFreqFloat;
    }
};

class LoadingHintScreenRotating : public MenuScreen {
public:
    QpcTimer m_timer;     // +0x10
    bool8_t  m_hintShown; // +0x18
    uint8_t  _pad_19[7];  // +0x19

    __declspec(noinline) LoadingHintScreenRotating(MenuController *ctrl, const char *pageName);
    virtual void OnEvent2(uint32_t argA, uint32_t argB) {}
    void RequestHint();
    virtual void Update();
}; // sizeof = 0x20

class LoadingHintScreenBaseDescriptor {
public:
    uint32_t               m_vtable; // +0x00
    void                  *m_next;   // +0x04
    LoadingHintScreenBase *m_screen; // +0x08
    const char            *m_name;   // +0x0C

    LoadingHintScreenBase *GetOrCreate(MenuController *ctrl);
};

class LoadingHintScreenRotatingDescriptor {
public:
    uint32_t                   m_vtable; // +0x00
    void                      *m_next;   // +0x04
    LoadingHintScreenRotating *m_screen; // +0x08
    const char                *m_name;   // +0x0C

    LoadingHintScreenRotating *GetOrCreate(MenuController *ctrl);
};

// =========================================================================
// OnlineMenuController
// =========================================================================

struct VoiceChatSlot {
    int32_t m_state;       // +0x00
    int32_t m_playerId;    // +0x04
    float   m_stopTimeSec; // +0x08
    bool8_t m_active;      // +0x0C
    uint8_t _pad_0D[3];

    __forceinline VoiceChatSlot()
        : m_state(0), m_playerId(0), m_stopTimeSec(0.0f), m_active(0) {}
}; // size = 0x10

class OnlineMenuController : public MenuController {
public:
    VoiceChatSlot   m_voiceChatSlots[3];    // +0x30..+0x5F
    uint8_t         _pad_60[0x60];          // +0x60..+0xBF
    MmDkCResSprite *m_playerIconSprites[8]; // +0xC0..+0xDF
    uint8_t         _pad_E0[0x15];          // +0xE0..+0xF4
    uint8_t         m_selectedPlayerIdx;    // +0xF5
    bool8_t         m_useLuaTalkingStatus;  // +0xF6
    bool8_t         m_fieldF7;              // +0xF7
    bool8_t         m_fieldF8;              // +0xF8
    uint8_t         _pad_F9[0x03];          // sizeof = 0xFC

    OnlineMenuController(MenuScreenListProvider *provider);
    virtual void ResetState();
    virtual void UpdateImpl(uint32_t timeMs, bool8_t useOverlay) {}
    virtual void OnLoaded() {}

    __forceinline void CallVirtualResetState() {
        static_cast<MenuController *>(this)->ResetState();
    }

    void SetJoinResult(bool8_t success);
    void HideVoiceChatSlot(int32_t slotIdx);
    uint8_t GetSelectedPlayerIndex() const;
    void BindPlayerIconSprites();
    bool IsVoiceChatOutroPlaying(int32_t slotIndex);
    void StopVoiceChatSlot(int32_t playerId);
    void StopAllVoiceChatSlots();
    void SetSelectedPlayerIndex(uint8_t playerIdx);
    void BindPlayerAvatarIcon(uint8_t playerIdx);
    void SetUseLuaTalkingStatus(bool8_t enabled);

    void *operator new(size_t size);
};

#define DSF_SP_HUD_ONLINE_STATIC_ASSERT(cond, name) typedef char dsf_sp_hud_online_sa_##name[(cond) ? 1 : -1]
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(WorldNumericMarker) == 0x44, WorldNumericMarker_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(WorldNumericMarker, m_transform) == 0, WorldNumericMarker_m_transform);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(WorldNumericMarker, m_value) == 0x40, WorldNumericMarker_m_value);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(MenuController) == 0x30, MenuController_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(HudMinimapSlot) == 0x18, HudMinimapSlot_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMinimapSlot, m_textureBound) == 0, HudMinimapSlot_m_textureBound);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMinimapSlot, m_sprite) == 4, HudMinimapSlot_m_sprite);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(DareEntry) == 0x34, DareEntry_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(DareEntry, m_callback) == 0x2C, DareEntry_m_callback);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(CreditEntry) == 0x28, CreditEntry_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(CreditEntry, m_slotIndex) == 0x10, CreditEntry_m_slotIndex);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(CreditEntry, m_amount) == 0x18, CreditEntry_m_amount);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(CreditLineSlot) == 0x14, CreditLineSlot_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(CreditLineSlot, m_titleTextObj) == 0, CreditLineSlot_m_titleTextObj);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(CreditLineSlot, m_amountTextObj) == 4, CreditLineSlot_m_amountTextObj);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(LoadingHintScreenBase) == 0x20, LoadingHintScreenBase_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(LoadingHintScreenRotating) == 0x20, LoadingHintScreenRotating_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(VoiceChatSlot) == 0x10, VoiceChatSlot_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(VoiceChatSlot, m_stopTimeSec) == 8, VoiceChatSlot_m_stopTimeSec);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(VoiceChatSlot, m_active) == 12, VoiceChatSlot_m_active);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(ProfileManager, m_activeWillpower) == 0x14C, ProfileManager_m_activeWillpower);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_profileManager) == 0x36C, Engine_m_profileManager);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_gameWorldCoordinator) == 0x3B4, Engine_m_gameWorldCoordinator);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_zapController) == 0x678, Engine_m_zapController);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_gamerTagManager) == 0x718, Engine_m_gamerTagManager);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_localPlayerCount) == 0x744, Engine_m_localPlayerCount);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(Engine, m_minimapManager) == 0x760, Engine_m_minimapManager);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(MmDkMenu, m_varStore) == 0x50, MmDkMenu_m_varStore);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(MenuDescriptor) == 0x2C, MenuDescriptor_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(WidgetEventInfo, m_name) == 0x4, WidgetEventInfo_m_name);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iCarSpeed) == 0, HudMenuVars_iCarSpeed);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iCarSpeed_p2) == 0x4, HudMenuVars_iCarSpeed_p2);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iCar_Damage) == 0x8, HudMenuVars_iCar_Damage);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iSpeedometer_Km) == 0xC, HudMenuVars_iSpeedometer_Km);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, L_iMinimap_Display) == 0x10, HudMenuVars_L_iMinimap_Display);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iCredits_Bank) == 0x2C, HudMenuVars_iCredits_Bank);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iSS_zap_stats_show) == 0x3C, HudMenuVars_iSS_zap_stats_show);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, iSS_zap_blocked) == 0x4C, HudMenuVars_iSS_zap_blocked);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, PC_OfflineMode) == 0x60, HudMenuVars_PC_OfflineMode);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(HudMenuVars, m_flags64) == 0x64, HudMenuVars_m_flags64);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(LoadingScreenMenuController) == 0x34, LoadingScreenMenuController_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(SocialOverlayMenuController) == 0x3C, SocialOverlayMenuController_size);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(sizeof(OnlineMenuController) == 0xFC, OnlineMenuController_size);
#undef DSF_SP_HUD_ONLINE_STATIC_ASSERT

#endif // DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H
