#ifndef DSF_SPIKE_TU04_MOOD_LOADING_ONLINE_ERROR_H
#define DSF_SPIKE_TU04_MOOD_LOADING_ONLINE_ERROR_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif

#include "ui/PauseMenuState.h"
#include "render/ResourcePendingRefCount.h"
#include "common/dsf_base.h"
#include "audio/GameSoundManager.h"
#include "audio/AudioManagerService.h"
#include "common/PoolListLink.h"
#include "network/NetworkEvent.h"
#include "common/LoadingScreenManager.h"
#include <stddef.h>
#include <string.h>
#include <algorithm>
#include <functional>
#include <iterator>
#include <new>
#include "common/MoodManager.h"

// =========================================================================
// External Globals & C Functions
// =========================================================================

extern void __cdecl GameAllocator_Free(void *ptr);

extern int32_t g_ZapLevel_Five;
extern int32_t g_ZapLevel_Six;
extern int32_t g_ZapLevel_Seven;
extern int32_t g_ZapLevel_Eight;
extern const wchar_t *g_OnlineErrorButtonRetryId;
extern const wchar_t *g_OnlineErrorButtonOkId;
extern const int32_t g_InvalidPlatformUserId;
extern const char *g_OrbitStringEmptyBuf;

// =========================================================================
// Common Value / Helper Types
// =========================================================================

class ZapLevel {
public:
    int32_t m_level;
    ZapLevel &AssignValidated(const ZapLevel &rhs);
};

// =========================================================================
// ReplayVec4 & ReplayMoodState
// =========================================================================

#include "common/ScalarFloatInVec.h"

struct ReplayVec4 {
    float x;
    float y;
    float z;
    float w;

    void SetX(ScalarFloatInVec f) { x = f; }
    void SetY(ScalarFloatInVec f) { y = f; }
    void SetZ(ScalarFloatInVec f) { z = f; }
    void SetW(ScalarFloatInVec f) { w = f; }

    __declspec(noinline) Vec4f UnpackToVec4() const;
};

__declspec(noinline) ReplayVec4 __cdecl ReplayVec4_PackFromVec4(const Vec4f &v);

struct ReplayMoodState {
    ReplayVec4    vec4_params[20];   // +0x000
    float         scalar_params[48]; // +0x140
    MoodBlendSlot blend_slots[2];    // +0x200
    float         group_weights[14]; // +0x210

    ReplayMoodState(const MoodState &src);
    MoodState UnpackToRuntime() const;
};

// External std::copy instantiations from TU-03/TU-04
extern float * __cdecl Stl_CheckedCopy_Float48(const float *first, const float *last, float *dst);
extern MoodBlendSlot * __cdecl Stl_CheckedCopy_MoodBlendSlot2(const MoodBlendSlot *first, const MoodBlendSlot *last, MoodBlendSlot *dst);
extern float * __cdecl Stl_CheckedCopy_Float14(const float *first, const float *last, float *dst);

// =========================================================================
// External Subsystems & Engine
// =========================================================================

class Camera {
public:
    void **m_vftable; // +0x00
    int32_t GetBehaviourType() const;
};

struct CameraHandle {
    Camera *ptr;
    CameraHandle() : ptr(0) {}
    CameraHandle(Camera *p) : ptr(p) {}
    CameraHandle(const CameraHandle &rhs) : ptr(rhs.ptr) {}
};

class PlayerVehicleMgr {
public:
    CameraHandle GetViewportCamera(int32_t playerIdx);
};

class AsyncFChunkLoader {
public:
    void **m_vftable; // +0x00
    void ReleaseRequest(void **req);
};

