#ifndef DSF_SPIKE_WORLD_STREAMING_H
#define DSF_SPIKE_WORLD_STREAMING_H

#include "world/PhysicsWorld.h"
#include "profile/InputControlSetManager.h"
#include "profile/InputControlSlot.h"
#include "world/AnimatedPropManager.h"
#include "world/NonTrivialPtrArg.h"
#include "world/ShiftSceneTracking.h"
#include "world/WorldSectorPool.h"
#include <stddef.h>
#include <string.h>
#include <math.h>
#include <intrin.h>

// Placement new / delete for fixed containers
inline void * __cdecl operator new(size_t, void *p) {
    return p;
}
inline void __cdecl operator delete(void *, void *) {
}

__forceinline float DsfFsel(float a, float b, float c) {
    return (0.0f > a) ? c : b;
}

template <typename T>
struct ServiceProxy {
    T *ptr;
    __forceinline ServiceProxy(T *p) : ptr(p) {}
    __forceinline T *operator->() { return ptr; }
};

// ============================================================================
// External allocator & physics helpers
// ============================================================================

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

extern void __cdecl PhysicsWorld_AttachSectorJnr(void *world, void *jnrRes, void *callbackObj);
extern void __cdecl PhysicsWorld_DetachSectorJnr(void *world, void *jnrRes);
extern void __cdecl PhysicsWorld_ResetSector(void *world);
extern int32_t __cdecl PhysicsJnr_GetSectorId(void *jnrRes);
extern void __cdecl PhysicsWorld_UnregisterTerrainProvider(void *world, int32_t a, int32_t b);
extern void __cdecl PhysicsWorld_ReleaseWallBody(void *body);

extern const Mat44f * __cdecl StaticProp_GetFullTransformMatrix(const void *propInst);

extern void __cdecl WorldSectorPool_DebugHookB();

// ============================================================================
// Group 1: InputControlMap helpers (0x005805F0..0x00580850)
// ============================================================================

struct CompiledActionEntry {
    uint32_t m_words[7];
};

struct CompiledActionTable {
    int32_t             m_count;
    CompiledActionEntry m_entries[1];
};

// The world unit uses a separate external view at the manager address.
// The view adds no storage. Compiled entries have six slots, unlike raw entries.
class InputControlSetManagerProxy : public InputControlSetManager {};
#define WORLD_CONTROL_STATIC_ASSERT(cond, name) typedef char world_control_check_##name[(cond) ? 1 : -1]
WORLD_CONTROL_STATIC_ASSERT(sizeof(InputControlSetManagerProxy) == 0x160, manager_size);
WORLD_CONTROL_STATIC_ASSERT(sizeof(CompiledActionEntry) == 0x1C, compiled_entry);
WORLD_CONTROL_STATIC_ASSERT(offsetof(CompiledActionTable, m_entries) == 4, compiled_entries);
#undef WORLD_CONTROL_STATIC_ASSERT

extern InputControlSetManagerProxy g_InputControlSetManagerA;

class InputControlMap {
public:
    uint32_t         m_header[4];   // +0x0000
    InputControlSlot m_slots[256];  // +0x0010 (0x1400 bytes)
    uint32_t         m_slotCount;   // +0x1410

    void Init(uint32_t header, CompiledActionTable *table, void *tableEnd, int32_t playerIndex);
    void InitDualPlayer(uint32_t controlSetId);
};

class IInputActionDispatcher {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void DispatchAction(uint32_t context, int32_t actionId) = 0; // +0x0C
    virtual void VSlot10() = 0;
    virtual void NotifyPlayer(int32_t playerIndex) = 0;                  // +0x14

    void NotifyDualPlayers();
    void DispatchFilteredActions(uint32_t context);
};

extern int32_t g_FilteredActionIds[10];

// ============================================================================
// Group 2: ShiftSectorVisibility (0x00580B00..0x00581490)
// ============================================================================

struct VisBlobHeader {
    int32_t  m_resourceId;          // +0x00
    uint8_t  m_neighborCount;       // +0x04
    uint8_t  m_gridDim;             // +0x05
    int16_t  m_cellHeightScaleRaw;  // +0x06
    int32_t  m_neighborSectorIds[1];// +0x08
};

struct VisHeightSlice {
    uint16_t m_sliceByteSize;       // +0x00
    uint16_t m_minHeight;           // +0x02
    uint16_t m_maxHeight;           // +0x04
    uint8_t  m_neighborMaskLens[1]; // +0x06
};

struct VisMaskCursor {
    void *m_maskPtr;
    VisMaskCursor() : m_maskPtr(0) {}
    VisMaskCursor(void *p) : m_maskPtr(p) {}
};

