#ifndef DSF_DECOMP_WORLD_SECTOR_POOL_H
#define DSF_DECOMP_WORLD_SECTOR_POOL_H

#include "dsf_decomp.h"
#include "world/AnimatedPropHandle.h"
#include <stddef.h>
#include <string.h>

struct StaticPropInstance;
struct GebiHeader;
struct ScndSpatialHeader;
class ShiftSectorVisibility;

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

#define WORLD_SECTOR_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
WORLD_SECTOR_STATIC_ASSERT(offsetof(SectorCallbackPalette, m_lastCallbackPtr) == 0x400, assert_last_callback);
WORLD_SECTOR_STATIC_ASSERT(offsetof(SectorCallbackPalette, m_paletteCount) == 0x181C, assert_palette_count);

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

    uint32_t IsPropEnabled(uint32_t index) const;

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

WORLD_SECTOR_STATIC_ASSERT(sizeof(StagingSectorDesc) == 0x18, assert_StagingSectorDesc_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(SectorCallbackPair) == 0x8, assert_SectorCallbackPair_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(SectorCallbackPalette) == 0x2824, assert_SectorCallbackPalette_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(SceneResourceHeaderBase) == 0x20, assert_SceneResourceHeaderBase_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(SceneResourcePhysicsBlock) == 0x20C, assert_SceneResourcePhysicsBlock_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(SceneResource) == 0x2C2C, assert_SceneResource_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(WorldSectorPoolNode) == 0x2C34, assert_WorldSectorPoolNode_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(WorldSectorPoolList) == 0x347F0, assert_WorldSectorPoolList_size);
WORLD_SECTOR_STATIC_ASSERT(sizeof(WorldSectorPool) == 0x34814, assert_WorldSectorPool_size);
WORLD_SECTOR_STATIC_ASSERT(offsetof(SceneResourceHeaderBase, m_desc) == 4, assert_sector_desc);
WORLD_SECTOR_STATIC_ASSERT(offsetof(StagingSectorDesc, m_sectorId) == 0, assert_descriptor_id);

#if defined(_MSC_VER) && !defined(__clang__)
WORLD_SECTOR_STATIC_ASSERT(offsetof(SceneResource, m_desc.m_sectorId) == 0x04, assert_sector_id);
WORLD_SECTOR_STATIC_ASSERT(offsetof(WorldSectorPoolNode, m_value) == 0x08, assert_sector_value);
WORLD_SECTOR_STATIC_ASSERT(offsetof(WorldSectorPool, m_sectorList.m_sentinelPrev) == 0x347EC, assert_sector_sentinel);
WORLD_SECTOR_STATIC_ASSERT(offsetof(WorldSectorPool, m_sectorList.m_sentinelNext) == 0x347F0, assert_sector_head);
WORLD_SECTOR_STATIC_ASSERT(offsetof(WorldSectorPool, m_mruStaticInstanceSector) == 0x34810, assert_sector_cache);
#endif
#undef WORLD_SECTOR_STATIC_ASSERT

#endif // DSF_DECOMP_WORLD_SECTOR_POOL_H
