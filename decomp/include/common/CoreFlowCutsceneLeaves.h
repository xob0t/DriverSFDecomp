#ifndef DSF_COREFLOWCUTSCENELEAVES_H
#define DSF_COREFLOWCUTSCENELEAVES_H

#include "common/dsf_base.h"
#include "common/FlowStatePtrArg.h"
#include <stddef.h>

#ifndef DSF_LAYOUT_ASSERT
#define DSF_LAYOUT_ASSERT(condition, name) typedef char dsf_layout_assert_##name[(condition) ? 1 : -1]
#endif

extern "C" {
    uint32_t __cdecl Gear_StrLen(const char *str);
}

template <typename T, int Capacity>
struct FlowPoolList {
    IntrusiveNode<T>         *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    void PushHistoryNode(T *value);

    __forceinline FlowPoolList()
        : pool_free_head(&nodes[0]), free_count(0), active_count(0) {
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
    }

    __forceinline IntrusiveNode<T> *End() {
        return reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
    }
};

template <typename T, int Capacity>
struct FlowServicePoolList {
    IntrusiveNode<T>         *pool_free_head;
    uint32_t                  free_count;
    uint32_t                  active_count;
    IntrusiveNode<T>          nodes[Capacity];
    IntrusiveListSentinel<T>  sentinel;

    __forceinline FlowServicePoolList() {
        pool_free_head = &nodes[0];
        IntrusiveNode<T> *end = reinterpret_cast<IntrusiveNode<T> *>(&sentinel);
        sentinel.next = end;
        sentinel.prev = end;
        free_count = 0;
        active_count = 0;
    }
};

class IActiveLifeBehaviour;

class FlowStateMachine {
public:
    IActiveLifeBehaviour           *m_currentState;        // +0x000
    FlowPoolList<void *, 12>        m_stateList;           // +0x004..+0x0A7 (sentinel @ +0x0A0)
    FlowServicePoolList<void *, 12> m_serviceList;         // +0x0A8..+0x14B (sentinel @ +0x144)
    int32_t                         m_pendingTransitionCmd;// +0x14C
    IntrusiveNode<void *>          *m_pendingTargetNode;   // +0x150
    IntrusiveNode<void *>          *m_wrapFallbackNode;    // +0x154

    FlowStateMachine();
    bool HasActiveState() const;
    void **RegisterStateService(void **outHandle, int32_t slot, FlowStatePtrArg owner);
    void UnregisterStateService(int32_t slot);
    __declspec(noinline) void ExitCurrentState();
    void RequestNextState();
    void RequestPreviousState();
};

typedef FlowPoolList<void *, 12> FlowPoolList12;
DSF_LAYOUT_ASSERT(sizeof(FlowPoolList12) == 0xA4, FixedPoolList12_size);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_currentState) == 0x000, FlowStateMachine_m_currentState);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_stateList) == 0x004, FlowStateMachine_m_stateList);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_serviceList) == 0x0A8, FlowStateMachine_m_serviceList);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_pendingTransitionCmd) == 0x14C, FlowStateMachine_m_pendingTransitionCmd);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_pendingTargetNode) == 0x150, FlowStateMachine_m_pendingTargetNode);
DSF_LAYOUT_ASSERT(offsetof(FlowStateMachine, m_wrapFallbackNode) == 0x154, FlowStateMachine_m_wrapFallbackNode);
DSF_LAYOUT_ASSERT(sizeof(FlowStateMachine) == 0x158, FlowStateMachine_size);

class AnimClipHandle {
public:
    void *m_clip; // +0x00

    AnimClipHandle();
    ~AnimClipHandle();
};

DSF_LAYOUT_ASSERT(sizeof(AnimClipHandle) == 0x04, AnimClipHandle_size);

class LuaBindingManager {
public:
    ~LuaBindingManager();
};

struct AnimIdToken {
    uint32_t m_id;

    AnimIdToken(uint32_t id) : m_id(id) {}
    ~AnimIdToken() {}
};

struct AnimRigAsset {
    uint8_t  m_pad00[0x28]; // +0x00..+0x27
    uint32_t m_rigId;       // +0x28

    AnimIdToken GetRigId() const {
        return AnimIdToken(m_rigId);
    }
};

struct AnimClipAsset {
    uint8_t  m_pad00[0x20]; // +0x00..+0x1F
    uint32_t m_clipId;      // +0x20
    uint8_t  m_pad24[0x18]; // +0x24..+0x3B
    uint32_t m_rigId;       // +0x3C

    AnimIdToken GetClipId() const {
        return AnimIdToken(m_clipId);
    }
    AnimIdToken GetRigId() const {
        return AnimIdToken(m_rigId);
    }
};

template <typename T>
struct AnimAssetHandle {
    T *m_ptr;

    AnimAssetHandle() : m_ptr(0) {}
    explicit AnimAssetHandle(T *ptr) : m_ptr(ptr) {}
    AnimAssetHandle(const AnimAssetHandle &other) : m_ptr(other.m_ptr) {}
};

template <typename T, int Capacity>
struct AnimPtrFixedArray {
    T       *m_data[Capacity];
    uint32_t m_count;

    T *const *Begin() const { return m_data; }
    T *const *End() const { return m_data + m_count; }
};

class AnimClipBank {
public:
    uint32_t                             m_pad00; // +0x000
    AnimPtrFixedArray<AnimClipAsset, 64> m_clips; // +0x004..+0x107

    AnimAssetHandle<AnimClipAsset> FindClipByIdAndRig(uint32_t clipId, const AnimRigAsset *rigAsset) const;
};

class AnimSkeletonBank {
public:
    uint32_t                            m_pad00;     // +0x00
    AnimPtrFixedArray<AnimRigAsset, 16> m_skeletons; // +0x04..+0x47

    AnimAssetHandle<AnimRigAsset> FindById(uint32_t rigId) const;
};

DSF_LAYOUT_ASSERT(sizeof(AnimIdToken) == 0x04, AnimIdToken_size);
DSF_LAYOUT_ASSERT(sizeof(AnimAssetHandle<AnimClipAsset>) == 0x04, AnimAssetHandle_size);
DSF_LAYOUT_ASSERT((sizeof(AnimPtrFixedArray<AnimRigAsset, 16>) == 0x44), AnimPtrFixedArray_size);
DSF_LAYOUT_ASSERT(sizeof(AnimRigAsset) == 0x2C, AnimRigAsset_size);
DSF_LAYOUT_ASSERT(offsetof(AnimRigAsset, m_rigId) == 0x28, AnimRigAsset_rigId);
DSF_LAYOUT_ASSERT(sizeof(AnimClipAsset) == 0x40, AnimClipAsset_size);
DSF_LAYOUT_ASSERT(offsetof(AnimClipAsset, m_clipId) == 0x20, AnimClipAsset_clipId);
DSF_LAYOUT_ASSERT(offsetof(AnimClipAsset, m_rigId) == 0x3C, AnimClipAsset_rigId);
DSF_LAYOUT_ASSERT(sizeof(AnimClipBank) == 0x108, AnimClipBank_size);
DSF_LAYOUT_ASSERT(offsetof(AnimClipBank, m_clips) == 0x04, AnimClipBank_clips);
DSF_LAYOUT_ASSERT(sizeof(AnimSkeletonBank) == 0x48, AnimSkeletonBank_size);
DSF_LAYOUT_ASSERT(offsetof(AnimSkeletonBank, m_skeletons) == 0x04, AnimSkeletonBank_skeletons);

#endif // DSF_COREFLOWCUTSCENELEAVES_H
