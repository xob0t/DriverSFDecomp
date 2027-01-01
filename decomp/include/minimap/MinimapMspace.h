#ifndef DSF_SPIKE_MINIMAP_MSPACE_H
#define DSF_SPIKE_MINIMAP_MSPACE_H

#include "ui/PauseMenuState.h"
#include <stddef.h>
#include <intrin.h>
#include "common/dsf_base.h"
#include "common/MspaceTable.h"
#include "common/PoolListLink.h"
#include "common/VehicleDeletionListener.h"
#include "common/LocalPlayerCountService.h"
#include "minimap/QuadBatcher.h"
#include "camera/CameraSystemService.h"
#include "camera/CameraAccessors.h"
#include "render/GraphicsManagerService.h"
#include "audio/OneShotSoundManagerService.h"

inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

extern void __cdecl GameAllocator_Free(void *ptr);

extern "C" {

    // Mspace C functions
    void * __cdecl Mspace_Create(void *externalBuf, uint32_t capacity, bool threadSafe);
    void __cdecl Mspace_Destroy(void **mspacePtr);
    void __cdecl Mspace_SetThreadSafe(void *mspace, bool threadSafe);
    void * __cdecl Mspace_Malloc(void *mspace, uint32_t size);
    void * __cdecl Mspace_Memalign(void *mspace, uint32_t alignment, uint32_t size);
    void * __cdecl Mspace_Realloc(void *mspace, void *ptr, uint32_t size);
    void __cdecl Mspace_FreeAndNull(void *mspace, void **ptr);
    void __cdecl Mspace_GetUsageStats(void *mspace, uint32_t *outA, uint32_t *outB, uint32_t *outC);

    // Vertex decl
    void * __cdecl VertexDecl_GetMinimapVehicleQuad(void *outDecl);
}

// Render state stack
void __cdecl RenderStateStack_PushLayerA(uint8_t layer);
void __cdecl RenderStateStack_PushLayerB(uint8_t layer);
void __cdecl RenderStateStack_PopLayerA();
void __cdecl RenderStateStack_PopLayerB();

// =========================================================================
// Forward declarations & Engine services
// =========================================================================

class GameVehicle;
class MinimapManager;
class WorldMap3DRenderer;
class MinimapMarkerManager;
class ShiftRenderOwner;
class MinimapVehicleQuadGen;

struct MinimapRenderTargetHandle {
    uint32_t handle;

    MinimapRenderTargetHandle() {}
    MinimapRenderTargetHandle(uint32_t h) : handle(h) {}
};

#include "vehicle/GameVehicleHandle.h"

struct MeshGenPtr {
    MinimapVehicleQuadGen *ptr;

    MeshGenPtr(MinimapVehicleQuadGen *p) : ptr(p) {}
    MeshGenPtr(const MeshGenPtr &other) : ptr(other.ptr) {}
};

class PlayerViewportRenderer {
public:
    uint8_t m_pad_0000[0x23AC];
    int32_t m_renderMode; // +0x23AC
};

class WorldRenderController {
public:
    void                   *m_vftable;               // +0x00
    void                   *m_renderCallbackVftable; // +0x04
    float                   m_backbufferDims[2];     // +0x08
    uint8_t                 m_pad_10[0x08];          // +0x10
    float                   m_viewportShaderScale[2];// +0x18
    PlayerViewportRenderer *m_viewports[2];          // +0x20
    int32_t                 m_activeViewportCount;   // +0x28
    void                   *m_rootRenderSlot;        // +0x2C

    void SetRenderModeAllViewports(int32_t renderMode);
};

class GameVehicle {
public:
    void *m_vftable; // +0x00
    void RegisterDeletionListener(PointerArgHandle listener, int32_t priority);
    void UnregisterDeletionListener(DeletionListenerPtr listener, int32_t priority);
};

class MinimapMarkerManager {
public:
    void SetMinimapMarkerViewportId(uint32_t markerHandle, int32_t viewportId);
};

class ShiftRenderOwner {
public:
    void DestroyViewportAndRenderTarget(void **renderViewPtr);
};

#include "render/ResourceObjectPoolOwner.h"

extern bool8_t g_PauseMapExitFlag;
extern uint32_t g_WorldMap3D_RoadParam;

#include "common/ServiceProxy.h"

class Engine;
extern Engine *g_Engine;
extern Engine *__cdecl Engine_GetSingleton();

