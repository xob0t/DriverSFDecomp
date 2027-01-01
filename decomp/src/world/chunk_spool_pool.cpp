#include "world/ChunkSpoolPool.h"

// 0x0055FA20 is COMDAT-folded with Vec4Array_FillRange (both 16-byte POD fill loops)
#pragma comment(linker, "/alternatename:?ChunkEntry_FillRange@@YAXPBUChunkEntry@@PAU1@1@Z=?Vec4Array_FillRange@@YAXPBUVec4f@@PAU1@1@Z")

// =========================================================================
// ChunkReader (TU-28) - 10 functions
// =========================================================================

// FUNCTION: DRIVER 0x008FB260
void ChunkReader::ChainRead(void *dst, uint32_t size) {
    switch (m_sourceMode) {
    case 1:
        FileLayer_Read(m_fileHandle, dst, size);
        break;
    case 3:
        m_parentReader->ChainRead(dst, size);
        break;
    default:
        break;
    }
}

// FUNCTION: DRIVER 0x008FB2A0
void ChunkReader::ChainWait() {
    switch (m_sourceMode) {
    case 1:
    case 2:
        FileLayer_WaitWhileBusy(m_fileHandle);
        break;
    case 3:
        m_parentReader->ChainWait();
        break;
    default:
        break;
    }
}

// FUNCTION: DRIVER 0x008FB2D0
bool8_t ChunkReader::ChainBusy() {
    switch (m_sourceMode) {
    case 1:
    case 2:
        return FileLayer_IsBusy(m_fileHandle);
    case 3:
        return m_parentReader->ChainBusy();
    default:
        return 0;
    }
}

// FUNCTION: DRIVER 0x008FB5E0
void ChunkReader::Seek(uint32_t offset) {
    switch (m_sourceMode) {
    case 1:
        FileLayer_Seek(m_fileHandle, offset);
        break;
    case 3:
        m_parentReader->Seek(m_parentReader->m_entries[m_parentEntryIndex].m_offset + offset);
        break;
    default:
        break;
    }
}

// FUNCTION: DRIVER 0x008FB770
void ChunkReader::GetName(uint32_t entryIndex, char *outName) {
    uint32_t size = m_entries[entryIndex].m_size;
    uint8_t nameLen = m_entries[entryIndex].m_nameLen;
    switch (m_sourceMode) {
    case 0:
        memcpy(outName, static_cast<uint8_t *>(m_payloadPtrs[entryIndex]) + size, nameLen);
        break;
    case 1:
        Seek(m_entries[entryIndex].m_offset + size);
        ChainRead(outName, nameLen);
        ChainWait();
        break;
    default:
        break;
    }
    outName[nameLen] = '\0';
}

// FUNCTION: DRIVER 0x008FB880
void ChunkReader::SetData(uint32_t entryIndex, void *data, uint32_t size, int32_t isBorrowed, int32_t alignment) {
    if (isBorrowed == 0) {
        if (m_payloadPtrs[entryIndex] != 0) {
            free(m_payloadPtrs[entryIndex]);
            m_payloadPtrs[entryIndex] = 0;
            m_entries[entryIndex].m_nameLen = 0;
        }
        SetEntry(entryIndex, size, 0, alignment);
        if (data != 0) {
            void *copy = malloc(size);
            memcpy(copy, data, size);
            m_payloadPtrs[entryIndex] = copy;
        }
    } else {
        if (m_payloadPtrs[entryIndex] != 0) {
            free(m_payloadPtrs[entryIndex]);
            m_payloadPtrs[entryIndex] = 0;
            m_entries[entryIndex].m_nameLen = 0;
        }
        SetEntry(entryIndex, size, static_cast<uint8_t>(isBorrowed), alignment);
        m_payloadPtrs[entryIndex] = data;
    }
}

