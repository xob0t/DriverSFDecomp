#ifndef DSF_SPIKE_GARAGE_FRONTEND_H
#define DSF_SPIKE_GARAGE_FRONTEND_H

#include "common/EngineServiceSlot.h"
#include "common/SafeString.h"
#include "ui/PauseMenuState.h"
#include "render/RenderFrameCounter.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "common/dsf_base.h"
#include "camera/CameraAccessors.h"
#include "ui/FrontendOverlayManager.h"
#include "ui/FrontendMenuManager.h"
#include "render/ShiftSceneSnapshot.h"
#include "render/SkyCloudsRenderer.h"
#include "ui/MmDkVarTable.h"

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

// =========================================================================
// Forward Declarations & External C Functions
// =========================================================================

class Engine;
class SpoolSystem;
class ShiftRenderOwner;
class PlatformHost;
struct SimClock120Hz;
class CityState;
class EnvironmentLightingState;
struct MoodState;
struct ShaderParamBlock;
class ChallengeLeaderboardController;
class TransitionsManager;
class WorldRenderController;
class GamerTagManager;
class MinimapManager;
class WorldMarkerRenderer;
class SubtitleManager;
class MenuController;
class MenuDescriptor;
class ChunkReader;
class MmDkMenu;
class MmDkDisplayDriver;
class MmDkInputDriver;
class MmDkFsAdapter;
class MmDkResourceBridge;
class MmDkRenderContext;
class MmDkResourceManager;
class MmDkScriptContext;
class UiTextRenderer;

extern Engine *g_Engine;
extern uint32_t g_ShaderConstId_LowResMapUv;
extern uint32_t g_ShaderConstId_HiResMapAUv;
extern uint32_t g_ShaderParam_HiResMapATexture;
extern const uint64_t g_HiResMapATextureUid;
extern uint32_t g_ShaderConstId_ShiftShadowUvTransform;
extern uint32_t g_ShaderParam_ShiftShadowTexture;
extern const uint64_t g_HiResMapBTextureUid;
extern ShaderParamBlock *g_WorldEnvironmentShaderParamBlock;
extern uint32_t g_MmDkGlobalDisplayFlag;
struct lua_State;
extern lua_State *g_lua_State;
extern MmDkRenderContext *g_MmDkActiveRenderContext;
extern MmDkResourceBridge *g_MmDkResourceBridge;

#include "common/ServiceSlotRef.h"

struct ServiceHandle {
    void *ptr;
    ServiceHandle() {}
    ServiceHandle(void *p) : ptr(p) {}
    ServiceHandle(const ServiceHandle &other) : ptr(other.ptr) {}
};

extern Engine * __cdecl Engine_GetSingleton();
extern ServiceHandle __cdecl ClassFactory_CreateService(uint32_t classId);
extern void __cdecl GameAllocator_Free(void *ptr);

extern ShaderParamBlock * __cdecl ShaderParamBlock_AllocFromFrameArena_00BA96B0(uint32_t capacity);
extern void __cdecl EnvironmentClouds_BindScrollAndCoverageParams(ShaderParamBlock *block);
extern void __cdecl EnvironmentClouds_BindHorizonFadeParams(ShaderParamBlock *block);

extern void __cdecl CallLuaFunction(const char *funcName, const char *sig, ...);
extern void __cdecl lua_getfield(void *L, int32_t idx, const char *k);
extern int32_t __cdecl lua_type(void *L, int32_t idx);
extern int32_t __cdecl Lua_PCall(lua_State *L, int32_t nargs, int32_t nresults, int32_t unusedFlag);

extern MenuController * __cdecl MenuRegistry_GetControllerById(uint32_t menuId);
extern MenuDescriptor * __cdecl MenuRegistry_GetDescriptorById(uint32_t menuId);

extern MmDkRenderContext * __cdecl MmDk_GetSecondaryContext();
extern void __cdecl MmDk_SetSecondaryContext(MmDkRenderContext *ctx);

class AsyncTaskGroup {
public:
    void Wait();
    void Release();
    void Destruct();
    void Destroy();
};

// =========================================================================
// Engine & Subsystem Service Interfaces
// =========================================================================