class Engine {
public:
    uint8_t                         m_pad_000[0x00C];
    GraphicsManager                *m_graphicsManager;       // +0x00C
    uint8_t                         m_pad_010[0x004];
    ShiftRenderOwner               *m_shiftRenderOwner;      // +0x014
    uint8_t                         m_pad_018[0x0D8];
    WorldMap3DRenderer             *m_worldMap3DRenderer;    // +0x0F0
    uint8_t                         m_pad_0F4[0x254];
    CameraSystem * volatile         m_cameraSystem;          // +0x348
    uint8_t                         m_pad_34C[0x06C];
    WorldRenderController          *m_worldRenderController; // +0x3B8
    uint8_t                         m_pad_3BC[0x36C];
    OneShotSoundManager            *m_oneShotSoundManager;   // +0x728
    uint8_t                         m_pad_72C[0x018];
    uint32_t                        m_localPlayerCount;  // +0x744, service address
    uint8_t                         m_pad_748[0x018];
    MinimapManager                 *m_minimapManager;        // +0x760
    MinimapMarkerManager * volatile m_minimapMarkerManager;  // +0x764

    static Engine *Get() {
        if (g_Engine == 0) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }

    static ServiceProxy<CameraSystem> GetCameraSystemProxy() {
        return ServiceProxy<CameraSystem>(Get()->m_cameraSystem);
    }

    static ServiceProxy<MinimapMarkerManager> GetMinimapMarkerManagerProxy() {
        return ServiceProxy<MinimapMarkerManager>(Get()->m_minimapMarkerManager);
    }
};

typedef char assert_player_count_slot[offsetof(Engine, m_localPlayerCount) == 0x744 ? 1 : -1];

// =========================================================================
// Fixed containers used in Minimap
// =========================================================================

template <typename T>
inline T *FindLinear(T *first, T *last, const T &val) {
    for (; first != last; ++first) {
        if (val == *first) {
            break;
        }
    }
    return first;
}

template <typename T, int Capacity>
struct FixedVector {
    T        data[Capacity];
    uint32_t count;

    struct Iterator {
        T *ptr;
        Iterator() : ptr(0) {}
        Iterator(T *p) : ptr(p) {}
    };

    T *Begin() { return data; }
    T *End() { return data + count; }
    uint32_t Size() const { return count; }

    void PushBack(const T &val) {
        T *slot = &data[count];
        if (slot != 0) {
            *slot = val;
        }
        count++;
    }

    __declspec(noinline) Iterator Erase(Iterator pos);
};

struct HighlightTrackerEntry {
    uint32_t words[7];
};

struct UnderTrailerArrowEntry {
    uint32_t words[5];
};

template <typename T, int Capacity>
struct FixedPoolListEx {
    void                     *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    void PushFront(const T &val);
    void PushBack(const T &val);
    IntrusiveNode<T> *AllocAndCopy(const T &val);

    IntrusiveNode<T> *Begin() { return sentinel.next; }
    IntrusiveNode<T> *EndPtr() { return reinterpret_cast<IntrusiveNode<T> *>(&sentinel); }

    bool IsFull() const {
        return pool_free_head == reinterpret_cast<const void *>(&sentinel);
    }

    void PopBackUnlink() {
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        IntrusiveNode<T> *node = *reinterpret_cast<IntrusiveNode<T> * volatile *>(&end->prev);
        IntrusiveNode<T> *prev = node->prev;
        node->prev = reinterpret_cast<IntrusiveNode<T> *>(pool_free_head);
        free_count++;
        active_count--;
        pool_free_head = node;
        prev->next = end;
        end->prev = prev;
    }

    void InitEmpty() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        sentinel.next = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.prev = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
    }

    FixedPoolListEx() {
        InitEmpty();
    }

    FixedPoolListEx(const FixedPoolListEx<T, Capacity> &other);
};

// The return type of the out-of-line AllocAndCopy is part of its decorated name.
template <>
struct IntrusiveNode<UnderTrailerArrowEntry> : dsf::PoolListNode<UnderTrailerArrowEntry> {};

template <typename T, int Capacity, typename NodeType>
struct MinimapPoolStorage {
    typedef dsf::PoolListLink<T> Link;
    typedef NodeType Node;

    Node     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    Node      nodes[Capacity];
    Link      sentinel;

    void InitEmpty() {
        pool_free_head = &nodes[0];
        free_count = 0;
        active_count = 0;
        sentinel.next = &sentinel;
        sentinel.prev = &sentinel;
    }
};

template <typename T, int Capacity, typename NodeType>
struct MinimapPoolNodes {
    typedef NodeType Node;

    Node     *pool_free_head;
    uint32_t  free_count;
    uint32_t  active_count;
    Node      nodes[Capacity];

