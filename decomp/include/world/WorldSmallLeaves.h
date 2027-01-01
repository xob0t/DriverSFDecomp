#ifndef DSF_WORLDSMALLLEAVES_H
#define DSF_WORLDSMALLLEAVES_H

#ifndef _HAS_EXCEPTIONS
#define _HAS_EXCEPTIONS 0
#endif
#include "common/dsf_base.h"
#include "common/PoolListBase.h"
#include "common/LuaCbRaceInfraLeaves.h"
#include "vehicle/TrafficSpoolerLeaves.h"
#include "vehicle/VehicleContainersLeaves.h"
#include "world/ChunkReader.h"
#include "world/ShiftTerrainManager.h"
#include "world/StreamingJobs.h"
#include <new>
#include "world/AnimatedPropManager.h"
#include "render/EnvironmentLightingState.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class ChunkReader;

struct SpoolPackageHeader {
    uint16_t m_unknown;
    uint16_t m_entityCount;
    uint32_t m_unknown04;
    uint32_t m_bucketSizes[4];
    uint8_t m_bucketMaxCounts[4];
};

struct SpoolEvictionLink {
    SpoolEvictionLink *m_prev;
    SpoolEvictionLink *m_next;
};

struct SpoolMapRange {
    const SpoolEvictionLink *first;
    const SpoolEvictionLink *last;
};

struct SpoolSlotNode : SpoolEvictionLink {
    uint16_t m_key;
    uint8_t m_value[6];
};

struct SpoolSlotMap {
    uint8_t m_poolHeader[0xC];
    SpoolSlotNode m_nodes[64];
    SpoolEvictionLink m_sentinel;
    uint8_t m_tail[0x41C];

    __declspec(noinline) SpoolMapRange *EqualRange(SpoolMapRange *out, const uint16_t *key) const;
};

struct SpoolEvictionNode : SpoolEvictionLink {
    uint16_t m_incomingId;
    uint16_t m_victimId;
};

struct SpoolEvictionSwapMap {
    SpoolEvictionNode *m_freeHead;
    uint32_t m_freeCount;
    uint32_t m_activeCount;
    SpoolEvictionNode m_nodes[64];
    SpoolEvictionLink m_sentinel;
    uint8_t m_trailing[4];

    __declspec(noinline) SpoolMapRange *EqualRange(SpoolMapRange *out, const uint16_t *key) const;
};

struct SpoolFreeStack {
    uint32_t m_slots[64];
    uint32_t m_count;
};

struct SpoolEntityEntry {
    uint16_t m_entityId;
    uint16_t m_unknown[2];
};

struct SpoolPackageSlot {
    uint8_t m_pad_00[0x10];    // +0x00..+0x0F
    int32_t m_state;           // +0x10 (+0xAF78 in SpoolSystem for package 0)
    uint8_t m_pad_14[0x5720];
    SpoolFreeStack m_freeStacks[4]; // +0x5734
    SpoolSlotMap m_slotKeys;
    SpoolEvictionSwapMap m_loading;
    SpoolEvictionSwapMap m_loaded;
    SpoolEvictionSwapMap m_evictionSwapMap; // +0x69A4
    SpoolEvictionSwapMap m_claimed;
    SpoolEvictionSwapMap m_inSwap;
    void *m_handler; // +0x72EC
    uint8_t m_pad_72F0[8];
    SpoolPackageHeader *m_header; // +0x72F8
    SpoolEntityEntry *m_entities;
    uint8_t m_pad_7300[0x4C];

    float EstimateLoadTime(uint32_t count, uint32_t bucket) const;
    uint32_t IsEntityEvictionClaimed(uint16_t id) const;
    uint32_t IsEntityInEvictionSwap(uint16_t id) const;
    uint32_t IsEntityLoading(uint16_t id) const;
    uint32_t ContainsSlotKey(uint16_t id) const;
    bool IsEntityPresent(uint16_t entityId) const;

    bool8_t IsEntityBeingEvicted(uint16_t entityId) const;
    bool IsEntityEvictionVictim(int16_t entityId) const;
    uint32_t GetFreeSlotCount(int32_t bucket) const;
    uint32_t GetMaxSpooledVehicles(int32_t bucketIndex);
};

