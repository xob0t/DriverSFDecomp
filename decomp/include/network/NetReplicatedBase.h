#ifndef DSF_NETWORK_NET_REPLICATED_BASE_H
#define DSF_NETWORK_NET_REPLICATED_BASE_H

#include "dsf_decomp.h"
#include "network/NetBitStream.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) \
    typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

class NetReplicatedObject;
class ScriptedBuffer;

// Shared global-namespace SNO/SNV intrusive pool base templates and replicated base classes.
template <typename T>
struct PoolNode {
    PoolNode<T> *prev;  // +0x00 (also next-free when on free list)
    PoolNode<T> *next;  // +0x04
    T            value; // +0x08
};

template <typename T>
struct PoolListBase {
    PoolNode<T> *prev; // +0x00
    PoolNode<T> *next; // +0x04
};

enum PoolNoInitTag { kPoolNoInit };

template <typename T, int Capacity>
struct PoolStorageBase {
    PoolNode<T> *pool_free_head;                          // +0x00
    uint32_t     free_count;                              // +0x04
    uint32_t     active_count;                            // +0x08
    uint8_t      storage[Capacity * sizeof(PoolNode<T>)]; // +0x0C

    PoolStorageBase()
        : pool_free_head(reinterpret_cast<PoolNode<T> *>(storage))
        , free_count(0)
        , active_count(0) {}

    PoolStorageBase(PoolNoInitTag) {}
};

class ScriptedBufferContainer {
public:
    ScriptedBufferContainer();
    virtual ~ScriptedBufferContainer();

    void GetBuffer(ScriptedBuffer *&outBuf, uint8_t bufferIdx);
    void DeserializeAllSlots(NetBitStream *stream);
    static int32_t __cdecl MeasureSerializedSize(NetBitStream *stream);

    int8_t m_bufferPoolIndices[24]; // +0x04
};

class NetComponent {
public:
    virtual void vslot00() = 0;
    virtual void vslot04() = 0;
    virtual void vslot08() = 0;
    virtual void vslot0C() = 0;
    virtual void SetNetId(int32_t netId) = 0;     // +0x10
    virtual void vslot14() = 0;
    virtual void SetIsLocal(bool8_t isLocal) = 0; // +0x18

    NetReplicatedObject *m_owner; // +0x04
};

DSF_LAYOUT_ASSERT(sizeof(PoolNode<uint32_t>) == 0x0C, PoolNode_u32_size);
DSF_LAYOUT_ASSERT(offsetof(PoolNode<uint32_t>, value) == 0x08, PoolNode_u32_value);
DSF_LAYOUT_ASSERT(sizeof(PoolListBase<uint32_t>) == 0x08, PoolListBase_u32_size);
DSF_LAYOUT_ASSERT((sizeof(PoolStorageBase<uint32_t, 2>) == 0x24), PoolStorageBase_u32_2_size);
DSF_LAYOUT_ASSERT(sizeof(ScriptedBufferContainer) == 0x1C, ScriptedBufferContainer_size);
DSF_LAYOUT_ASSERT(offsetof(ScriptedBufferContainer, m_bufferPoolIndices) == 0x04, ScriptedBufferContainer_indices);
DSF_LAYOUT_ASSERT(sizeof(NetComponent) == 0x08, NetComponent_size);
DSF_LAYOUT_ASSERT(offsetof(NetComponent, m_owner) == 0x04, NetComponent_m_owner);

#endif // DSF_NETWORK_NET_REPLICATED_BASE_H