class SpoolSystem {
public:
    uint32_t GetPackageBucketCapacity(int32_t packageId, int32_t arg);
    void RequestEntityChecked(int32_t packageId, uint16_t entityIdx, int32_t a3, int32_t a4);
    void UnrequestEntityWrapper(int32_t packageId, uint16_t entityIdx, int32_t a3, int32_t a4);
    bool IsLoaded(int32_t packageId, uint16_t entityIdx);
    bool8_t IsEntityBeingEvicted(int32_t packageId, uint16_t entityIdx);
    bool8_t IsPackageReadyForRequests(int32_t packageId);
};

class ShiftRenderOwner {
public:
    int32_t GetActiveViewportIndexClamped();
};

struct SystemTimeInfo {
    uint16_t year;        // +0x00
    uint8_t  month;       // +0x02
    uint8_t  dayOfWeek;   // +0x03
    uint8_t  day;         // +0x04
    uint8_t  hour;        // +0x05
    uint8_t  minute;      // +0x06
    uint8_t  second;      // +0x07
    uint16_t millisecond; // +0x08

    SystemTimeInfo()
        : year(0), month(0), dayOfWeek(0), day(0),
          hour(0), minute(0), second(0), millisecond(0) {}
};

#include "common/PlatformHost.h"

#include "common/SimClock120Hz.h"

#include "render/EnvironmentLightingState.h"

struct CityStateViewportSlot {
    uint32_t                  m_unk00;       // +0x00
    EnvironmentLightingState *m_envLighting; // +0x04
    uint8_t                   m_pad08[0x2EA8];
}; // size = 0x2EB0

class CityState {
public:
    CityStateViewportSlot m_viewports[2];
};

struct Color4f;

class TransitionsManager {
public:
    void StartTransition(int32_t slotType, const Color4f *color, int32_t audioMode,
                         float fadeTime, float holdTime, int32_t param7,
                         uint32_t flags, int32_t param9, int32_t viewportIdx,
                         int32_t param11);
    void StartTransitionColor(int32_t slotType, Color4f color, int32_t audioMode,
                              float fadeTime, float holdTime, int32_t param7,
                              uint32_t flags, int32_t param9, int32_t viewportIdx,
                              int32_t param11);
    void RenderLayer(void *renderCtx, int32_t layer);
};

#define DSF_VSLOT_PAD_4(p) \
    virtual void p##_0(); virtual void p##_1(); virtual void p##_2(); virtual void p##_3()