DSF_LAYOUT_ASSERT(offsetof(SpoolPackageHeader, m_entityCount) == 2, spool_entity_count);
DSF_LAYOUT_ASSERT(sizeof(SpoolEntityEntry) == 6, spool_entry_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_entities) == 0x72FC, spool_entries);

class SpoolSystem {
public:
    uint8_t          m_pad_0000[0xAF68]; // +0x0000..+0xAF67
    SpoolPackageSlot m_packages[14];     // +0xAF68..+0x6FD8F (14 x 0x734C = 413224 B)

    uint32_t m_state; // +0x6FD90

    bool IsEntityPresent(int32_t packageId, uint16_t entityId) const;
    void SetPackageHandler(int32_t id, void *handler);
    bool8_t IsEntityBeingEvicted(int32_t packageId, uint16_t entityId);
    uint32_t GetPackageBucketCapacity(int32_t packageId, int32_t bucketIndex);
    bool8_t IsPackageReadyForRequests(int32_t packageId);
};

class ChunkBatchLoader {
public:
    uint8_t      m_pad_0000[0x1010]; // +0x0000..+0x100F
    ChunkReader *m_callbackReader;   // +0x1010
    uint32_t     m_callbackFlags;    // +0x1014

    void SetCompletionCallback(ChunkReader *reader, uint32_t flags);
};

DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionLink) == 0x08, SpoolEvictionLink_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionLink, m_next) == 0x04, SpoolEvictionLink_next);
DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionNode) == 0x0C, SpoolEvictionNode_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionNode, m_incomingId) == 0x08, SpoolEvictionNode_incoming);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionNode, m_victimId) == 0x0A, SpoolEvictionNode_victim);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_freeHead) == 0x00, SpoolEvictionSwapMap_freeHead);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_freeCount) == 0x04, SpoolEvictionSwapMap_freeCount);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_activeCount) == 0x08, SpoolEvictionSwapMap_activeCount);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_nodes) == 0x0C, SpoolEvictionSwapMap_nodes);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_sentinel) == 0x30C, SpoolEvictionSwapMap_sentinel);
DSF_LAYOUT_ASSERT(offsetof(SpoolEvictionSwapMap, m_trailing) == 0x314, SpoolEvictionSwapMap_trailing);
DSF_LAYOUT_ASSERT(sizeof(SpoolEvictionSwapMap) == 0x318, SpoolEvictionSwapMap_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_evictionSwapMap) == 0x69A4, SpoolPackageSlot_swapMap);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageHeader, m_bucketMaxCounts) == 0x18, SpoolPackageHeader_counts);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_header) == 0x72F8, SpoolPackageSlot_header);
DSF_LAYOUT_ASSERT(offsetof(SpoolSystem, m_state) == 0x6FD90, SpoolSystem_state);
DSF_LAYOUT_ASSERT(sizeof(SpoolPackageSlot) == 0x734C, SpoolPackageSlot_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_state) == 0x10, SpoolPackageSlot_state);
DSF_LAYOUT_ASSERT(offsetof(SpoolSystem, m_packages) == 0xAF68, SpoolSystem_packages);

DSF_LAYOUT_ASSERT(sizeof(SpoolFreeStack) == 0x104, SpoolFreeStack_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolFreeStack, m_count) == 0x100, SpoolFreeStack_count);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_freeStacks) == 0x5734, SpoolPackageSlot_freeStacks);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_handler) == 0x72EC, SpoolPackageSlot_handler);

DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackReader) == 0x1010, ChunkBatchLoader_reader);
DSF_LAYOUT_ASSERT(offsetof(ChunkBatchLoader, m_callbackFlags) == 0x1014, ChunkBatchLoader_flags);

struct AmbientPathObjectManager {
    void InitSelfRef(AmbientPathObjectManager **outSelf);
};

struct SpolUid {
    uint32_t lo;
    uint32_t hi;
};

struct SpolList {
    SpolUid m_entries[1100];
    uint32_t m_count;

    uint32_t FindUid(uint32_t lo, uint32_t hi);
};

DSF_LAYOUT_ASSERT(sizeof(SpolUid) == 8, spol_uid_size);
DSF_LAYOUT_ASSERT(offsetof(SpolList, m_entries) == 0, spol_entries);
DSF_LAYOUT_ASSERT(offsetof(SpolList, m_count) == 0x2260, spol_count);

