#ifndef DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H
#define DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H

#define _HAS_EXCEPTIONS 0
#include "common/EngineServiceSlot.h"
#include "common/SafeString.h"
#include "world/PhysicsWorld.h"
#include "common/dsf_base.h"
#include "fx/ExplosionManager.h"
#include "world/DynamicAtrdSpatialGrid.h"
#include "vehicle/VehicleProvider.h"
#include "world/ChunkReader.h"
#include "world/LevelChunkLoader.h"
#include "world/ResourceRegistryLayout.h"
#include "world/BillProvider.h"
#include <stddef.h>
#include <new>
#include <algorithm>

// Forward declarations
struct AIVec4;
class Engine;
class ShiftAsrdAtrdOwner;
class AsrdProvider;
class AtrdProvider;
class JnrProvider;
class GepmProvider;
class AsrdResourceWrapper;
class AtrdResourceWrapper;
class JnrResourceWrapper;
class GepmResourceWrapper;
class AsyncFChunkLoader;
class AsyncSpoolTaskQueue;
class WorldAudioZoneService;

// External globals
extern Engine *g_Engine;

// External engine / runtime functions
extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl ClassFactory_MakeObject(void *outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl LoadingPump_WaitForAsyncSpoolQueue();
extern void __cdecl Quat_UnpackSmallestThree32(Vec4f *outQuat, uint32_t packed);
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

#include "common/ServiceSlotRef.h"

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

#include "common/UncheckedIteratorTag.h"

// =========================================================================
// Resource Wrappers, Listeners, and Providers
// =========================================================================

struct AsrdChunkHeader;
struct AtrdChunkHeader;
struct AtrdCircleQueryInput;
class IAtrdQueryVisitor;

class AsrdResourceWrapper : public IResourceWrapper {
public:
    AsrdChunkHeader *m_header; // +0x04

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload() {}
    virtual bool IsReady() { return false; }
    virtual uint32_t GetType() { return 0; }

    bool FindRangeByUid(uint64_t uid, const void **outBegin, const void **outEnd) const;
};

class AtrdResourceWrapper : public IResourceWrapper {
public:
    AtrdChunkHeader *m_header; // +0x04

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload();
    virtual bool IsReady() { return false; }
    virtual uint32_t GetType() { return 0; }

    void QueryCircle(const AtrdCircleQueryInput *input, IAtrdQueryVisitor *visitor);
};

class JnrResourceWrapper : public IResourceWrapper {
public:
    void *m_data; // +0x04

    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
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

    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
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

// =========================================================================
// ShiftAsrdAtrdOwner
// =========================================================================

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
#if defined(_MSC_VER) && !defined(__clang__)
typedef char assert_shift_atrd_grid[offsetof(ShiftAsrdAtrdOwner, m_dynamicAtrdGrid) == 0xA0 ? 1 : -1];
#endif
typedef char assert_shift_atrd_size[sizeof(ShiftAsrdAtrdOwner) == 0x91F4 ? 1 : -1];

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
    __declspec(noinline) void FromQuatAndTranslation(const Vec4f *quat, const AIVec4 *translation);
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

struct SystemEventListenerPtr;

class AsyncSpoolTaskQueue {
public:
    void EnqueueCallback(SystemEventListenerPtr listener, int32_t mode);
    void EnqueueTask(ObjectHandle<IAsyncSpoolTask> task);
};

#include "world/FChunkRequestFlags.h"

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
    ObjectHandle<ChunkBatchLoader> CreateRequest(FChunkRequestFlags flags);
    bool IsRequestLoaded(const ChunkBatchLoader *request) const;
    void SubmitRequest(ChunkBatchLoader *request);
    void ReleaseRequest(ChunkBatchLoader **requestInOut);
};

class WorldAudioZoneService {
public:
    void Shutdown();
    ~WorldAudioZoneService();
};

struct VsctRecord {
    uint16_t spoolId;      // +0x00
    uint8_t  vehicleType;  // +0x02
    uint8_t  occupantRig;  // +0x03
    uint16_t reserved;     // +0x04
    char     name[16];     // +0x06
    uint8_t  nameNul;      // +0x16
    uint8_t  const17;      // +0x17
    uint8_t  shiftUp;      // +0x18
    uint8_t  shiftDown;    // +0x19
    uint8_t  isAutomatic;  // +0x1A
    uint8_t  category;     // +0x1B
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

#define DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(cond, name) typedef char dsf_chunk_providers_async_sa_##name[(cond) ? 1 : -1]
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(sizeof(ShiftAsrdAtrdOwner) == 0x91F4, ShiftAsrdAtrdOwner_size);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(ShiftAsrdAtrdOwner, m_asrdWrappers) == 0, ShiftAsrdAtrdOwner_m_asrdWrappers);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(ShiftAsrdAtrdOwner, m_atrdWrappers) == 0x50, ShiftAsrdAtrdOwner_m_atrdWrappers);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(ShiftAsrdAtrdOwner, m_dynamicAtrdGrid) == 0xA0, ShiftAsrdAtrdOwner_m_dynamicAtrdGrid);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(AtrdRecord, m_typeAndSubtype) == 0x06, AtrdRecord_m_typeAndSubtype);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(AtrdPackedScale10x3, m_hi) == 0x04, AtrdPackedScale10x3_m_hi);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(AtrdPackedScale10x3, m_lo) == 0x06, AtrdPackedScale10x3_m_lo);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(sizeof(AsyncFChunkLoader) == 0x5690, AsyncFChunkLoader_size);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(VsctRecord, spoolId) == 0, VsctRecord_spoolId);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(VsctRecord, vehicleType) == 0x02, VsctRecord_vehicleType);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(VsctRecord, occupantRig) == 0x03, VsctRecord_occupantRig);
DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT(offsetof(VsctRecord, name) == 0x06, VsctRecord_name);
#undef DSF_CHUNK_PROVIDERS_ASYNC_STATIC_ASSERT

struct IsResourceWrapperReady {
    bool operator()(IResourceWrapper *wrapper) const {
        return wrapper->IsReady();
    }
};

PodPtrIter<IResourceWrapper *> __cdecl ResourceWrapperArray_FindFirstReady(
    PodPtrIter<IResourceWrapper *> first,
    PodPtrIter<IResourceWrapper *> last,
    IsResourceWrapperReady pred);

PodPtrIter<IResourceWrapper *> __cdecl ResourceWrapperArray_CompactPending(
    PodPtrIter<IResourceWrapper *> first,
    PodPtrIter<IResourceWrapper *> last,
    PodPtrIter<IResourceWrapper *> dst,
    IsResourceWrapperReady pred,
    UncheckedIteratorTag);

#endif // DSF_SPIKE_CHUNK_PROVIDERS_ASYNC_H
