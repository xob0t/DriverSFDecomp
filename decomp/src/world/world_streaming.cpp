#include "world/SpoolAsyncIoJob.h"
#include "world/WorldSmallLeaves.h"
#include "world/StreamingJobs.h"
#include "world/WorldStreaming.h"

// ============================================================================
// Group 1: InputControlMap (0x005805F0..0x00580850)
// ============================================================================

// FUNCTION: DRIVER 0x005805F0 SIZE 0x55
void InputControlMap::InitDualPlayer(uint32_t controlSetId) {
    for (int32_t i = 0; i < 2; ++i) {
        int32_t tableHeader;
        CompiledActionTable *table = static_cast<CompiledActionTable *>(
            g_InputControlSetManagerA.GetCompiledActionTable(i, controlSetId, &tableHeader));
        InputControlMap *map = this + i;
        if (map != 0) {
            map->Init(tableHeader, table, table->m_entries + table->m_count, i);
        }
    }
}

// FUNCTION: DRIVER 0x00580810
void IInputActionDispatcher::NotifyDualPlayers() {
    for (int32_t i = 0; i < 2; ++i) {
        NotifyPlayer(i);
    }
}

// FUNCTION: DRIVER 0x00580850
void IInputActionDispatcher::DispatchFilteredActions(uint32_t context) {
    for (int32_t actionId = 0x49; actionId < 0x7D; ++actionId) {
        bool excluded = false;
        for (uint32_t i = 0; i < 10; ++i) {
            if (actionId == g_FilteredActionIds[i]) {
                excluded = true;
                break;
            }
        }
        if (!excluded) {
            DispatchAction(context, actionId);
        }
    }
}

// ============================================================================
// Group 2: ShiftSectorVisibility (0x00580B00..0x00581490)
// ============================================================================

// FUNCTION: DRIVER 0x00580B00
void ShiftSectorVisibility::Reset() {
    m_focusedCellX = 0;
    m_focusedCellZ = 0;
    m_prevFocusedCellPacked = 0xFFFEFFFEu;
    m_isEnabled = 0;
    m_resourceId = -1;
    m_visBlobHeader = 0;
}

// FUNCTION: DRIVER 0x00580C70
void ShiftSectorVisibility::ExpandMaskBank(VisMask256 *outMask, const uint8_t *rleBank) {
    uint32_t count = m_visBlobHeader->m_neighborCount;
    const uint8_t *bankCursor = rleBank + count;
    uint32_t i = 0;
    if (count > 0) {
        do {
            const uint8_t *cursor = bankCursor;
            const uint8_t *end = bankCursor + rleBank[i];
            int32_t bitIdx = 0;
            int32_t nibblePhase = 0;
            bool bitVal = false;
            while (cursor < end) {
                uint32_t runLen = ShiftSectorVisibility_DecodeRleNibbleCount(&cursor, &nibblePhase);
                for (uint32_t k = 0; k < runLen; ++k) {
                    int32_t byteIdx = bitIdx >> 3;
                    int32_t shift = 7 - (bitIdx & 7);
                    outMask[i].m_bytes[byteIdx] = (uint8_t)((outMask[i].m_bytes[byteIdx] & ~(1 << shift)) | ((uint8_t)bitVal << shift));
                    ++bitIdx;
                }
                bitVal = !bitVal;
            }
            bankCursor = end;
            ++i;
        } while (i < m_visBlobHeader->m_neighborCount);
    }
}

// FUNCTION: DRIVER 0x00580E10
void ShiftSectorVisibility::SelectNeighbor(int32_t sectorId) {
    m_selectedNeighborMask = 0;
    if (g_ShiftSectorVisibility_Enabled != 0 && m_activeSlicePtr != 0) {
        VisHeightSlice *slice = m_activeSlicePtr;
        uint8_t *maskPtr = slice->m_neighborMaskLens + m_visBlobHeader->m_neighborCount;
        for (uint32_t i = 0; i < m_visBlobHeader->m_neighborCount; ++i) {
            if (m_neighborSectorIds[i] == sectorId) {
                m_selectedNeighborMask = maskPtr;
                m_selectedNeighborIndex = i;
                return;
            }
            maskPtr += slice->m_neighborMaskLens[i];
        }
    }
}

// FUNCTION: DRIVER 0x00580E70
void __cdecl ShiftSectorVisibility_InitCursor(void **outMaskPtr) {
    *outMaskPtr = g_ShiftSectorVisibility_AllOnesPtr;
}

// FUNCTION: DRIVER 0x00580E80
void __cdecl ShiftSectorVisibility_ClearGlobalMaskPtr() {
    g_ShiftSectorVisibility_GlobalMaskPtr = 0;
}