DSF_LAYOUT_ASSERT(offsetof(SpoolPackageHeader, m_bucketSizes) == 0x8, SpoolPackageHeader_m_bucketSizes);

typedef SpoolPackageSlot dsf_SpoolPackage;

struct ShiftGridKey {
    uint32_t words[2];
};

struct ShiftGridCell;
struct ShiftGridCellVTable {
    void *reserved00[7];
    uint32_t (__thiscall *GetResourceId)(const ShiftGridCell *);
    void *reserved20[3];
    void (__thiscall *SetState)(ShiftGridCell *, int32_t);
};

DSF_LAYOUT_ASSERT(offsetof(ShiftGridCellVTable, SetState) == 0x2C, shift_cell_set_state);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCellVTable, GetResourceId) == 0x1C, shift_cell_resource_id);

struct ShiftGridCell {
    ShiftGridCellVTable *vftable;
    uint32_t pad04;
    ShiftGridKey m_key;
    dsf_SpoolPackage *owner_package;
    void *backing_model;
    float priority_score;
    float m_loadTime;
    float priority_bias;
    uint16_t m_sizeUnits;
    uint16_t resource_id;
    int16_t entity_id;
    int16_t evicted_entity_id;
    int32_t backing_state;
    uint8_t m_pad30[8];
    int32_t request_type;
    uint8_t m_pad3C[8];
    int32_t job_state;
    uint8_t pad48;
    bool m_flag49;
    uint8_t m_pad4A[3];
    uint8_t active;
    bool m_hasKey;
    uint8_t m_pad4F;

    int16_t GetEntityId() const;
    void SetLoadTime(float value);
    void SetStateNine();
    void SetStateOne();
    bool IsStateNine() const;
    bool GetFlag49() const;
    bool IsStateFive() const;
    bool IsStateSix() const;
    bool IsStateSeven() const;
    bool HasNoOwnerPackage() const;
    bool HasBackingModel() const;
    void ResetPriority();
    void ReducePriority(float value);
    bool IsStateEight() const;
    void SetPriority(float value);
    uint32_t GetResourceId() const;
    void SetKey(const ShiftGridKey *key);
    const ShiftGridKey *GetKey() const;
    void SetState(int32_t state);
    float EstimateLoadTime() const;
    dsf_SpoolPackage **GetOwnerPackage(dsf_SpoolPackage **out) const;
    void SetActive(uint8_t value);
    uint8_t IsActive() const;
    int32_t GetRequestType() const;
};

DSF_LAYOUT_ASSERT(sizeof(ShiftGridKey) == 8, shift_grid_key_size);
DSF_LAYOUT_ASSERT(sizeof(ShiftGridCell) == 0x50, shift_grid_cell_size);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, entity_id) == 0x28, ShiftGridCell_entity_id);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, backing_model) == 0x14, ShiftGridCell_backing_model);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, m_key) == 0x8, ShiftGridCell_m_key);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, owner_package) == 0x10, ShiftGridCell_owner_package);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, priority_score) == 0x18, ShiftGridCell_priority_score);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, m_loadTime) == 0x1C, ShiftGridCell_m_loadTime);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, m_sizeUnits) == 0x24, ShiftGridCell_m_sizeUnits);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, resource_id) == 0x26, ShiftGridCell_resource_id);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, backing_state) == 0x2C, ShiftGridCell_backing_state);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, request_type) == 0x38, ShiftGridCell_request_type);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, job_state) == 0x44, ShiftGridCell_job_state);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, m_flag49) == 0x49, ShiftGridCell_m_flag49);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, active) == 0x4D, ShiftGridCell_active);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridCell, m_hasKey) == 0x4E, ShiftGridCell_m_hasKey);