struct VisMaskBuffer {
    uint8_t  m_data[0x100]; // +0x000
    uint32_t m_size;        // +0x100

    __declspec(noinline) void Resize(uint32_t newSize, const uint8_t &fillValue);
};

extern uint32_t __fastcall ShiftSectorVisibility_DecodeRleNibbleCount(const uint8_t **cursor, int32_t *nibblePhase);

extern uint8_t       g_ShiftSectorVisibility_Enabled;
extern uint8_t       g_ShiftSectorVisibility_UseExpandedCache;
extern void         *g_ShiftSectorVisibility_AllOnesPtr;
extern void         *g_ShiftSectorVisibility_GlobalMaskPtr;
extern uint32_t      g_ShiftVisDebugCellZ;
extern volatile uint32_t g_ShiftVisDebugCellX;
extern uint8_t       g_ShiftVisDebugSelectionValid;
extern uint8_t       g_ShiftVisExpandedMaskCache[1];
extern VisMaskBuffer g_ShiftSectorVisibility_MaskVec;
extern uint8_t       g_ShiftSectorVisibility_ZeroMask[0x100];
extern uint8_t       g_ShiftSectorVisibility_AllOnesMask[0x100];

struct VisMask256 {
    uint8_t m_bytes[0x100];
};

class ShiftSectorVisibility {
public:
    VisBlobHeader  *m_visBlobHeader;        // +0x00
    int32_t        *m_neighborSectorIds;    // +0x04
    uint32_t       *m_cellOffsetGrid;       // +0x08
    float           m_cellHeightScale;      // +0x0C
    VisHeightSlice *m_activeSlicePtr;       // +0x10
    void           *m_selectedNeighborMask; // +0x14
    void           *m_activeRleBankPtr;     // +0x18
    uint32_t        m_selectedNeighborIndex;// +0x1C
    uint8_t         m_hasExpandedMask;      // +0x20
    uint8_t         m_pad21[3];             // +0x21
    int32_t         m_resourceId;           // +0x24
    uint16_t        m_focusedCellX;         // +0x28
    uint16_t        m_focusedCellZ;         // +0x2A
    uint32_t        m_prevFocusedCellPacked;// +0x2C
    uint8_t         m_isEnabled;            // +0x30
    uint8_t         m_pad31[3];             // +0x31
    uint32_t        m_visMode;              // +0x34

    void Reset();
    __declspec(noinline) void ExpandMaskBank(VisMask256 *outMask, const uint8_t *rleBank);
    void ExpandNeighborCellMask(VisMask256 *outMask, int32_t dx, int32_t dz, uint32_t sliceIndex);
    void SelectNeighbor(int32_t sectorId);
    void BindResource(VisBlobHeader *blob);
    VisMaskCursor ResolveSelection();
    VisMaskCursor GetExpandedMask(int32_t slotIndex);
};

void __cdecl ShiftSectorVisibility_InitCursor(void **outMaskPtr);
void __cdecl ShiftSectorVisibility_ClearGlobalMaskPtr();
void __cdecl ShiftSectorVisibility_InitializeGlobals();

// ============================================================================
// Group 3: SectorQuadtree (0x005814E0..0x00581530)
// ============================================================================

struct SectorQuadtreeNode {
    uint8_t  m_header[8];   // +0x00
    uint16_t m_children[4]; // +0x08
};

struct SectorQuadtreeHelper {
    int32_t CountNodes(const SectorQuadtreeNode *nodes, const SectorQuadtreeNode *node);
};

uint32_t __cdecl SectorQuadtree_ComputeMortonHeapIndex(uint32_t depth, uint32_t x, uint32_t y, uint32_t maxNodes);

// ============================================================================
// Groups 4 and 5: sector resources and streaming services
// ============================================================================

struct StaticPropInstance {
    uint32_t m_packedPos;   // +0x00
    uint32_t m_flagsAndRot; // +0x04
    uint16_t m_field08;     // +0x08
    uint16_t m_modelIndex;  // +0x0A
    uint32_t m_field0C;     // +0x0C
    uint32_t m_field10;     // +0x10

    Mat44f DecodeYawMatrix() const;
    Mat44f GetWorldMatrix() const;
};

struct GebiHeader {
    uint32_t            m_field00;           // +0x00
    StaticPropInstance *m_instances;         // +0x04
    uint32_t            m_field08;           // +0x08
    uint16_t            m_instanceCountFlags;// +0x0C
    uint16_t            m_field0E;           // +0x0E
    uint16_t            m_range0Begin;       // +0x10
    uint16_t            m_range0End;         // +0x12
    uint16_t            m_range1Begin;       // +0x14
    uint16_t            m_range1End;         // +0x16
    uint16_t            m_range2Begin;       // +0x18
};

