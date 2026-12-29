#ifndef DSF_WORLD_PHYSICS_FRAGMENT_POOL_H
#define DSF_WORLD_PHYSICS_FRAGMENT_POOL_H

#include "dsf_decomp.h"
#include "world/PropMatrix.h"
#include <stddef.h>

struct FragmentRenderSubmission;

struct PhysicsPropFragment {
    Mat44fEx m_prevWorldMat;      // +0x00 (0x40 bytes)
    Mat44fEx m_localOffsetMat;    // +0x40 (0x40 bytes)
    uint8_t  m_pad80[0x20];       // +0x80
    uint64_t m_modelUid;          // +0xA0
    int32_t  m_modelUidIndex;     // +0xA8
    void    *m_carrierBody;       // +0xAC
    void    *m_physicsConstraint; // +0xB0
    int32_t  m_renderFrameCount;  // +0xB4
    uint8_t  m_padB8[0x04];       // +0xB8
    uint32_t m_ownerTag;          // +0xBC
    uint8_t  m_padC0[0x0C];       // +0xC0
    uint8_t  m_flagCC;            // +0xCC
    uint8_t  m_padCD[0x13];       // total 0xE0

    PhysicsPropFragment();
    ~PhysicsPropFragment();
    void ReleasePhysics();
    bool Init(const void *desc);
    bool InitConstrained(const void *desc);
    bool SpawnRigidBodyAndInit(const void *params);
    void Tick();
    void BuildRenderSubmission(FragmentRenderSubmission *outSub);
    Mat44fEx GetInterpolatedTransform(float interpAlpha, uint32_t frameCounter);
};

#define PHYSICS_FRAGMENT_STATIC_ASSERT(cond, name) typedef char assert_physics_fragment_##name[(cond) ? 1 : -1]
PHYSICS_FRAGMENT_STATIC_ASSERT(sizeof(PhysicsPropFragment) == 0xE0, size);
PHYSICS_FRAGMENT_STATIC_ASSERT(offsetof(PhysicsPropFragment, m_modelUid) == 0xA0, model_uid);
PHYSICS_FRAGMENT_STATIC_ASSERT(offsetof(PhysicsPropFragment, m_carrierBody) == 0xAC, body);
PHYSICS_FRAGMENT_STATIC_ASSERT(offsetof(PhysicsPropFragment, m_ownerTag) == 0xBC, owner_tag);
#undef PHYSICS_FRAGMENT_STATIC_ASSERT

template <typename T>
struct PoolIter {
    IntrusiveNode<T> *m_node;
    __forceinline PoolIter() {}
    __forceinline PoolIter(IntrusiveNode<T> *n) : m_node(n) {}
    __forceinline PoolIter(const PoolIter &o) : m_node(o.m_node) {}
};

template <typename T, int Capacity>
struct FragmentPoolList {
    typedef IntrusiveNode<T> Node;
    typedef PoolIter<T>      Iter;

    Node                    *m_poolFreeHead; // +0x00
    uint32_t                 m_freeCount;    // +0x04
    uint32_t                 m_activeCount;  // +0x08
    uint32_t                 m_pad0C;                                                 // +0x0C
    __declspec(align(8)) uint8_t m_storage[Capacity * sizeof(Node)];                  // +0x10
    IntrusiveListSentinel<T> m_sentinel;

    __forceinline FragmentPoolList()
        : m_freeCount(0), m_activeCount(0) {
        m_poolFreeHead = reinterpret_cast<Node *>(m_storage);
        Node *end = End();
        m_sentinel.next = end;
        m_sentinel.prev = end;
    }

    __forceinline Node *End() {
        return reinterpret_cast<Node *>(&m_sentinel);
    }

    __forceinline Node *StorageBegin() {
        return reinterpret_cast<Node *>(m_storage);
    }
};

struct PhysicsFragmentPool : public FragmentPoolList<PhysicsPropFragment, 32> {
    __forceinline PhysicsFragmentPool() {}
    // Newest at sentinel.next (+0x1D14), oldest at sentinel.prev (+0x1D10).
    void PushFront(const PhysicsPropFragment &val);
    Node *AllocNode(const PhysicsPropFragment &val);
    void ClearPhysics();
    void SplicePhysicsNodeBefore(Iter pos, PhysicsFragmentPool *src, Iter node);
};

#endif // DSF_WORLD_PHYSICS_FRAGMENT_POOL_H