    MinimapPoolNodes()
        : pool_free_head(&nodes[0]), free_count(0), active_count(0) {}
};

template <>
struct FixedPoolListEx<UnderTrailerArrowEntry, 32>
    : MinimapPoolNodes<UnderTrailerArrowEntry, 32, IntrusiveNode<UnderTrailerArrowEntry> >
    , dsf::PoolListLink<UnderTrailerArrowEntry> {
    typedef dsf::PoolListLink<UnderTrailerArrowEntry> Link;
    FixedPoolListEx() {
        this->next = this;
        this->prev = this;
    }
    FixedPoolListEx(const FixedPoolListEx &other);
    Node *AllocAndCopy(const UnderTrailerArrowEntry &val);
};

template <>
struct FixedPoolListEx<HighlightTrackerEntry, 64>
    : MinimapPoolStorage<HighlightTrackerEntry, 64, dsf::PoolListNode<HighlightTrackerEntry> > {
    FixedPoolListEx() { InitEmpty(); }
    FixedPoolListEx(const FixedPoolListEx &other);
    void PushBack(const HighlightTrackerEntry &val);
};

template <>
struct FixedPoolListEx<float, 32>
    : MinimapPoolStorage<float, 32, dsf::PoolListNode<float> > {
    FixedPoolListEx() { InitEmpty(); }
    FixedPoolListEx(const FixedPoolListEx &other);
    void PushBack(const float &val);
};

typedef FixedPoolListEx<UnderTrailerArrowEntry, 32> MinimapArrowList;
typedef FixedPoolListEx<HighlightTrackerEntry, 64> MinimapTrackerList;
typedef FixedPoolListEx<float, 32> MinimapFloatList;
DSF_LAYOUT_ASSERT(sizeof(MinimapArrowList::Node) == 0x1C, minimap_arrow_node);
DSF_LAYOUT_ASSERT(offsetof(MinimapArrowList::Node, value) == 8, minimap_arrow_value);
DSF_LAYOUT_ASSERT(offsetof(MinimapArrowList, nodes) == 0x0C, minimap_arrow_nodes);
DSF_LAYOUT_ASSERT(sizeof(MinimapPoolNodes<UnderTrailerArrowEntry, 32, IntrusiveNode<UnderTrailerArrowEntry> >) == 0x38C, minimap_arrow_sentinel);
DSF_LAYOUT_ASSERT(sizeof(MinimapArrowList) == 0x394, minimap_arrow_list);
DSF_LAYOUT_ASSERT(sizeof(MinimapTrackerList::Node) == 0x24, minimap_tracker_node);
DSF_LAYOUT_ASSERT(offsetof(MinimapTrackerList::Node, value) == 8, minimap_tracker_value);
DSF_LAYOUT_ASSERT(offsetof(MinimapTrackerList, nodes) == 0x0C, minimap_tracker_nodes);
DSF_LAYOUT_ASSERT(offsetof(MinimapTrackerList, sentinel) == 0x90C, minimap_tracker_sentinel);
DSF_LAYOUT_ASSERT(sizeof(MinimapTrackerList) == 0x914, minimap_tracker_list);
DSF_LAYOUT_ASSERT(sizeof(MinimapFloatList::Node) == 0x0C, minimap_float_node);
DSF_LAYOUT_ASSERT(sizeof(MinimapFloatList::Link) == 8, minimap_float_link);
DSF_LAYOUT_ASSERT(sizeof(MinimapFloatList) == 0x194, minimap_float_list);

// =========================================================================
// Interfaces / Base classes
// =========================================================================

#include "common/IPropSystemListener.h"

class IMinimapManagerBase {
public:
    virtual ~IMinimapManagerBase() = 0;
};

inline IMinimapManagerBase::~IMinimapManagerBase() {}

// =========================================================================
// Minimap subcomponents
// =========================================================================

#include "minimap/MinimapRoadTileGrid.h"

class MinimapPlayerMarker {
public:
    uint8_t  m_pad_00[0x24];
    uint32_t m_colour;       // +0x24
    uint32_t m_markerHandle; // +0x28

    void BindViewport(int32_t viewportId);
    void SetColour(const uint32_t *colour);
};

struct MinimapHighlightEntry {
    uint32_t modelUid;
    bool     flag;
    uint8_t  pad[3];

    bool operator==(const MinimapHighlightEntry &other) const {
        return modelUid == other.modelUid && flag == other.flag;
    }

    bool operator!=(const MinimapHighlightEntry &other) const {
        bool res = true;
        if (modelUid == other.modelUid) {
            res = (flag != other.flag);
        }
        return res;
    }
};