class IHudManager {
public:
    virtual void vslot000() = 0;
    virtual void vslot004() = 0;
    virtual void vslot008() = 0;
    virtual void vslot00C() = 0;
    virtual void vslot010() = 0;
    virtual void vslot014() = 0;
    virtual void vslot018() = 0;
    virtual void vslot01C() = 0;
    virtual void vslot020() = 0;
    virtual void vslot024() = 0;
    virtual void vslot028() = 0;
    virtual void vslot02C() = 0;
    virtual void vslot030() = 0;
    virtual void vslot034() = 0;
    virtual void vslot038() = 0;
    virtual void vslot03C() = 0;
    virtual void vslot040() = 0;
    virtual void vslot044() = 0;
    virtual void vslot048() = 0;
    virtual void vslot04C() = 0;
    virtual void vslot050() = 0;
    virtual void vslot054() = 0;
    virtual void vslot058() = 0;
    virtual void vslot05C() = 0;
    virtual void vslot060() = 0;
    virtual void vslot064() = 0;
    virtual void vslot068() = 0;
    virtual void vslot06C() = 0;
    virtual void vslot070() = 0;
    virtual void vslot074() = 0;
    virtual void vslot078() = 0;
    virtual void vslot07C() = 0;
    virtual void vslot080() = 0;
    virtual void vslot084() = 0;
    virtual void vslot088() = 0;
    virtual void vslot08C() = 0;
    virtual void vslot090() = 0;
    virtual void vslot094() = 0;
    virtual void vslot098() = 0;
    virtual void vslot09C() = 0;
    virtual void vslot0A0() = 0;
    virtual void vslot0A4() = 0;
    virtual void vslot0A8() = 0;
    virtual void vslot0AC() = 0;
    virtual void vslot0B0() = 0;
    virtual void vslot0B4() = 0;
    virtual void vslot0B8() = 0;
    virtual void vslot0BC() = 0;
    virtual void vslot0C0() = 0;
    virtual void vslot0C4() = 0;
    virtual void vslot0C8() = 0;
    virtual void vslot0CC() = 0;
    virtual void vslot0D0() = 0;
    virtual void vslot0D4() = 0;
    virtual void vslot0D8() = 0;
    virtual void vslot0DC() = 0;
    virtual void vslot0E0() = 0;
    virtual void vslot0E4() = 0;
    virtual void vslot0E8() = 0;
    virtual void vslot0EC() = 0;
    virtual void vslot0F0() = 0;
    virtual void vslot0F4() = 0;
    virtual void vslot0F8() = 0;
    virtual void vslot0FC() = 0;
    virtual void vslot100() = 0;
    virtual void vslot104() = 0;
    virtual void vslot108() = 0;
    virtual void vslot10C() = 0;
    virtual void vslot110() = 0;
    virtual void vslot114() = 0;
    virtual void vslot118() = 0;
    virtual void vslot11C() = 0;
    virtual void vslot120() = 0;
    virtual void vslot124() = 0;
    virtual void vslot128() = 0;
    virtual void vslot12C() = 0;
    virtual void vslot130() = 0;
    virtual void vslot134() = 0;
    virtual void vslot138() = 0;
    virtual void vslot13C() = 0;
    virtual void vslot140() = 0;
    virtual void vslot144() = 0;
    virtual void vslot148() = 0;
    virtual void vslot14C() = 0;
    virtual void vslot150() = 0;
    virtual void vslot154() = 0;
    virtual void vslot158() = 0;
    virtual void vslot15C() = 0;
    virtual void vslot160() = 0;
    virtual void vslot164() = 0;
    virtual void vslot168() = 0;
    virtual void vslot16C() = 0;
    virtual void vslot170() = 0;
    virtual void vslot174() = 0;
    virtual void vslot178() = 0;
    virtual void vslot17C() = 0;
    virtual void vslot180() = 0;
    virtual void vslot184() = 0;
    virtual void vslot188() = 0;
    virtual void vslot18C() = 0;
    virtual void vslot190() = 0;
    virtual void vslot194() = 0;
    virtual void vslot198() = 0;
    virtual void vslot19C() = 0;
    virtual void vslot1A0() = 0;
    virtual void vslot1A4() = 0;
    virtual void vslot1A8() = 0;
    virtual void vslot1AC() = 0;
    virtual void vslot1B0() = 0;
    virtual void vslot1B4() = 0;
    virtual void vslot1B8() = 0;
    virtual void vslot1BC() = 0;
    virtual void vslot1C0() = 0;
    virtual void vslot1C4() = 0;
    virtual void vslot1C8() = 0;
    virtual void vslot1CC() = 0;
    virtual void vslot1D0() = 0;
    virtual void vslot1D4() = 0;
    virtual void vslot1D8() = 0;
    virtual void vslot1DC() = 0;
    virtual void vslot1E0() = 0;
    virtual void vslot1E4() = 0;
    virtual void vslot1E8() = 0;
    virtual void vslot1EC() = 0;
    virtual void vslot1F0() = 0;
    virtual void vslot1F4() = 0;
    virtual void vslot1F8() = 0;
    virtual void vslot1FC() = 0;
    virtual void vslot200() = 0;
    virtual void vslot204() = 0;
    virtual void vslot208() = 0;
    virtual void vslot20C() = 0;
    virtual void vslot210() = 0;
    virtual void vslot214() = 0;
    virtual void vslot218() = 0;
    virtual int32_t SetHudIntParam(const char *menuName, const char *varName, int32_t val) = 0; // +0x21C
};