// FUNCTION: DRIVER 0x00580E90
void ShiftSectorVisibility::BindResource(VisBlobHeader *blob) {
    m_visBlobHeader = blob;
    m_neighborSectorIds = blob->m_neighborSectorIds;
    m_cellOffsetGrid = reinterpret_cast<uint32_t *>(m_neighborSectorIds + blob->m_neighborCount);
    m_activeSlicePtr = 0;
    m_selectedNeighborMask = 0;
    m_cellHeightScale = (float)blob->m_cellHeightScaleRaw * 0.0625f;
    m_resourceId = blob->m_resourceId;
    switch (m_visMode) {
        case 2:
        case 4:
            m_isEnabled = 1;
            break;
    }
}

// FUNCTION: DRIVER 0x00580EE0
VisMaskCursor ShiftSectorVisibility::ResolveSelection() {
    uint32_t cellZ = m_focusedCellZ;
    if (m_selectedNeighborMask == 0) {
        uint32_t cellX = m_focusedCellX;
        g_ShiftVisDebugCellX = cellX;
        void *mask = *reinterpret_cast<void * volatile *>(&g_ShiftSectorVisibility_AllOnesPtr);
        g_ShiftVisDebugCellZ = cellZ;
        g_ShiftVisDebugSelectionValid = 0;
        return VisMaskCursor(mask);
    }
    uint32_t cellX = m_focusedCellX;
    g_ShiftVisDebugCellZ = cellZ;
    g_ShiftVisDebugSelectionValid = 1;
    g_ShiftVisDebugCellX = cellX;
    return VisMaskCursor(m_selectedNeighborMask);
}

// FUNCTION: DRIVER 0x00580F40
VisMaskCursor ShiftSectorVisibility::GetExpandedMask(int32_t slotIndex) {
    if (m_hasExpandedMask != 0 && g_ShiftSectorVisibility_UseExpandedCache != 0 && g_ShiftSectorVisibility_Enabled != 0) {
        return VisMaskCursor(&g_ShiftVisExpandedMaskCache[(static_cast<uint32_t>(slotIndex) * 0x20u + m_selectedNeighborIndex) * 0x100u]);
    }
    return VisMaskCursor(g_ShiftSectorVisibility_AllOnesPtr);
}

// Both the size-aware resize and the byte fills address this same buffer.
__declspec(align(16)) VisMaskBuffer g_ShiftSectorVisibility_MaskVec = {};
__declspec(align(16)) uint8_t g_ShiftSectorVisibility_ZeroMask[0x100] = {};

// FUNCTION: DRIVER 0x00581430
void __cdecl ShiftSectorVisibility_InitializeGlobals() {
    uint8_t fill = 0;
    g_ShiftSectorVisibility_MaskVec.Resize(0x100, fill);
    memset(g_ShiftSectorVisibility_ZeroMask, 0, 0x100);
    memset(g_ShiftSectorVisibility_MaskVec.m_data, 0xFF, 0x100);
    g_ShiftSectorVisibility_GlobalMaskPtr = g_ShiftSectorVisibility_MaskVec.m_data;
    g_ShiftSectorVisibility_AllOnesPtr = g_ShiftSectorVisibility_MaskVec.m_data;
}

// FUNCTION: DRIVER 0x00581490
void VisMaskBuffer::Resize(uint32_t newSize, const uint8_t &fillValue) {
    if (newSize >= m_size && newSize > m_size) {
        uint8_t *it = m_data + m_size;
        uint8_t *end = m_data + newSize;
        while (it != end) {
            if (it != 0) {
                *it = fillValue;
            }
            ++it;
        }
    }
    m_size = newSize;
}

// ============================================================================
// Group 4: SceneResource & StaticPropInstance (0x00581960..0x00583020)
// ============================================================================

// FUNCTION: DRIVER 0x00581960
SceneResource::SceneResource() {
    m_animatedPropCount = 0;
    for (int32_t i = 0; i < 50; ++i) {
        m_animatedPropHandles[i] = g_InvalidAnimatedPropHandle;
    }
    m_pvsrVisOwner = 0;
}

// FUNCTION: DRIVER 0x00582890
void SceneResource::ReleaseAnimatedProps() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    AnimatedPropManager *mgr = g_Engine->m_animatedPropManager;
    for (int32_t i = 0; i < m_animatedPropCount; ++i) {
        mgr->DestroyByHandle(m_animatedPropHandles[i]);
    }
    m_animatedPropCount = 0;
}

// FUNCTION: DRIVER 0x00582B40
SceneResource::~SceneResource() {
    if (m_desc.m_jnrPhysicsResource != 0) {
        PhysicsWorld_DetachSectorJnr(g_PhysicsWorldHandle, m_desc.m_jnrPhysicsResource);
    }
    ReleaseAnimatedProps();
    void *baseVftable = &g_SceneResourcePhysicsBaseVftable;
    memcpy(&m_physics, &baseVftable, sizeof(baseVftable));
}

