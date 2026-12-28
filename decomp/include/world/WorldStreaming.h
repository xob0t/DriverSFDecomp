#ifndef DSF_SPIKE_WORLD_STREAMING_H
#define DSF_SPIKE_WORLD_STREAMING_H

#include "profile/InputControlSetManager.h"
#include "profile/InputControlSlot.h"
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

template <typename T>
struct NonTrivialPtrArg {
    T *m_ptr;
    NonTrivialPtrArg(T *p) : m_ptr(p) {}
    NonTrivialPtrArg(const NonTrivialPtrArg &o) : m_ptr(o.m_ptr) {}
};

// ============================================================================
// External allocator & physics helpers
// ============================================================================

extern void * __cdecl GameAllocator_Allocate(size_t size);
extern void __cdecl GameAllocator_Free(void *ptr);

extern void *g_PhysicsWorldHandle;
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
// Group 4 & 5: SceneResource, SectorCallbackPalette, WorldSectorPool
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

union SectorIdKey {
    struct {
        uint16_t x;
        uint16_t z;
    } parts;
    int32_t packed;

    bool operator==(const SectorIdKey &rhs) const {
        return packed == rhs.packed;
    }
};

struct StagingSectorDesc {
    SectorIdKey            m_sectorId;           // +0x00
    GebiHeader            *m_gebiHeader;         // +0x04
    void                  *m_jnrPhysicsResource; // +0x08
    ScndSpatialHeader     *m_scndSpatialHeader;  // +0x0C
    ShiftSectorVisibility *m_pvsrVisOwner;       // +0x10
    void                  *m_extraResource;      // +0x14

    __forceinline StagingSectorDesc() {
        m_sectorId.packed = -1;
        m_scndSpatialHeader = 0;
        m_gebiHeader = 0;
        m_jnrPhysicsResource = 0;
        m_pvsrVisOwner = 0;
        *reinterpret_cast<void * volatile *>(&m_extraResource) = 0;
    }

    void StageJnrResource(void *jnrRes);
    void StageScndResource(ScndSpatialHeader *scndRes);
};

struct SectorCallbackPair {
    void    *first;  // +0x00
    uint8_t  second; // +0x04
    uint8_t  pad[3]; // +0x05
};

struct SectorCallbackHashNode {
    SectorCallbackHashNode *m_bucketNext; // +0x00
    SectorCallbackHashNode *m_iterNext;   // +0x04
    SectorCallbackPair      m_value;      // +0x08
};

struct SectorCallbackHashMap {
    struct Index {
        SectorCallbackHashNode *m_buckets[257]; // +0x000..+0x403
        SectorCallbackHashNode *m_iterHead;     // +0x404
    };

    SectorCallbackHashNode *m_poolFreeHead; // +0x0000
    uint32_t                m_poolFreeCount;// +0x0004
    uint32_t                m_activeCount;  // +0x0008
    uint8_t                 m_nodesStorage[256 * sizeof(SectorCallbackHashNode)]; // +0x000C (0x1000 bytes)
    Index                   m_index;        // +0x100C..+0x1413
    uint32_t                m_reserved;     // +0x1414

    SectorCallbackHashMap() {}
    __forceinline SectorCallbackHashMap(const SectorCallbackHashMap &src) {
        m_poolFreeHead = reinterpret_cast<SectorCallbackHashNode *>(m_nodesStorage);
        m_poolFreeCount = 0;
        m_activeCount = 0;
        memset(&m_index, 0, sizeof(m_index));
        CopyBuckets(src);
    }

    __declspec(noinline) void CopyBuckets(const SectorCallbackHashMap &src);
};

#define SECTOR_MAP_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
SECTOR_MAP_STATIC_ASSERT(sizeof(SectorCallbackHashMap::Index) == 0x408, assert_sector_index_size);
SECTOR_MAP_STATIC_ASSERT(offsetof(SectorCallbackHashMap::Index, m_iterHead) == 0x404, assert_sector_index_head);
SECTOR_MAP_STATIC_ASSERT(offsetof(SectorCallbackHashMap, m_index) == 0x100C, assert_sector_map_index);
SECTOR_MAP_STATIC_ASSERT(offsetof(SectorCallbackHashMap, m_reserved) == 0x1414, assert_sector_map_reserved);
SECTOR_MAP_STATIC_ASSERT(sizeof(SectorCallbackHashMap) == 0x1418, assert_sector_map_size);
#undef SECTOR_MAP_STATIC_ASSERT