class OnlineErrorManager;
typedef void (__cdecl *OnlineErrorDialogEventFn)(void *, void *, int32_t);

class DialogHost {
public:
    int32_t OpenSimple(
        uint32_t flags,
        void *tracker,
        OnlineErrorManager *owner,
        void *callbackFn,
        const wchar_t *title,
        const wchar_t *body,
        const wchar_t *button);
};

// Prefix only. The full manager includes the performance counter at +0x12768.
class __declspec(align(8)) FrontendMenuManager {
public:
    uint32_t   m_pad00;      // +0x00
    DialogHost m_dialogHost; // +0x04

    void SetLayerInputBlocked(int32_t layer, bool8_t blocked);
};
typedef char assert_menu_prefix_alignment[__alignof(FrontendMenuManager) == 8 ? 1 : -1];
typedef char assert_dialog_host_offset[offsetof(FrontendMenuManager, m_dialogHost) == 4 ? 1 : -1];

class ISuspendableSystem {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual void vslot14() = 0;
    virtual void vslot18() = 0;
    virtual void vslot1C() = 0;
    virtual void vslot20() = 0;
    virtual void vslot24() = 0;
    virtual void Resume() = 0;  // +0x28
    virtual void vslot2C() = 0;
    virtual void vslot30() = 0;
    virtual void vslot34() = 0;
    virtual void Suspend() = 0; // +0x38
};

struct OverlayPtrArg {
    void *ptr;
    OverlayPtrArg(void *p) : ptr(p) {}
    OverlayPtrArg(const OverlayPtrArg &rhs) : ptr(rhs.ptr) {}
};

class IOverlayRenderable;
template <typename T> struct CopyPtrHandle;

class OverlayRenderLayer {
public:
    void AddOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(CopyPtrHandle<IOverlayRenderable> overlay);
    void RemoveOverlay(OverlayPtrArg overlay);
};

class OnlineSessionBaseManager {
public:
    uint8_t m_pad_00[0x3C];
    int32_t m_onlineSessionActive; // +0x3C
    uint8_t m_pad_40[0x5C];
    bool8_t m_isSessionReady;      // +0x9C

    void ResetInvite();
};

#include "common/FlowStatePtrArg.h"

class IPauseMenuFlowManager {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void TransitionTo(int32_t stateId, const char *name, FlowStatePtrArg arg) = 0; // +0x10
};

class PlatformUserService {
public:
    uint8_t m_pad_00[0x90];
    int32_t m_activeUserId; // +0x90
};

class NetworkManager {
public:
    uint8_t m_pad_000[0x488];
    int32_t m_lobbyState; // +0x488

    __declspec(noinline) bool IsLANMode();
};

#include "common/ServiceSlotRef.h"

template <typename T>
struct PtrHandle {
    T *ptr;
    T *operator->() const { return ptr; }
    bool operator!=(const T *rhs) const { return ptr != rhs; }
};

class Engine {
public:
    uint8_t                      m_pad_000[0x30];
    IPauseMenuFlowManager       *m_pauseMenuFlowManager;     // +0x030
    uint8_t                      m_pad_034[0x1C];
    AudioManager                *m_audioManager;             // +0x050
    uint8_t                      m_pad_054[0x1A0];
    AsyncFChunkLoader           *m_asyncFChunkLoader;        // +0x1F4
    uint8_t                      m_pad_1F8[0x64];
    GameSoundManager            *m_gameSoundManager;         // +0x25C
    uint8_t                      m_pad_260[0x5C];
    ISuspendableSystem          *m_controller;               // +0x2BC
    ISuspendableSystem          *m_cameraSubController;      // +0x2C0
    uint8_t                      m_pad_2C4[0x6C];
    OverlayRenderLayer          *m_overlayRenderLayer;       // +0x330
    uint8_t                      m_pad_334[0x3C];
    PlatformUserService         *m_platformUserService;      // +0x370
    uint8_t                      m_pad_374[0x248];
    NetworkManager              *m_networkManager;           // +0x5BC
    uint8_t                      m_pad_5C0[0x70];
    OnlineSessionBaseManager    *m_onlineSessionBaseManager; // +0x630
    uint8_t                      m_pad_634[0x50];
    PtrHandle<PlayerVehicleMgr>  m_playerVehicleMgr;         // +0x684
    uint8_t                      m_pad_688[0x90];
    IHudManager                 *m_hudManager;               // +0x718
    FrontendMenuManager      *m_frontendOverlayManager;   // +0x71C