struct ScndSpatialHeader {
    uint8_t  m_pad00[0x20]; // +0x00
    uint16_t m_sectorCoordX;// +0x20
    uint16_t m_pad22;       // +0x22
    uint16_t m_sectorCoordZ;// +0x24
};

struct ScenePropBitset {
    uint32_t m_words[129]; // 0x204 bytes

    ScenePropBitset();
};

class __declspec(align(8)) PropSystem {
public:
    void *m_vftable; // +0x00
    void ApplyDisabledTypesToSector(NonTrivialPtrArg<SceneResource> sector);
};

struct ProviderListenerEntry {
    void *m_listener;
    void *m_callback;
};

template <int Capacity>
struct ProviderListenerList {
    ProviderListenerEntry m_entries[Capacity];
    int32_t               m_count;

    struct Iterator {
        ProviderListenerEntry *m_ptr;
        Iterator() {}
        Iterator(ProviderListenerEntry *p) : m_ptr(p) {}
    };

    ProviderListenerEntry *end() { return &m_entries[m_count]; }

    __forceinline ProviderListenerEntry *FindByListener(void *listener) {
        ProviderListenerEntry *last = end();
        ProviderListenerEntry *it = m_entries;
        for (; it != last; ++it) {
            if (it->m_listener == listener) {
                break;
            }
        }
        return it;
    }

    __forceinline void PushBack(const ProviderListenerEntry &entry) {
        ProviderListenerEntry *slot = end();
        if (slot != 0) {
            *slot = entry;
        }
        ++m_count;
    }

    Iterator EraseAt(Iterator pos);
    __declspec(noinline) void RemoveByPointer(NonTrivialPtrArg<void> listener);
    void RegisterOrUpdate(void *listener, void *callback);
};

struct GrtdProvider {
    uint8_t                 m_pad00[0x54];
    ProviderListenerList<1> m_listeners; // +0x54
};

class Engine {
public:
    uint8_t                 m_pad000[0x16C];
    GrtdProvider * volatile m_grtdProvider;      // +0x16C
    uint8_t                 m_pad170[0xD4];
    PropSystem             *m_propSystem;         // +0x244
    uint8_t                 m_pad248[0x4];
    AnimatedPropManager    *m_animatedPropManager;// +0x24C

    static Engine * __cdecl GetSingleton();
};

extern Engine *g_EngineSingleton;

__forceinline Engine *GetEngineSingleton() {
    if (g_EngineSingleton == 0) {
        g_EngineSingleton = Engine::GetSingleton();
    }
    return g_EngineSingleton;
}

extern void *g_SceneResourcePhysicsVftable;
extern void *g_SceneResourcePhysicsBaseVftable;

// ============================================================================
// Group 6: GrtdTerrain & ShiftSceneTracking (0x00584280..0x005860B0)
// ============================================================================

uint32_t __cdecl GrtdTerrain_QuantizeHeightU16(float height);

struct Vec4fExt : public Vec4f {
    void SetWFromSelect();
};

struct GrtdTerrainQuery {
    Vec4fExt m_bestPlane;       // +0x00
    float    m_queryHeight;     // +0x10
    float    m_bestHeight;      // +0x14
    uint32_t m_field18;         // +0x18
    uint32_t m_bestSurfaceType; // +0x1C
    uint32_t m_bestFlags;       // +0x20

    void AcceptSurfaceSample(float sampleHeight, const Vec4f *plane, uint32_t surfaceType, uint32_t flags);
};

struct GrtdTile {
    uint8_t  m_pad00[0x10]; // +0x00
    float    m_originX;     // +0x10
    float    m_originY;     // +0x14
    float    m_originZ;     // +0x18
    int32_t  m_cellCountX;  // +0x1C
    int32_t  m_cellCountZ;  // +0x20
    float    m_cellSizeX;   // +0x24
    float    m_cellSizeZ;   // +0x28

    static bool __cdecl ContainsPointXZ(const GrtdTile *tile, float x, float z);
};

struct GrtdLeafCell {
    uint8_t  m_pad00[0x08]; // +0x00
    float    m_sizeX;       // +0x08
    float    m_sizeZ;       // +0x0C

    static bool __cdecl ContainsPointXZ(const GrtdLeafCell *cell, float x, float z, float originX, float originZ);
};