#define DSF_VSLOT_PAD_16(p) \
    DSF_VSLOT_PAD_4(p##_a); DSF_VSLOT_PAD_4(p##_b); DSF_VSLOT_PAD_4(p##_c); DSF_VSLOT_PAD_4(p##_d)

#include "common/GamerTagManager.h"

#include "ui/WorldMarkerRenderer.h"

class __declspec(align(8)) MinimapManager {
public:
    void **m_vftable; // +0x00
    void RenderHUDMarkerOverlay();
};

struct SpeechChannel;

class SubtitleManager {
public:
    void Initialize();
    void Shutdown();
    void ClearCompletionCallback(SpeechChannel *channel);
    void Update();
    bool IsMovieTrackPlaying(uint32_t trackCrc32);
    void StopTrack(uint32_t trackCrc32);
    void SetPaused(bool paused);
    void Render(void *renderCtx);
};

class Engine {
public:
    uint8_t                         m_pad_000[0x014];
    ShiftRenderOwner               *m_shiftRenderOwner;              // +0x014
    uint8_t                         m_pad_018[0x004];
    PlatformHost                   *m_platformHost;                  // +0x01C
    uint8_t                         m_pad_020[0x05C];
    SimClock120Hz * volatile        m_simClock120Hz;                 // +0x07C
    uint8_t                         m_pad_080[0x168];
    SubtitleManager                *m_subtitleManager;               // +0x1E8
    uint8_t                         m_pad_1EC[0x018];
    SpoolSystem * volatile          m_spoolSystem;                   // +0x204
    uint8_t                         m_pad_208[0x12C];
    CityState                      *m_cityState;                     // +0x334
    uint8_t                         m_pad_338[0x01C];
    TransitionsManager             *m_transitionsManager;            // +0x354
    uint8_t                         m_pad_358[0x060];
    WorldRenderController          *m_worldRenderController;         // +0x3B8
    uint8_t                         m_pad_3BC[0x35C];
    GamerTagManager                *m_gamerTagManager;               // +0x718
    FrontendOverlayManager         *m_frontendOverlayManager;        // +0x71C
    ChallengeLeaderboardController *m_challengeLeaderboardController;// +0x720
    uint8_t                         m_pad_724[0x03C];
    MinimapManager                 *m_minimapManager;                // +0x760
    uint8_t                         m_pad_764[0x004];
    WorldMarkerRenderer            *m_worldMarkerRenderer;           // +0x768

    static __forceinline Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    __forceinline ServiceSlotRef<SimClock120Hz> GetSimClockRef() {
        ServiceSlotRef<SimClock120Hz> ref;
        ref.ptr = m_simClock120Hz;
        return ref;
    }

    __forceinline ServiceSlotRef<SpoolSystem> GetSpoolSystemRef() {
        ServiceSlotRef<SpoolSystem> ref;
        ref.ptr = m_spoolSystem;
        return ref;
    }

    __forceinline ServiceSlotRef<SubtitleManager> GetSubtitleManagerRef() {
        ServiceSlotRef<SubtitleManager> ref;
        ref.ptr = m_subtitleManager;
        return ref;
    }
};

// =========================================================================
// ShaderParamBlock
// =========================================================================

#include "render/ShaderParamKey.h"

struct ShaderParamBlock {
    uint32_t        m_capacity;     // +0x00
    uint32_t        m_count;        // +0x04
    Vec4f          *m_valuesArray;  // +0x08
    ShaderParamKey *m_keysArray;    // +0x0C

    void AddTextureRef(const uint32_t *paramId, const uint64_t *texUid);
};

__declspec(noinline) Vec4f * __cdecl WorldMapUv_ComputeScaleOffset(
    Vec4f *out, float worldW, float worldH, float texW, float texH, float borderX, float borderY);
void __cdecl WorldShaderParams_BindLowResMapUv(ShaderParamBlock *block);
void __cdecl WorldShaderParams_BindHiResMapA(ShaderParamBlock *block);
void __cdecl WorldShaderParams_BindHiResMapB(ShaderParamBlock *block);
MoodState * __cdecl EnvironmentClouds_GetActiveMoodState();
float __cdecl EnvironmentClouds_GetScrollTimeSeconds(bool useRealtime);
void __cdecl WorldEnvironmentShaderBlock_BuildGlobalBlock();

// =========================================================================
// GarageManager, GarageVehicleGroup, GarageChallengeEntry, VehicleInfoRecord
// =========================================================================

struct GarageChallengeEntry {
    char     m_strA[16];     // +0x00
    char     m_strB[16];     // +0x10
    uint32_t m_data[8];      // +0x20

    GarageChallengeEntry &operator=(const GarageChallengeEntry &rhs);
    __forceinline GarageChallengeEntry(const GarageChallengeEntry &rhs) {
        for (int i = 0; i < 8; ++i) {
            m_data[i] = rhs.m_data[i];
        }
        Str_CopySafe(m_strA, 0x10, rhs.m_strA);
        Str_CopySafe(m_strB, 0x10, rhs.m_strB);
    }
};

struct GarageChallengeEntryList {
    GarageChallengeEntry m_entries[8]; // +0x000
    int32_t              m_count;      // +0x200

    GarageChallengeEntryList &operator=(const GarageChallengeEntryList &rhs);
};

void __cdecl GarageChallengeEntry_CopyRange(
    const GarageChallengeEntry *first,
    const GarageChallengeEntry *last,
    GarageChallengeEntry *dst);

struct VehicleInfoRecord {
    uint8_t  m_pad_00[0xA0];
    uint32_t m_unlockState;          // +0xA0
    uint32_t m_pad_A4;               // +0xA4
    uint32_t m_missionNetworkId;     // +0xA8
    char     m_unlockMissionName[64];// +0xAC

    void SetUnlockMission(const char *missionName);
};

template <typename T>
struct FixedVecIter {
    T *m_ptr;
    FixedVecIter() {}
    FixedVecIter(T *p) : m_ptr(p) {}
};

struct GarageVehicleGroup {
    struct VehicleList {
        uint32_t m_ids[20]; // +0x00
        int32_t  m_count;   // +0x50
    };

    VehicleList m_vehicles;    // +0x00
    char     m_groupName[16];  // +0x54
    char     m_groupCode[2];   // +0x64
    uint8_t  m_pad_66[2];      // +0x66
    uint32_t m_sortOrder;      // +0x68

    GarageVehicleGroup() { m_vehicles.m_count = 0; }
    GarageVehicleGroup(const GarageVehicleGroup &rhs);
    FixedVecIter<uint32_t> InsertSlot(FixedVecIter<uint32_t> pos, const uint32_t &val);
}; // size = 0x6C

struct GarageGroupVector {
    GarageVehicleGroup m_groups[40]; // +0x0000
    int32_t            m_count;      // +0x10E0

    FixedVecIter<GarageVehicleGroup> Insert(FixedVecIter<GarageVehicleGroup> pos, const GarageVehicleGroup &val);
};

#define GARAGE_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup::VehicleList, m_ids) == 0, assert_vehicle_ids);
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup::VehicleList, m_count) == 0x50, assert_vehicle_count);
GARAGE_STATIC_ASSERT(sizeof(GarageVehicleGroup::VehicleList) == 0x54, assert_vehicle_list_size);
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup, m_vehicles) == 0, assert_group_vehicles);
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup, m_groupName) == 0x54, assert_group_name);
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup, m_groupCode) == 0x64, assert_group_code);
GARAGE_STATIC_ASSERT(offsetof(GarageVehicleGroup, m_sortOrder) == 0x68, assert_group_sort_order);
GARAGE_STATIC_ASSERT(sizeof(GarageVehicleGroup) == 0x6C, assert_vehicle_group_size);
GARAGE_STATIC_ASSERT(offsetof(GarageGroupVector, m_count) == 0x10E0, assert_group_count);
GARAGE_STATIC_ASSERT(sizeof(GarageGroupVector) == 0x10E4, assert_group_vector_size);
#undef GARAGE_STATIC_ASSERT

