#ifndef DSF_SPIKE_CHUNK_PROVIDERS_AUDIO_H
#define DSF_SPIKE_CHUNK_PROVIDERS_AUDIO_H

#define _HAS_EXCEPTIONS 0
#include "common/dsf_base.h"
#include "world/ResourceRegistryLayout.h"
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <algorithm>

// Forward declarations
class Engine;
class ChunkReader;
class AnodResourceWrapper;
class AnodProvider;
class AtrdResourceWrapper;
class AsrdResourceWrapper;
class ScndResourceWrapper;
class ScndProvider;
class ScndProviderOwner;
class AmbienceBankProvider;
class AmbvProvider;
class CprtAudioProvider;
class SpeechChunkProvider;
class SpeechChunkWrapper;
class SpoolManager;
class SfarAudioProvider;

// External globals
extern Engine *g_Engine;

// External engine / runtime / Wwise functions
extern Engine * __cdecl Engine_GetSingleton();
extern void * __cdecl ClassFactory_MakeObject(void *outObj, uint32_t classId);
extern void * __cdecl ClassFactory_GetClassInfo(uint32_t classId);
extern void __cdecl ObjectPool_Create(uint32_t poolId, uint32_t capacity);
extern void __cdecl ObjectPool_Destroy(uint32_t poolId);
extern uint32_t __cdecl AtrdRecord_GetByteSizeForType(uint32_t attrType);
extern int32_t __cdecl Game_Snprintf(char *buf, uint32_t size, const char *fmt, ...);
extern uint32_t __cdecl AK_SoundEngine_GetIDFromString(const char *str);
extern int32_t __cdecl AK_SoundEngine_LoadBank(
    uint32_t bankId, void *callback, void *cookie, int32_t memPoolId);
extern int32_t __cdecl AK_SoundEngine_UnloadBank(
    uint32_t bankId, void *callback, void *cookie);
extern void __cdecl SpeechChunkWrapper_LoadCallback(
    uint32_t bankId, int32_t result, int32_t memPoolId, void *cookie);
extern void __cdecl SpeechChunkWrapper_UnloadCallback(
    uint32_t bankId, int32_t result, int32_t memPoolId, void *cookie);

template <typename T>
struct VolatilePtrSlot {
    T *ptr;
    __forceinline T *Get() const {
        return *const_cast<T * const volatile *>(&ptr);
    }
    __forceinline T *operator->() const {
        return Get();
    }
};

// Value-returned Vec4f helper
struct Vec4fVal {
    float x;
    float y;
    float z;
    float w;

    __forceinline Vec4fVal() {}
    __forceinline Vec4fVal(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
};

// Fixed-capacity intrusive pointer list pool (12-byte nodes + 8-byte sentinel)
template <typename T, uint32_t Capacity>
class FixedPtrListPool {
public:
    struct Node {
        Node *prev;  // +0x00
        Node *next;  // +0x04
        T     value; // +0x08 (total 0x0C)
    };

    Node     *m_poolFreeHead; // +0x00
    uint32_t  m_freeCount;    // +0x04
    uint32_t  m_activeCount;  // +0x08
    Node      m_nodes[Capacity];
    Node     *m_sentinelPrev;
    Node     *m_sentinelNext;

    __forceinline FixedPtrListPool() {
        m_poolFreeHead = m_nodes;
        m_freeCount = 0;
        m_activeCount = 0;
        Node *endNode = End();
        m_sentinelNext = endNode;
        m_sentinelPrev = endNode;
    }

    __forceinline Node *End() {
        return reinterpret_cast<Node *>(&m_sentinelPrev);
    }

    __forceinline const Node *End() const {
        return reinterpret_cast<const Node *>(&m_sentinelPrev);
    }

    __forceinline void PushBack(const T &val) {
        Node *node = m_poolFreeHead;
        T *slot = &node->value;
        if (m_freeCount != 0) {
            Node *nextFree = node->prev;
            if (slot != NULL) {
                *slot = val;
            }
            --m_freeCount;
            m_poolFreeHead = nextFree;
        } else {
            if (slot != NULL) {
                *slot = val;
            }
            ++m_poolFreeHead;
        }
        Node *prev = m_sentinelPrev;
        ++m_activeCount;
        Node *endNode = End();
        node->prev = prev;
        node->next = endNode;
        endNode->prev->next = node;
        endNode->prev = node;
    }
};

// =========================================================================
// ChunkReader & Resource Base Interfaces
// =========================================================================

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
    bool OpenFromMemory(void *data, uint32_t flags);
    uint32_t GetEntryCount() const;
    uint32_t GetTag(uint32_t entryIndex) const;
    uint8_t GetVersion(uint32_t entryIndex) const;
    void *GetPtr(uint32_t entryIndex) const;
};