// FUNCTION: DRIVER 0x008FBE90
void *ChunkReader::ReadEntry(uint32_t entryIndex, void *dst, int32_t storePtr) {
    uint32_t sectorSize = FileLayer_SectorSize();
    uint32_t align = 1u << m_entries[entryIndex].m_alignShift;
    uint32_t paddedName = static_cast<uint8_t>(m_entries[entryIndex].m_nameLen + 3u) & 0xFCu;
    uint32_t alignedSize = (m_entries[entryIndex].m_size + paddedName + align - 1u) & ~(align - 1u);
    uint32_t readSize = (alignedSize + sectorSize - 1u) & ~(sectorSize - 1u);

    Seek(m_entries[entryIndex].m_offset);
    switch (m_sourceMode) {
    case 1:
        FileLayer_Read(m_fileHandle, dst, readSize);
        break;
    case 3:
        m_parentReader->ChainRead(dst, readSize);
        break;
    default:
        break;
    }
    if (storePtr == 1) {
        m_payloadPtrs[entryIndex] = dst;
    }
    return dst;
}

// FUNCTION: DRIVER 0x008FC760
template <>
void ChunkEntryArray::Resize(uint32_t newCount, const ChunkEntry &fillValue) {
    if (newCount < m_count) {
    } else if (newCount > m_count) {
        ChunkEntry_FillRange(&fillValue, m_data + m_count, m_data + newCount);
    }
    m_count = newCount;
}

// FUNCTION: DRIVER 0x008FC400
bool ChunkReader::LoadMem(const void *buf, int32_t isBorrowed, uint32_t unusedFlag) {
    (void)unusedFlag;
    const ChunkFileHeader *hdr = static_cast<const ChunkFileHeader *>(buf);
    if (hdr->m_magic != 0x4B4E4843u) {
        return false;
    }
    uint32_t count = hdr->m_entryCount;
    ChunkEntry defaultEntry;
    m_entriesArr.Resize(count, defaultEntry);
    void *nullPtr = 0;
    m_payloadPtrsArr.Resize(count, nullPtr);
    if (count != 0) {
        memcpy(m_entries, static_cast<const uint8_t *>(buf) + sizeof(ChunkFileHeader), count * sizeof(ChunkEntry));
        for (uint32_t i = 0; i != count; ++i) {
            ChunkEntry &entry = m_entries[i];
            uint32_t origSize = entry.m_size;
            SetData(
                i,
                const_cast<uint8_t *>(static_cast<const uint8_t *>(buf)) + entry.m_offset,
                origSize + entry.m_nameLen,
                isBorrowed,
                1 << entry.m_alignShift);
            entry.m_size = origSize;
        }
    }
    return true;
}

// FUNCTION: DRIVER 0x008FC530
bool ChunkReader::Open(const char *path, bool async, bool flag200) {
    int32_t flags = 0;
    if (flag200) {
        flags = 0x200;
    }
    m_fileHandle = FileLayer_Open(path, flags);
    if (m_fileHandle == -1) {
        return false;
    }
    if (FileLayer_GetSize(m_fileHandle) < 0x20u) {
        FileLayer_Close(m_fileHandle);
        m_fileHandle = -1;
        return false;
    }
    m_sourceMode = 1;
    if (async) {
        m_asyncState = 1;
        m_openSucceeded = 0;
        m_headerReadFlag = 0;
        return true;
    }
    return OpenSyncHeader();
}

// =========================================================================
// SpoolBuffer / SpoolSlot (TU-28) - 4 functions
// =========================================================================

// FUNCTION: DRIVER 0x008FC870
bool __cdecl SpoolBuffer_AcquireOwner(void *slot) {
    bool acquired = false;
    EnterCriticalSection(&g_SpoolBufferCritSec);
    if (g_ActiveSpoolSlotOwner == 0) {
        g_ActiveSpoolSlotOwner = slot;
        acquired = true;
    }
    LeaveCriticalSection(&g_SpoolBufferCritSec);
    return acquired;
}

// FUNCTION: DRIVER 0x008FC8B0
void __cdecl SpoolBuffer_ReleaseOwner(void *slot) {
    EnterCriticalSection(&g_SpoolBufferCritSec);
    if (g_ActiveSpoolSlotOwner == slot) {
        if (g_SpoolOverflowBuffer != 0) {
            _aligned_free(g_SpoolOverflowBuffer);
            g_SpoolOverflowBuffer = 0;
            g_SpoolOverflowCapacity = 0;
        }
        g_ActiveSpoolSlotOwner = 0;
    }
    LeaveCriticalSection(&g_SpoolBufferCritSec);
}