// FUNCTION: DRIVER 0x00582B70
void SceneResource::Refresh() {
    {
        GebiHeader *gebi = m_desc.m_gebiHeader;
        StaticPropInstance *base = gebi->m_instances;
        uint32_t idx = gebi->m_range0Begin;
        StaticPropInstance *it = base + idx;
        StaticPropInstance *end = base + gebi->m_range0End;
        for (; it != end; ++it, ++idx) {
            TrySpawnAnimatedProp(it, idx);
        }
    }
    {
        GebiHeader *gebi = m_desc.m_gebiHeader;
        StaticPropInstance *base = gebi->m_instances;
        uint32_t idx = gebi->m_range1Begin;
        StaticPropInstance *it = base + idx;
        StaticPropInstance *end = base + gebi->m_range1End;
        for (; it != end; ++it, ++idx) {
            TrySpawnAnimatedProp(it, idx);
        }
    }
    {
        GebiHeader *gebi = m_desc.m_gebiHeader;
        StaticPropInstance *base = gebi->m_instances;
        uint32_t idx = gebi->m_range2Begin;
        StaticPropInstance *it = base + idx;
        StaticPropInstance *end = base + (gebi->m_instanceCountFlags & 0x7FFF);
        for (; it != end; ++it, ++idx) {
            TrySpawnAnimatedProp(it, idx);
        }
    }
}

// FUNCTION: DRIVER 0x00582C10
void SceneResource::ResetState() {
    ReleaseAnimatedProps();
    memset(m_physics.m_propBitsetWords, 0, sizeof(m_physics.m_propBitsetWords));
    Refresh();
    PhysicsWorld_ResetSector(g_PhysicsWorldHandle);
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    PropSystem *ps = g_Engine->m_propSystem;
    if (ps != 0) {
        ps->ApplyDisabledTypesToSector(this);
    }
}

// FUNCTION: DRIVER 0x00582C70
void SceneResource::Copy(const StagingSectorDesc *desc) {
    m_desc = *desc;
    memset(m_physics.m_propBitsetWords, 0, sizeof(m_physics.m_propBitsetWords));
    m_physics.m_physicsGebiHeader = m_desc.m_gebiHeader;
    m_isBaseLodSector = (m_desc.m_sectorId.packed == -0x10002) ? 1u : 0u;
    if (m_desc.m_jnrPhysicsResource != 0) {
        PhysicsWorld_AttachSectorJnr(g_PhysicsWorldHandle, m_desc.m_jnrPhysicsResource, &m_physics);
    }
    Refresh();
    if (desc->m_pvsrVisOwner != 0) {
        m_pvsrVisOwner = desc->m_pvsrVisOwner;
    }
    m_callbackPalette.Reset();
    BuildSpatialQuadtree();
    ComputeWorldBounds();
    RegisterModelFlags();
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    PropSystem *ps = g_Engine->m_propSystem;
    if (ps != 0) {
        ps->ApplyDisabledTypesToSector(this);
    }
}

// FUNCTION: DRIVER 0x00582D40
void SceneResource::MarkPropSmashed(uint32_t propIdx) {
    m_physics.m_propBitsetWords[propIdx >> 5] |= (1u << (propIdx & 31));
}

// FUNCTION: DRIVER 0x00582D60
ScenePropBitset::ScenePropBitset() {
    memset(m_words, 0, sizeof(m_words));
}

// FUNCTION: DRIVER 0x00583020
Mat44f StaticPropInstance::GetWorldMatrix() const {
    if ((m_flagsAndRot & 0x80000000u) != 0) {
        return DecodeYawMatrix();
    }
    return *StaticProp_GetFullTransformMatrix(this);
}

// ============================================================================
// Group 5: WorldSectorPool, ProviderListenerList, SceneResourceSubState
// ============================================================================

// FUNCTION: DRIVER 0x0053A460
SceneResource *WorldSectorPool::FindSectorById(int32_t sectorId) {
    SceneResource *cached = m_mruStaticInstanceSector;
    if (cached == 0 || cached->m_desc.m_sectorId.packed != sectorId) {
        WorldSectorPoolNode *it = m_sectorList.m_sentinelNext;
        WorldSectorPoolNode *end = m_sectorList.end();
        for (; it != end; it = it->m_next) {
            if (it->m_value.m_desc.m_sectorId.packed == sectorId) {
                return &it->m_value;
            }
        }
        return 0;
    }
    return cached;
}

// FUNCTION: DRIVER 0x005830B0
void StagingSectorDesc::StageJnrResource(void *jnrRes) {
    m_jnrPhysicsResource = jnrRes;
    m_sectorId.packed = PhysicsJnr_GetSectorId(jnrRes);
}

// FUNCTION: DRIVER 0x005830D0
void StagingSectorDesc::StageScndResource(ScndSpatialHeader *scndRes) {
    m_scndSpatialHeader = scndRes;
    SectorIdKey key;
    key.parts.x = scndRes->m_sectorCoordX;
    key.parts.z = scndRes->m_sectorCoordZ;
    m_sectorId = key;
}

// FUNCTION: DRIVER 0x00583100
void WorldSectorPool::NoOpThunk() {
    WorldSectorPool_DebugHookB();
}

// FUNCTION: DRIVER 0x00583110
void WorldSectorPool::StubNoOp(uint32_t, uint32_t) {
}