#include "world/AudioResourceInterfaces.h"

// =========================================================================
// Group 1: ANOD Provider & Wrapper
// =========================================================================

#include "world/AnodChunk.h"

class AnodResourceWrapper : public IResourceWrapper {
public:
    AnodChunkHeader *m_header; // +0x04

    __forceinline AnodResourceWrapper() : m_header(NULL) {}

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload();
    virtual void vslot0C() {}
    virtual uint32_t GetType() { return 0x444F4E41u; }
};

class AnodProvider : public ResourceRegistry {
public:
    virtual ~AnodProvider() {}

    AnodEntry *FindOwnedWrapper(uint64_t uid);
};

extern AnodEntry * __cdecl AnodEntryTable_LowerBoundByUid(
    AnodEntry *first, AnodEntry *last, const uint64_t *uid, int32_t unusedPred);
extern ObjectHandle<AnodResourceWrapper> __cdecl AnodResourceWrapper_Create();
extern ObjectHandle<AnodProvider> __cdecl AnodProvider_Create();

// =========================================================================
// Group 2: ATRD Broadcaster, KD-Tree, & Wrapper
// =========================================================================

struct AtrdLoadEvent {
    AtrdResourceWrapper *m_wrapper;  // +0x00
    bool8_t              m_isLoaded; // +0x04
    uint8_t              m_pad_05[3];
};

struct AtrdEventListenerNode {
    typedef void (AtrdEventListenerNode::*Callback)(const AtrdLoadEvent *);

    AtrdEventListenerNode *m_next;     // +0x00
    AtrdEventListenerNode *m_prev;     // +0x04
    Callback               m_callback; // +0x08

    __forceinline AtrdEventListenerNode() : m_callback(NULL) {}
};

extern AtrdEventListenerNode g_AtrdLoadListenerList;

extern void __cdecl AtrdEventBroadcaster_Dispatch(const AtrdLoadEvent *ev);

struct AtrdPackedPos {
    uint32_t m_packed[2];

    Vec4fVal *UnpackVec4(Vec4fVal *out) const;
};

struct AtrdCircle2D {
    float m_x;      // +0x00
    float m_z;      // +0x04
    float m_radius; // +0x08

    __forceinline AtrdCircle2D() {}
    __forceinline AtrdCircle2D(float x, float z, float r) : m_x(x), m_z(z), m_radius(r) {}
};

struct AtrdCircleQuery {
    float m_center[2]; // +0x00 (x, z)
    float m_radius;    // +0x08
    float m_radiusSq;  // +0x0C
};

struct AtrdCircleQueryInput {
    float    m_x;      // +0x00
    float    m_y;      // +0x04
    float    m_z;      // +0x08
    float    m_w;      // +0x0C
    uint32_t m_type;   // +0x10
    float    m_radius; // +0x14
};

class IAtrdQueryVisitor {
public:
    virtual void vslot00() = 0;
    virtual void OnMatch(const AtrdPackedPos *record, float distSq) = 0; // +0x04
};

struct AtrdKdTreeIter {
    void    *m_ptr;    // +0x00
    uint32_t m_stride; // +0x04
    uint32_t m_type;   // +0x08
};

struct AtrdChunkHeader {
    uint32_t m_typeCount;        // +0x00
    uint8_t  m_pad_04[0x14];     // +0x04
    uint32_t m_versionMagic;     // +0x18 (must be 0x29)
    uint32_t m_typeOffsets[20];  // +0x1C (+0x20 is [type + 1])

    inline AtrdKdTreeIter GetTypeBegin(uint32_t type) {
        if (type >= m_typeCount) {
            type = 0;
        }
        AtrdKdTreeIter it;
        it.m_ptr = reinterpret_cast<uint8_t *>(this) + m_typeOffsets[type];
        it.m_stride = AtrdRecord_GetByteSizeForType(type);
        it.m_type = type;
        return it;
    }

    inline AtrdKdTreeIter GetTypeEnd(uint32_t type) {
        if (type >= m_typeCount) {
            type = 0;
        }
        AtrdKdTreeIter it;
        it.m_ptr = reinterpret_cast<uint8_t *>(this) + m_typeOffsets[type + 1];
        it.m_stride = AtrdRecord_GetByteSizeForType(type);
        it.m_type = type;
        return it;
    }
};

class AtrdResourceWrapper : public IResourceWrapper {
public:
    AtrdChunkHeader *m_header; // +0x04

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload();
    virtual void vslot0C() {}
    virtual uint32_t GetType() { return 0; }

