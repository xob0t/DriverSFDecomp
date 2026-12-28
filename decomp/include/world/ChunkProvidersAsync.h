#ifndef DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H
#define DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "fx/ExplosionManager.h"
#include "world/LevelChunkLoader.h"
#include "world/ResourceRegistryLayout.h"
#include <stddef.h>
#include <new>
#include <algorithm>

// Forward declarations
class Engine;
class ShiftAsrdAtrdOwner;
class DynamicAtrdSpatialGrid;
class AsrdProvider;
class AtrdProvider;
class JnrProvider;
class GepmProvider;
class BillProvider;
class AsrdResourceWrapper;
class AtrdResourceWrapper;
class JnrResourceWrapper;
class GepmResourceWrapper;
class AsyncFChunkLoader;
class AsyncSpoolTaskQueue;
class WorldAudioZoneService;
class VehicleProvider;
struct VsctRecord;

// External globals
extern Engine *g_Engine;
extern void *g_PhysicsWorldHandle;

// External engine / runtime functions
extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl ClassFactory_MakeObject(void *outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl LoadingPump_WaitForAsyncSpoolQueue();
extern int32_t __cdecl Str_CopySafe(char *dst, uint32_t dstSize, const char *src);
extern void __cdecl Quat_UnpackSmallestThree32(Vec4f *outQuat, uint32_t packed);
extern void __cdecl Engine_DestroyServiceSlot(int32_t slotIndex);
extern void __cdecl Engine_DestroyIntrusiveListServiceSlot(int32_t slotIndex);
extern void __cdecl Engine_DestroyTrivialServiceSlot(int32_t slotIndex);
extern void * __cdecl Jnr_ParsePayload(void *data);
extern void * __cdecl Gepm_ParsePayload(void *data);
extern void __cdecl PhysicsWorld_RegisterGepm(void *world, void *gepmData, uint32_t id);

// Service proxy for ordering receiver load before argument pushes
template <typename T>
struct ServiceProxy {
    T *ptr;
    __forceinline ServiceProxy(T *p) : ptr(p) {}
    __forceinline T *operator->() { return ptr; }
};

template <typename T>
struct ServiceSlotRef {
    T *ptr;
    T *operator->() const { return ptr; }
};

// POD pointer handle (4-byte struct with operator==, passed by value in std::remove)
template <typename T>
struct PodHandle {
    T *ptr;

    bool operator==(const PodHandle &rhs) const { return ptr == rhs.ptr; }
};

// Non-POD iterator wrapper (returned via sret) & POD iterator
template <typename T>
struct FixedArrayIter {
    T *m_ptr;

    FixedArrayIter() {}
    FixedArrayIter(T *p) : m_ptr(p) {}
    FixedArrayIter(const FixedArrayIter &other) : m_ptr(other.m_ptr) {}

    T &operator*() const { return *m_ptr; }
    FixedArrayIter &operator++() {
        ++m_ptr;
        return *this;
    }
    FixedArrayIter operator++(int) {
        FixedArrayIter tmp = *this;
        ++m_ptr;
        return tmp;
    }
    bool operator==(const FixedArrayIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const FixedArrayIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

template <typename T>
struct PodPtrIter {
    T *m_ptr;

    T &operator*() const { return *m_ptr; }
    PodPtrIter &operator++() {
        ++m_ptr;
        return *this;
    }
    PodPtrIter operator++(int) {
        PodPtrIter tmp = *this;
        ++m_ptr;
        return tmp;
    }
    bool operator==(const PodPtrIter &rhs) const { return m_ptr == rhs.m_ptr; }
    bool operator!=(const PodPtrIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

struct UncheckedIteratorTag {
    uint8_t m_dummy;
};

// =========================================================================
// Resource Wrappers, Listeners, and Providers
// =========================================================================

class IResourceWrapper {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual ~IResourceWrapper() {} // vtable +0x14
};

class AsrdResourceWrapper : public IResourceWrapper {
public:
    void *m_header; // +0x04

    bool FindRangeByUid(uint64_t uid, const void **outBegin, const void **outEnd) const;
};

class AtrdResourceWrapper : public IResourceWrapper {
public:
    void *m_header; // +0x04
};

class JnrResourceWrapper : public IResourceWrapper {
public:
    void *m_data; // +0x04

    void LoadAndDispatchAdd(class ChunkReader *chunkReader, uint32_t entryIndex);
};

struct GepmChunkHeader {
    uint32_t m_id;         // +0x00
    union {
        uint32_t m_offset; // +0x04
        void    *m_ptr;
    };
};

class GepmResourceWrapper : public IResourceWrapper {
public:
    uint32_t m_id;     // +0x04
    void    *m_parsed; // +0x08

    void LoadAndDispatchAdd(class ChunkReader *chunkReader, uint32_t entryIndex);
};

class IResourceProvider {
public:
    virtual ~IResourceProvider() {}
};

template <typename WrapperT, uint32_t Capacity>
class ResourceProviderBase : public IResourceProvider {
public:
    FixedArray<WrapperT *, Capacity>    m_wrappers;
    FixedArray<ProviderListenerPair, 1> m_listeners;

    __forceinline ResourceProviderBase() {}
};

class AsrdProvider : public IResourceProvider {
public:
    ObjectHandle<AsrdResourceWrapper> AcquireWrapper();
    void RemoveWrapper(ObjectHandle<AsrdResourceWrapper> *wrapper);
};

class AtrdProvider : public IResourceProvider {
public:
    ObjectHandle<AtrdResourceWrapper> AcquireWrapper();
    void RemoveWrapper(ObjectHandle<AtrdResourceWrapper> *wrapper);
};

class JnrProvider : public ResourceRegistry {
public:
    virtual ~JnrProvider() {}

    ObjectHandle<JnrResourceWrapper> AcquireWrapper();
};

class GepmProvider : public ResourceProviderBase<GepmResourceWrapper, 60> {
public:
    virtual ~GepmProvider() {}

    ObjectHandle<GepmResourceWrapper> AcquireWrapper();
    void RemoveWrapper(ObjectHandle<GepmResourceWrapper> *wrapper);
    void DispatchAdd(ObjectHandle<GepmResourceWrapper> wrapper);
    void DispatchRemove(ObjectHandle<GepmResourceWrapper> wrapper);
};

class BillProvider : public IResourceProvider {
public:
    void ReleaseSharedWrapper(void *wrapper);
};

// =========================================================================
// ShiftAsrdAtrdOwner & DynamicAtrdSpatialGrid
// =========================================================================

class IAtrdTypeHandler {
public:
    virtual void PureSlot() = 0;
    ~IAtrdTypeHandler() {}
};

class DefaultAtrdTypeHandler : public IAtrdTypeHandler {
public:
    virtual void PureSlot() {}
};

class DynamicAtrdSpatialGrid {
public:
    uint8_t                m_recordPool[0x8CB4];        // +0x0000
    void                  *m_cellBuckets[257];          // +0x8CB4
    uint32_t               m_nextInstanceId;            // +0x90B8
    IAtrdTypeHandler      *m_typeHandlers[19];          // +0x90BC
    DefaultAtrdTypeHandler m_defaultHandler0;           // +0x9108
    DefaultAtrdTypeHandler m_defaultHandler1;           // +0x910C
    DefaultAtrdTypeHandler m_defaultHandler2;           // +0x9110
    DefaultAtrdTypeHandler m_defaultHandler3;           // +0x9114
    DefaultAtrdTypeHandler m_defaultHandler4;           // +0x9118
    DefaultAtrdTypeHandler m_defaultHandler5;           // +0x911C
    DefaultAtrdTypeHandler m_defaultHandler6;           // +0x9120
    DefaultAtrdTypeHandler m_defaultHandler7;           // +0x9124
    DefaultAtrdTypeHandler m_defaultHandler8;           // +0x9128
    DefaultAtrdTypeHandler m_defaultHandler9;           // +0x912C
    DefaultAtrdTypeHandler m_defaultHandler10;          // +0x9130
    DefaultAtrdTypeHandler m_defaultHandler11;          // +0x9134
    DefaultAtrdTypeHandler m_defaultHandler12;          // +0x9138
    DefaultAtrdTypeHandler m_defaultHandler13;          // +0x913C
    DefaultAtrdTypeHandler m_defaultHandler14;          // +0x9140
    DefaultAtrdTypeHandler m_defaultHandler15;          // +0x9144
    DefaultAtrdTypeHandler m_defaultHandler16;          // +0x9148
    DefaultAtrdTypeHandler m_defaultHandler17;          // +0x914C
    DefaultAtrdTypeHandler m_defaultHandler18;          // +0x9150

    ~DynamicAtrdSpatialGrid();
    void Clear();
};

class ShiftAsrdAtrdOwner {
public:
    FixedArray<AsrdResourceWrapper *, 19> m_asrdWrappers;    // +0x00 (count +0x4C)
    FixedArray<AtrdResourceWrapper *, 19> m_atrdWrappers;    // +0x50 (count +0x9C)
    DynamicAtrdSpatialGrid                m_dynamicAtrdGrid; // +0xA0

    bool QueryOwnedWrappers(uint32_t uidLo, uint32_t uidHi, const void **outBegin, const void **outEnd);
    void ClearAll();
    void RemoveAsrdWrapper(ObjectHandle<AsrdResourceWrapper> *wrapper);
    void RemoveAtrdWrapper(ObjectHandle<AtrdResourceWrapper> *wrapper);
};

// =========================================================================
// ATRD Packed Types & Helpers
// =========================================================================

struct Int16Pair {
    int16_t m_x;
    int16_t m_y;

    Int16Pair() {}
    Int16Pair(int16_t x, int16_t y) : m_x(x), m_y(y) {}
    Int16Pair(const Int16Pair &other) : m_x(other.m_x), m_y(other.m_y) {}
};

struct AtrdPackedInt8Pair {
    int8_t m_x;
    int8_t m_y;

    Int16Pair UnpackInt16() const;
};

struct AtrdPackedU16 {
    uint16_t m_value;

    void Set(uint16_t val);
};

struct AtrdRecord {
    uint8_t  m_pad_00[6];
    uint16_t m_typeAndSubtype; // +0x06

    uint32_t GetSubtypeId() const;
};

struct Vec4fVal {
    float x;
    float y;
    float z;
    float w;

    __forceinline Vec4fVal() {}
    __forceinline Vec4fVal(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
};

struct AtrdPackedColor565 {
    uint16_t m_packed;

    Vec4fVal UnpackVec4() const;
};

struct AtrdPackedScale10x3 {
    uint8_t  m_pad_00[4];
    uint16_t m_hi; // +0x04
    uint16_t m_lo; // +0x06

    Vec4fVal UnpackVec4() const;
};

struct Mat44fEx : public Mat44f {
    void FromQuatAndTranslation(const Vec4f *quat, const Vec4fVal *translation);
};

struct AtrdPackedQuat {
    uint16_t m_hi;
    uint16_t m_lo;

    Mat44fEx *UnpackRotationMat4(Mat44fEx *outMat) const;
};

struct HavokStreamSlice {
    Vec4fVal m_vec;

    void Init(float x, float y, float z);
};

// =========================================================================
// ParticleSystem, LevelChunkLoader, VehicleSpec, Core Services
// =========================================================================

class IParticleSystemPackage {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void ReloadPackage(uint32_t arg) = 0; // +0x08
};

class ParticleSystemPackageHandle {
public:
    IParticleSystemPackage *m_package;

    void ReloadPackage(uint32_t arg);
};

class ChunkReader {
public:
    void        **m_vftable;           // +0x0000
    int32_t       m_sourceMode;        // +0x0004
    uint8_t       m_entries[17600];    // +0x0008
    uint32_t      m_entryCount;        // +0x44C8
    void         *m_payloadPtrs[1100]; // +0x44CC
    uint32_t      m_ptrCount;          // +0x55FC
    int32_t       m_fileHandle;        // +0x5600
    ChunkReader  *m_parentReader;      // +0x5604
    int32_t       m_parentEntryIndex;  // +0x5608
    int32_t       m_childRefcount;     // +0x560C
    uint32_t      m_asyncState;        // +0x5610
    uint8_t       m_headerReadFlag;    // +0x5614
    bool8_t       m_openSucceeded;     // +0x5615
    uint8_t       m_pad_5616[2];       // +0x5616 (total 0x5618)

    ChunkReader();
    ~ChunkReader();
    uint8_t GetVersion(uint32_t entryIndex) const;
    void *GetPtr(uint32_t entryIndex) const;
};

class ChunkBatchLoader {
public:
    virtual ~ChunkBatchLoader() {} // vtable +0x00

    void SetCompletionCallback(ChunkReader *reader, uint32_t flags);
};

class IAsyncSpoolTask {
public:
    virtual void PureSlot() = 0;
    ~IAsyncSpoolTask() {}
};

class AsyncSpoolTaskQueue {
public:
    void EnqueueTask(ObjectHandle<IAsyncSpoolTask> task);
};

class AsyncFChunkLoader : public IAsyncSpoolTask {
public:
    FixedArray<ChunkBatchLoader *, 8> m_allRequests;        // +0x0004 (count +0x0024)
    FixedArray<ChunkBatchLoader *, 8> m_pendingLoadQueue;   // +0x0028 (count +0x0048)
    FixedArray<ChunkBatchLoader *, 8> m_pendingUnloadQueue; // +0x004C (count +0x006C)
    ChunkReader                       m_chunkReader;        // +0x0070 (size 0x5618)
    ChunkBatchLoader                 *m_activeRequest;      // +0x5688
    bool8_t                           m_isTaskEnqueued;     // +0x568C
    uint8_t                           m_pad_568D[3];

    AsyncFChunkLoader();
    ~AsyncFChunkLoader();
    virtual void PureSlot() {}

    AsyncFChunkLoader *ScalarDeletingDtor(uint8_t flags);
    ObjectHandle<ChunkBatchLoader> CreateRequest(uint32_t flags);
    bool IsRequestLoaded(const ChunkBatchLoader *request) const;
    void SubmitRequest(ChunkBatchLoader *request);
    void ReleaseRequest(ChunkBatchLoader **requestInOut);
};

class WorldAudioZoneService {
public:
    void Shutdown();
    ~WorldAudioZoneService();
};

struct PodServiceSlot {
    uint8_t m_dummy;
};

struct VsctRecord {
    uint16_t spoolId;     // +0x00
    uint8_t  vehicleType; // +0x02
    uint8_t  occupantRig; // +0x03
    uint16_t reserved;    // +0x04
    char     name[16];    // +0x06
};

class VehicleProvider {
public:
    const VsctRecord *HasModelInfo(uint32_t modelId) const;
};

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            uint8_t                     m_pad_000[0x020];
            AsyncSpoolTaskQueue        *m_asyncSpoolTaskQueue;   // +0x020
            uint8_t                     m_pad_024[0x130];
            ShiftAsrdAtrdOwner         *m_shiftAsrdAtrdOwner;    // +0x154
            uint8_t                     m_pad_158[0x008];
            GepmProvider               *m_gepmProvider;          // +0x160
            JnrProvider                *m_jnrProvider;           // +0x164
            uint8_t                     m_pad_168[0x08C];
            AsyncFChunkLoader          *m_asyncFChunkLoader;     // +0x1F4
            uint8_t                     m_pad_1F8[0x070];
            WorldAudioZoneService      *m_worldAudioZoneService; // +0x268
            uint8_t                          m_pad_26C[0x514];
            ServiceSlotRef<VehicleProvider>  m_vehicleProvider;       // +0x780
        };
    };

    __forceinline ServiceProxy<VehicleProvider> GetVehicleProvider() {
        return ServiceProxy<VehicleProvider>(m_vehicleProvider.ptr);
    }

    static __forceinline Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }
};

// Free functions in this batch
extern uint32_t __cdecl AtrdType_GetSubtypeBaseId(uint32_t attrType);
extern uint32_t __cdecl AtrdType_GetSubtypeEndId(uint32_t attrType);
extern void __cdecl Engine_DestroySlot_WorldAudioZoneService(int32_t slotIndex);
extern void __cdecl Engine_DestroySlot_ExplosionManager(int32_t slotIndex);
extern void __cdecl Engine_DestroyPodServiceSlot(int32_t slotIndex);

#endif // DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H