    static Engine *s_instance;
    static Engine * __cdecl GetSingleton();

    static __forceinline Engine *Get() {
        if (s_instance == 0) {
            s_instance = GetSingleton();
        }
        return s_instance;
    }

    static inline ServiceSlotRef<AudioManager> GetAudioManager() {
        ServiceSlotRef<AudioManager> r;
        r.ptr = Get()->m_audioManager;
        return r;
    }

    static inline ServiceSlotRef<AsyncFChunkLoader> GetAsyncFChunkLoader() {
        ServiceSlotRef<AsyncFChunkLoader> r;
        r.ptr = Get()->m_asyncFChunkLoader;
        return r;
    }

    static inline ServiceSlotRef<PlatformUserService> GetPlatformUserService() {
        ServiceSlotRef<PlatformUserService> r;
        r.ptr = Get()->m_platformUserService;
        return r;
    }
};

// =========================================================================
// LoadingScreenManager
// =========================================================================

struct MmDkMenuVarTable {
    int32_t *FindVariable(const char *name, int32_t flags);
};

struct MmDkMenu {
    uint32_t         m_pad_00[0x50 / 4];
    MmDkMenuVarTable m_varTable; // +0x50
};

class MenuController;
extern MenuController * __cdecl MenuRegistry_GetControllerByName(const char *name);

// =========================================================================
// Hermes & OrbitString
// =========================================================================

class HermesAsyncCallContextBase {
public:
    void *m_callback; // +0x04

    virtual ~HermesAsyncCallContextBase() {}
    HermesAsyncCallContextBase();
};

class HermesAsyncCallContextWithData : public HermesAsyncCallContextBase {
public:
    void *m_userData; // +0x08

    HermesAsyncCallContextWithData(void *userData);
};

class HermesLANService {
public:
    bool IsLANMode();
};

extern HermesLANService * __cdecl Hermes_GetLANService();

class HermesSessionSubObj {
public:
    uint8_t m_pad_00[0x20]; // PC 1.04 0x009E61F5 / 0x006E4CD1: 0x20 B
    ~HermesSessionSubObj();
};

class HermesSessionDescriptor : public HermesAsyncCallContextBase {
public:
    uint8_t             m_pad_08[8];
    HermesSessionSubObj m_subObj; // +0x10

    HermesSessionDescriptor *ScalarDeletingDtor(uint8_t flags);
};

class OrbitString {
public:
    const char *m_data;

    uint32_t GetCapacity() const;
};

// =========================================================================
// OnlineErrorManager
// =========================================================================

#include "network/IOnlineErrorListener.h"

struct OnlineErrorListenerPtr {
    IOnlineErrorListener *m_ptr;
    OnlineErrorListenerPtr() {}
    OnlineErrorListenerPtr(IOnlineErrorListener *p) : m_ptr(p) {}
};

// Listener nodes own the value. The end of the list holds only the two links.
template <>
struct TU04PoolStorage<OnlineErrorListenerPtr, 10> {
    typedef dsf::PoolListNode<OnlineErrorListenerPtr> Node;

    Node     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    Node      storage[10];

    __forceinline TU04PoolStorage()
        : pool_free_head(storage), free_count(0), active_count(0) {}
};

template <>
struct TU04PoolSentinel<OnlineErrorListenerPtr> {
    typedef dsf::PoolListLink<OnlineErrorListenerPtr> Link;
    Link sentinel;
};

template <>
struct TU04FixedPoolList<OnlineErrorListenerPtr, 10>
    : TU04PoolStorage<OnlineErrorListenerPtr, 10>, TU04PoolSentinel<OnlineErrorListenerPtr> {
    __forceinline TU04FixedPoolList() {
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }

    TU04FixedPoolList(const TU04FixedPoolList &rhs);
    void Remove(const OnlineErrorListenerPtr &val);
};

typedef TU04FixedPoolList<OnlineErrorListenerPtr, 10> OnlineErrorListenerList;
DSF_LAYOUT_ASSERT(sizeof(OnlineErrorListenerList::Node) == 12, online_error_node_size);
DSF_LAYOUT_ASSERT(sizeof(OnlineErrorListenerList::Link) == 8, online_error_link);
DSF_LAYOUT_ASSERT(sizeof(TU04PoolStorage<OnlineErrorListenerPtr, 10>) == 0x84, online_error_storage_size);
DSF_LAYOUT_ASSERT(sizeof(OnlineErrorListenerList) == 0x8C, online_error_list_size);

