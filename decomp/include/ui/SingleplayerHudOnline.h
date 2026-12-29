#ifndef DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H
#define DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H

#define _HAS_EXCEPTIONS 0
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

template <typename T>
struct ServiceProxy {
    T *ptr;
    ServiceProxy(T *p) : ptr(p) {}
    T *operator->() { return ptr; }
};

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

class PlatformHost {
public:
    DSF_VSLOT_PAD_16(p0);
    virtual void p1_0();          // +0x40 (slot 16)
    virtual int32_t UseMetricUnits(); // +0x44 (slot 17)
};

class __declspec(align(8)) ProfileManager {
public:
    uint8_t _pad_00[0x14C];
    int32_t m_activeWillpower; // +0x14C
};

class ZapController {
public:
    bool8_t IsInZapOrTransitioning(int32_t playerIdx);
};

class OnlineSessionService {
public:
    bool8_t IsOfflineMode();
};

class UiTextRenderer {
public:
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

class GamerTagManager {
public:
    virtual void g0_0();                                                       // +0x00 (0)
    virtual void g0_1();                                                       // +0x04 (1)
    virtual float GetVehicleSpeed(int32_t playerIdx);                          // +0x08 (2)
    virtual void g0_3();                                                       // +0x0C (3)
    virtual void g1_0();                                                       // +0x10 (4)
    virtual bool8_t IsHudSpeedActive();                                        // +0x14 (5)
    virtual void g1_2();                                                       // +0x18 (6)
    virtual void g1_3();                                                       // +0x1C (7)
    DSF_VSLOT_PAD_4(g2);                                                       // +0x20..+0x2C (8..11)
    DSF_VSLOT_PAD_4(g3);                                                       // +0x30..+0x3C (12..15)
    DSF_VSLOT_PAD_16(g4);                                                      // +0x40..+0x7C (16..31)
    DSF_VSLOT_PAD_4(g5);                                                       // +0x80..+0x8C (32..35)
    DSF_VSLOT_PAD_4(g6);                                                       // +0x90..+0x9C (36..39)
    DSF_VSLOT_PAD_4(g7);                                                       // +0xA0..+0xAC (40..43)
    virtual void g8_0();                                                       // +0xB0 (44)
    virtual void FormatCredits(int32_t amount, char *outBuf, bool8_t showSign);// +0xB4 (45)
    virtual void *GetHudFont();                                                // +0xB8 (46)
    virtual void g8_3();                                                       // +0xBC (47)
    virtual void g9_0();                                                       // +0xC0 (48)
    virtual UiTextRenderer *GetTextRenderer();                                 // +0xC4 (49)
    virtual void g9_2();                                                       // +0xC8 (50)
    virtual void g9_3();                                                       // +0xCC (51)
    DSF_VSLOT_PAD_4(g10);                                                      // +0xD0..+0xDC (52..55)
    DSF_VSLOT_PAD_4(g11);                                                      // +0xE0..+0xEC (56..59)
    DSF_VSLOT_PAD_4(g12);                                                      // +0xF0..+0xFC (60..63)
    DSF_VSLOT_PAD_16(g13);                                                     // +0x100..+0x13C (64..79)
    DSF_VSLOT_PAD_16(g14);                                                     // +0x140..+0x17C (80..95)
    virtual void RequestUnlockTexture(const uint64_t *uid);                    // +0x180 (96)
    virtual void g15_1();                                                      // +0x184 (97)
    virtual void CancelPendingUnlockTexture();                                 // +0x188 (98)
    virtual void g15_3();                                                      // +0x18C (99)
    DSF_VSLOT_PAD_4(g16);                                                      // +0x190..+0x19C (100..103)
    DSF_VSLOT_PAD_4(g17);                                                      // +0x1A0..+0x1AC (104..107)
    DSF_VSLOT_PAD_4(g18);                                                      // +0x1B0..+0x1BC (108..111)
    DSF_VSLOT_PAD_4(g19);                                                      // +0x1C0..+0x1CC (112..115)
    virtual void g20_0();                                                      // +0x1D0 (116)
    virtual void g20_1();                                                      // +0x1D4 (117)
    virtual void g20_2();                                                      // +0x1D8 (118)
    virtual const uint16_t *GetWorldIconString();                              // +0x1DC (119)
};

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

class MenuScreenListProvider {
public:
    virtual void VSlot00();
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
    virtual void VSlot03(); // +0x0C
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

struct HudMenuVars {
    int32_t *iCarSpeed;              // +0x00 (HUD +0x30)
    int32_t *iCarSpeed_p2;           // +0x04 (HUD +0x34)
    int32_t *iCar_Damage;            // +0x08 (HUD +0x38)
    int32_t *iSpeedometer_Km;        // +0x0C (HUD +0x3C)
    int32_t *L_iMinimap_Display;     // +0x10 (HUD +0x40)
    int32_t *L_iMinimap_SS_Display;  // +0x14 (HUD +0x44)
    int32_t *iDare_Accept;           // +0x18 (HUD +0x48)
    int32_t *iShowPIP;               // +0x1C (HUD +0x4C)
    int32_t *iShowPreviewPIP;        // +0x20 (HUD +0x50)
    int32_t *iWillpower_Reward;      // +0x24 (HUD +0x54)
    int32_t *L_Dare_Complete_Playing;// +0x28 (HUD +0x58)
    int32_t *iCredits_Bank;          // +0x2C (HUD +0x5C)
    int32_t *iCredits_Bank_Flash;    // +0x30 (HUD +0x60)
    int32_t *iZapThumbnail;          // +0x34 (HUD +0x64)
    int32_t *L_iZapThumbnail;        // +0x38 (HUD +0x68)
    int32_t *iSS_p1_zap_stats_show;  // +0x3C (HUD +0x6C)
    int32_t *iSS_p2_zap_stats_show;  // +0x40 (HUD +0x70)
    int32_t *iZap_Reticule;          // +0x44 (HUD +0x74)
    int32_t *iZap_Blocked;           // +0x48 (HUD +0x78)
    int32_t *iSS_zap_blocked[2];     // +0x4C (HUD +0x7C, +0x80)
    int32_t *iGoogleMap_Display;     // +0x54 (HUD +0x84)
    int32_t *iSS_p1_zap_cursor;      // +0x58 (HUD +0x88)
    int32_t *iSS_p2_zap_cursor;      // +0x5C (HUD +0x8C)
    int32_t *PC_OfflineMode;         // +0x60 (HUD +0x90)
    bool     m_ssZapBlockedCache[2]; // +0x64 (HUD +0x94..+0x95)
    uint8_t  _pad_66[2];             // +0x66 (HUD +0x96..+0x97)
}; // size = 0x68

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
            if (m_menuVars.m_ssZapBlockedCache[playerIdx] != isBlocked) {
                *m_menuVars.iSS_zap_blocked[playerIdx] = isBlocked ? 1 : 0;
                m_menuVars.m_ssZapBlockedCache[playerIdx] = isBlocked;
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
        static float s_qpcFreq = GetQpcFrequencyFloat();
        return static_cast<float>(delta) / s_qpcFreq;
    }
};

class LoadingHintScreenRotating : public MenuScreen {
public:
    QpcTimer m_timer;     // +0x10
    bool8_t  m_hintShown; // +0x18
    uint8_t  _pad_19[7];  // +0x19