// FUNCTION: DRIVER 0x008FC910
void __cdecl SpoolSlot_PrepareBuffer(void *slot, uint32_t size) {
    EnterCriticalSection(&g_SpoolBufferCritSec);
    if (g_ActiveSpoolSlotOwner == slot) {
        if (size > 0x280000u) {
            if (g_SpoolOverflowBuffer == 0) {
                g_SpoolOverflowBuffer = _aligned_malloc(size, 0x10);
                g_SpoolOverflowCapacity = size;
            } else if (size > g_SpoolOverflowCapacity) {
                _aligned_free(g_SpoolOverflowBuffer);
                g_SpoolOverflowBuffer = _aligned_malloc(size, 0x10);
                g_SpoolOverflowCapacity = size;
            }
        }
    }
    LeaveCriticalSection(&g_SpoolBufferCritSec);
}

// FUNCTION: DRIVER 0x008FC980
void * __cdecl SpoolSlot_GetBuffer(void *slot) {
    void *result = 0;
    EnterCriticalSection(&g_SpoolBufferCritSec);
    if (g_ActiveSpoolSlotOwner == slot) {
        result = g_SpoolOverflowBuffer;
        if (result == 0) {
            result = g_SpoolStaticBuffer;
        }
    }
    LeaveCriticalSection(&g_SpoolBufferCritSec);
    return result;
}

// =========================================================================
// Traffic Weighted Model Selection (TU-28) - 1 function
// =========================================================================

static __forceinline Engine *GetTrafficEngine() {
    if (g_Engine == 0) {
        g_Engine = Engine_GetSingleton();
    }
    return g_Engine;
}

// FUNCTION: DRIVER 0x00916870
int32_t TrafficWeightedModelSet::PickWeightedModel(uint32_t seed) const {
    TrafficManagerOverrideView *tm = GetTrafficEngine()->m_trafficManager;
    if (tm->m_overrideModelId != -1) {
        return tm->m_overrideModelId;
    }
    LaggedFibRng rng(seed);
    float pick = rng.NextFloat01() * m_totalWeight;
    int32_t i = m_startIndex;
    int32_t end = i + m_count;
    if (i < end) {
        const TrafficWeightedPair *pairs = static_cast<const TrafficWeightedPair *>(g_TrafficWeightedPairsTable);
        do {
            pick -= pairs[i].m_weight;
            if (pick < 0.0f) {
                return pairs[i].m_modelId;
            }
            ++i;
        } while (i < end);
    }
    return 0;
}

// =========================================================================
// ObjectPool (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x00869990
ObjectPoolSlot * __cdecl ObjectPoolTable_Create() {
    memset(g_ObjectPoolTable_Storage, 0, sizeof(g_ObjectPoolTable_Storage));
    g_ObjectPoolTableTeardownNode.m_fn = &ObjectPoolTable_Teardown;
    g_ObjectPoolTableTeardownNode.m_next = GetSingletonDestructorListHead();
    GetSingletonDestructorListHead() = &g_ObjectPoolTableTeardownNode;
    return g_ObjectPoolTable_Storage;
}

// FUNCTION: DRIVER 0x00869B50 SIZE 20
void __cdecl ObjectPoolTable_Teardown() {
    if (!g_ObjectPoolTable)
        g_ObjectPoolTable = ObjectPoolTable_Create();
}

// FUNCTION: DRIVER 0x00869D50
void * __cdecl ObjectPool_Alloc(int32_t poolId) {
    if (g_ObjectPoolTable == 0) {
        g_ObjectPoolTable = ObjectPoolTable_Create();
    }
    ObjectPoolSlot &slot = g_ObjectPoolTable[poolId];
    ObjectPoolFreeNode *node = slot.m_freeHead;
    if (slot.m_freeCount != 0) {
        slot.m_freeHead = node->m_next;
        --slot.m_freeCount;
        ++slot.m_activeCount;
        return node;
    }
    slot.m_bumpCursor += slot.m_elemSize;
    ++slot.m_activeCount;
    return node;
}