    void QueryCircle(const AtrdCircleQueryInput *input, IAtrdQueryVisitor *visitor);
};

extern void __cdecl AtrdKdTree_VisitNodeInRadius(
    AtrdKdTreeIter iter,
    const AtrdCircleQuery *query,
    IAtrdQueryVisitor *visitor);

extern void __cdecl AtrdKdTree_TraverseCircleRecursive(
    AtrdKdTreeIter first,
    AtrdKdTreeIter last,
    const AtrdCircleQuery *query,
    IAtrdQueryVisitor *visitor);

extern void __cdecl AtrdKdTree_QueryCircle(
    AtrdKdTreeIter first,
    AtrdKdTreeIter last,
    const AtrdCircle2D &circle,
    IAtrdQueryVisitor *visitor);

// =========================================================================
// Group 3: ASRD Wrapper & LowerBound
// =========================================================================

struct AsrdEntry {
    uint64_t m_uid;        // +0x00
    uint32_t m_pad_08;     // +0x08
    uint32_t m_dataOffset; // +0x0C (total 0x10)
};

struct AsrdChunkHeader {
    uint32_t  m_versionMagic; // +0x00 (must be 0x29)
    uint32_t  m_entryCount;   // +0x04
    uint32_t  m_pad_08;       // +0x08
    uint32_t  m_pad_0C;       // +0x0C
    AsrdEntry m_entries[1];   // +0x10
};

class AsrdResourceWrapper : public IResourceWrapper {
public:
    AsrdChunkHeader *m_header; // +0x04

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload() {}
    virtual void vslot0C() {}
    virtual uint32_t GetType() { return 0; }

    bool FindRangeByUid(uint64_t uid, const void **outBegin, const void **outEnd) const;
};

extern AsrdEntry * __cdecl AsrdEntryTable_LowerBoundByUid(
    AsrdEntry *first, AsrdEntry *last, const uint64_t *uid, int32_t unusedPred);

// =========================================================================
// Group 4: SCND Provider & Wrapper
// =========================================================================

struct ScndChunkHeader {
    uint32_t m_offset00; // +0x00
    uint32_t m_offset04; // +0x04
    uint32_t m_field08;  // +0x08
    uint32_t m_count0C;  // +0x0C
    uint32_t m_flags10;  // +0x10
};

class ScndResourceWrapper : public IResourceWrapper {
public:
    ScndChunkHeader *m_data; // +0x04

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload() {}
    virtual void vslot0C() {}
    virtual uint32_t GetType() { return 0x444E4353u; }
};

class ScndProviderOwner {
public:
    uint8_t                               m_pad_00[0x0C]; // +0x00
    FixedArray<ScndResourceWrapper *, 19> m_wrappers;     // +0x0C (count at +0x58)

    void RemoveWrapper(ObjectHandle<ScndResourceWrapper> *wrapper);
    void DispatchAdd(ObjectHandle<ScndResourceWrapper> wrapper, uint32_t classId);
};

class ScndProvider {
public:
    virtual ~ScndProvider() {}

    ObjectHandle<ScndResourceWrapper> AcquireWrapper();
    void RemoveWrapper(ObjectHandle<ScndResourceWrapper> *wrapper);
};

extern ObjectHandle<ScndProvider> __cdecl ScndProvider_Create();

// =========================================================================
// Group 5: AmbienceBankProvider & SharedEmbedded / AmbvProvider
// =========================================================================

#include "world/AmbienceProviders.h"

extern ObjectHandle<AmbvProvider> __cdecl AmbvProvider_Create();

// =========================================================================
// Group 6: CPRT Audio Provider & Wrapper
// =========================================================================

struct CprtEntry {
    uint64_t m_surfaceMaskA; // +0x00
    uint64_t m_surfaceMaskB; // +0x08
    uint32_t m_soundEventId; // +0x10
    float    m_minSpeed;     // +0x14
    float    m_maxSpeed;     // +0x18
    uint32_t m_contactType;  // +0x1C (0 = impact, nonzero = scrape)
};

class CprtAudioProvider : public SharedEmbeddedProvider {
public:
    FixedPtrListPool<CprtEntry *, 128> m_entries; // +0x0C (sentinel at +0x618, size 0x614)

    CprtAudioProvider()
        : ResourceTypeDescriptor(0x54525043u) {}

    CprtEntry *FindCollisionImpactEntry(uint32_t surfaceA, uint32_t surfaceB, float impactSpeed) const;
    CprtEntry *FindScrapeContactEntry(uint32_t surfaceA, uint32_t surfaceB, float impactSpeed) const;
    void LoadFromMemory(void *chunkData);
};
DSF_LAYOUT_ASSERT(sizeof(CprtAudioProvider) == 0x624, cprt_audio_provider_size);