// FUNCTION: DRIVER 0x00583150
void WorldSectorPool::ResetSectorById(SectorIdKey sectorId) {
    WorldSectorPoolNode *end = m_sectorList.end();
    for (WorldSectorPoolNode *it = m_sectorList.m_sentinelNext; it != end; it = it->m_next) {
        if (it->m_value.m_desc.m_sectorId == sectorId) {
            it->m_value.ResetState();
        }
    }
}

// FUNCTION: DRIVER 0x00583180
void WorldSectorPool::SetPropTypeEnabled(uint64_t propTypeHash, bool enabled) {
    WorldSectorPoolNode *end = m_sectorList.end();
    for (WorldSectorPoolNode *it = m_sectorList.m_sentinelNext; it != end; it = it->m_next) {
        it->m_value.SetPropTypeDisabledMask(propTypeHash, enabled);
    }
}

// FUNCTION: DRIVER 0x00583D30
bool WorldSectorPool::FindStaticInstance(const StaticPropInstance *inst, StaticInstanceHit *outHit) {
    SceneResource *mru = m_mruStaticInstanceSector;
    if (mru != 0) {
        uint32_t idx = (uint32_t)(inst - mru->m_desc.m_gebiHeader->m_instances);
        if (idx < (uint32_t)(mru->m_desc.m_gebiHeader->m_instanceCountFlags & 0x7FFF)) {
            outHit->m_sector = mru;
            outHit->m_instanceIndex = idx;
            return true;
        }
    }
    for (WorldSectorPoolNode *it = m_sectorList.m_sentinelNext; it != m_sectorList.end(); it = it->m_next) {
        SceneResource *sector = &it->m_value;
        uint32_t idx = (uint32_t)(inst - sector->m_desc.m_gebiHeader->m_instances);
        if (idx < (uint32_t)(sector->m_desc.m_gebiHeader->m_instanceCountFlags & 0x7FFF)) {
            outHit->m_sector = sector;
            outHit->m_instanceIndex = idx;
            m_mruStaticInstanceSector = &it->m_value;
            return true;
        }
    }
    return false;
}

// FUNCTION: DRIVER 0x00583DF0
WorldSectorPoolList::Iterator WorldSectorPoolList::Remove(Iterator it) {
    WorldSectorPoolNode *prev = it.m_node->m_prev;
    WorldSectorPoolNode *next = it.m_node->m_next;
    prev->m_next = next;
    next->m_prev = prev;
    it.m_node->m_value.~SceneResource();
    WorldSectorPoolNode *node = it.m_node;
    node->m_prev = m_poolFreeHead;
    ++m_poolFreeCount;
    --m_activeCount;
    m_poolFreeHead = node;
    return Iterator(next);
}

// FUNCTION: DRIVER 0x00583E30
template <>
ProviderListenerList<30>::Iterator ProviderListenerList<30>::EraseAt(Iterator pos) {
    ProviderListenerEntry *dst = pos.m_ptr;
    ProviderListenerEntry *src = pos.m_ptr + 1;
    ProviderListenerEntry *last = end();
    while (src != last) {
        *dst = *src;
        ++dst;
        ++src;
    }
    --m_count;
    return pos;
}

// FUNCTION: DRIVER 0x00583E70 SIZE 0xB7
void SectorCallbackHashMap::CopyBuckets(const SectorCallbackHashMap &src) {
    SectorCallbackHashNode *iterHead = 0;
    SectorCallbackHashNode *const *srcBegin = src.m_index.m_buckets;
    SectorCallbackHashNode **dstBucket = m_index.m_buckets;
    SectorCallbackHashNode *const *srcEnd = srcBegin + 257;
    if (srcBegin != srcEnd) {
        SectorCallbackHashNode *const *srcBucket = src.m_index.m_buckets;
        do {
            for (const SectorCallbackHashNode *srcNode = *srcBucket; srcNode != 0; srcNode = srcNode->m_bucketNext) {
                SectorCallbackHashNode *dstNode = m_poolFreeHead;
                SectorCallbackPair *valSlot = &dstNode->m_value;
                if (m_poolFreeCount != 0) {
                    SectorCallbackHashNode *nextFree = dstNode->m_bucketNext;
                    new (valSlot) SectorCallbackPair(srcNode->m_value);
                    --m_poolFreeCount;
                    m_poolFreeHead = nextFree;
                } else {
                    new (valSlot) SectorCallbackPair(srcNode->m_value);
                    ++m_poolFreeHead;
                }
                ++m_activeCount;
                dstNode->m_bucketNext = *dstBucket;
                dstNode->m_iterNext = iterHead;
                *dstBucket = dstNode;
                iterHead = dstNode;
            }
            ++srcBucket;
            ++dstBucket;
        } while (srcBucket != srcEnd);
    }
    m_index.m_iterHead = iterHead;
}

