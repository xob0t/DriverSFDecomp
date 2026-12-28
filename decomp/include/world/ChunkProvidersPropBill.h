#ifndef DSF_SPIKE_CHUNK_PROVIDERS_PROP_BILL_H
#define DSF_SPIKE_CHUNK_PROVIDERS_PROP_BILL_H

#define _HAS_EXCEPTIONS 0
#include "dsf_decomp.h"
#include "world/PropResource.h"
#include "world/ResourceRegistryLayout.h"
#include "world/PropProvider.h"
#include <stddef.h>
#include <math.h>
#include <intrin.h>
#include <new>
#include <algorithm>
#include <functional>

// Forward declarations
struct lua_State;
class Engine;
class ChunkReader;
class VehicleProvider;
class BillProvider;
class BillResourceWrapper;
class GebiProvider;
class GebiResourceWrapper;
class GrtdProvider;
class GrtdResourceWrapper;
class AnodResourceWrapper;
class PropSystem;
class PropLuaWatchManager;
class LuaVehicleAvailabilityHelper;
struct VsctRecord;

// Lua constants
enum {
    LUA_REGISTRYINDEX = -10000,
    LUA_GLOBALSINDEX  = -10002
};

// External globals
extern Engine    *g_Engine;
extern lua_State *g_lua_State;
extern uint32_t   g_InvalidPropHandleLo;
extern uint32_t   g_InvalidPropHandleHi;