class MinimapUnderTrailerArrows : public IPropSystemListener, public IVehicleDeletionListener {
public:
    int32_t                                     m_viewportIndex;    // +0x08
    float                                       m_unk0C;            // +0x0C
    FixedPoolListEx<GameVehicle *, 32>          m_excludedVehicles; // +0x10 .. +0x1A4
    FixedPoolListEx<UnderTrailerArrowEntry, 32> m_activeArrows;     // +0x1A4 .. +0x538

    MinimapUnderTrailerArrows();
    virtual ~MinimapUnderTrailerArrows();

    void ExcludeVehicle(GameVehicle *vehicle);
    void ClearExcludedVehicles();
    void ClearActiveArrows();
    void *ScalarDeletingDtor(uint8_t flags);
};

class MinimapVehicleQuadGen {
public:
    virtual void Generate() = 0;
};

class MinimapVehicleQuadGenImpl : public MinimapVehicleQuadGen {
public:
    virtual void Generate() {}
};

#pragma pack(push, 1)
struct MinimapVehicleColours {
    uint32_t vehicle;
    uint32_t highlighted;
};
#pragma pack(pop)

struct MinimapViewport {
    Mat44f                                     m_regularVehicleMatrices[512];     // +0x00000
    uint32_t                                   m_regularVehicleCount;             // +0x08000
    Mat44f                                     m_highlightedVehicleMatrices[512]; // +0x08004
    uint32_t                                   m_highlightedVehicleMatrixCount;   // +0x10004
    FixedPoolListEx<HighlightTrackerEntry, 64> m_highlightTrackers;               // +0x10008 .. +0x1091C
    FixedVector<MinimapHighlightEntry, 64>     m_highlightedVehicleModels;        // +0x1091C .. +0x10B20
    GameVehicle                               *m_excludedHighlightVehicles[64];   // +0x10B20 .. +0x10C20
    uint32_t                                   m_excludedHighlightVehicleCount;   // +0x10C20
    MinimapUnderTrailerArrows                  m_underTrailerArrows;              // +0x10C24 .. +0x1115C
    MinimapRenderTargetHandle                         m_renderTargetHandle;              // +0x1115C
    uint32_t                                   m_renderViewHandle;                // +0x11160
    Mat44f                                     m_computedCameraMatrix;            // +0x11164 .. +0x111A4
    uint8_t                                    m_pad_111A4[0x04];                 // +0x111A4 .. +0x111A8
    MinimapRoadTileGrid                        m_roadTileGrid;                    // +0x111A8 .. +0x19EE0
    uint8_t                                    m_pad_19EE0[0x44];                 // +0x19EE0 .. +0x19F24
    MinimapPlayerMarker                        m_playerMarker;                    // +0x19F24 .. +0x19F50
    Mat44f                                     m_targetMatrix;                    // +0x19F50 .. +0x19F90
    float                                      m_mapHeadingRad;                   // +0x19F90
    uint32_t                                   m_pad_19F94;                       // +0x19F94
    uint64_t                                   m_vehicleQuadMeshUid;              // +0x19F98
    uint32_t                                   m_markerHandleA;                   // +0x19FA0
    uint32_t                                   m_markerHandleB;                   // +0x19FA4
    uint8_t                                    m_pad_19FA8[4];
    float                                      m_value19FAC;
    float                                      m_viewportAspectRatio;             // +0x19FB0
    float                                      m_viewportFov;                     // +0x19FB4
    float                                      m_cameraHeight;                    // +0x19FB8
    float                                      m_cameraHeightUnexpanded;      // +0x19FBC
    float                                      m_cameraHeightExpanded;        // +0x19FC0
    float                                      m_cameraDistanceBehind;            // +0x19FC4
    float                                      m_cameraDistanceUnexpanded;    // +0x19FC8
    float                                      m_cameraDistanceExpanded;      // +0x19FCC
    float                                      m_cameraPitch;                     // +0x19FD0
    float                                      m_cameraPitchUnexpanded;       // +0x19FD4
    float                                      m_cameraPitchExpanded;         // +0x19FD8
    float                                      m_spriteWidth;                 // +0x19FDC
    float                                      m_spriteHeight;                // +0x19FE0
    float                                      m_spriteY;                     // +0x19FE4
    float                                      m_viewportWidth;                   // +0x19FE8
    float                                      m_viewportHeight;                  // +0x19FEC
    float                                      m_viewportCenterX;                 // +0x19FF0
    float                                      m_viewportCenterY;                 // +0x19FF4
    float                                      m_viewportTopY;                    // +0x19FF8
    float                                      m_viewportRadius;                  // +0x19FFC
    uint8_t                                    m_pad_1A000[0x08];                 // +0x1A000
    float                                      m_viewportRadiusSq;                // +0x1A008
    float                                      m_viewportParam7;                  // +0x1A00C
    float                                      m_viewportParam8;                  // +0x1A010
    float                                      m_viewportScaleFactor;             // +0x1A014
    uint8_t                                    m_pad_1A018[0x20];             // +0x1A018
    uint8_t                                    m_markerFadeAlpha;             // +0x1A038
    uint8_t                                    m_pad_1A039[3];                // +0x1A039
    float                                      m_markerFadeDistance;          // +0x1A03C
    bool                                       m_rotationDampening;           // +0x1A040
    bool                                       m_drawJunctionDensity;         // +0x1A041
    uint8_t                                    m_pad_1A042[2];
    float                                      m_value1A044;
    float                                      m_value1A048;
    uint8_t                                    m_pad_1A04C[0x14];
    float                                      m_rotationDampeningFactor;        // +0x1A060
    uint8_t                                    m_pad_1A064[4];
    QuadBatcher                                m_quadBatcher;                     // +0x1A068 .. +0x1A0F0
    bool8_t                                    m_isVisible;                       // +0x1A0F0
    bool8_t                                    m_isEnabled;                       // +0x1A0F1
    bool                                       m_rotationState;               // +0x1A0F2
    bool8_t                                    m_isPauseMapOverride;              // +0x1A0F3
    uint8_t                                    m_pad_1A0F4[4];                // +0x1A0F4
    bool                                       m_densityColours;              // +0x1A0F8
    bool                                       m_roadOutlines;                // +0x1A0F9
    uint8_t                                    m_pad_1A0FA[2];                // +0x1A0FA
    float                                      m_outlineWidth;                // +0x1A0FC
    uint32_t                                   m_roadColour;                      // +0x1A100
    uint32_t                                   m_roadOutlineColour;               // +0x1A104
    float                                      m_densityMultiplier;           // +0x1A108
    int32_t                                    m_atlasMode;                   // +0x1A10C
    bool                                       m_vehicles;                    // +0x1A110
    uint8_t                                    m_pad_1A111;
    MinimapVehicleColours                      m_vehicleColours;              // +0x1A112
    uint8_t                                    m_pad_1A11A[6];