// =========================================================================
// VehicleProviderEF / VehicleProviderED (TU-26) - 2 functions
// =========================================================================

// FUNCTION: DRIVER 0x0086B4A0
VehicleProviderEF::VehicleProviderEF()
    : VehicleProviderBase(0xEFu, 3u, VehicleProviderEDEF_Vtable)
{
}

// FUNCTION: DRIVER 0x0086C340
VehicleProviderED::VehicleProviderED()
    : VehicleProviderBase(0xEDu, 3u, VehicleProviderEDEF_Vtable)
{
}

// =========================================================================
// VehicleSpecManager / VehicleSpecIndex (TU-26)
// =========================================================================

// FUNCTION: DRIVER 0x0086BCF0
void VehicleSpecManager::LoadResource(const VehicleSpecResourceInfo *info) {
    int32_t modelId = info->m_modelId;
    VehicleSpecIndex::Range range;
    m_specMap.EqualRange(&range, &modelId);
    if (range.first == range.last) {
        CreateAndInsertSpec(modelId, info, -1);
    }
}

// FUNCTION: DRIVER 0x0086BDC0 SIZE 0x49
VehicleSpecIndex::Range* VehicleSpecIndex::EqualRange(Range *out, const int32_t *key) {
    return FindRange(out, key);
}

// FUNCTION: DRIVER 0x0086BE90
int32_t VehicleSpecIndexOps::Erase(const int32_t *key) {
    Range range;
    EqualRange(&range, key);
    Link *node = range.first;
    if (node != range.last) {
        Link *prev = node->prev;
        Link *next = node->next;
        prev->next = next;
        next->prev = prev;
        node->prev = poolHead;
        poolHead = static_cast<Node *>(node);
        ++freeCount;
        --activeCount;
        return 1;
    }
    return 0;
}

// =========================================================================
// VehicleSpecAllocator (TU-26) - 1 function
// =========================================================================

// FUNCTION: DRIVER 0x00888A10
void __cdecl VehicleSpecAllocator_GetOrCreate() {
    if (g_VehicleSpecAllocator == 0) {
        g_VehicleSpecAllocator = new VehicleSpecAllocator();
        g_VehicleSpecAllocator->InitPools();
    }
}

// FUNCTION: DRIVER 0x0086BD40
void VehicleSpecManager::LoadResourceWithArg(const VehicleSpecResourceInfo *info, int32_t variant) {
    int32_t modelId = info->m_modelId;
    VehicleSpecIndex::Range range;
    m_specMap.EqualRange(&range, &modelId);
    if (range.first == range.last) {
        CreateAndInsertSpec(modelId, info, variant);
    }
}

// PC 1.04 zero-initialized factory and streaming storage.
ObjectPoolSlot g_ObjectPoolTable_Storage[91]; // 0x01447764
ObjectPoolSlot *g_ObjectPoolTable;            // 0x01448BF8
VehicleSpecAllocator *g_VehicleSpecAllocator; // 0x0144BCFC

__declspec(align(16)) uint8_t g_SpoolStaticBuffer[0x280000]; // 0x0145A7D0
void *g_ActiveSpoolSlotOwner;                               // 0x016DA7D0
void *g_SpoolOverflowBuffer;                                // 0x016DA7D4
uint32_t g_SpoolOverflowCapacity;                           // 0x016DA7D8
CriticalSection g_SpoolBufferCritSec;                       // 0x016DA7DC

DSF_LAYOUT_ASSERT(sizeof(g_ObjectPoolTable_Storage) == 0x888, object_pool_storage_size);
DSF_LAYOUT_ASSERT(sizeof(g_SpoolStaticBuffer) == 0x280000, spool_static_buffer_size);

SingletonDestructorNode g_ObjectPoolTableTeardownNode; // 0x0144775C

// Initial allocation strides for the three vehicle pools.
uint32_t g_PhysicsVehicleByteSize = 0x13E0;  // 0x00F3CFF8
uint32_t g_VehicleDynamicsByteSize = 0x13E0; // 0x00F3F254
uint32_t g_VehicleSpecByteSize = 0x49C0;     // 0x00F3EE34
