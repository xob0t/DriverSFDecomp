#ifndef DSF_WORLD_BILL_PROVIDER_H
#define DSF_WORLD_BILL_PROVIDER_H

#include "world/ResourceRegistry.h"
#include "world/ChunkResourceInterfaces.h"

class ChunkReader;

template <uint32_t ListenerCap>
class ListenerProviderBase : public IResourceProvider {
public:
    FixedArray<ProviderListenerPair, ListenerCap> m_listeners;

    __forceinline ListenerProviderBase() {}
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

    virtual void LoadAndDispatchAdd(ChunkReader *chunkReader, uint32_t entryIndex) {}
    virtual void vslot04() {}
    virtual void UnloadAndDispatchRemove() {}
    virtual bool IsReady() { return false; }
    virtual uint32_t GetType() { return 0; }

    bool GetBillboardPosition(int16_t id, Vec4f *outPos);
};

class BillProvider : public ListenerProviderBase<1> {
public:
    BillResourceWrapper m_sharedWrapper; // +0x0010 (size 0x20EC, total 0x20FC)

    virtual ~BillProvider() {}

    ObjectHandle<BillResourceWrapper> AcquireSharedWrapper();
    void ReleaseSharedWrapper(void *wrapper);
    void DispatchAdd(ObjectHandle<BillResourceWrapper> wrapper);
    void DispatchRemove(ObjectHandle<BillResourceWrapper> wrapper);
    bool GetBillboardPosition(int16_t id, Vec4f *outPos);
};

extern ObjectHandle<BillProvider> __cdecl BillProvider_Create();

#define BILL_STATIC_ASSERT(cond, name) typedef char name[(cond) ? 1 : -1]
BILL_STATIC_ASSERT(sizeof(BillPositionLink) == 8 && offsetof(BillPositionLink, next) == 4, assert_bill_link);
BILL_STATIC_ASSERT(sizeof(BillPositionPair) == 0x14 && offsetof(BillPositionPair, m_key) == 0, assert_bill_pair);
BILL_STATIC_ASSERT(offsetof(BillPositionPair, m_value) == 4, assert_bill_position);
BILL_STATIC_ASSERT(sizeof(BillPositionNode) == 0x1C, assert_bill_node);
BILL_STATIC_ASSERT(sizeof(BillPositionRange) == 8 && offsetof(BillPositionRange, second) == 4, assert_bill_range);
BILL_STATIC_ASSERT(sizeof(((BillPositionMap *)0)->m_nodes) == 0x20D0, assert_bill_nodes);
BILL_STATIC_ASSERT(sizeof(BillPositionMap) == 0x20E8, assert_bill_map);
BILL_STATIC_ASSERT(sizeof(BillResourceWrapper) == 0x20EC, assert_bill_wrapper);
BILL_STATIC_ASSERT(sizeof(ListenerProviderBase<1>) == 0x10, assert_bill_listener_base);
BILL_STATIC_ASSERT(sizeof(BillProvider) == 0x20FC, assert_bill_provider);
#undef BILL_STATIC_ASSERT

#endif