    void AppendVehicleMatrix(const Mat44f &mat);
    static uint64_t __cdecl CreateVehicleQuadMesh();
};

DSF_LAYOUT_ASSERT(sizeof(MinimapVehicleColours) == 8, minimap_colour_size);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_vehicleColours) + offsetof(MinimapVehicleColours, vehicle) == 0x1A112, minimap_vehicle_offset);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_vehicleColours) + offsetof(MinimapVehicleColours, highlighted) == 0x1A116, minimap_highlight_offset);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_value19FAC) == 0x19FAC, minimap_value19FAC);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_value1A044) == 0x1A044, minimap_value1A044);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_value1A048) == 0x1A048, minimap_value1A048);

DSF_LAYOUT_ASSERT(offsetof(MinimapUnderTrailerArrows, m_activeArrows) == 0x1A4, minimap_active_arrows);
DSF_LAYOUT_ASSERT(sizeof(MinimapUnderTrailerArrows) == 0x538, minimap_under_trailer_arrows);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraHeightUnexpanded) == 0x19FBC, MinimapViewport_m_cameraHeightUnexpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraHeightExpanded) == 0x19FC0, MinimapViewport_m_cameraHeightExpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraDistanceUnexpanded) == 0x19FC8, MinimapViewport_m_cameraDistanceUnexpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraDistanceExpanded) == 0x19FCC, MinimapViewport_m_cameraDistanceExpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraPitchUnexpanded) == 0x19FD4, MinimapViewport_m_cameraPitchUnexpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_cameraPitchExpanded) == 0x19FD8, MinimapViewport_m_cameraPitchExpanded);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_spriteWidth) == 0x19FDC, MinimapViewport_m_spriteWidth);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_spriteHeight) == 0x19FE0, MinimapViewport_m_spriteHeight);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_spriteY) == 0x19FE4, MinimapViewport_m_spriteY);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_markerFadeAlpha) == 0x1A038, MinimapViewport_m_markerFadeAlpha);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_markerFadeDistance) == 0x1A03C, MinimapViewport_m_markerFadeDistance);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_rotationDampening) == 0x1A040, MinimapViewport_m_rotationDampening);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_drawJunctionDensity) == 0x1A041, MinimapViewport_m_drawJunctionDensity);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_rotationState) == 0x1A0F2, MinimapViewport_m_rotationState);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_densityColours) == 0x1A0F8, MinimapViewport_m_densityColours);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_roadOutlines) == 0x1A0F9, MinimapViewport_m_roadOutlines);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_rotationDampeningFactor) == 0x1A060, MinimapViewport_m_rotationDampeningFactor);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_roadOutlineColour) == 0x1A104, MinimapViewport_m_roadOutlineColour);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_excludedHighlightVehicleCount) == 0x10C20, MinimapViewport_m_excludedHighlightVehicleCount);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_outlineWidth) == 0x1A0FC, MinimapViewport_m_outlineWidth);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_densityMultiplier) == 0x1A108, MinimapViewport_m_densityMultiplier);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_atlasMode) == 0x1A10C, MinimapViewport_m_atlasMode);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_vehicles) == 0x1A110, MinimapViewport_m_vehicles);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_highlightTrackers) == 0x10008, minimap_highlight_trackers);
DSF_LAYOUT_ASSERT(offsetof(MinimapViewport, m_underTrailerArrows) == 0x10C24, minimap_viewport_arrows);