extern CprtAudioProvider * __cdecl CprtAudioProvider_Create();

// =========================================================================
// Group 7: SpeechChunkProvider & SpeechChunkWrapper
// =========================================================================

struct SpeechLineEntry {
    uint8_t m_data[0x90];
};

struct SpeechGroupEntry {
    uint8_t          m_pad_00[0x14]; // +0x00
    SpeechLineEntry *m_lines;        // +0x14
    uint16_t         m_lineCount;    // +0x18
    uint8_t          m_pad_1A[0x1A]; // +0x1A (total 0x34)
};

struct SpeechMissionEntry {
    SpeechGroupEntry *m_groups[31];  // +0x00..+0x7B
    uint16_t          m_missionId;   // +0x7C
    uint16_t          m_pad_7E;      // +0x7E
    uint16_t          m_groupCount;  // +0x80
    uint8_t           m_pad_82[0x0E];// +0x82 (total 0x90)
};

struct SpeechFreeDriveEntry {
    SpeechGroupEntry *m_groups[100]; // +0x000..+0x18F
    uint16_t          m_freeDriveId; // +0x190 (400)
    uint16_t          m_groupCount;  // +0x192
    uint8_t           m_pad_194[0x0C];// +0x194 (total 0x1A0)
};

class SpeechChunkWrapper : public IResourceWrapper {
public:
    void    *m_parsedData;  // +0x04
    uint32_t m_chunkKind;   // +0x08 (0 = CMFD, 1 = CMMS)
    uint32_t m_wwiseBankId; // +0x0C
    uint32_t m_bankState;   // +0x10 (0 = unloaded, 1 = loading, 2 = unloading, 3 = loaded)

    virtual void Load(ChunkReader *chunkReader, uint32_t entryIndex);
    virtual void vslot04() {}
    virtual void Unload();
    virtual void vslot0C() {}
    virtual uint32_t GetType() { return 0; }

    SpeechMissionEntry *GetMissionData() const;
    SpeechFreeDriveEntry *GetFreeDriveData() const;
    uint16_t ParseMissionChunk(void *chunkData);
    uint16_t ParseFreeDriveChunk(void *chunkData);
    void RelocateMissionSubtree(uint8_t **cursorInOut, SpeechMissionEntry **outEntry);
    void LoadBank(void *chunkData);
};

class IActiveLifeBehaviour {
public:
    virtual ~IActiveLifeBehaviour() {}
};

class SpeechChunkProvider : public IActiveLifeBehaviour {
public:
    FixedPtrListPool<VolatilePtrSlot<SpeechChunkWrapper>, 2> m_wrappers; // +0x04 (sentinel at +0x28, size 0x2C)

    SpeechChunkProvider();
    virtual ~SpeechChunkProvider();
    SpeechChunkProvider *ScalarDeletingDtor(uint8_t flags);

    SpeechMissionEntry *FindMissionData(uint32_t missionId) const;
    SpeechFreeDriveEntry *FindFreeDriveData(uint32_t freeDriveId) const;
    bool IsBankLoaded(uint32_t bankId) const;
    bool IsBankUnloaded(uint32_t bankId) const;
};

class SpoolManager {
public:
    bool IsLoaded(uint32_t category, uint32_t bankId) const;
};

// =========================================================================
// Group 8: SFAR Audio Provider
// =========================================================================

struct SfarEntry {
    uint64_t m_surfaceMask; // +0x00
};

class SfarAudioProvider {
public:
    uint8_t                             m_pad_00[0x0C];
    FixedPtrListPool<SfarEntry *, 32>   m_entries; // +0x0C (sentinel at +0x198)

    SfarEntry *FindSurfaceEntry(uint32_t surfaceIndex) const;
};

// =========================================================================
// Engine Service Table
// =========================================================================

class Engine {
public:
    union {
        void *m_serviceSlots[0x200];
        struct {
            uint8_t                         m_pad_000[0x170];
            AnodProvider                   *m_anodProvider;      // +0x170
            uint8_t                         m_pad_174[0x010];
            ScndProviderOwner              *m_scndProviderOwner; // +0x184
            uint8_t                         m_pad_188[0x07C];
            VolatilePtrSlot<SpoolManager>   m_spoolManager;      // +0x204
        };
    };

    static __forceinline Engine *GetSingleton() {
        if (g_Engine == NULL) {
            g_Engine = Engine_GetSingleton();
        }
        return g_Engine;
    }
};

#endif // DSF_SPIKE_CHUNK_PROVIDERS_AUDIO_H