template <int PadBytes>
struct GarageFixedVecStorage {
    uint8_t m_storage[PadBytes];
    int32_t m_count;
    GarageFixedVecStorage() : m_count(0) {}
};

class GarageManager : public IActiveLifeBehaviour {
public:
    uint8_t                       m_flag04;             // +0x0004
    uint8_t                       m_flag05;             // +0x0005
    uint8_t                       m_flag06;             // +0x0006
    uint8_t                       m_flag07;             // +0x0007
    uint8_t                       m_flag08;             // +0x0008
    uint8_t                       m_flag09;             // +0x0009
    uint8_t                       m_pad_000A[2];        // +0x000A
    GarageFixedVecStorage<0x0EC4> m_vec000C;            // count at +0x0ED0
    GarageFixedVecStorage<0x1224> m_vec0ED4;            // count at +0x20F8
    GarageFixedVecStorage<0x10E0> m_vec20FC;            // count at +0x31DC
    GarageFixedVecStorage<0x0050> m_vec31E0;            // count at +0x3230
    uint8_t                       m_pad_3234[0x002C];   // +0x3234
    uint16_t                      m_unk3260;            // +0x3260
    uint16_t                      m_unk3262;            // +0x3262
    int32_t                       m_vehicleSortKeys[304]; // +0x3264
    uint8_t                       m_pad_3724[0x0004];     // +0x3724..+0x3727 (PC 1.04 0x006C7D90: new(0x3728))

    GarageManager();
    virtual ~GarageManager();
    GarageManager *ScalarDeletingDtor(uint8_t flags);
    void GroupAddCar(GarageVehicleGroup &group, int32_t vehicleId);
};

// =========================================================================
// FrontendMenuManager, MenuChunkLoader & MmDk
// =========================================================================

class MmDkDisplayDriver {
public:
    virtual ~MmDkDisplayDriver();
};

class MmDkInputDriver {
public:
    virtual ~MmDkInputDriver();
    void HandleCharInput(MmDkMenu *menu, uint32_t a2, uint32_t a3, int32_t a4);
    void HandleVirtualKey(MmDkMenu *menu, uint32_t a2, uint32_t a3, uint32_t a4);
    void HandleMouseWheel(MmDkMenu *menu, int32_t delta);
};

class MmDkFsAdapter {
public:
    virtual ~MmDkFsAdapter();
};

class MmDkResourceBridge {
public:
    virtual ~MmDkResourceBridge();
    void ClearTextCache();
};

class MmDkRenderContext {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void SetActive(int32_t flag); // +0x08
};

class MmDkSecondaryContext {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void Release(); // +0x08
};

extern MmDkSecondaryContext * __cdecl MmDk_GetSecondaryContext2();
extern void __cdecl MmDk_SetSecondaryContext2(MmDkSecondaryContext *ctx);