extern void __cdecl OnlineErrorManager_OnErrorDialogEvent();

class OnlineErrorManager {
public:
    int32_t                                      m_pendingErrorCode;      // +0x00
    bool8_t                                      m_hasDeferredError;      // +0x04
    bool8_t                                      m_isDialogOpen;          // +0x05
    bool8_t                                      m_suppressDialogFlag;    // +0x06
    bool8_t                                      m_deferErrorsFlag;       // +0x07
    bool8_t                                      m_fatalErrorLatched;     // +0x08
    uint8_t                                      m_pad_09[3];
    TU04FixedPoolList<void *, 4>                 m_dialogCallbackTracker; // +0x0C (size 0x44)
    OnlineErrorListenerList                       m_listeners;            // +0x50 (size 0x8C)
    int32_t                                      m_activeDialogHandle;    // +0xDC
    IOnlineErrorListener                         m_defaultListener;       // +0xE0

    OnlineErrorManager();

    __declspec(noinline) const wchar_t *GetBodyStringId(int32_t errorCode);
    __declspec(noinline) const wchar_t *GetTitleStringId(int32_t errorCode);
    __declspec(noinline) int32_t GetRecoveryAction(int32_t errorCode);
    void UnregisterListener(IOnlineErrorListener *listener);
    __declspec(noinline) void RegisterListener(IOnlineErrorListener *listener);
    bool AnyListenerSuppressesError(int32_t errorCode);
    bool NotifyListenersOnError(int32_t errorCode);
    __declspec(noinline) void ShowErrorDialog(int32_t errorCode, uint32_t flags);
    __declspec(noinline) void ResetSessionAndExitToMenu();
    bool NotifyListenersPreDialog(int32_t errorCode);
    void ShowPendingErrorIfSignedIn();
    void ShowPendingErrorOnMenuEnter();
    __declspec(noinline) void DispatchRecoveryAction();
    void FlushDeferredError();
};


#define DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(cond, name) typedef char dsf_mood_loading_online_err_sa_##name[(cond) ? 1 : -1]
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(sizeof(ReplayMoodState) == 0x248, ReplayMoodState_size);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(ReplayMoodState, vec4_params) == 0, ReplayMoodState_vec4_params);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(ReplayMoodState, scalar_params) == 0x140, ReplayMoodState_scalar_params);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(ReplayMoodState, blend_slots) == 0x200, ReplayMoodState_blend_slots);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(ReplayMoodState, group_weights) == 0x210, ReplayMoodState_group_weights);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(FrontendMenuManager, m_dialogHost) == 0x04, FrontendMenuManager_m_dialogHost);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_onlineSessionActive) == 0x3C, OnlineSessionBaseManager_m_onlineSessionActive);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(OnlineSessionBaseManager, m_isSessionReady) == 0x9C, OnlineSessionBaseManager_m_isSessionReady);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(PlatformUserService, m_activeUserId) == 0x90, PlatformUserService_m_activeUserId);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(NetworkManager, m_lobbyState) == 0x488, NetworkManager_m_lobbyState);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_pauseMenuFlowManager) == 0x30, Engine_m_pauseMenuFlowManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_audioManager) == 0x50, Engine_m_audioManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_asyncFChunkLoader) == 0x1F4, Engine_m_asyncFChunkLoader);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_gameSoundManager) == 0x25C, Engine_m_gameSoundManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_controller) == 0x2BC, Engine_m_controller);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_cameraSubController) == 0x2C0, Engine_m_cameraSubController);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_overlayRenderLayer) == 0x330, Engine_m_overlayRenderLayer);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_platformUserService) == 0x370, Engine_m_platformUserService);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_networkManager) == 0x5BC, Engine_m_networkManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_onlineSessionBaseManager) == 0x630, Engine_m_onlineSessionBaseManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_playerVehicleMgr) == 0x684, Engine_m_playerVehicleMgr);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_hudManager) == 0x718, Engine_m_hudManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(offsetof(MmDkMenu, m_varTable) == 0x50, MmDkMenu_m_varTable);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(sizeof(OnlineErrorManager) == 0xE4, OnlineErrorManager_size);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(sizeof(HermesSessionSubObj) == 0x20, HermesSessionSubObj_size);
DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT(sizeof(HermesSessionDescriptor) == 0x30, HermesSessionDescriptor_size);
#undef DSF_MOOD_LOADING_ONLINE_ERR_STATIC_ASSERT

#endif // DSF_SPIKE_TU04_MOOD_LOADING_ONLINE_ERROR_H