extern void *g_ShiftSceneTrackingVftable;
extern void *g_IPropSystemListenerBaseVftable;
extern void *g_TerrainPatchWallBodies[2];

#define DSF_WORLD_STREAMING_STATIC_ASSERT(cond, name) typedef char dsf_world_streaming_sa_##name[(cond) ? 1 : -1]
DSF_WORLD_STREAMING_STATIC_ASSERT(sizeof(InputControlMap) == 0x1414, InputControlMap_size);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(InputControlMap, m_header) == 0, InputControlMap_m_header);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(InputControlMap, m_slots) == 0x10, InputControlMap_m_slots);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(InputControlMap, m_slotCount) == 0x1410, InputControlMap_m_slotCount);
DSF_WORLD_STREAMING_STATIC_ASSERT(sizeof(VisMaskBuffer) == 0x104, VisMaskBuffer_size);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(VisMaskBuffer, m_data) == 0, VisMaskBuffer_m_data);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(VisMaskBuffer, m_size) == 0x100, VisMaskBuffer_m_size);
DSF_WORLD_STREAMING_STATIC_ASSERT(sizeof(ShiftSectorVisibility) == 0x38, ShiftSectorVisibility_size);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ShiftSectorVisibility, m_visBlobHeader) == 0, ShiftSectorVisibility_m_visBlobHeader);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ShiftSectorVisibility, m_selectedNeighborIndex) == 0x1C, ShiftSectorVisibility_m_selectedNeighborIndex);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ShiftSectorVisibility, m_isEnabled) == 0x30, ShiftSectorVisibility_m_isEnabled);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ShiftSectorVisibility, m_visMode) == 0x34, ShiftSectorVisibility_m_visMode);
DSF_WORLD_STREAMING_STATIC_ASSERT(sizeof(StaticPropInstance) == 0x14, StaticPropInstance_size);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(StaticPropInstance, m_packedPos) == 0, StaticPropInstance_m_packedPos);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(StaticPropInstance, m_modelIndex) == 0xA, StaticPropInstance_m_modelIndex);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(StaticPropInstance, m_field10) == 0x10, StaticPropInstance_m_field10);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_instances) == 0x4, GebiHeader_m_instances);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_instanceCountFlags) == 0xC, GebiHeader_m_instanceCountFlags);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_range0Begin) == 0x10, GebiHeader_m_range0Begin);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_range0End) == 0x12, GebiHeader_m_range0End);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_range1Begin) == 0x14, GebiHeader_m_range1Begin);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_range1End) == 0x16, GebiHeader_m_range1End);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GebiHeader, m_range2Begin) == 0x18, GebiHeader_m_range2Begin);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ScndSpatialHeader, m_sectorCoordX) == 0x20, ScndSpatialHeader_m_sectorCoordX);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(ScndSpatialHeader, m_sectorCoordZ) == 0x24, ScndSpatialHeader_m_sectorCoordZ);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdProvider, m_listeners) == 0x54, GrtdProvider_m_listeners);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(Engine, m_grtdProvider) == 0x16C, Engine_m_grtdProvider);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(Engine, m_propSystem) == 0x244, Engine_m_propSystem);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(Engine, m_animatedPropManager) == 0x24C, Engine_m_animatedPropManager);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTerrainQuery, m_bestPlane) == 0, GrtdTerrainQuery_m_bestPlane);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTerrainQuery, m_queryHeight) == 0x10, GrtdTerrainQuery_m_queryHeight);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTerrainQuery, m_bestHeight) == 0x14, GrtdTerrainQuery_m_bestHeight);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTerrainQuery, m_bestSurfaceType) == 0x1C, GrtdTerrainQuery_m_bestSurfaceType);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTerrainQuery, m_bestFlags) == 0x20, GrtdTerrainQuery_m_bestFlags);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_originX) == 0x10, GrtdTile_m_originX);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_originZ) == 0x18, GrtdTile_m_originZ);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_cellCountX) == 0x1C, GrtdTile_m_cellCountX);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_cellCountZ) == 0x20, GrtdTile_m_cellCountZ);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_cellSizeX) == 0x24, GrtdTile_m_cellSizeX);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdTile, m_cellSizeZ) == 0x28, GrtdTile_m_cellSizeZ);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdLeafCell, m_sizeX) == 0x8, GrtdLeafCell_m_sizeX);
DSF_WORLD_STREAMING_STATIC_ASSERT(offsetof(GrtdLeafCell, m_sizeZ) == 0xC, GrtdLeafCell_m_sizeZ);
#undef DSF_WORLD_STREAMING_STATIC_ASSERT

#endif // DSF_SPIKE_WORLD_STREAMING_H