struct MmDkMenuScriptState {
    uint8_t  m_pad_00[0x18];
    uint32_t m_userParam; // +0x18
};

class MmDkMenu {
public:
    uint8_t               m_pad_000[0x1D8];
    uint32_t              m_unk1D8;          // +0x1D8
    uint8_t               m_pad_1DC[0x0A4];
    MmDkResourceManager  *m_resourceManager; // +0x280
    uint8_t               m_pad_284[0x018];
    MmDkVarTable         *m_varTable;        // +0x29C
    uint8_t               m_pad_2A0[0x004];
    MmDkScriptContext    *m_scriptContext;   // +0x2A4

    MmDkMenuScriptState *GetScriptState();
    void SetInputState(int32_t state);
    MmDkResourceManager *GetResourceManager();
    MmDkVarTable *GetVariableTable();
    MmDkScriptContext *GetScriptContext();
};

class MenuScreenDescriptor;

class MenuScreenListProvider {
public:
    virtual void VSlot00();                   // +0x00
    virtual void VSlot01();                   // +0x04
    virtual void Release();                   // +0x08 (slot 2)
    virtual void VSlot03();                   // +0x0C (slot 3)
    virtual MenuScreenDescriptor *GetFirst(); // +0x10 (slot 4)
};

class MenuController {
public:
    void                   **m_vftable;            // +0x00
    void                    *m_binaryDataPtr;      // +0x04
    MmDkMenu                *m_mmdkMenu;           // +0x08
    int32_t                  m_menuId;             // +0x0C
    MenuScreenListProvider  *m_screenListProvider; // +0x10
    uint8_t                  m_pad_14[0x08];       // +0x14
    bool8_t                  m_isLoaded;           // +0x1C
    bool8_t                  m_isActive;           // +0x1D
    uint8_t                  m_pad_1E;             // +0x1E
    bool8_t                  m_wantsInputEnabled;  // +0x1F

    bool8_t LoadFromChunk(void *ptr, uint32_t size);
    void SetInputEnabled(uint8_t enabled);
    void Unload();

    __forceinline void SetUserParam(uint32_t userParam) {
        if (m_mmdkMenu != 0) {
            m_mmdkMenu->GetScriptState()->m_userParam = userParam;
        }
    }
};

class MenuDescriptor {
public:
    virtual void vslot00();
    virtual MenuController *CreateController(); // +0x04
    virtual void DestroyController();           // +0x08
    uint32_t m_unk04;                           // +0x04
    char     m_name[32];                        // +0x08
    uint8_t  m_pad_28[4];                       // +0x28..+0x2B (PC 1.04 sizeof == 0x2C)
};

class ChunkReader {
public:
    void **m_vftable; // +0x00
    void GetName(uint32_t idx, char *outName);
    uint32_t GetSize(uint32_t idx);
    void *GetPtr(uint32_t idx);
};

struct AsyncTaskGroupHolder {
    AsyncTaskGroup *m_handle; // +0x00

    __forceinline ~AsyncTaskGroupHolder() {
        m_handle->Wait();
        m_handle->Destroy();
    }
};


class MenuChunkLoader {
public:
    void                *m_vftable;      // +0x00
    FrontendMenuManager *m_menuManager;  // +0x04
    MenuController      *m_controller;   // +0x08

    void OnChunkLoaded(ChunkReader *reader, uint32_t chunkIdx);
    void UnloadMenu();
};

struct Mat44f;
struct ColorRGBA;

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

// =========================================================================
// MmDk Small Helpers
// =========================================================================

void __cdecl MmDk_SetGlobalDisplayFlag(uint32_t flag);

struct MmDkPair {
    uint32_t m_first;  // +0x00
    uint32_t m_second; // +0x04

    MmDkPair &Set(uint32_t a, uint32_t b);
};

class MmDkObject {
public:
    uint8_t  m_pad_00[0x1C];
    void    *m_resourcePtr; // +0x1C
    uint16_t m_flags16;     // +0x20

    void *GetResourcePtr();
    uint16_t GetFlags16();
};

class MmDkNode {
public:
    uint8_t  m_pad_00[0x0C];
    uint16_t m_typeId16;      // +0x0C
    uint16_t m_pad_0E;        // +0x0E
    void    *m_parentOrData;  // +0x10

    uint16_t GetTypeId16();
    void *GetParentOrData();
};

class MmDkScriptContext {
public:
    uint8_t  m_pad_000[0x7C8];
    uint32_t m_activeFlag; // +0x7C8

