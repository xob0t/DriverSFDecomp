#ifndef DSF_WORLD_CHUNK_SPOOL_POOL_H
#define DSF_WORLD_CHUNK_SPOOL_POOL_H

#include "common/dsf_base.h"
#include "common/CriticalSection.h"
#include "common/FileLayer.h"
#include "common/LaggedFibRng.h"
#include "common/ObjectPool.h"
#include "world/ChunkReader.h"
#include "vehicle/VehicleSpecManager.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>

extern void __cdecl FileLayer_Read(int32_t handle, void *dst, uint32_t size);
extern int32_t __cdecl FileLayer_Seek(int32_t handle, uint32_t pos);
extern bool8_t __cdecl FileLayer_IsBusy(int32_t handle);
extern uint32_t __cdecl FileLayer_SectorSize();
extern void __cdecl FileLayer_WaitWhileBusy(int32_t fileHandle);
extern void __cdecl ChunkEntry_FillRange(const ChunkEntry *value, ChunkEntry *begin, ChunkEntry *end);

extern uint8_t         g_SpoolStaticBuffer[0x280000];
extern void           *g_ActiveSpoolSlotOwner;
extern void           *g_SpoolOverflowBuffer;
extern uint32_t        g_SpoolOverflowCapacity;
extern CriticalSection g_SpoolBufferCritSec;

bool __cdecl SpoolBuffer_AcquireOwner(void *slot);
void __cdecl SpoolBuffer_ReleaseOwner(void *slot);
void __cdecl SpoolSlot_PrepareBuffer(void *slot, uint32_t size);
void * __cdecl SpoolSlot_GetBuffer(void *slot);

struct TrafficManagerOverrideView {
    uint8_t m_pad_000000[0x5CA9F0];
    int32_t m_overrideModelId; // +0x5CA9F0
};

DSF_LAYOUT_ASSERT(offsetof(TrafficManagerOverrideView, m_overrideModelId) == 0x5CA9F0, traffic_mgr_override_model);

class Engine {
public:
    uint8_t                     m_pad_000[0x758];
    TrafficManagerOverrideView *m_trafficManager; // +0x758
};

DSF_LAYOUT_ASSERT(offsetof(Engine, m_trafficManager) == 0x758, traffic_engine_mgr);

extern Engine *g_Engine;
extern Engine * __cdecl Engine_GetSingleton();

struct TrafficWeightedPair {
    int32_t m_modelId; // +0x00
    float   m_weight;  // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(TrafficWeightedPair) == 0x08, traffic_pair_size);

extern void *g_TrafficWeightedPairsTable;

struct TrafficWeightedModelSet {
    int32_t m_startIndex;  // +0x00
    int32_t m_count;       // +0x04
    float   m_totalWeight; // +0x08

    int32_t PickWeightedModel(uint32_t seed) const;
};

DSF_LAYOUT_ASSERT(sizeof(TrafficWeightedModelSet) == 0x0C, traffic_set_size);

struct VehicleSpecPool {
    uint8_t m_data[0x1C];

    uint32_t Setup(uint32_t elemSize);
};

DSF_LAYOUT_ASSERT(sizeof(VehicleSpecPool) == 0x1C, vspec_pool_size);

struct VehicleSpecAllocator;
extern VehicleSpecAllocator *g_VehicleSpecAllocator;
extern uint32_t              g_PhysicsVehicleByteSize;
extern uint32_t              g_VehicleDynamicsByteSize;
extern uint32_t              g_VehicleSpecByteSize;

struct VehicleSpecAllocator {
    VehicleSpecPool m_physicsPool;  // +0x00
    VehicleSpecPool m_dynamicsPool; // +0x1C
    VehicleSpecPool m_specPool;     // +0x38
    VehicleSpecPool m_extraPool;    // +0x54

    VehicleSpecAllocator();

    __forceinline void InitPools() {
        m_physicsPool.Setup(g_PhysicsVehicleByteSize);
        m_dynamicsPool.Setup(g_VehicleDynamicsByteSize);
        m_specPool.Setup(g_VehicleSpecByteSize);
    }
};

DSF_LAYOUT_ASSERT(sizeof(VehicleSpecAllocator) == 0x70, vspec_alloc_size);

void __cdecl VehicleSpecAllocator_GetOrCreate();

#endif // DSF_WORLD_CHUNK_SPOOL_POOL_H