struct CallbackPtrTable {
    void *m_ptrs[256];
};

struct SectorCallbackPalette {
    CallbackPtrTable      m_callbackPtrs;               // +0x0000
    void                 *m_lastCallbackPtr;            // +0x0400
    SectorCallbackHashMap m_callbackMap;                // +0x0404 (size 0x1418 -> ends at +0x181C)
    uint32_t              m_paletteCount;               // +0x181C
    uint8_t               m_instancePaletteIndex[0x1000];// +0x1820
    uint8_t               m_lastPaletteIndex;           // +0x2820
    uint8_t               m_pad2821[3];                 // +0x2821

    SectorCallbackPalette();
    SectorCallbackPalette(const SectorCallbackPalette &src);
    void Reset();
};

typedef char assert_last_callback[offsetof(SectorCallbackPalette, m_lastCallbackPtr) == 0x400 ? 1 : -1];
typedef char assert_palette_count[offsetof(SectorCallbackPalette, m_paletteCount) == 0x181C ? 1 : -1];

struct AnimatedPropHandle {
    uint32_t m_lo;
    uint32_t m_hi;

    AnimatedPropHandle() : m_lo(0), m_hi(0) {}
};

extern AnimatedPropHandle g_InvalidAnimatedPropHandle;

struct ScenePropBitset {
    uint32_t m_words[129]; // 0x204 bytes

    ScenePropBitset();
};

class SceneResource;

class AnimatedPropManager {
public:
    void DestroyByHandle(AnimatedPropHandle handle);
};

class PropSystem {
public:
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

struct SceneResourceHeaderBase {
    ShiftSectorVisibility *m_pvsrVisOwner;       // +0x0000
    StagingSectorDesc      m_desc;               // +0x0004..+0x001B
    uint32_t               m_isBaseLodSector;    // +0x001C

    __forceinline SceneResourceHeaderBase() {
        m_isBaseLodSector = 3;
    }
};

struct SceneResourcePhysicsBase {
    virtual void OnPhysicsCallback() {}
};

struct SceneResourcePhysicsBlock : public SceneResourcePhysicsBase {
    uint32_t    m_propBitsetWords[129];   // +0x04 (0x204 bytes)
    GebiHeader *m_physicsGebiHeader;      // +0x208

    __forceinline SceneResourcePhysicsBlock() {
        memset(m_propBitsetWords, 0, sizeof(m_propBitsetWords));
    }
};

class SceneResource : public SceneResourceHeaderBase {
public:
    SceneResourcePhysicsBlock m_physics;               // +0x0020 (ends at +0x022C)
    SectorCallbackPalette     m_callbackPalette;       // +0x022C (0x2824 bytes -> ends at +0x2A50)
    float                     m_worldAabbMinMax[8];    // +0x2A50
    AnimatedPropHandle        m_animatedPropHandles[50];// +0x2A70 (0x190 bytes -> ends at +0x2C00)
    int32_t                   m_animatedPropCount;     // +0x2C00
    uint32_t                  m_quadtreeNodeCount;     // +0x2C04
    void                     *m_quadtreeNodes;         // +0x2C08
    uint16_t                 *m_quadtreeInstanceIndices;// +0x2C0C
    float                     m_sectorWorldSpan;       // +0x2C10
    uint32_t                  m_pad2C14[2];            // +0x2C14
    Vec4f                     m_sectorOriginVec4;      // +0x2C1C (ends at +0x2C2C)

    SceneResource();
    SceneResource(const SceneResource &src);
    __declspec(noinline) ~SceneResource();

    __declspec(noinline) void ReleaseAnimatedProps();
    __declspec(noinline) void Refresh();
    __declspec(noinline) void ResetState();
    void Copy(const StagingSectorDesc *desc);
    void MarkPropSmashed(uint32_t propIdx);