DSF_LAYOUT_ASSERT(sizeof(SpoolMapRange) == 8, spool_range_size);
DSF_LAYOUT_ASSERT(sizeof(SpoolSlotNode) == 0x10, spool_slot_node_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolSlotNode, m_key) == 8, spool_slot_node_key);
DSF_LAYOUT_ASSERT(offsetof(SpoolSlotMap, m_sentinel) == 0x40C, spool_slot_map_end);
DSF_LAYOUT_ASSERT(sizeof(SpoolSlotMap) == 0x830, spool_slot_map_span);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_slotKeys) == 0x5B44, SpoolPackageSlot_m_slotKeys);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_loading) == 0x6374, SpoolPackageSlot_m_loading);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_loaded) == 0x668C, SpoolPackageSlot_m_loaded);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_claimed) == 0x6CBC, SpoolPackageSlot_m_claimed);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageSlot, m_inSwap) == 0x6FD4, SpoolPackageSlot_m_inSwap);

struct SpoolRenderPoolItem {
    uint8_t object[0x80];
    uint16_t previous;
    uint16_t next;
    uint8_t tail[4];
};
struct SpoolRenderPool {
    uint16_t count;
    uint16_t freeHead;
    uint16_t activeHead;
    uint16_t reserved;
    SpoolRenderPoolItem items[64];
    SpoolRenderPoolItem *Allocate();
};

DSF_LAYOUT_ASSERT(sizeof(SpoolRenderPoolItem) == 0x88, spool_render_item_size);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPoolItem, previous) == 0x80, SpoolRenderPoolItem_previous);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPoolItem, next) == 0x82, SpoolRenderPoolItem_next);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPool, count) == 0x0, SpoolRenderPool_count);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPool, freeHead) == 0x2, SpoolRenderPool_freeHead);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPool, activeHead) == 0x4, SpoolRenderPool_activeHead);
DSF_LAYOUT_ASSERT(offsetof(SpoolRenderPool, items) == 0x8, SpoolRenderPool_items);

struct AmbientPathEntry {
    uint32_t m_words[20];
};
DSF_LAYOUT_ASSERT(sizeof(AmbientPathEntry) == 0x50, AmbientPathEntry_size);

void __cdecl AmbientPathEntry_FillRange(
    const AmbientPathEntry *prototypeEntry,
    AmbientPathEntry *first,
    AmbientPathEntry *last);

struct SpolUidTable32 {
    SpolUid  m_entries[32];
    uint32_t m_count;

    uint32_t FindUidIndex(uint32_t lo, uint32_t hi);
};
DSF_LAYOUT_ASSERT(offsetof(SpolUidTable32, m_count) == 0x100, SpolUidTable32_count);
DSF_LAYOUT_ASSERT(sizeof(SpolUidTable32) == 0x104, SpolUidTable32_size);

struct ShiftGridGrilPair {
    int32_t m_resourceId;
    int32_t m_chunkIndex;
};
DSF_LAYOUT_ASSERT(sizeof(ShiftGridGrilPair) == 0x08, ShiftGridGrilPair_size);

struct ShiftGridResourceMap {
    ChunkReader        m_chunkReader;
    ShiftGridGrilPair *m_grilPairs;
    uint32_t          *m_gilhCountPtr;
    void              *m_geglBuffer;
    uint32_t           m_maxGegrNonrSize;
    uint32_t           m_maxGegrMdxnSize;
    uint32_t           m_maxGeirNonrSize;
    uint32_t           m_maxGeirMdxnSize;
    void              *m_taskRegistry[19];
    uint32_t           m_taskRegistryCount;
    void              *m_activePollQueue[19];
    uint32_t           m_activePollQueueCount;

    ShiftGridResourceMap();
    ShiftGridGrilPair *Find(int32_t cellResourceId);
    void AppendActivePollTask(ShiftGridTask *task);
};
DSF_LAYOUT_ASSERT(offsetof(ShiftGridResourceMap, m_grilPairs) == 0x5618, sgrm_gril);
DSF_LAYOUT_ASSERT(offsetof(ShiftGridResourceMap, m_activePollQueue) == 0x5684, sgrm_poll);

class GuiSpooler {
public:
    uint8_t         m_pad0000[0x2278];
    PooledU16List32 m_requestQueue;
    PooledU16List32 m_loadedList;
    PooledU16List32 m_releaseQueue;
    int16_t         m_loadingEntityId;
    int16_t         m_unloadingEntityId;
    uint32_t        m_magicTag;