class MinimapManager : public IVehicleDeletionListener, public IMinimapManagerBase {
public:
    MinimapViewport                m_viewports[2];                  // +0x00008 .. +0x34248
    MinimapRenderTargetHandle             m_sharedRenderHandles[2];        // +0x34248
    float                          m_lastZonePromptTimeSec;         // +0x34250
    int32_t                        m_localPlayerCount;              // +0x34254
    uint8_t                        m_currentCityZoneId;             // +0x34258
    uint8_t                        m_pad_34259[0x07];               // +0x34259
    uint64_t                       m_iconUidAE;                     // +0x34260
    float                          m_highlightedIconScale;          // +0x34268
    float                          m_highlightedIconYOffset;        // +0x3426C
    bool8_t                        m_locationPromptsEnabled;        // +0x34270
    bool8_t                        m_initStarted;                   // +0x34271
    bool8_t                        m_initComplete;                  // +0x34272
    uint8_t                        m_pad_34273;                     // +0x34273
    FixedVector<GameVehicle *, 64> m_deletionListenerVehicles;      // +0x34274 .. +0x34378
    int32_t                       *m_mmdkVarCurrentCityZone;        // +0x34378
    int32_t                       *m_mmdkVarRoadSign;               // +0x3437C

    __declspec(noinline) virtual ~MinimapManager();

    // External helpers
    void UpdateCameraMatrix(const Mat44f *mat, int32_t viewportIdx);
    void CreateRenderTarget(uint32_t *outHandles, uint32_t width, uint32_t height, uint32_t flags);
    void RenderClampedMarkers(int32_t viewportIdx);
    void RemoveAllHighlightedVehicleModelUIDs(int32_t viewportIdx);
    void ShutdownHUD();
    void UpdatePlayerMarkerAndFrustum(uint32_t renderViewHandle, MinimapViewport *viewport, int32_t viewportIdx);
    void UpdateMarkers(uint32_t renderViewHandle, MinimapViewport *viewport, int32_t viewportIdx);

    void SetHighlightedVehicleGadgetID(const uint64_t &uid);
    void SetHighlightedVehicleMarkerIconScale(float scale);
    void SetHighlightedVehicleMarkerIconYOffset(float offset);
    void SetMarkerFadeAlphaValue(uint8_t value, int32_t idx);
    void SetMarkerFadeDistance(float value, int32_t idx);
    void SetOn(bool value, int32_t idx);
    void SetRotationState(bool value, int32_t idx);
    void SetRoadDensityColoursEnabled(bool value, int32_t idx);
    void SetRoadOutlinesEnabled(bool value, int32_t idx);
    void SetRoadOutlineWidthInLanes(float value, int32_t idx);
    void SetRotationDampeningState(bool value, int32_t idx);
    void SetDensityColourRoadMultiplier(float value, int32_t idx);
    void SetAtlasModelMode(int32_t value, int32_t idx);
    void SetVehicles(bool value, int32_t idx);
    void SetCameraHeightUnexpanded(float value, int32_t idx);
    void SetCameraHeightExpanded(float value, int32_t idx);
    void SetCameraPitchUnexpanded(float value, int32_t idx);
    void SetCameraPitchExpanded(float value, int32_t idx);
    void SetCameraDistanceBehindUnexpanded(float value, int32_t idx);
    void SetCameraDistanceBehindExpanded(float value, int32_t idx);
    void SetViewportAspectRatio(float value, int32_t idx);
    void SetSpriteWidth(float value, int32_t idx);
    void SetSpriteHeight(float value, int32_t idx);
    void SetDrawJunctionExitDensityIndicator(bool value, int32_t idx);
    void SetSpriteYPosition(float value, int32_t idx);
    bool GetRoadOutlinesEnabled(int32_t idx);
    float GetRoadOutlineWidthInLanes(int32_t idx);