// External engine / runtime / Lua functions
extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl ClassFactory_MakeObject(void *outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern uint32_t __cdecl ClassFactory_ClassOf(void *obj);
extern void * __cdecl ClassFactory_FreeObject(uint32_t classId, void *obj);
extern void __cdecl Gebi_PostLoadNotify();

extern void __cdecl lua_pushnumber(lua_State *L, float n);
extern void __cdecl lua_createtable(lua_State *L, int32_t narr, int32_t nrec);
extern void __cdecl lua_pushstring(lua_State *L, const char *s);
extern void __cdecl lua_settable(lua_State *L, int32_t idx);
extern void __cdecl lua_setfield(lua_State *L, int32_t idx, const char *k);
extern void __cdecl lua_settop(lua_State *L, int32_t idx);
extern void __cdecl lua_rawgeti(lua_State *L, int32_t idx, int32_t n);
extern int32_t __cdecl lua_rawequal(lua_State *L, int32_t idx1, int32_t idx2);
extern int32_t __cdecl luaL_ref(lua_State *L, int32_t t);
extern void __cdecl luaL_unref(lua_State *L, int32_t t, int32_t ref);

// Service proxy / slot helpers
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

// Value-returned Vec4f helper (forces sret copy pattern like ChunkProvidersAsync.h)
struct Vec4fVal {
    float x;
    float y;
    float z;
    float w;

    __forceinline Vec4fVal() {}
    __forceinline Vec4fVal(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
};

// Iterator wrapper for Reflections' FixedArray (preserves un-threaded loop exit check)
template <typename T>
struct FixedArrayIter {
    T *m_ptr;

    __forceinline FixedArrayIter() {}
    __forceinline FixedArrayIter(T *p) : m_ptr(p) {}
    __forceinline FixedArrayIter(const FixedArrayIter &other) : m_ptr(other.m_ptr) {}

    __forceinline T &operator*() const { return *m_ptr; }
    __forceinline T *operator->() const { return m_ptr; }
    __forceinline FixedArrayIter &operator++() {
        ++m_ptr;
        return *this;
    }
    __forceinline bool operator==(const FixedArrayIter &rhs) const { return m_ptr == rhs.m_ptr; }
    __forceinline bool operator!=(const FixedArrayIter &rhs) const { return m_ptr != rhs.m_ptr; }
};

// =========================================================================
// ChunkReader / Resource Base Interfaces
// =========================================================================

class ChunkReader {
public:
    uint8_t GetVersion(uint32_t entryIndex) const;
    void *GetPtr(uint32_t entryIndex) const;
};

class IResourceWrapper {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void vslot10() = 0;
    virtual ~IResourceWrapper() {} // vtable +0x14
};

class IResourceProvider {
public:
    virtual ~IResourceProvider() {}
};

template <uint32_t ListenerCap>
class ListenerProviderBase : public IResourceProvider {
public:
    FixedArray<ProviderListenerPair, ListenerCap> m_listeners;

    __forceinline ListenerProviderBase() {}
};

template <typename WrapperT, uint32_t WrapperCap, uint32_t ListenerCap>
class ResourceProviderBase : public IResourceProvider {
public:
    FixedArray<WrapperT *, WrapperCap>            m_wrappers;
    FixedArray<ProviderListenerPair, ListenerCap> m_listeners;

    __forceinline ResourceProviderBase() {}
};

// =========================================================================
// BILL Provider & Position Map
// =========================================================================

struct BillChunkEntry {
    Vec4f    m_pos;        // +0x00
    int16_t  m_id;         // +0x10
    uint8_t  m_pad_12[14]; // +0x12 (stride 0x20)
};

struct BillChunkHeader {
    uint32_t m_count; // +0x00
    union {
        uint32_t        m_entriesOffset; // +0x04
        BillChunkEntry *m_entries;
    };
};

struct BillPositionPair {
    int16_t m_key;   // +0x00
    int16_t m_pad;   // +0x02
    Vec4f   m_value; // +0x04 (total 0x14)

    __forceinline BillPositionPair() {}
    __forceinline BillPositionPair(int16_t k, const Vec4f &v) : m_key(k), m_value(v) {}
};

struct BillPositionLink {
    BillPositionLink *prev; // +0x00
    BillPositionLink *next; // +0x04
};

struct BillPositionNode : BillPositionLink { BillPositionPair value; }; // +0x08 (total 0x1C)

struct BillPositionRange {
    BillPositionLink *first;
    BillPositionLink *second;
    BillPositionRange() {}
    BillPositionRange(BillPositionLink *f, BillPositionLink *s) : first(f), second(s) {}
};

class BillPositionMap {
public:
    BillPositionNode *m_poolFreeHead; // +0x0000
    uint32_t          m_freeCount;    // +0x0004
    uint32_t          m_activeCount;  // +0x0008
    BillPositionNode  m_nodes[300];   // +0x000C (0x20D0 bytes)
    BillPositionLink  m_sentinel;     // +0x20DC
    uint8_t           m_compPad[4];   // +0x20E4 (total 0x20E8)

    __forceinline BillPositionMap() {
        m_freeCount = 0;
        m_activeCount = 0;
        BillPositionLink *endNode = End();
        m_sentinel.next = endNode;
        m_poolFreeHead = m_nodes;
        m_sentinel.prev = endNode;
    }

    __forceinline BillPositionLink *End() {
        return &m_sentinel;
    }

    BillPositionNode *AllocAndCopyNode(const BillPositionPair *val);
    BillPositionRange EqualRange(const int16_t *key);

    __forceinline BillPositionLink *Find(const int16_t *key) {
        BillPositionRange range = EqualRange(key);
        if (range.first == range.second) {
            return End();
        }
        return range.first;
    }

    Vec4f &FindOrInsert(const int16_t *key);
};

class BillResourceWrapper : public IResourceWrapper {
public:
    BillPositionMap m_positionMap; // +0x0004 (size 0x20E8, total 0x20EC)

    virtual void vslot00() {}
    virtual void vslot04() {}
    virtual void vslot08() {}
    virtual void vslot0C() {}
    virtual void vslot10() {}

    bool GetBillboardPosition(int16_t id, Vec4f *outPos);
    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
};

class BillProvider : public ListenerProviderBase<1> {
public:
    BillResourceWrapper m_sharedWrapper; // +0x0010 (size 0x20EC, total 0x20FC)

    virtual ~BillProvider() {}

    ObjectHandle<BillResourceWrapper> AcquireSharedWrapper();
    void DispatchAdd(ObjectHandle<BillResourceWrapper> wrapper);
    void DispatchRemove(ObjectHandle<BillResourceWrapper> wrapper);
    bool GetBillboardPosition(int16_t id, Vec4f *outPos);
};

// =========================================================================
// GEBI & GRTD Providers & Wrappers
// =========================================================================

struct GebiChunkHeader {
    uint32_t m_field00;  // +0x00
    uint32_t m_offset04; // +0x04
    uint32_t m_field08;  // +0x08
    uint16_t m_flags0C;  // +0x0C
    uint16_t m_field0E;  // +0x0E
    uint32_t m_pad10[4]; // +0x10..+0x1C
    uint32_t m_offset20; // +0x20
    uint32_t m_offset24; // +0x24
    uint32_t m_offset28; // +0x28
};

class GebiResourceWrapper : public IResourceWrapper {
public:
    void *m_data; // +0x04

    __forceinline GebiResourceWrapper() : m_data(NULL) {}

    virtual void vslot00() {}
    virtual void vslot04() {}
    virtual void vslot08() {}
    virtual void vslot0C() {}
    virtual void vslot10() {}

    uint32_t GetType();
    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
    void UnloadAndDispatchRemove();
};

class GebiProvider : public ResourceProviderBase<GebiResourceWrapper, 19, 30> {
public:
    virtual ~GebiProvider() {}

    void DispatchAdd(ObjectHandle<GebiResourceWrapper> wrapper);
    void DispatchRemove(ObjectHandle<GebiResourceWrapper> wrapper);
    ObjectHandle<GebiResourceWrapper> AcquireWrapper();
    void RemoveWrapper(ObjectHandle<GebiResourceWrapper> *wrapper);
};

class GrtdResourceWrapper : public IResourceWrapper {
public:
    void *m_data; // +0x04

    __forceinline GrtdResourceWrapper() : m_data(NULL) {}

    virtual void vslot00() {}
    virtual void vslot04() {}
    virtual void vslot08() {}
    virtual void vslot0C() {}
    virtual void vslot10() {}

    uint32_t GetType();
    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
    void UnloadAndDispatchRemove();
};

class GrtdProvider : public ResourceRegistry {
public:
    virtual ~GrtdProvider() {}

    ObjectHandle<GrtdResourceWrapper> AcquireWrapper();
};

// =========================================================================
// Lua Vehicle Model Availability
// =========================================================================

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

class LuaVehicleAvailabilityHelper {
public:
    void PushVehicleModelAvailabilityEntry(const VsctRecord *rec, const char *paradigm);
    void PopulateVehiclesAvailableGlobal();
};

// =========================================================================
// PropHandle / PropUid64 / PropLuaWatchManager / StaticPropInstance
// =========================================================================

struct PropUid64 {
    uint32_t m_lo; // +0x00
    uint32_t m_hi; // +0x04
};

struct PropHandle {
    uint32_t m_field00;    // +0x00
    uint32_t m_field04;    // +0x04
    uint32_t m_field08;    // +0x08
    bool8_t  m_activeFlag; // +0x0C
    uint8_t  m_pad_0D[3];

    PropHandle();
};

struct PropLuaWatchEntry {
    uint64_t  m_spatialFilter;          // +0x00 (forces 8-byte alignment)
    Vec4f     m_position;               // +0x08
    float     m_radius;                 // +0x18
    PropUid64 m_modelUid;               // +0x1C
    int32_t   m_luaCallbackRef;         // +0x24
    int32_t   m_contextId;              // +0x28
    PropUid64 m_runtimePropHandle;      // +0x2C
    bool8_t   m_isChildPropCreateWatch; // +0x34
    uint8_t   m_pad_35[3];              // +0x35 (total 0x38)
};

struct PropLuaWatchNode;
struct PropLuaWatchLink {
    union { PropLuaWatchLink *prev; PropLuaWatchNode *nextFree; }; // +0x00
    PropLuaWatchLink *next; // +0x04
};
struct PropLuaWatchNode : PropLuaWatchLink { PropLuaWatchEntry value; }; // +0x08 (total 0x40)
class PropLuaWatchPool {
public:
    PropLuaWatchNode *m_poolFreeHead; // +0x0000
    uint32_t          m_freeCount;    // +0x0004
    uint32_t          m_activeCount;  // +0x0008
    uint32_t          m_pad_000C;     // +0x000C
    PropLuaWatchNode  m_nodes[128];   // +0x0010 (0x2000 bytes)
    // Recycled nodes store the free-list head in nextFree in place of prev.
    PropLuaWatchLink  m_sentinel;     // +0x2010 (next at +0x2014)

    __forceinline PropLuaWatchNode *AllocNode(const PropLuaWatchEntry *val) {
        PropLuaWatchNode *node = m_poolFreeHead;
        PropLuaWatchEntry *slot = &node->value;
        if (m_freeCount != 0) {
            PropLuaWatchNode *nextFree = node->nextFree;
            if (slot != NULL) {
                *slot = *val;
            }
            --m_freeCount;
            m_poolFreeHead = nextFree;
        } else {
            if (slot != NULL) {
                *slot = *val;
            }
            ++m_poolFreeHead;
        }
        ++m_activeCount;
        return node;
    }

    void RemoveByLuaRef(const PropLuaWatchEntry *target);
    PropLuaWatchNode *PushBack(const PropLuaWatchEntry *val);
};

class IPropSystemListener {
public:
    virtual ~IPropSystemListener() {}
};

struct ListenerUserData {
    void *ptr;
    __forceinline ListenerUserData() : ptr(NULL) {}
    __forceinline ListenerUserData(void *p) : ptr(p) {}
};

struct PropSystemListenerPair {
    IPropSystemListener *m_listener;
    ListenerUserData     m_userData;

    __forceinline PropSystemListenerPair() {}
    __forceinline PropSystemListenerPair(IPropSystemListener *l, ListenerUserData ud)
        : m_listener(l), m_userData(ud) {}
};

class PropSystemListenerArray {
public:
    PropSystemListenerPair m_listeners[33]; // +0x000 (0x108 bytes)
    int32_t                m_count;         // +0x108

    __forceinline FixedArrayIter<PropSystemListenerPair> Begin() {
        return FixedArrayIter<PropSystemListenerPair>(m_listeners);
    }
    __forceinline FixedArrayIter<PropSystemListenerPair> End() {
        return FixedArrayIter<PropSystemListenerPair>(m_listeners + m_count);
    }
    __forceinline FixedArrayIter<PropSystemListenerPair> Find(IPropSystemListener *listener) {
        FixedArrayIter<PropSystemListenerPair> it = Begin();
        FixedArrayIter<PropSystemListenerPair> end = End();
        for (; it != end && it->m_listener != listener; ++it) {
        }
        return it;
    }

    void Register(IPropSystemListener *listener, ListenerUserData userData);

    __forceinline void Unregister(IPropSystemListener *listener) {
        FixedArrayIter<PropSystemListenerPair> end = End();
        FixedArrayIter<PropSystemListenerPair> it = Find(listener);
        if (it != end) {
            PropSystemListenerPair *src = it.m_ptr + 1;
            if (src != end.m_ptr) {
                PropSystemListenerPair *dst = it.m_ptr;
                do {
                    *dst = *src;
                    ++src;
                    ++dst;
                } while (src != end.m_ptr);
            }
            --m_count;
        }
    }
};

class PropSystem {
public:
    void                   *m_vftable;          // +0x000
    void                   *m_secondaryVftable; // +0x004
    PropSystemListenerArray m_listeners;        // +0x008 (count at +0x110)

    __forceinline void RegisterListener(IPropSystemListener *listener) {
        m_listeners.Register(listener, ListenerUserData());
    }
};

class PropLuaWatchManager : public IPropSystemListener {
public:
    PropLuaWatchPool m_watchPool; // +0x0008 (aligned 8 after vtable +0x00)

    virtual ~PropLuaWatchManager();
    PropLuaWatchManager *ScalarDeletingDtor(uint8_t flags);

    void Init();
    int32_t RemoveWatchByCallbackAndContext(int32_t callbackRef, int32_t contextId);
    int32_t RemoveWatchByCallbackAndHandle(int32_t callbackRef, const PropUid64 *handle);
    int32_t RemoveChildPropCreateWatch(int32_t callbackRef);
    int32_t AddSpatialWatch(
        int32_t callbackRef,
        int32_t contextId,
        uint64_t spatialFilter,
        const Vec4f *pos,
        float radius,
        const PropUid64 *modelUid);
    int32_t AddHandleWatch(int32_t callbackRef, const PropUid64 *handle);
    bool AddChildPropCreateWatch(int32_t callbackRef);
};

struct StaticPropInstance {
    uint32_t m_word0; // +0x00
    uint32_t m_word1; // +0x04 (x: 20 bits)
    uint32_t m_word2; // +0x08 (y: 16 bits)
    uint32_t m_word3; // +0x0C (z: 20 bits)

    Vec4fVal UnpackPosition() const;
};

// =========================================================================
// PropProvider / PropTypeTable / AnodResourceWrapper
// =========================================================================

class PropTypeProxy {
public:
    __declspec(noinline) void Init(PropResourceHeader *resource, PropTypeRecord *typeRecord);
};

class PropResourceWrapper : public IResourceWrapper {
public:
    PropResourceHeader *m_header; // +0x04

    __forceinline bool FindTypeByUid64Inline(uint64_t uid, PropTypeProxy *outProxy);
    bool FindTypeByUid64(uint64_t uid, PropTypeProxy *outProxy);
    void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex);
};

#include "world/AnodChunk.h"

class AnodResourceWrapper : public IResourceWrapper {
public:
    void *m_data; // +0x04

    uint32_t GetType();
};

// =========================================================================
// Engine Service Table
// =========================================================================

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            uint8_t                         m_pad_000[0x168];
            GebiProvider                   *m_gebiProvider;    // +0x168
            GrtdProvider                   *m_grtdProvider;    // +0x16C
            uint8_t                         m_pad_170[0x004];
            PropProvider                   *m_propProvider;    // +0x174
            uint8_t                         m_pad_178[0x06C];
            BillProvider                   *m_billProvider;    // +0x1E4
            uint8_t                         m_pad_1E8[0x05C];
            PropSystem                     *m_propSystem;      // +0x244
            uint8_t                         m_pad_248[0x538];
            ServiceSlotRef<VehicleProvider> m_vehicleProvider; // +0x780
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

// Free functions
extern ObjectHandle<BillProvider> __cdecl BillProvider_Create();
extern ObjectHandle<GebiResourceWrapper> __cdecl GebiResourceWrapper_Create();
extern ObjectHandle<GrtdResourceWrapper> __cdecl GrtdResourceWrapper_Create();
extern bool __cdecl PropUid64_NotEqual(const PropUid64 *a, const PropUid64 *b);
extern PropTypeRecord * __cdecl PropTypeTable_LowerBoundByUid64(
    PropTypeRecord *first, PropTypeRecord *last, const uint64_t *uid, int32_t unusedPred);
extern ObjectHandle<PropProvider> __cdecl PropProvider_Create();

// Only the links, payloads and range are standard-layout. Check their offsets
// here and measure the enclosing node, pool and owner offsets in the x86 layout.
#define PROP_BILL_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
PROP_BILL_STATIC_ASSERT(sizeof(BillPositionLink) == 8 && offsetof(BillPositionLink, next) == 4, assert_bill_link);
PROP_BILL_STATIC_ASSERT(sizeof(BillPositionPair) == 0x14 && offsetof(BillPositionPair, m_key) == 0, assert_bill_pair);
PROP_BILL_STATIC_ASSERT(offsetof(BillPositionPair, m_value) == 4, assert_bill_position);
PROP_BILL_STATIC_ASSERT(sizeof(BillPositionNode) == 0x1C, assert_bill_node);
PROP_BILL_STATIC_ASSERT(sizeof(BillPositionRange) == 8 && offsetof(BillPositionRange, second) == 4, assert_bill_range);
PROP_BILL_STATIC_ASSERT(sizeof(((BillPositionMap *)0)->m_nodes) == 0x20D0, assert_bill_nodes);
PROP_BILL_STATIC_ASSERT(sizeof(BillPositionMap) == 0x20E8, assert_bill_map);
PROP_BILL_STATIC_ASSERT(sizeof(BillResourceWrapper) == 0x20EC, assert_bill_wrapper);

PROP_BILL_STATIC_ASSERT(sizeof(PropLuaWatchLink) == 8 && offsetof(PropLuaWatchLink, next) == 4, assert_watch_link);
PROP_BILL_STATIC_ASSERT(offsetof(PropLuaWatchLink, nextFree) == 0 && offsetof(PropLuaWatchLink, prev) == 0, assert_watch_free);
PROP_BILL_STATIC_ASSERT(sizeof(PropLuaWatchEntry) == 0x38, assert_watch_entry);
PROP_BILL_STATIC_ASSERT(offsetof(PropLuaWatchEntry, m_luaCallbackRef) == 0x24, assert_watch_ref);
PROP_BILL_STATIC_ASSERT(sizeof(PropLuaWatchNode) == 0x40, assert_watch_node);
PROP_BILL_STATIC_ASSERT(sizeof(((PropLuaWatchPool *)0)->m_nodes) == 0x2000, assert_watch_nodes);
PROP_BILL_STATIC_ASSERT(sizeof(PropLuaWatchPool) == 0x2018, assert_watch_pool);
PROP_BILL_STATIC_ASSERT(sizeof(PropLuaWatchManager) == 0x2020, assert_watch_manager);
#undef PROP_BILL_STATIC_ASSERT

#endif // DSF_SPIKE_CHUNK_PROVIDERS_PROP_BILL_H