// FUNCTION: DRIVER 0x00583F30 SIZE 0x4C
template <>
void ProviderListenerList<1>::RemoveByPointer(NonTrivialPtrArg<void> listener) {
    ProviderListenerEntry *it = FindByListener(listener.m_ptr);
    if (it != end()) {
        ProviderListenerEntry *dst = it;
        ProviderListenerEntry *src = it;
        ProviderListenerEntry *last = end();
        while (++src != last) {
            *dst = *src;
            ++dst;
        }
        --m_count;
    }
}

// FUNCTION: DRIVER 0x00583F80
template <>
void ProviderListenerList<30>::RegisterOrUpdate(void *listener, void *callback) {
    ProviderListenerEntry *it = FindByListener(listener);
    ProviderListenerEntry *last = end();
    if (it != last) {
        it->m_callback = callback;
        return;
    }
    if (last != 0) {
        last->m_listener = listener;
        _ReadWriteBarrier();
        last->m_callback = callback;
    }
    ++m_count;
}

// FUNCTION: DRIVER 0x00583FD0
WorldSectorPool *WorldSectorPool::ScalarDeletingDtor(uint8_t flags) {
    Destruct();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

// FUNCTION: DRIVER 0x00583FF0
SectorCallbackPalette::SectorCallbackPalette(const SectorCallbackPalette &src)
    : m_callbackPtrs(src.m_callbackPtrs),
      m_lastCallbackPtr(src.m_lastCallbackPtr),
      m_callbackMap(src.m_callbackMap),
      m_paletteCount(src.m_paletteCount)
{
    memcpy(m_instancePaletteIndex, src.m_instancePaletteIndex, sizeof(m_instancePaletteIndex));
    m_lastPaletteIndex = src.m_lastPaletteIndex;
}

// FUNCTION: DRIVER 0x00584090
WorldSectorPool * __cdecl WorldSectorPool::Create() {
    WorldSectorPool *pool = reinterpret_cast<WorldSectorPool *>(GameAllocator_Allocate(sizeof(WorldSectorPool)));
    if (pool != 0) {
        return new (pool) WorldSectorPool();
    }
    return 0;
}

// FUNCTION: DRIVER 0x00584220
void WorldSectorPoolList::CopyAppend(const SceneResource &src) {
    WorldSectorPoolNode *node = m_poolFreeHead;
    if (m_poolFreeCount != 0) {
        WorldSectorPoolNode *nextFree = node->m_prev;
        new (&node->m_value) SceneResource(src);
        --m_poolFreeCount;
        m_poolFreeHead = nextFree;
    } else {
        new (&node->m_value) SceneResource(src);
        ++m_poolFreeHead;
    }
    ++m_activeCount;
    WorldSectorPoolNode *sentinel = end();
    node->m_prev = m_sentinelPrev;
    node->m_next = sentinel;
    m_sentinelPrev->m_next = node;
    m_sentinelPrev = node;
}

// ============================================================================
// Group 6: GrtdTerrain & ShiftSceneTracking (0x00584280..0x005860B0)
// ============================================================================

// FUNCTION: DRIVER 0x00584280
uint32_t __cdecl GrtdTerrain_QuantizeHeightU16(float height) {
    if (height <= -500.0f) {
        return 0;
    }
    return (uint16_t)(int32_t)((height - -50.0f) * 163.8375f);
}

// FUNCTION: DRIVER 0x00584490
void GrtdTerrainQuery::AcceptSurfaceSample(float sampleHeight, const Vec4f *plane, uint32_t surfaceType, uint32_t flags) {
    float curBest = m_bestHeight;
    float threshold = m_queryHeight + 0.5f;
    float diff = curBest - sampleHeight;
    float thrDiff = threshold - curBest;
    float minDiff = curBest - -500.0f;
    float negDiff = -diff;
    float r1 = DsfFsel(diff, 1.0f, sampleHeight - threshold);
    float r2 = DsfFsel(thrDiff, 1.0f, negDiff);
    float r3 = DsfFsel(r1, r2, r1);
    float r4 = DsfFsel(r3, minDiff, r3);
    if (r4 <= 0.0f) {
        m_bestHeight = sampleHeight;
        static_cast<Vec4f &>(m_bestPlane) = *plane;
        m_bestPlane.SetWFromSelect();
        m_bestSurfaceType = surfaceType;
        m_bestFlags = flags;
    }
}

// FUNCTION: DRIVER 0x00584540
void ShiftSceneTracking::ValidateRegistryNoOp(const Vec4f *p0, const Vec4f *p1) {
    volatile float box[4];
    box[0] = p0->x;
    float p0z = p0->z;
    p0 = *reinterpret_cast<const Vec4f * volatile *>(&p1);
    box[0] = p0z;
    box[0] = p0->x;
    float p1z = p0->z;
    _ReadWriteBarrier();
    GrtdTileList *list = &m_grtdTiles;
    void **it = list->m_tiles;
    void **end = it + list->m_count;
    box[0] = p1z;
    for (; it != end; ++it) {
        _ReadWriteBarrier();
    }
}

// FUNCTION: DRIVER 0x005855A0
void ShiftSceneTracking::Destruct() {
    m_vftable = &g_ShiftSceneTrackingVftable;
    PhysicsWorld_UnregisterTerrainProvider(g_PhysicsWorldHandle, 0, 0);
    ServiceProxy<GrtdProvider>(GetEngineSingleton()->m_grtdProvider)->m_listeners.RemoveByPointer(this);
    for (int32_t i = 0; i < 2; ++i) {
        if (g_TerrainPatchWallBodies[i] != 0) {
            PhysicsBody_Destroy(g_TerrainPatchWallBodies[i]);
            g_TerrainPatchWallBodies[i] = 0;
        }
    }
    m_vftable = &g_IPropSystemListenerBaseVftable;
}

// FUNCTION: DRIVER 0x005857E0
bool __cdecl GrtdTile::ContainsPointXZ(const GrtdTile *tile, float x, float z) {
    float halfX = (float)tile->m_cellCountX * tile->m_cellSizeX * 0.5f;
    float halfZ = (float)tile->m_cellCountZ * tile->m_cellSizeZ * 0.5f;
    float dx = fabsf(x - (tile->m_originX + halfX)) - halfX;
    float dz = fabsf(z - (tile->m_originZ + halfZ)) - halfZ;
    if (dz < dx) {
        dz = dx;
    }
    return dz <= 0.0f;
}

// FUNCTION: DRIVER 0x00585850
bool __cdecl GrtdLeafCell::ContainsPointXZ(const GrtdLeafCell *cell, float x, float z, float originX, float originZ) {
    float halfX = cell->m_sizeX * 0.5f;
    float dx = fabsf(x - (halfX + originX)) - halfX;
    float halfZ = cell->m_sizeZ * 0.5f;
    float dz = fabsf(z - (halfZ + originZ)) - halfZ;
    if (dz < dx) {
        dz = dx;
    }
    return dz <= 0.0f;
}

// FUNCTION: DRIVER 0x005860B0
ShiftSceneTracking *ShiftSceneTracking::ScalarDeletingDtor(uint8_t flags) {
    Destruct();
    if ((flags & 1) != 0) {
        GameAllocator_Free(this);
    }
    return this;
}

static __forceinline uint32_t DecodeNextNibble(const uint8_t **cursor, int32_t *phase) {
    uint32_t r;
    if (*phase == 0) {
        *phase = 1;
        r = static_cast<uint32_t>(**cursor) >> 4;
    } else {
        r = static_cast<uint32_t>(**cursor) & 0xFu;
        ++(*cursor);
        *phase = 0;
    }
    return r;
}

// FUNCTION: DRIVER 0x00580B70
uint32_t __fastcall ShiftSectorVisibility_DecodeRleNibbleCount(const uint8_t **cursor, int32_t *nibblePhase) {
    uint32_t n0 = DecodeNextNibble(cursor, nibblePhase);
    if (n0 == 0xEu) {
        uint32_t hi = DecodeNextNibble(cursor, nibblePhase);
        uint32_t lo = DecodeNextNibble(cursor, nibblePhase);
        return (hi << 4) + lo + 0xEu;
    }
    if (n0 == 0xFu) {
        uint32_t acc = DecodeNextNibble(cursor, nibblePhase);
        acc = (acc << 4) + DecodeNextNibble(cursor, nibblePhase);
        acc = (acc << 4) + DecodeNextNibble(cursor, nibblePhase);
        return acc + 0x10Du;
    }
    return n0;
}

// FUNCTION: DRIVER 0x00599740
uint32_t ShiftGridTask::MarkDestroyed() {
    if (is_destroyed) return 1;
    is_destroyed = 1;
    return 0;
}

// FUNCTION: DRIVER 0x00599A90
ShiftGridJob::ShiftGridJob() {
    task = 0;
    channel_index = 0;
    assigned_cell = 0;
    is_releasing = 0;
    load_failed = 0;
    callback_registered = 0;
}

// Zero-filled .data in PC 1.04.
uint32_t g_ShiftVisDebugCellZ = 0; // 0x01222148
volatile uint32_t g_ShiftVisDebugCellX = 0; // 0x0122214C
uint8_t g_ShiftVisDebugSelectionValid = 0; // 0x01222150

// PC 1.04 zero-filled storage.
uint8_t g_ShiftVisExpandedMaskCache[0x4000] = {}; // 0x0121E040
void *g_ShiftSectorVisibility_AllOnesPtr = 0; // 0x01222140
void *g_ShiftSectorVisibility_GlobalMaskPtr = 0; // 0x012221E4

void *g_PhysicsWorldHandle = 0; // 0x00FEDD74

// PC 1.04 initial values in .data.
uint8_t g_ShiftSectorVisibility_Enabled = 1; // 0x00F080C8
uint8_t g_ShiftSectorVisibility_UseExpandedCache = 1; // 0x00F080C9

// FUNCTION: DRIVER 0x005A0AF0
float SpoolPackageSlot::EstimateLoadTime(uint32_t count, uint32_t bucket) const {
    if (!m_header)
        return 0.0f;
    return count * 0.3f + (count * m_header->m_bucketSizes[bucket]) * 7.947286e-8f;
}

// Input binding exclusions at 0x00F080A0.
int32_t g_FilteredActionIds[10] = {
    0x49, 0x4C, 0x4E, 0x4F, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64
};

// FUNCTION: DRIVER 0x0059C250 SIZE 18
void ShiftGridCell::ResetPriority() {
    priority_score = 1.0e30f;
    m_flag49 = false;
}

// FUNCTION: DRIVER 0x0059C3F0 SIZE 27
void ShiftGridCell::ReducePriority(float value) {
    priority_score = value > priority_score ? priority_score : value;
}

// FUNCTION: DRIVER 0x0059C320 SIZE 10
bool ShiftGridCell::IsStateEight() const {
    return backing_state == 8;
}

// FUNCTION: DRIVER 0x0059C270 SIZE 14
void ShiftGridCell::SetPriority(float value) {
    priority_score = value;
}

// FUNCTION: DRIVER 0x0059C280
uint32_t ShiftGridCell::GetResourceId() const {
    return resource_id;
}

// FUNCTION: DRIVER 0x0059C290 SIZE 33
void ShiftGridCell::SetKey(const ShiftGridKey *key) {
    if (key) {
        m_hasKey = true;
        m_key = *key;
    } else {
        m_hasKey = false;
    }
}

// FUNCTION: DRIVER 0x0059C2C0 SIZE 13
const ShiftGridKey *ShiftGridCell::GetKey() const {
    return m_hasKey ? &m_key : 0;
}

// FUNCTION: DRIVER 0x0059C2D0
void ShiftGridCell::SetState(int32_t state) {
    job_state = state;
}

// FUNCTION: DRIVER 0x0059C410 SIZE 49
float ShiftGridCell::EstimateLoadTime() const {
    if (owner_package)
        return m_loadTime;
    return static_cast<float>(static_cast<uint32_t>(m_sizeUnits) << 11) * 7.947286206899662e-08f + 0.3f;
}

// FUNCTION: DRIVER 0x0059C2E0 SIZE 12
dsf_SpoolPackage **ShiftGridCell::GetOwnerPackage(dsf_SpoolPackage **out) const {
    *out = owner_package;
    return out;
}

// FUNCTION: DRIVER 0x0059C2F0 SIZE 10
void ShiftGridCell::SetActive(uint8_t value) {
    active = value;
}

// FUNCTION: DRIVER 0x0059C300 SIZE 4
uint8_t ShiftGridCell::IsActive() const {
    return active;
}

// FUNCTION: DRIVER 0x0059C310 SIZE 4
int32_t ShiftGridCell::GetRequestType() const {
    return request_type;
}

// FUNCTION: DRIVER 0x0059C330 SIZE 5
int16_t ShiftGridCell::GetEntityId() const {
    return entity_id;
}

// FUNCTION: DRIVER 0x0059C340 SIZE 14
void ShiftGridCell::SetLoadTime(float value) {
    m_loadTime = value;
}

// FUNCTION: DRIVER 0x0059C360 SIZE 8
void ShiftGridCell::SetStateNine() {
    backing_state = 9;
}

// FUNCTION: DRIVER 0x0059C370 SIZE 8
void ShiftGridCell::SetStateOne() {
    backing_state = 1;
}

// FUNCTION: DRIVER 0x0059C380 SIZE 10
bool ShiftGridCell::IsStateNine() const {
    return backing_state == 9;
}

// FUNCTION: DRIVER 0x0059C390 SIZE 4
bool ShiftGridCell::GetFlag49() const {
    return m_flag49;
}

// FUNCTION: DRIVER 0x0059C3C0 SIZE 10
bool ShiftGridCell::IsStateFive() const {
    return backing_state == 5;
}

// FUNCTION: DRIVER 0x0059C3D0 SIZE 10
bool ShiftGridCell::IsStateSix() const {
    return backing_state == 6;
}

// FUNCTION: DRIVER 0x0059C3E0 SIZE 10
bool ShiftGridCell::IsStateSeven() const {
    return backing_state == 7;
}

// FUNCTION: DRIVER 0x0059C450 SIZE 9
bool ShiftGridCell::HasNoOwnerPackage() const {
    return owner_package == 0;
}

// FUNCTION: DRIVER 0x0059C460 SIZE 9
bool ShiftGridCell::HasBackingModel() const {
    return backing_model != 0;
}

// FUNCTION: DRIVER 0x00583000 SIZE 28
uint32_t SceneResourcePhysicsBlock::IsPropEnabled(uint32_t index) const {
    uint8_t bits = static_cast<uint8_t>(m_propBitsetWords[index >> 5] >> (index & 31));
    return static_cast<uint8_t>(~bits) & 1;
}

uint16_t g_NextSpoolAsyncIoJobSeqId = 0; // 0x012249B0

// FUNCTION: DRIVER 0x0059AA30 SIZE 192
void SpoolAsyncIoJob::Bind(SpoolIoClient *client, SpoolIoRequest *request) {
    m_client = client;
    m_request = request;
    m_seqId = g_NextSpoolAsyncIoJobSeqId++;
    m_state = 2;
    m_inFlight = 0;
    m_isComplete = 0;
    m_flag1E = 0;
    m_flag1F = 0;
    if (m_seqId == 0xFFFF) m_seqId = 0;
    switch (m_request->m_kind) {
    case 0:
    case 1:
        m_estDuration = 0.3f;
        break;
    case 2:
    case 3:
        m_estDuration = static_cast<float>(m_request->m_byteSize) * 7.9472862e-8f + 0.3f;
        break;
    case 4:
        m_estDuration = m_request->m_explicitTime;
        break;
    }
    m_deadline = m_request->m_deadline < 0.0f ? m_estDuration + 1.0f : m_request->m_deadline;
}

// FUNCTION: DRIVER 0x0059AB70 SIZE 63
void SpoolAsyncIoJob::UpdateDeadline(uint32_t) {
    if (!m_client || !m_request) {
        m_deadline = 0.0f;
    } else if (m_request->m_kind != 4) {
        m_deadline -= 1.0f / 120.0f;
        if (m_deadline < 0.0f) m_deadline = 0.0f;
    }
}

// FUNCTION: DRIVER 0x0059AC30 SIZE 4
float SpoolAsyncIoJob::GetDeadline() const {
    return m_deadline;
}

// FUNCTION: DRIVER 0x0059ACA0 SIZE 4
float SpoolAsyncIoJob::GetEstimatedDuration() const {
    return m_estDuration;
}

// FUNCTION: DRIVER 0x0059B000 SIZE 13
void SpoolAsyncIoJob::ClearOutput(uint32_t *out) const {
    *out = 0;
}

// FUNCTION: DRIVER 0x0059ACE0 SIZE 10
void SpoolAsyncIoJob::SetState(uint32_t state) {
    m_state = state;
}

// FUNCTION: DRIVER 0x0059ACF0 SIZE 4
uint32_t SpoolAsyncIoJob::GetState() const {
    return m_state;
}

// FUNCTION: DRIVER 0x0059AD20 SIZE 5
uint16_t SpoolAsyncIoJob::GetSequence() const {
    return m_seqId;
}

// FUNCTION: DRIVER 0x0059AD70 SIZE 5
void SpoolAsyncIoJob::SetFlag1E() {
    m_flag1E = 1;
}

// FUNCTION: DRIVER 0x0059AD80 SIZE 5
void SpoolAsyncIoJob::ClearFlag1E() {
    m_flag1E = 0;
}

// FUNCTION: DRIVER 0x0059AD90 SIZE 4
bool8_t SpoolAsyncIoJob::GetFlag1E() const {
    return m_flag1E;
}

// FUNCTION: DRIVER 0x0059ADA0 SIZE 5
void SpoolAsyncIoJob::SetFlag1EFromSlot29() {
    m_flag1E = 1;
}

// FUNCTION: DRIVER 0x0059AE10 SIZE 9
bool SpoolAsyncIoJob::IsNotInFlight() const {
    return m_inFlight == 0;
}

// FUNCTION: DRIVER 0x0059AE20 SIZE 4
bool8_t SpoolAsyncIoJob::IsInFlight() const {
    return m_inFlight;
}

// FUNCTION: DRIVER 0x0059AE30 SIZE 4
bool8_t SpoolAsyncIoJob::IsComplete() const {
    return m_isComplete;
}

// FUNCTION: DRIVER 0x0059AFA0
void SpoolAsyncIoJob::Finish() {
    if (m_client && m_request) {
        m_client->OnFinished(m_request);
    }
    m_client = 0;
    m_request = 0;
    m_flag1F = 0;
}

// FUNCTION: DRIVER 0x0059AFD0 SIZE 29
const char *SpoolAsyncIoJob::GetStatusName() const {
    if (m_inFlight) return "Load";
    return m_isComplete ? "Res" : "NotNd";
}

// FUNCTION: DRIVER 0x0059AFF0 SIZE 6
const char *SpoolAsyncIoJob::GetDefaultStatusName() const {
    return "NotNd";
}

// FUNCTION: DRIVER 0x00863000 SIZE 0x17
InputControlSlot **InputControlMap::GetSlotByActionId(InputControlSlot **out, int32_t action) {
    *out = &m_slots.m_items[action - m_field04];
    return out;
}

// FUNCTION: DRIVER 0x005996F0
ShiftGridTask::ShiftGridTask(int32_t type, void *modelArg, void *ownerArg, uint32_t tagArg, uint8_t flag)
    : model(modelArg), state(0), task_type(type), unknown_0c(0), owner(ownerArg),
      tag(tagArg), is_destroyed(flag), pending_release(0), supports_soft_release(type == 0) {}

void *g_TerrainPatchWallBodies[2];                  // 0x01223F28