    __declspec(noinline) LoadingHintScreenRotating(MenuController *ctrl, const char *pageName);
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
    uint32_t m_unk00;  // +0x00
    uint32_t m_unk04;  // +0x04
    float    m_timer;  // +0x08
    bool8_t  m_active; // +0x0C
    uint8_t  _pad_0D[3];

    __forceinline VoiceChatSlot()
        : m_unk00(0), m_unk04(0), m_timer(0.0f), m_active(0) {}
}; // size = 0x10

class OnlineMenuController : public MenuController {
public:
    VoiceChatSlot m_voiceChatSlots[3];   // +0x30..+0x5F
    uint8_t       _pad_60[0x95];         // +0x60..+0xF4
    uint8_t       m_selectedPlayerIdx;   // +0xF5
    bool8_t       m_useLuaTalkingStatus; // +0xF6
    bool8_t       m_fieldF7;             // +0xF7
    bool8_t       m_fieldF8;             // +0xF8

    OnlineMenuController(MenuScreenListProvider *provider);
    virtual void ResetState();

    __forceinline void CallVirtualResetState() {
        static_cast<MenuController *>(this)->ResetState();
    }

    void SetJoinResult(bool8_t success);
    void HideVoiceChatSlot(int32_t slotIdx);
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
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(VoiceChatSlot, m_timer) == 8, VoiceChatSlot_m_timer);
DSF_SP_HUD_ONLINE_STATIC_ASSERT(offsetof(VoiceChatSlot, m_active) == 12, VoiceChatSlot_m_active);
#undef DSF_SP_HUD_ONLINE_STATIC_ASSERT

#endif // DSF_SPIKE_SINGLEPLAYER_HUD_ONLINE_H
