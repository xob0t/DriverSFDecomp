#ifndef DSF_WORLD_ANIMATED_PROP_MANAGER_H
#define DSF_WORLD_ANIMATED_PROP_MANAGER_H

#include "world/AnimatedPropHandle.h"
#include <stddef.h>

struct SpoolCentrePos;

struct PropHandle {
    void    *m_prop;       // +0x00
    int32_t  m_generation; // +0x04
};

struct AnimatedPropListNode {
    AnimatedPropListNode *m_next; // +0x00
    AnimatedPropListNode *m_prev; // +0x04

    __forceinline AnimatedPropListNode() {
        m_prev = this;
        m_next = this;
    }

    __forceinline ~AnimatedPropListNode() {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
        m_next = this;
        m_prev = this;
    }

    __forceinline bool IsEmpty() const {
        return m_next == this && m_prev == this;
    }

    __forceinline void InsertBefore(AnimatedPropListNode *node) {
        if (this != node) {
            node->m_prev->m_next = node->m_next;
            node->m_next->m_prev = node->m_prev;
            node->m_next = this;
            node->m_prev = m_prev;
            node->m_prev->m_next = node;
            node->m_next->m_prev = node;
        }
    }
};

struct AnimatedPropInstance : public AnimatedPropListNode {
    uint8_t m_pad08[0xB8];    // +0x08..+0xBF
    int32_t m_playbackState;  // +0xC0
    uint8_t m_padC4[0x0C];    // +0xC4..+0xCF
    int32_t m_generation;     // +0xD0
    uint8_t m_padD4[0x08];    // +0xD4..+0xDB (total 0xDC)

    AnimatedPropInstance();
    ~AnimatedPropInstance();
    void Release();
    void Update(const SpoolCentrePos *centre, float maxDistSq);
};

class IPropSmashCallback {
public:
    virtual ~IPropSmashCallback() {}
    virtual void VSlot04() = 0;
    virtual void VSlot08() = 0;
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData) = 0; // +0x0C
};

class AnimatedPropManager : public IPropSmashCallback {
public:
    AnimatedPropInstance m_instances[30];       // +0x0004 (30 * 0xDC = 0x19C8)
    AnimatedPropListNode m_freeListSentinel;    // +0x19CC
    AnimatedPropListNode m_activeListSentinel;  // +0x19D4
    float                m_halfRateAccumulator; // +0x19DC

    AnimatedPropManager();
    virtual ~AnimatedPropManager();
    AnimatedPropManager *ScalarDeletingDtor(uint8_t flags);

    virtual void VSlot04() {}
    virtual void VSlot08() {}
    virtual void OnDestroy(PropHandle handle, AnimatedPropInstance *userData);

    void StartPlayback(AnimatedPropHandle handle);
    AnimatedPropHandle EvictOldestIfFull(uint32_t unused1, uint32_t unused2);
    void ReleaseInstance(AnimatedPropInstance *inst);
    __declspec(noinline) void ClearAll();
    void Init();
    void DestroyByHandle(AnimatedPropHandle handle);
    void Tick();
    bool HasAnimationData(uint64_t uid, void **outWrapper);
};

#define ANIMATED_PROP_STATIC_ASSERT(cond, name) typedef char assert_animated_prop_##name[(cond) ? 1 : -1]
ANIMATED_PROP_STATIC_ASSERT(sizeof(AnimatedPropInstance) == 0xDC, instance_size);
ANIMATED_PROP_STATIC_ASSERT(sizeof(IPropSmashCallback) == 4, callback_size);
ANIMATED_PROP_STATIC_ASSERT(sizeof(AnimatedPropManager) == 0x19E0, manager_size);
ANIMATED_PROP_STATIC_ASSERT(__alignof(AnimatedPropManager) == 4, manager_alignment);
#if defined(_MSC_VER) && !defined(__clang__)
ANIMATED_PROP_STATIC_ASSERT(offsetof(AnimatedPropManager, m_instances) == 4, instances);
ANIMATED_PROP_STATIC_ASSERT(offsetof(AnimatedPropManager, m_freeListSentinel) == 0x19CC, free_list);
ANIMATED_PROP_STATIC_ASSERT(offsetof(AnimatedPropManager, m_activeListSentinel) == 0x19D4, active_list);
ANIMATED_PROP_STATIC_ASSERT(offsetof(AnimatedPropManager, m_halfRateAccumulator) == 0x19DC, accumulator);
#endif
#undef ANIMATED_PROP_STATIC_ASSERT

#endif // DSF_WORLD_ANIMATED_PROP_MANAGER_H