    void TrySpawnAnimatedProp(StaticPropInstance *inst, uint32_t propIdx);
    void SetPropTypeDisabledMask(uint64_t propTypeHash, bool enabled);
    void BuildSpatialQuadtree();
    void ComputeWorldBounds();
    void RegisterModelFlags();
};

struct StaticInstanceHit {
    SceneResource *m_sector;
    uint32_t       m_instanceIndex;
};

struct WorldSectorPoolNode {
    WorldSectorPoolNode *m_prev;
    WorldSectorPoolNode *m_next;
    SceneResource        m_value;
};

struct WorldSectorPoolList {
    WorldSectorPoolNode *m_poolFreeHead;  // +0x00000
    int32_t              m_poolFreeCount; // +0x00004
    int32_t              m_activeCount;   // +0x00008
    uint8_t              m_nodesStorage[19 * sizeof(WorldSectorPoolNode)]; // +0x0000C (0x347DC bytes)
    WorldSectorPoolNode *m_sentinelPrev;  // +0x347E8
    WorldSectorPoolNode *m_sentinelNext;  // +0x347EC

    struct Iterator {
        WorldSectorPoolNode *m_node;
        Iterator() {}
        Iterator(WorldSectorPoolNode *n) : m_node(n) {}
    };

    __forceinline WorldSectorPoolList() {
        m_poolFreeHead = reinterpret_cast<WorldSectorPoolNode *>(m_nodesStorage);
        m_poolFreeCount = 0;
        m_activeCount = 0;
        WorldSectorPoolNode *sentinel = end();
        m_sentinelNext = sentinel;
        m_sentinelPrev = sentinel;
    }

    WorldSectorPoolNode *end() {
        return reinterpret_cast<WorldSectorPoolNode *>(&m_sentinelPrev);
    }

    Iterator Remove(Iterator it);
    void CopyAppend(const SceneResource &src);
};

class WorldSectorPool {
public:
    virtual ~WorldSectorPool() {}

    WorldSectorPoolList  m_sectorList;              // +0x00004 (sentinel at +0x347EC)
    StagingSectorDesc    m_stagingDesc;             // +0x347F4
    uint32_t             m_pad3480C;                // +0x3480C
    SceneResource       *m_mruStaticInstanceSector; // +0x34810

    __forceinline WorldSectorPool() {}

    __declspec(noinline) void Destruct();
    WorldSectorPool *ScalarDeletingDtor(uint8_t flags);

    void NoOpThunk();
    void StubNoOp(uint32_t a, uint32_t b);
    SceneResource *FindSectorById(int32_t sectorId);
    void ResetSectorById(SectorIdKey sectorId);
    void SetPropTypeEnabled(uint64_t propTypeHash, bool enabled);
    bool FindStaticInstance(const StaticPropInstance *inst, StaticInstanceHit *outHit);

    static WorldSectorPool * __cdecl Create();
};

typedef char assert_sector_id[offsetof(SceneResource, m_desc.m_sectorId) == 0x04 ? 1 : -1];
typedef char assert_sector_value[offsetof(WorldSectorPoolNode, m_value) == 0x08 ? 1 : -1];
typedef char assert_sector_sentinel[offsetof(WorldSectorPool, m_sectorList.m_sentinelPrev) == 0x347EC ? 1 : -1];
typedef char assert_sector_head[offsetof(WorldSectorPool, m_sectorList.m_sentinelNext) == 0x347F0 ? 1 : -1];
typedef char assert_sector_cache[offsetof(WorldSectorPool, m_mruStaticInstanceSector) == 0x34810 ? 1 : -1];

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

struct GrtdTileList {
    void    *m_tiles[19]; // +0x00
    uint32_t m_count;     // +0x4C
};

class ShiftSceneTracking {
public:
    void         *m_vftable;                 // +0x00
    GrtdTileList  m_grtdTiles;               // +0x04
    void         *m_cachedTile;              // +0x54
    void         *m_cachedLeafCell;          // +0x58
    void         *m_cachedPackedPlanePtr;    // +0x5C
    float         m_cachedLeafOriginXZ[2];   // +0x60
    Vec4f         m_cachedUnpackedPlane;     // +0x68

    void ValidateRegistryNoOp(const Vec4f *p0, const Vec4f *p1);
    __declspec(noinline) void Destruct();
    ShiftSceneTracking *ScalarDeletingDtor(uint8_t flags);
};

#endif // DSF_SPIKE_WORLD_STREAMING_H