    bool IsInRequestQueue(int16_t entityId) const;
    bool IsInLoadedList(int16_t entityId) const;
    bool IsInReleaseQueue(int16_t entityId) const;
};
DSF_LAYOUT_ASSERT(offsetof(GuiSpooler, m_requestQueue) == 0x2278, gs_req);
DSF_LAYOUT_ASSERT(offsetof(GuiSpooler, m_loadedList) == 0x240C, gs_loaded);
DSF_LAYOUT_ASSERT(offsetof(GuiSpooler, m_releaseQueue) == 0x25A0, gs_rel);

struct PtrVec64 : public FixedVector<void *, 64> {
    void PushBack(void *const &elem);
};
DSF_LAYOUT_ASSERT(sizeof(PtrVec64) == 0x104, PtrVec64_size);

void __cdecl SpoolCentreSlotArray_FillCopy(
    const SpoolCentreSlot *value,
    SpoolCentreSlot *first,
    SpoolCentreSlot *last);

struct SceneModelHandle {
    void *m_model;
    SceneModelHandle() : m_model(0) {}
    SceneModelHandle(void *m) : m_model(m) {}
};
DSF_LAYOUT_ASSERT(sizeof(SceneModelHandle) == 4, SceneModelHandle_size);

struct SpoolModelFreeStack {
    SceneModelHandle m_slots[64];
    uint32_t         m_count;

    bool empty() const { return m_count == 0; }
    SceneModelHandle &back() { return m_slots[m_count - 1]; }
    void pop_back() { --m_count; }
};
DSF_LAYOUT_ASSERT(sizeof(SpoolModelFreeStack) == 0x104, SpoolModelFreeStack_size);

struct SpoolPackageFull {
    uint8_t              m_pad_00[0x10];
    int32_t              m_state;
    uint8_t              m_pad_14[0x5618];
    void                *m_ssicLoaderModel;
    uint8_t              m_pad_5630[0x104];
    SpoolModelFreeStack  m_freeStacks[4];
    SpoolSlotMap         m_slotKeys;
    SpoolEvictionSwapMap m_loading;
    SpoolEvictionSwapMap m_loaded;
    SpoolEvictionSwapMap m_evictionSwapMap;
    SpoolEvictionSwapMap m_claimed;
    SpoolEvictionSwapMap m_inSwap;
    void                *m_handler;
    uint8_t              m_pad_72F0[8];
    SpoolPackageHeader  *m_header;
    SpoolEntityEntry    *m_entities;
    uint8_t              m_pad_7300[0x45];
    uint8_t              m_closePending;
    uint8_t              m_pad_7346[6];

    bool IsIdleOrReady() const;
    SceneModelHandle PopFreeSlot(uint16_t entityId, int32_t bucketIdx);
    const SpoolEvictionLink *FindEvictionSwapByVictim(uint16_t incomingId, int16_t victimEntityId) const;
};
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageFull, m_freeStacks) == 0x5734, spf_free);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageFull, m_evictionSwapMap) == 0x69A4, spf_swap);
DSF_LAYOUT_ASSERT(offsetof(SpoolPackageFull, m_header) == 0x72F8, spf_header);
DSF_LAYOUT_ASSERT(sizeof(SpoolPackageFull) == 0x734C, spf_size);

struct FixedPtrVector256 {
    void   *m_data[256];
    int32_t m_count;

    struct Iterator {
        void **m_ptr;
        Iterator() {}
        Iterator(void **p) : m_ptr(p) {}
    };

    Iterator EraseAt(Iterator pos);
};
DSF_LAYOUT_ASSERT(sizeof(FixedPtrVector256) == 0x404, fpv256_size);

struct ViewportHandle {
    void *m_handle;
    ViewportHandle() : m_handle(0) {}
    ViewportHandle(void *h) : m_handle(h) {}
};
DSF_LAYOUT_ASSERT(sizeof(ViewportHandle) == 4, ViewportHandle_size);

class SceneViewportLayerFull {
public:
    void          **m_vftable;
    void           *m_viewportHandle;
    bool8_t         m_renderEnabled;
    uint8_t         m_pad09[3];
    void           *m_sceneContext;

    ViewportHandle GetViewportHandle() const;
};
DSF_LAYOUT_ASSERT(sizeof(SceneViewportLayerFull) == 0x10, svl_size);

#endif // DSF_WORLDSMALLLEAVES_H