    // Target methods
    void SetValue19FAC(float value, int32_t viewportIdx);
    void SetValue1A044(float value, int32_t viewportIdx);
    void SetValue1A048(float value, int32_t viewportIdx);
    void SetVehicleColour(const uint32_t *colour, int32_t viewportIdx);
    void SetHighlightedVehicleColour(const uint32_t *colour, int32_t viewportIdx);
    void SetRoadColour(const uint32_t *colour, int32_t viewportIdx);
    void SetRoadOutlineColour(const uint32_t *colour, int32_t viewportIdx);
    void SetPauseMapOverride(bool8_t overrideFlag, int32_t viewportIdx);
    uint32_t *GetRoadOutlineColour(int viewportIdx);
    void RemoveAllExcludedFromHighlights(int viewportIdx);
    void SetRotationDampeningFactor(float value, int viewportIdx);
    void SetViewportFOV(float fov, int32_t viewportIdx);
    float GetViewportFOV(int32_t viewportIdx);
    void SetCameraHeight(float height, int32_t viewportIdx);
    void SetCameraDistanceBehind(float dist, int32_t viewportIdx);
    void SetCameraPitch(float pitch, int32_t viewportIdx);
    void SetViewportScreenRect(
        float width,
        float height,
        float centerX,
        float centerY,
        float radius,
        float param7,
        float param8,
        int32_t viewportIdx
    );
    Vec4f ScreenToViewportUV(const Vec4f *screenPos, int32_t viewportIdx);
    void AddHighlightedVehicleModelUID(uint32_t modelUid, bool flag, int32_t viewportIdx);
    void UnderTrailerArrowsExcludeGameVehicle(GameVehicle *vehicle, int32_t viewportIdx);
    void RegisterVehicleDeletionListener(GameVehicleHandle vehicle);
    void UnregisterVehicleDeletionListener(GameVehicleHandle vehicle);
    void SetTargetMatrix(const Mat44f *mat, int32_t viewportIdx);
    RenderTarget **GetActiveRenderTarget(RenderTarget **outRt, int32_t viewportIdx);
    int32_t ResolveViewportIndexFromView(uint32_t renderViewHandle);
    void AllocateRenderTargets();
    void RenderHUDMarkerOverlay();
    void SetHighlightedVehicleModelUID(uint32_t modelUid, bool flag, int32_t viewportIdx);
    void UpdateAllViewports();
    void *ScalarDeletingDtor(uint8_t flags);
};

DSF_LAYOUT_ASSERT(sizeof(MinimapViewport) == 0x1A120, minimap_viewport_stride);
DSF_LAYOUT_ASSERT(sizeof(MinimapManager) == 0x34380, minimap_manager_size);

// =========================================================================
// WorldMap3DRenderer
// =========================================================================

class WorldMapCameraHook {
public:
    virtual void vslot0() = 0;
    virtual void vslot1() = 0;
    virtual void vslot2() = 0;
    virtual void vslot3() = 0;
    virtual void vslot4() = 0;
    virtual void vslot5() = 0;
    virtual void vslot6() = 0;
    virtual void vslot7() = 0;
    virtual void SetActive(bool active) = 0; // +0x20
};

class WorldMap3DRenderer {
public:
    uint32_t                       m_pad_04;              // +0x04
    void                          *m_renderViewPtr;       // +0x08
    uint32_t                       m_pad_0C;              // +0x0C
    MinimapRoadTileGrid            m_roadTileGrid;        // +0x10 .. +0x8D48
    Mat44f                         m_currentCameraMatrix; // +0x8D48
    Mat44f                         m_targetCameraMatrix;  // +0x8D88
    uint8_t                        m_pad_8DC8[0xA0];      // +0x8DC8
    Camera * volatile              m_dedicatedCamera;     // +0x8E68
    WorldMapCameraHook * volatile  m_cameraHook;          // +0x8E6C
    void                          *m_shaderConstBlock;    // +0x8E70
    float                          m_minAltitude;         // +0x8E74
    float                          m_maxAltitude;         // +0x8E78
    bool8_t                        m_isActive;            // +0x8E7C
    bool8_t                        m_showRoadGrid;        // +0x8E7D
    uint8_t                        m_pad_8E7E[0x02];      // +0x8E7E
    int32_t                        m_zoomAudioState;      // +0x8E80
    uint8_t                        m_pad_8E84[0x08];      // +0x8E84
    bool8_t                        m_isMapOpen;           // +0x8E8C
    uint8_t                        m_pad_8E8D[0x03];      // +0x8E8D