    void SetActiveFlag(uint32_t flag);
};

#define DSF_GARAGE_FRONTEND_STATIC_ASSERT(cond, name) typedef char dsf_garage_frontend_sa_##name[(cond) ? 1 : -1]
DSF_GARAGE_FRONTEND_STATIC_ASSERT(sizeof(CityStateViewportSlot) == 0x2EB0, CityStateViewportSlot_size);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(CityStateViewportSlot, m_envLighting) == 4, CityStateViewportSlot_m_envLighting);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(sizeof(GarageChallengeEntry) == 0x40, GarageChallengeEntry_size);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(GarageChallengeEntry, m_strA) == 0, GarageChallengeEntry_m_strA);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(GarageChallengeEntry, m_strB) == 0x10, GarageChallengeEntry_m_strB);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(GarageChallengeEntry, m_data) == 0x20, GarageChallengeEntry_m_data);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(sizeof(GarageChallengeEntryList) == 0x204, GarageChallengeEntryList_size);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(GarageChallengeEntryList, m_entries) == 0, GarageChallengeEntryList_m_entries);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(GarageChallengeEntryList, m_count) == 0x200, GarageChallengeEntryList_m_count);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x14, Engine_m_shiftRenderOwner);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_platformHost) == 0x1C, Engine_m_platformHost);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_simClock120Hz) == 0x7C, Engine_m_simClock120Hz);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_subtitleManager) == 0x1E8, Engine_m_subtitleManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_spoolSystem) == 0x204, Engine_m_spoolSystem);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_cityState) == 0x334, Engine_m_cityState);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_transitionsManager) == 0x354, Engine_m_transitionsManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_worldRenderController) == 0x3B8, Engine_m_worldRenderController);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_gamerTagManager) == 0x718, Engine_m_gamerTagManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_frontendOverlayManager) == 0x71C, Engine_m_frontendOverlayManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_challengeLeaderboardController) == 0x720, Engine_m_challengeLeaderboardController);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_minimapManager) == 0x760, Engine_m_minimapManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(Engine, m_worldMarkerRenderer) == 0x768, Engine_m_worldMarkerRenderer);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(VehicleInfoRecord, m_unlockState) == 0xA0, VehicleInfoRecord_m_unlockState);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(VehicleInfoRecord, m_missionNetworkId) == 0xA8, VehicleInfoRecord_m_missionNetworkId);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(VehicleInfoRecord, m_unlockMissionName) == 0xAC, VehicleInfoRecord_m_unlockMissionName);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkMenuScriptState, m_userParam) == 0x18, MmDkMenuScriptState_m_userParam);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkMenu, m_resourceManager) == 0x280, MmDkMenu_m_resourceManager);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkMenu, m_varTable) == 0x29C, MmDkMenu_m_varTable);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkMenu, m_scriptContext) == 0x2A4, MmDkMenu_m_scriptContext);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_vftable) == 0, MenuController_m_vftable);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_binaryDataPtr) == 0x4, MenuController_m_binaryDataPtr);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_mmdkMenu) == 0x8, MenuController_m_mmdkMenu);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_menuId) == 0xC, MenuController_m_menuId);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_screenListProvider) == 0x10, MenuController_m_screenListProvider);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_isLoaded) == 0x1C, MenuController_m_isLoaded);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_isActive) == 0x1D, MenuController_m_isActive);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MenuController, m_wantsInputEnabled) == 0x1F, MenuController_m_wantsInputEnabled);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkObject, m_resourcePtr) == 0x1C, MmDkObject_m_resourcePtr);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkObject, m_flags16) == 0x20, MmDkObject_m_flags16);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkNode, m_typeId16) == 0xC, MmDkNode_m_typeId16);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkNode, m_parentOrData) == 0x10, MmDkNode_m_parentOrData);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(offsetof(MmDkScriptContext, m_activeFlag) == 0x7C8, MmDkScriptContext_m_activeFlag);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(sizeof(GarageManager) == 0x3728, GarageManager_size);
DSF_GARAGE_FRONTEND_STATIC_ASSERT(sizeof(MenuDescriptor) == 0x2C, MenuDescriptor_size);
#undef DSF_GARAGE_FRONTEND_STATIC_ASSERT

MmDkRenderContext *MmDk_GetActiveRenderContext();

#endif // DSF_SPIKE_GARAGE_FRONTEND_H