    virtual ~WorldMap3DRenderer();

    void RenderMarkers(void *renderCtx, void *renderViewPtr);

    void Deactivate();
    void Render(void * volatile renderCtx);
    void UpdateZoomAudio(float zoomDelta, float altitude);
    void *ScalarDeletingDtor(uint8_t flags);
};

DSF_LAYOUT_ASSERT(sizeof(WorldMap3DRenderer) == 0x8E90, world_map_renderer_size);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_roadTileGrid) == 0x10, world_map_renderer_grid);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_currentCameraMatrix) == 0x8D48, world_map_renderer_current_matrix);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_targetCameraMatrix) == 0x8D88, world_map_renderer_target_matrix);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_dedicatedCamera) == 0x8E68, world_map_renderer_camera);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_cameraHook) == 0x8E6C, world_map_renderer_hook);
DSF_LAYOUT_ASSERT(offsetof(WorldMap3DRenderer, m_isMapOpen) == 0x8E8C, world_map_renderer_map_open);
#define DSF_MINIMAP_MSPACE_STATIC_ASSERT(cond, name) typedef char dsf_minimap_mspace_sa_##name[(cond) ? 1 : -1]
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(PlayerViewportRenderer, m_renderMode) == 0x23AC, PlayerViewportRenderer_m_renderMode);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(WorldRenderController, m_backbufferDims) == 0x8, WorldRenderController_m_backbufferDims);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(WorldRenderController, m_viewportShaderScale) == 0x18, WorldRenderController_m_viewportShaderScale);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(WorldRenderController, m_viewports) == 0x20, WorldRenderController_m_viewports);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(WorldRenderController, m_activeViewportCount) == 0x28, WorldRenderController_m_activeViewportCount);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(WorldRenderController, m_rootRenderSlot) == 0x2C, WorldRenderController_m_rootRenderSlot);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_graphicsManager) == 0xC, Engine_m_graphicsManager);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_shiftRenderOwner) == 0x14, Engine_m_shiftRenderOwner);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_worldMap3DRenderer) == 0xF0, Engine_m_worldMap3DRenderer);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_cameraSystem) == 0x348, Engine_m_cameraSystem);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_worldRenderController) == 0x3B8, Engine_m_worldRenderController);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_oneShotSoundManager) == 0x728, Engine_m_oneShotSoundManager);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_localPlayerCount) == 0x744, Engine_m_localPlayerCount);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_minimapManager) == 0x760, Engine_m_minimapManager);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(Engine, m_minimapMarkerManager) == 0x764, Engine_m_minimapMarkerManager);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(sizeof(MinimapRoadTileGrid) == 0x8D38, MinimapRoadTileGrid_size);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(MinimapPlayerMarker, m_markerHandle) == 0x28, MinimapPlayerMarker_m_markerHandle);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(sizeof(MinimapHighlightEntry) == 0x8, MinimapHighlightEntry_size);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(MinimapHighlightEntry, modelUid) == 0, MinimapHighlightEntry_modelUid);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(offsetof(MinimapHighlightEntry, flag) == 0x4, MinimapHighlightEntry_flag);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(sizeof(MinimapUnderTrailerArrows) == 0x538, MinimapUnderTrailerArrows_size);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(sizeof(MinimapViewport) == 0x1A120, MinimapViewport_size);
DSF_MINIMAP_MSPACE_STATIC_ASSERT(sizeof(MinimapManager) == 0x34380, MinimapManager_size);
#undef DSF_MINIMAP_MSPACE_STATIC_ASSERT

DSF_LAYOUT_ASSERT(offsetof(MinimapManager, m_iconUidAE) == 0x34260, MinimapManager_m_iconUidAE);
DSF_LAYOUT_ASSERT(offsetof(MinimapManager, m_highlightedIconScale) == 0x34268, MinimapManager_m_highlightedIconScale);
DSF_LAYOUT_ASSERT(offsetof(MinimapManager, m_highlightedIconYOffset) == 0x3426C, MinimapManager_m_highlightedIconYOffset);

#endif // DSF_SPIKE_MINIMAP_MSPACE_H
